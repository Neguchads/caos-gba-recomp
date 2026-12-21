# RecompLauncher local integration

SDK reference: [e6430cab](https://github.com/elripalda/RecompLauncher-SDK/tree/e6430cab2579e50f953e04c79e25f55234e877b8). Build locally from a verified ROM, then:

```sh
python scripts/package_recomplauncher.py --exe .local-build/aria_recomp --output .local-launcher
```

Use .exe on Windows. In RecompLauncher choose Add a build and select the folder. The manifest passes the original ROM and a dedicated data/saves/player.sav path. State slots use the battery path. The installation contains generated native game code and must not be redistributed. No hosted build or auto-prepare distribution is claimed. The local contract tests exercise staging and manifest identity; actual launcher application validation remains pending.

## Windows MinGW runtime

The MSYS2 SDL2 compatibility DLL loads SDL3 dynamically. The packaging script
detects this case and stages SDL3 and, when required, libiconv from the trusted
runtime directory. It also copies available component license notices.

```powershell
. ../../compiladores/env-gba.ps1 -Quiet
python scripts/package_recomplauncher.py --exe .local-build/aria_recomp.exe --runtime-dir C:/msys64/mingw64/bin --output .local-build/release-0.1.0-rc.3
```

Use a new output directory. In Developer tools, choose Add a build and select
that directory. Select the user's verified USA v1.0 ROM during setup. The
candidate was launched directly in a Windows window with only System32 on
PATH. The manifest passed the pinned SDK JSON schema. The launcher application's
own Add a build and Play flow remains to be checked.

To verify a candidate's command line and save path in a disposable copy, run
the following with your local ROM path. The test leaves the candidate intact.

```powershell
python scripts/verify_launcher_candidate.py --candidate .local-build/release-0.1.0-rc.3 --rom "G:/path/to/your.gba"
```

## Validação local da aplicação — 2026-12-19

A candidata rc.3 foi adicionada pelo botão **Adicionar build local** ao RecompLauncher 0.95.0-beta.2 instalado neste PC. A biblioteca mostra **Castlevania: Aria of Sorrow Recomp (local developer build)**. O launcher indica quatro itens para conferir e nenhum save. A ROM USA local confere com o SHA-1 esperado. Não cliquei em **Jogar**; o fluxo Play segue pendente.

Esta operação só criou uma entrada na biblioteca local. Não houve upload, envio de arquivos, cadastro público nem publicação no catálogo RecompLauncher. A distribuição continua bloqueada pela revisão jurídica em docs/DEFINITIVE_RELEASE.md.

## Candidata privada atual — rc.4

A candidata Windows mais recente está em `.local-build/release-0.1.0-rc.4` e suas notas versionadas ficam em `release/0.1.0-rc.4/NOTES.md`. O pacote contém código de jogo gerado localmente e não pode ser distribuído enquanto os gates legais e de release estiverem abertos. Não anexar ao GitHub nem publicar no catálogo.

O manifesto `recomplauncher.json` continua sem versão embutida; ele descreve somente o fluxo local de ROM e save. A entrada já existente na biblioteca do aplicativo ainda corresponde à rc.3. Esta atualização documental não adiciona a rc.4 ao aplicativo e não executa **Jogar**. A validação de salvar na estátua, reiniciar a aplicação e carregar o slot continua pendente.
