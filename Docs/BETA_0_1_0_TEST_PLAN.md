# NEXORA: HORIZON — Beta 0.1.0

## Objetivo
Primeira rodada de validação do protótipo NEXORA: HORIZON (Unreal Engine 5.4), com foco em estabilidade da base C++, inicialização, controles e desempenho móvel. Esta branch congela a evolução de funcionalidades durante a preparação do beta.

## Estado real do pacote
- Projeto Unreal: `NEXORA_HORIZON.uproject`, Engine Association 5.4.
- Código C++ e configurações estão versionados.
- O repositório ainda não contém um mapa Unreal `.umap` nem conteúdo final suficiente para um pacote jogável completo.
- O workflow Android preflight faz verificações estáticas. Ele **não** compila Unreal, não executa o UnrealBuildTool, não cozinha conteúdo e não gera APK.
- Não existe binário beta Android/Windows validado neste momento.

## Requisitos para compilar com Unreal Engine 5.4
Em um computador Windows com Unreal Engine 5.4 instalado:
1. Instalar Visual Studio 2022 com workload Desktop development with C++, Game development with C++, Windows 10/11 SDK e ferramentas MSVC compatíveis.
2. Instalar os componentes Android exigidos pela documentação do UE 5.4 (Android Studio/SDK, NDK e JDK nas versões indicadas pelo próprio UE 5.4).
3. Clonar esta branch e abrir `NEXORA_HORIZON.uproject`.
4. Gerar os project files para Visual Studio e compilar a configuração Development Editor para Win64.
5. Corrigir todos os erros de compilação antes de iniciar o teste de jogo.
6. Para Android, configurar SDK/NDK/JDK no editor, compilar/cook para Android ASTC ou ETC2 conforme suporte do aparelho e gerar APK de teste.
7. Instalar o APK em um dispositivo de teste e validar inicialização, controles touch, HUD, câmera, movimento e estabilidade.

## Comandos de referência (Windows)
Executar no prompt de desenvolvedor do Visual Studio, ajustando o caminho da instalação:
```bat
" C:\Program Files\Epic Games\UE_5.4\Engine\Build\BatchFiles\Build.bat" NexoraHorizonEditor Win64 Development -Project="%CD%\NEXORA_HORIZON.uproject" -WaitMutex -NoHotReload
```
Para empacotamento Android, preferir o Project Launcher/Packaging do próprio UE 5.4 depois que a compilação Editor passar e os SDKs estiverem configurados. O comando acima é apenas referência para a compilação Win64 Editor, não gera APK.

## Roteiro de teste beta
- [ ] Projeto abre no Unreal 5.4 sem erro de descriptor.
- [ ] Módulo C++ compila em Development Editor.
- [ ] Mundo inicia e cria GameMode/PlayerStart.
- [ ] Personagem anda, corre, pula e alterna câmera.
- [ ] HUD touch aparece e responde a toque.
- [ ] Ciclo dia/noite e clima atualizam sem travamentos.
- [ ] Veículos permitem entrar/sair e responder aos controles.
- [ ] NPCs aparecem, seguem rotinas e não provocam crashes.
- [ ] Casas/interiores e atividades domésticas são verificadas.
- [ ] SaveGame persiste necessidades, economia e relações.
- [ ] Teste Android: inicialização, orientação, memória, FPS e aquecimento.
- [ ] Logs de crash e warnings são registrados por etapa.

## Limitação de execução
A compilação real exige Unreal Engine 5.4 e toolchain C++/Android instalados. Um runner padrão do GitHub Actions não possui esses componentes. Não se deve marcar o beta como compilado ou APK pronto até que a compilação e o teste em dispositivo tenham sido executados e seus logs registrados.
