#include "ui/menu_search.hpp"
#include <cassert>
using aria::ui::MenuSearchMatch;
int main() {
    assert(MenuSearchMatch("HD Graphics / Adaptive widescreen", "wide graphics"));
    assert(MenuSearchMatch("Camera Câmera / áudio", "CÂMERA AUDIO"));
    assert(MenuSearchMatch("Save state slot", "  STATE\t save "));
    assert(!MenuSearchMatch("Save state", "save audio"));
    assert(!MenuSearchMatch("Save state", ""));
    assert(!MenuSearchMatch("Save state", "  \t "));
    assert(MenuSearchMatch("Gameplay & QoL", "qol"));
    assert(!MenuSearchMatch("abc", "\xc3"));
}
