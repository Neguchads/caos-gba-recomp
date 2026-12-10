#pragma once
#include <string>
#include <string_view>
namespace aria::ui {

inline char menuSearchQuery[96]{};
inline bool menuSearchOpen = false;
inline bool menuSearchNeedsFocus = false;

inline void ResetMenuSearch() {
    menuSearchQuery[0] = 0;
    menuSearchOpen = false;
    menuSearchNeedsFocus = false;
}

inline void OpenMenuSearch() {
    menuSearchQuery[0] = 0;
    menuSearchOpen = true;
    menuSearchNeedsFocus = true;
}

enum class SearchNavigation { Card, Back };

inline bool MenuSearchActive(std::string_view query) {
    return query.find_first_not_of(" \t\r\n") != std::string_view::npos;
}

inline bool ConsumeSearchNavigation(char* query, SearchNavigation navigation) {
    if (!MenuSearchActive(query)) return false;
    if (navigation == SearchNavigation::Back) query[0] = 0;
    return true;
}

// Locale-independent ASCII plus common Latin-1 accents in UTF-8. Unknown
// bytes remain intact; never apply locale-sensitive tolower to signed bytes.
inline std::string FoldSearch(std::string_view input) {
    std::string out;
    for (size_t i = 0; i < input.size(); ++i) {
        unsigned char c = input[i];
        if (c >= 'A' && c <= 'Z') { out += char(c + 32); continue; }
        if (c == 0xc3 && i + 1 < input.size()) {
            unsigned char d = input[i + 1];
            if (d >= 0x80 && d <= 0x9e) d += 0x20;
            char folded = 0;
            if (d >= 0xa0 && d <= 0xa5) folded = 'a';
            else if (d == 0xa7) folded = 'c';
            else if (d >= 0xa8 && d <= 0xab) folded = 'e';
            else if (d >= 0xac && d <= 0xaf) folded = 'i';
            else if (d == 0xb1) folded = 'n';
            else if (d >= 0xb2 && d <= 0xb6) folded = 'o';
            else if (d >= 0xb9 && d <= 0xbc) folded = 'u';
            else if (d == 0xbd || d == 0xbf) folded = 'y';
            if (folded) { out += folded; ++i; continue; }
        }
        out += char(c);
    }
    return out;
}
inline bool MenuSearchMatch(std::string_view text, std::string_view query) {
    const auto hay = FoldSearch(text), needle = FoldSearch(query);
    size_t start = 0;
    bool any = false;
    while ((start = needle.find_first_not_of(" \t\r\n", start)) != std::string::npos) {
        size_t end = needle.find_first_of(" \t\r\n", start);
        auto token = needle.substr(start, end == std::string::npos ? end : end-start);
        if (hay.find(token) == std::string::npos) return false;
        any = true;
        if (end == std::string::npos) break;
        start = end;
    }
    return any;
}
}
