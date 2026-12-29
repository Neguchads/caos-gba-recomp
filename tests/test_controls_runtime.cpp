#define SDL_MAIN_HANDLED
#include "input/sdl_gameplay_bindings.hpp"
#include "ui/gameplay_controls_panel.hpp"

#include <cassert>
#include <string_view>

using namespace aria::input;
using namespace aria::ui;

namespace {
GameplayBindings persisted;
bool saveAllowed = true;
bool isCustomized = false;

bool save(const GameplayBindings& bindings, bool customized) {
    if (!saveAllowed) return false;
    persisted = bindings;
    isCustomized = customized;
    return true;
}

SDL_Event key(SDL_Scancode scan, bool repeat = false) {
    SDL_Event event{};
    event.type = SDL_KEYDOWN;
    event.key.keysym.scancode = scan;
    event.key.repeat = repeat;
    return event;
}

SDL_Event mouse(Uint8 button, int x, int y) {
    SDL_Event event{};
    event.type = SDL_MOUSEBUTTONDOWN;
    event.button.button = button;
    event.button.x = x;
    event.button.y = y;
    return event;
}

SDL_Event pad(Uint8 button, SDL_JoystickID instance) {
    SDL_Event event{};
    event.type = SDL_CONTROLLERBUTTONDOWN;
    event.cbutton.button = button;
    event.cbutton.which = instance;
    return event;
}
}

int main() {
    saveGameplayBindings = save;
    displayedGameplayBindings = PcGameplayBindings();
    assert(displayedGameplayBindings.Get(BindingDevice::Keyboard, 6, 0) == SDL_SCANCODE_W);
    assert(displayedGameplayBindings.Get(BindingDevice::Mouse, 1, 0) == SDL_BUTTON_LEFT);

    controlCapture = BindingCell{BindingDevice::Keyboard, 0, 1};
    assert(CaptureControlEvent(key(SDL_SCANCODE_T, true), 6));
    assert(controlCapture);
    SDL_Event window{};
    window.type = SDL_WINDOWEVENT;
    assert(!CaptureControlEvent(window, 6));
    assert(CaptureControlEvent(key(SDL_SCANCODE_T), 6));
    assert(!controlCapture && isCustomized);
    assert(persisted.Get(BindingDevice::Keyboard, 0, 1) == SDL_SCANCODE_T);

    controlCapture = BindingCell{BindingDevice::Mouse, 0, 1};
    mouseCaptureTarget = {10, 20, 110, 60};
    assert(!CaptureControlEvent(mouse(SDL_BUTTON_LEFT, 125, 40), 6));
    assert(controlCapture);
    assert(CaptureControlEvent(mouse(SDL_BUTTON_X2, 40, 40), 6));
    assert(!controlCapture);
    assert(persisted.Get(BindingDevice::Mouse, 0, 1) == SDL_BUTTON_X2);

    controlCapture = BindingCell{BindingDevice::Gamepad, 0, 1};
    assert(CaptureControlEvent(pad(SDL_CONTROLLER_BUTTON_B, 7), 6));
    assert(controlCapture);
    assert(CaptureControlEvent(pad(SDL_CONTROLLER_BUTTON_B, 6), 6));
    assert(!controlCapture);
    assert(persisted.Get(BindingDevice::Gamepad, 0, 1) == SDL_CONTROLLER_BUTTON_B + 1);
    assert(persisted.Get(BindingDevice::Gamepad, 1, 0) == 0);
    const auto guideLabel = controls_panel::InputLabel(
        BindingDevice::Gamepad, kReservedGamepadGuideCode, true);
    assert(std::string_view(guideLabel.text) == "Guia (reservado)");
    controlCapture = BindingCell{BindingDevice::Gamepad, 0, 1};
    assert(CaptureControlEvent(pad(SDL_CONTROLLER_BUTTON_GUIDE, 6), 6));
    assert(!controlCapture);
    assert(persisted.Get(BindingDevice::Gamepad, 0, 1) == SDL_CONTROLLER_BUTTON_B + 1);

    controlCapture = BindingCell{BindingDevice::Keyboard, 1, 0};
    assert(CaptureControlEvent(key(SDL_SCANCODE_ESCAPE), 6));
    assert(!controlCapture);
    assert(persisted.Get(BindingDevice::Keyboard, 1, 0) == SDL_SCANCODE_J);
    saveAllowed = false;
    controlCapture = BindingCell{BindingDevice::Keyboard, 1, 0};
    assert(CaptureControlEvent(key(SDL_SCANCODE_O), 6));
    assert(controlsSaveFailed);
    assert(displayedGameplayBindings.Get(BindingDevice::Keyboard, 1, 0) == SDL_SCANCODE_J);
    saveAllowed = true;

    Uint8 keyboard[SDL_NUM_SCANCODES]{};
    keyboard[SDL_SCANCODE_T] = 1;
    assert(PollGameplayButtons(persisted, keyboard, SDL_NUM_SCANCODES, 0, nullptr) ==
           (GBA_KEY_MASK & ~GBA_KEY_A));
    keyboard[SDL_SCANCODE_T] = 0;
    assert(PollGameplayButtons(persisted, keyboard, SDL_NUM_SCANCODES,
                              SDL_BUTTON(SDL_BUTTON_X2), nullptr) == (GBA_KEY_MASK & ~GBA_KEY_A));
    assert(ApplyAnalogDirections(GBA_KEY_MASK, 6553, 0, 0.2f) == GBA_KEY_MASK);
    assert(ApplyAnalogDirections(GBA_KEY_MASK, 6554, -6554, 0.2f) ==
           (GBA_KEY_MASK & ~GBA_KEY_RIGHT & ~GBA_KEY_UP));

    controlClear = BindingCell{BindingDevice::Keyboard, 0, 1};
    ApplyControlsCommand(nullptr, persisted);
    assert(persisted.Get(BindingDevice::Keyboard, 0, 1) == 0);
    controlsCommand = ControlsCommand::ClearAll;
    ApplyControlsCommand(nullptr, persisted);
    assert(PollGameplayButtons(persisted, keyboard, SDL_NUM_SCANCODES,
                              SDL_BUTTON(SDL_BUTTON_X2), nullptr) == GBA_KEY_MASK);
    controlsCommand = ControlsCommand::RestoreDefaults;
    ApplyControlsCommand(nullptr, persisted);
    assert(!isCustomized);

    constexpr std::array<SDL_Scancode, kGameplayActionCount> classicKeyboard{
        SDL_SCANCODE_Z, SDL_SCANCODE_X, SDL_SCANCODE_BACKSPACE, SDL_SCANCODE_RETURN,
        SDL_SCANCODE_RIGHT, SDL_SCANCODE_LEFT, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN,
        SDL_SCANCODE_A, SDL_SCANCODE_S,
    };
    controlsCommand = ControlsCommand::ClassicGba;
    ApplyControlsCommand(classicKeyboard.data(), persisted);
    assert(isCustomized);
    assert(persisted.Get(BindingDevice::Keyboard, 0, 0) == SDL_SCANCODE_Z);
    assert(persisted.Get(BindingDevice::Gamepad, 0, 0) == SDL_CONTROLLER_BUTTON_A + 1);
    controlsCommand = ControlsCommand::PcWasd;
    ApplyControlsCommand(classicKeyboard.data(), persisted);
    assert(persisted.Get(BindingDevice::Keyboard, 6, 0) == SDL_SCANCODE_W);
    assert(persisted.Get(BindingDevice::Mouse, 1, 0) == SDL_BUTTON_LEFT);

#if SDL_VERSION_ATLEAST(2, 0, 14)
    assert(SDL_Init(SDL_INIT_GAMECONTROLLER) == 0);
    const int index = SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,
                       SDL_CONTROLLER_AXIS_MAX, SDL_CONTROLLER_BUTTON_MAX, 0);
    assert(index >= 0);
    auto* controller = SDL_GameControllerOpen(index);
    assert(controller);
    auto bindings = PcGameplayBindings();
    bindings.Set(BindingDevice::Gamepad, 0, 1, SDL_CONTROLLER_BUTTON_X + 1);
    assert(SDL_JoystickSetVirtualButton(SDL_GameControllerGetJoystick(controller),
                                      SDL_CONTROLLER_BUTTON_X, 1) == 0);
    SDL_GameControllerUpdate();
    assert(PollGameplayButtons(bindings, keyboard, SDL_NUM_SCANCODES, 0, controller) ==
           (GBA_KEY_MASK & ~GBA_KEY_A));
    SDL_GameControllerClose(controller);
    assert(SDL_JoystickDetachVirtual(index) == 0);
    SDL_Quit();
#endif

#if SDL_VERSION_ATLEAST(2, 0, 18)
    assert(SDL_setenv("SDL_VIDEODRIVER", "dummy", 1) == 0);
    assert(SDL_Init(SDL_INIT_VIDEO) == 0);
    auto* window720 = SDL_CreateWindow("capture-coordinates", 0, 0, 720, 480, SDL_WINDOW_HIDDEN);
    assert(window720);
    auto* renderer = SDL_CreateRenderer(window720, -1, SDL_RENDERER_SOFTWARE);
    assert(renderer && SDL_RenderSetLogicalSize(renderer, 240, 160) == 0);
    displayedGameplayBindings = persisted;
    mouseCaptureTarget = {200, 140, 280, 220};
    controlCapture = BindingCell{BindingDevice::Mouse, 1, 0};
    const auto logicalClick = mouse(SDL_BUTTON_LEFT, 80, 60);
    assert(!CaptureControlEvent(logicalClick, 6));
    assert(CaptureControlEvent(WindowMouseCaptureEvent(logicalClick, renderer), 6));
    assert(persisted.Get(BindingDevice::Mouse, 1, 0) == SDL_BUTTON_LEFT);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window720);
    SDL_Quit();
#endif
}
