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
        {"Normal gameplay", "Jogo normal"},
        {"Turn the cheat master switch off.", "Desative as trapaças."},
        {"Training profile", "Perfil de treino"},
        {"Enable infinite HP and MP. This replaces the current cheat settings.",
         "Ative HP e MP infinitos. Isso substitui os ajustes atuais de trapaças."},
        {"EWRAM address", "Endereço na EWRAM"},
        {"Enter a hex address from 02000000 to 0203FFFF.",
         "Informe um endereço hexadecimal de 02000000 a 0203FFFF."},
        {"EWRAM byte", "Byte na EWRAM"},
        {"View the current byte or stage a hex value from 00 to FF.",
         "Consulte o byte atual ou prepare um valor hexadecimal de 00 a FF."},
        {"Write EWRAM byte", "Gravar byte na EWRAM"},
        {"Write the staged byte on the next gameplay frame.",
         "Grave o byte preparado no próximo quadro de jogo."},
        {"Performance & Dev", "Desempenho e dev"},
        {"Display", "Tela"},
        {"Pause when unfocused", "Pausar ao perder o foco"},
        {"Pause gameplay while another window has focus.", "Pause o jogo enquanto outra janela tem o foco."},
        {"Mute when unfocused", "Silenciar ao perder o foco"},
        {"Silence game audio while another window has focus.", "Silencie o jogo enquanto outra janela tem o foco."},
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
        {"Resume game", "Retomar jogo"},
        {"Close settings and return to the game.", "Feche as configurações e volte ao jogo."},
        {"State slot", "Slot de estado"},
        {"SRAM file path", "Caminho do arquivo SRAM"},
        {"Enter the path of a 32 KiB .sav. Export needs a new file.",
         "Informe o caminho de um .sav de 32 KiB. A exportação exige um arquivo novo."},
        {"Import SRAM and exit", "Importar SRAM e sair"},
        {"Back up the active save, replace it, and exit. Reopen the game to use it.",
         "Crie um backup do save atual, substitua-o e saia. Reabra o jogo para usá-lo."},
        {"Export SRAM", "Exportar SRAM"},
        {"Write current SRAM to the new .sav path.", "Grave a SRAM atual no novo caminho .sav."},
        {"SRAM exported", "SRAM exportada"},
        {"SRAM transfer failed", "Falha na transferência de SRAM"},
        {"Save state", "Salvar estado"},
        {"Load state", "Carregar estado"},
        {"Save the current position to this slot.", "Salve a posição atual neste slot."},
        {"Restore the selected state slot.", "Restaure o estado do slot selecionado."},
        {"Select", "Selecionar"},
        {"OPEN", "ABRIR"},
        {"On", "Ativado"},
        {"Off", "Desativado"},
        {"Unavailable", "Indisponível"},
        {"Saved", "Salvo"},
        {"Done", "Concluído"},
        {"Fullscreen", "Tela cheia"},
        {"Choose windowed or fullscreen output.", "Escolha entre janela e tela cheia."},
        {"Windowed", "Janela"},
        {"Borderless", "Sem bordas"},
        {"Exclusive", "Exclusiva"},
        {"Window scale", "Escala da janela"},
        {"Resize the window in native-size steps.", "Redimensione a janela em múltiplos da resolução nativa."},
        {"View mode", "Modo de exibição"},
        {"Native, fixed widescreen, or live window aspect.",
         "Use a proporção nativa, widescreen fixo ou a proporção da janela."},
        {"Linear filter", "Filtro linear"},
        {"Smooth the final game image.", "Suavize a imagem final do jogo."},
        {"Volume", "Volume"},
        {"Enable or mute game audio output.", "Ative ou silencie o áudio do jogo."},
        {"Set the in-game mixer volume.", "Ajuste o volume do áudio do jogo."},
        {"Enable save states, fast-forward, and rewind.",
         "Ative estados salvos, avanço rápido e retrocesso."},
        {"Fast-forward", "Avanço rápido"},
        {"Run without the normal frame limiter until switched off.",
         "Suspenda o limite de quadros até desativar o avanço rápido."},
        {"Fast-forward speed", "Velocidade do avanço rápido"},
        {"Target emulation multiplier while fast-forward is active.",
         "Ajuste o multiplicador de velocidade durante o avanço rápido."},
        {"Rewind 1 second", "Retroceder 1 segundo"},
        {"Return to an earlier point kept in temporary memory.",
         "Volte a um ponto anterior mantido na memória temporária."},
        {"Back", "Voltar"},
    };
    for (const auto& translation : translations) {
        if (translation.english == english) return translation.portuguese;
    }
    return english;
}

} // namespace aria::ui
