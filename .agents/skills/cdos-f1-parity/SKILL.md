---
name: cdos-f1-parity
description: Desenvolva ou revise fatias de paridade do menu F1 do AriaRecomp usando o menu CDOS como referência visual, com funcionalidades nativas do GBA e evidência verificável.
---

# Paridade do menu F1 com CDOS

Use esta skill para implementar, revisar ou validar uma das seis fatias de paridade do menu F1 descritas em [`docs/CDOS_PARITY.md`](../../../docs/CDOS_PARITY.md).

## Regras do projeto

- Siga a ordem de fatias aprovada: **1, 3, 2, 5, 4, 6**. Conclua a implementação e as verificações automatizadas disponíveis antes de começar a próxima. Acumule os testes manuais do proprietário para o fim quando solicitado.
- Mantenha uma branch e um PR por fatia; a branch e o PR atuais estão listados em `docs/CDOS_PARITY.md`.
- Para o F1, compare a hierarquia, dimensões, cores, coluna de abas, painéis roláveis, botões e rodapé com a referência do CDOS. Preserve as funções próprias da Aria, incluindo oito abas e dez slots; apresente os slots 1–5 de início e mantenha os slots 6–10 acessíveis.
- Na Home, use um único painel rolável com títulos ciano e separadores; não acrescente cartões bordados por seção. A disponibilidade de `Load` deve ser calculada pelo slot da própria linha, independente do slot selecionado globalmente.
- Altere o runtime por adapters CMake pequenos, com âncoras verificadas e fontes geradas em `.local-build`. Não edite `third_party/`, código C++ gerado a partir da ROM, ROMs, BIOS ou saves.
- Use configurações existentes e callbacks tipados. Não apresente controles decorativos ou opções sem implementação como se fossem funcionais.
- Confirme comportamento na janela do jogo quando possível. Separe compilação, testes automatizados, inspeção visual e testes físicos do proprietário; não trate um como prova do outro.
- Inclua opções de escolha do catálogo e mensagens de erro entre as strings EN/PT-BR verificadas. Teste as quatro famílias de glifos e a combinação de um slot selecionado vazio com outro slot que contém save.
- Atualize o spec da fatia, `docs/CDOS_PARITY.md`, `HANDOFF.md`, `ROADMAP.md`, README e `docs/UI_DESIGN_SYSTEM.md` quando o trabalho mudar o status ou os critérios.
- Registre comandos, revisão, resultado e pendências em `logs/verification/`. Inclua no handoff o primeiro passo claro de retomada.

## Fluxo de trabalho

1. Leia `AGENTS.md`, o spec da fatia, `docs/CDOS_PARITY.md`, `HANDOFF.md` e `ROADMAP.md`; confira branch e alterações existentes antes de editar.
2. Localize o ponto de entrada real no app e a API da dependência fixada. Use Serena com o repositório correto para navegação por símbolos quando necessário.
3. Defina o resultado observável e o menor caminho completo; preserve alterações locais não relacionadas.
4. Implemente e automatize regressões relevantes. Para o build MinGW, carregue `compiladores/env-gba.ps1` no mesmo PowerShell da invocação do CMake.
5. Rode os checks requeridos, inspecione a janela quando a mudança for visual, registre evidências e atualize os documentos de acompanhamento antes do PR.
6. Abra ou atualize somente o PR da fatia atual. Não faça merge enquanto houver revisão, CI ou teste manual obrigatório pendente.
