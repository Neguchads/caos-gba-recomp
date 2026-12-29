#include "ui/menu_search.hpp"
#include <cassert>
using aria::ui::MenuSearchMatch;
int main() {
    assert(MenuSearchMatch("HD Graphics / Adaptive widescreen", "wide graphics"));
    assert(MenuSearchMatch("Camera Câmera / áudio", "CÂMERA AUDIO"));
    assert(MenuSearchMatch("Save state slot", "  STATE\t save "));
    char query[] = "SRAM";
    using aria::ui::ConsumeSearchNavigation;
    using aria::ui::SearchNavigation;
    assert(ConsumeSearchNavigation(query, SearchNavigation::Card));
    assert(aria::ui::MenuSearchActive(query));
    assert(ConsumeSearchNavigation(query, SearchNavigation::Back));
    assert(!ConsumeSearchNavigation(query, SearchNavigation::Card));
    char blank[] = " \t";
    assert(!ConsumeSearchNavigation(blank, SearchNavigation::Card));
    assert(!MenuSearchMatch("Save state", "save audio"));
    assert(!MenuSearchMatch("Save state", ""));
    assert(!MenuSearchMatch("Save state", "  \t "));
    assert(MenuSearchMatch("Gameplay & QoL", "qol"));
    assert(!MenuSearchMatch("abc", "\xc3"));
    aria::ui::OpenMenuSearch();
    assert(aria::ui::menuSearchOpen);
    assert(!aria::ui::MenuSearchActive(aria::ui::menuSearchQuery));
    aria::ui::ResetMenuSearch();
    assert(!aria::ui::menuSearchOpen);
    assert(!aria::ui::MenuSearchActive(aria::ui::menuSearchQuery));
}
