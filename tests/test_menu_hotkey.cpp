#include "ui/menu_hotkey.hpp"
#include <cassert>
using namespace aria::ui;
int main() {
    assert(ResolveF1(true,false,false,false,false,false)==F1Action::ToggleMenu);
    assert(ResolveF1(true,false,true,false,false,false)==F1Action::LoadSlotOne);
    assert(ResolveF1(true,false,false,true,false,false)==F1Action::SaveSlotOne);
    assert(ResolveF1(true,true,false,false,false,false)==F1Action::Ignore);
    assert(ResolveF1(false,false,false,false,false,false)==F1Action::Ignore);
    assert(ResolveF1(true,false,true,true,false,false)==F1Action::Ignore);
    assert(ResolveF1(true,false,false,false,true,false)==F1Action::Ignore);
    assert(ResolveF1(true,false,false,false,false,true)==F1Action::Ignore);
}
