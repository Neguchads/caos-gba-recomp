#pragma once

#include <string_view>

namespace aria::ui {

inline constexpr char kMenuLanguageKey[] = "display.menu_language";

inline const char* MenuText(bool portuguese, const char* english) {
    if (!portuguese || !english) return english;
    struct Translation {
        std::string_view english;
        const char* portuguese;
    };
    constexpr Translation translations[] = {
        {"Menu language", "Idioma do menu"},
        {"Choose the language for F1 settings.", "Escolha o idioma do menu F1."},
        {"Home", "Início"},
        {"Display & Layout", "Tela e layout"},
        {"Mods & Campaigns", "Mods e campanhas"},
        {"Cheats", "Trapaças"},
        {"Performance & Dev", "Desempenho e dev"},
        {"Display", "Tela"},
        {"HD Graphics", "Gráficos HD"},
        {"Graphics", "Gráficos"},
        {"Audio", "Áudio"},
        {"Controls", "Controles"},
        {"System", "Sistema"},
        {"Assist Tools", "Ferramentas de assistência"},
        {"Assist & Cheats", "Assistência e trapaças"},
        {"Gameplay & QoL", "Jogabilidade e qualidade de vida"},
        {"Developer & Stage Select", "Desenvolvimento e seleção de fase"},
        {"Settings", "Configurações"},
        {"Search settings...", "Buscar configurações..."},
        {"No matching settings", "Nenhuma configuração encontrada"},
        {"Tap a section or setting", "Selecione uma seção ou configuração"},
        {"Resume", "Retomar"},
        {"Select", "Selecionar"},
        {"Back", "Voltar"},
    };
    for (const auto& translation : translations) {
        if (translation.english == english) return translation.portuguese;
    }
    return english;
}

} // namespace aria::ui
