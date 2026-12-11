#pragma once

#include <array>
#include <cstddef>

namespace aria::input {

enum class BindingDevice { Keyboard, Mouse, Gamepad };
inline constexpr std::size_t kGameplayActionCount = 10;
inline constexpr std::size_t kBindingSlots = 2;
inline constexpr std::size_t kBindingDeviceCount = 3;
// SDL2's Guide button is reserved for opening/canceling the host overlay.
// Gamepad codes are stored as SDL_CONTROLLER_BUTTON + 1, with zero unbound.
inline constexpr int kReservedGamepadGuideCode = 6;

// Codes stored in the INI. Zero is unbound. Mouse uses the SDL button number
// and gamepad uses the SDL2 controller button number plus one.
constexpr int BindingCodeLimit(BindingDevice device) {
    switch (device) {
        case BindingDevice::Keyboard: return 511;
        case BindingDevice::Mouse: return 5;
        case BindingDevice::Gamepad: return 21;
    }
    return 0;
}

class GameplayBindings {
public:
    constexpr int Get(BindingDevice device, std::size_t bit, std::size_t slot) const {
        if (!ValidCell(device, bit, slot)) return 0;
        return bindings_[static_cast<std::size_t>(device)][bit][slot];
    }

    constexpr bool Set(BindingDevice device, std::size_t bit, std::size_t slot, int code) {
        if (!SetLegacy(device, bit, slot, code)) return false;
        if (code == 0) return true;

        auto& deviceBindings = bindings_[static_cast<std::size_t>(device)];
        const int* target = &deviceBindings[bit][slot];
        for (auto& action : deviceBindings) {
            for (int& bound : action) {
                if (bound == code && &bound != target) bound = 0;
            }
        }
        return true;
    }

    // Import a stored profile without moving bindings shared by legacy actions.
    constexpr bool SetLegacy(BindingDevice device, std::size_t bit, std::size_t slot, int code) {
        if (!ValidCell(device, bit, slot) || code < 0 || code > BindingCodeLimit(device) ||
            (device == BindingDevice::Gamepad && code == kReservedGamepadGuideCode))
            return false;
        bindings_[static_cast<std::size_t>(device)][bit][slot] = code;
        return true;
    }

    constexpr void Clear() { bindings_ = {}; }

private:
    static constexpr bool ValidCell(BindingDevice device, std::size_t bit, std::size_t slot) {
        return static_cast<std::size_t>(device) < kBindingDeviceCount &&
               bit < kGameplayActionCount && slot < kBindingSlots;
    }

    using ActionBindings = std::array<int, kBindingSlots>;
    using DeviceBindings = std::array<ActionBindings, kGameplayActionCount>;
    std::array<DeviceBindings, kBindingDeviceCount> bindings_{};
};

} // namespace aria::input
