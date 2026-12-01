#pragma once
namespace aria::ui {
enum class F1Action { Ignore, ToggleMenu, LoadSlotOne, SaveSlotOne };
// SDL modifier flags are decoded at the host boundary. Only unmodified F1
// toggles; Shift+F1 and Ctrl+F1 preserve access to slot one.
constexpr F1Action ResolveF1(bool pressed, bool repeat, bool ctrl, bool shift, bool alt, bool gui) {
    if (!pressed || repeat || alt || gui || (ctrl && shift)) return F1Action::Ignore;
    if (shift) return F1Action::SaveSlotOne;
    if (ctrl) return F1Action::LoadSlotOne;
    return F1Action::ToggleMenu;
}
}
