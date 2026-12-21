#pragma once

#include <string.h>

static const char* const aria_menu_tabs[] = {
    "Home", "Display & Layout", "HD Graphics", "Audio",
    "Controls", "Mods & Campaigns", "Cheats", "Performance & Dev",
};

static inline const char* aria_menu_tab(const char* section, const char* key) {
    if (key && strcmp(key, "display.menu_language") == 0) return aria_menu_tabs[0];
    if (key && strcmp(key, "display.fps_readout") == 0) return aria_menu_tabs[7];
    if (!section) return aria_menu_tabs[0];
    if (strcmp(section, "Display") == 0) return aria_menu_tabs[1];
    if (strcmp(section, "Graphics") == 0 || strcmp(section, "HD Graphics") == 0)
        return aria_menu_tabs[2];
    if (strcmp(section, "Audio") == 0) return aria_menu_tabs[3];
    if (strcmp(section, "Controls") == 0) return aria_menu_tabs[4];
    if (strcmp(section, "Mods & Campaigns") == 0) return aria_menu_tabs[5];
    if (strcmp(section, "Assist & Cheats") == 0 || strcmp(section, "Gameplay & QoL") == 0)
        return aria_menu_tabs[6];
    if (strcmp(section, "Developer & Stage Select") == 0) return aria_menu_tabs[7];
    return aria_menu_tabs[0];
}
