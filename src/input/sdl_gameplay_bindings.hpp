#pragma once

#include "config/config_system.hpp"
#include "input/action_system.hpp"
#include "ui/gameplay_control_capture.hpp"

#include <SDL.h>
#include <array>

namespace aria::input {

static_assert(kReservedGamepadGuideCode == SDL_CONTROLLER_BUTTON_GUIDE + 1);

inline constexpr std::array<SDL_GameControllerButton, kGameplayActionCount> kClassicPad{
    SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_B, SDL_CONTROLLER_BUTTON_BACK,
    SDL_CONTROLLER_BUTTON_START, SDL_CONTROLLER_BUTTON_DPAD_RIGHT, SDL_CONTROLLER_BUTTON_DPAD_LEFT,
    SDL_CONTROLLER_BUTTON_DPAD_UP, SDL_CONTROLLER_BUTTON_DPAD_DOWN,
    SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_CONTROLLER_BUTTON_LEFTSHOULDER,
};

inline GameplayBindings DefaultGameplayBindings(const SDL_Scancode* keyboard) {
    GameplayBindings bindings;
    for (std::size_t bit = 0; bit < kGameplayActionCount; ++bit) {
        bindings.SetLegacy(BindingDevice::Keyboard, bit, 0, keyboard[bit]);
        bindings.SetLegacy(BindingDevice::Gamepad, bit, 0, kClassicPad[bit] + 1);
    }
    return bindings;
}

inline GameplayBindings PcGameplayBindings() {
    constexpr std::array<SDL_Scancode, kGameplayActionCount> keyboard{
        SDL_SCANCODE_SPACE, SDL_SCANCODE_J, SDL_SCANCODE_M, SDL_SCANCODE_RETURN,
        SDL_SCANCODE_D, SDL_SCANCODE_A, SDL_SCANCODE_W, SDL_SCANCODE_S,
        SDL_SCANCODE_K, SDL_SCANCODE_LSHIFT,
    };
    auto bindings = DefaultGameplayBindings(keyboard.data());
    bindings.Set(BindingDevice::Mouse, 1, 0, SDL_BUTTON_LEFT);
    bindings.Set(BindingDevice::Mouse, 8, 0, SDL_BUTTON_RIGHT);
    bindings.Set(BindingDevice::Mouse, 9, 0, SDL_BUTTON_X1);
    return bindings;
}

inline std::uint16_t PollGameplayButtons(const GameplayBindings& bindings,
        const Uint8* keyboard, int keyboardCount, Uint32 mouse, SDL_GameController* pad) {
    std::uint16_t keys = GBA_KEY_MASK;
    for (std::size_t bit = 0; bit < kGameplayActionCount; ++bit) {
        for (std::size_t slot = 0; slot < kBindingSlots; ++slot) {
            const int key = bindings.Get(BindingDevice::Keyboard, bit, slot);
            const int button = bindings.Get(BindingDevice::Mouse, bit, slot);
            const int padCode = bindings.Get(BindingDevice::Gamepad, bit, slot);
            if ((key > 0 && key < keyboardCount && keyboard[key]) ||
                (button > 0 && (mouse & SDL_BUTTON(button))) ||
                (pad && padCode > 0 && padCode <= SDL_CONTROLLER_BUTTON_MAX &&
                 SDL_GameControllerGetButton(pad, static_cast<SDL_GameControllerButton>(padCode - 1)))) {
                keys &= static_cast<std::uint16_t>(~(1u << bit));
                break;
            }
        }
    }
    return keys;
}

inline std::uint16_t ApplyAnalogDirections(std::uint16_t keys, int x, int y, float deadzone) {
    const int threshold = static_cast<int>(deadzone * 32767.0f);
    if (x > threshold) keys &= static_cast<std::uint16_t>(~GBA_KEY_RIGHT);
    if (x < -threshold) keys &= static_cast<std::uint16_t>(~GBA_KEY_LEFT);
    if (y > threshold) keys &= static_cast<std::uint16_t>(~GBA_KEY_DOWN);
    if (y < -threshold) keys &= static_cast<std::uint16_t>(~GBA_KEY_UP);
    return keys;
}

inline void RefreshControlsPreview(const GameplayBindings& bindings, SDL_GameController* pad) {
    using namespace aria::ui;
    displayedGameplayBindings = bindings;
    static const bool labelsInitialized = [] {
        for (std::size_t key = 1; key < gameplayKeyLabels.size(); ++key)
            gameplayKeyLabels[key] = SDL_GetScancodeName(static_cast<SDL_Scancode>(key));
        return true;
    }();
    (void)labelsInitialized;

    controlsPadFamily = ControlsPadFamily::Xbox;
#if SDL_VERSION_ATLEAST(2, 0, 14)
    if (pad) {
        switch (SDL_GameControllerGetType(pad)) {
            case SDL_CONTROLLER_TYPE_PS4:
            case SDL_CONTROLLER_TYPE_PS5: controlsPadFamily = ControlsPadFamily::PlayStation; break;
            case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO: controlsPadFamily = ControlsPadFamily::Nintendo; break;
            default: break;
        }
    }
#endif
#ifdef SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS
    controlsNintendoUsesLabels = SDL_GetHintBoolean(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, SDL_TRUE);
#endif
}

inline bool CommitControlsBinding(const GameplayBindings& bindings, bool customized = true) {
    using namespace aria::ui;
    controlsSaveFailed = !saveGameplayBindings || !saveGameplayBindings(bindings, customized);
    if (!controlsSaveFailed) displayedGameplayBindings = bindings;
    return !controlsSaveFailed;
}

inline void ApplyControlsCommand(const SDL_Scancode* classicKeyboard,
                                 const GameplayBindings& effective) {
    using namespace aria::ui;
    if (controlClear) {
        auto next = effective;
        const auto cell = *controlClear;
        controlClear.reset();
        if (next.Set(cell.device, cell.bit, cell.slot, 0)) CommitControlsBinding(next);
    }
    const auto command = controlsCommand;
    controlsCommand = ControlsCommand::None;
    switch (command) {
        case ControlsCommand::None: break;
        case ControlsCommand::ClearAll: CommitControlsBinding({}); break;
        case ControlsCommand::RestoreDefaults: CommitControlsBinding({}, false); break;
        case ControlsCommand::ClassicGba: CommitControlsBinding(DefaultGameplayBindings(classicKeyboard)); break;
        case ControlsCommand::PcWasd: CommitControlsBinding(PcGameplayBindings()); break;
    }
}

inline SDL_Event WindowMouseCaptureEvent(const SDL_Event& event, SDL_Renderer* renderer) {
    SDL_Event capture = event;
    // SDL's logical presentation scales the queued mouse event. The
    // ImGui capture target is measured in window coordinates.
#if SDL_VERSION_ATLEAST(2, 0, 18)
    SDL_RenderLogicalToWindow(renderer, static_cast<float>(event.button.x),
        static_cast<float>(event.button.y), &capture.button.x, &capture.button.y);
#else
    (void)renderer;
    SDL_GetMouseState(&capture.button.x, &capture.button.y);
#endif
    return capture;
}

inline bool CaptureControlEvent(const SDL_Event& event, SDL_JoystickID activePad) {
    using namespace aria::ui;
    if (!controlCapture) return false;
    const bool keyboard = event.type == SDL_KEYDOWN || event.type == SDL_KEYUP;
    const bool pad = event.type == SDL_CONTROLLERBUTTONDOWN || event.type == SDL_CONTROLLERBUTTONUP;
    const auto cell = *controlCapture;
    if ((event.type == SDL_KEYDOWN && (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE ||
                                       event.key.keysym.scancode == SDL_SCANCODE_F1)) ||
        (event.type == SDL_CONTROLLERBUTTONDOWN && event.cbutton.which == activePad &&
         (event.cbutton.button == SDL_CONTROLLER_BUTTON_GUIDE ||
          (event.cbutton.button == SDL_CONTROLLER_BUTTON_B && cell.device != BindingDevice::Gamepad)))) {
        controlCapture.reset();
        return true;
    }

    int code = 0;
    if (event.type == SDL_KEYDOWN && !event.key.repeat && cell.device == BindingDevice::Keyboard &&
        event.key.keysym.scancode != SDL_SCANCODE_F12) {
        code = event.key.keysym.scancode;
    } else if (event.type == SDL_CONTROLLERBUTTONDOWN && cell.device == BindingDevice::Gamepad &&
               event.cbutton.which == activePad) {
        code = event.cbutton.button + 1;
    } else if (event.type == SDL_MOUSEBUTTONDOWN && cell.device == BindingDevice::Mouse &&
               mouseCaptureTarget.Contains(static_cast<float>(event.button.x), static_cast<float>(event.button.y))) {
        code = event.button.button;
    }

    if (code != 0) {
        auto next = displayedGameplayBindings;
        if (next.Set(cell.device, cell.bit, cell.slot, code)) {
            CommitControlsBinding(next);
            controlCapture.reset();
        }
        return true;
    }
    // Leave mouse UI affordances and window/hotplug events available.
    return keyboard || pad;
}

} // namespace aria::input
