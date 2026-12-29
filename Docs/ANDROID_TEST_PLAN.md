# NEXORA: HORIZON — Plano de validação Android

## Resultado da pré-verificação
- Projeto Unreal Engine declarado como 5.4 em `NEXORA_HORIZON.uproject`.
- Configuração Android presente em `Config/DefaultEngine.ini`: ARM64 habilitado e ARMv7 desabilitado.
- Módulo C++ e classes de jogo estão no repositório.
- Nenhum workflow de GitHub Actions foi encontrado em `.github/workflows`.
- A árvore atual não contém uma pasta `Content/` com mapa inicial, assets, materiais ou Blueprints.
- Não foi executado UnrealBuildTool, cook, package ou instalação em dispositivo. Portanto, ainda não existe resultado de compilação ou teste de execução.

## Dispositivo-alvo inicial
Galaxy A16 (Android, ARM64). Tratar este aparelho como alvo de compatibilidade, não como garantia de desempenho.

## Pré-requisitos para gerar APK
1. Abrir o projeto com Unreal Engine 5.4 e os componentes Android correspondentes instalados.
2. Configurar Android SDK, NDK e JDK nas preferências da Unreal Engine, usando as versões exigidas pela instalação UE 5.4.
3. Confirmar que o módulo C++ compila para Android Development.
4. Criar/atribuir um mapa inicial e um GameMode válido; adicionar os assets e Blueprints necessários.
5. Configurar pacote Android, orientação, ícone, permissões mínimas e arquitetura ARM64.
6. Executar Package Project > Android (ASTC ou ETC2, conforme compatibilidade dos assets/dispositivo).
7. Instalar o APK em um dispositivo de teste e registrar logs com Logcat.

## Matriz de testes
| Etapa | Verificação | Critério |
|---|---|---|
| Build | Android Development ARM64 | Compilação sem erros |
| Cook | Conteúdo do mapa inicial | Nenhum asset obrigatório ausente |
| Instalação | APK no dispositivo | Instala e inicia |
| Inicialização | Menu/mapa inicial | Sem encerramento ou tela preta |
| Controles | Toque e teclado/mouse OTG | Movimento e câmera respondem |
| Câmera | Primeira/terceira pessoa | Alternância funcional |
| Mundo | Cidade/terreno/vegetação | Sem crash ou bloqueio |
| Pedestres | Spawner com população baixa | Movimento e semáforo funcionais |
| Estabilidade | Sessão de 10 minutos | Sem crash ou crescimento anormal de memória |
| Desempenho | Perfil de CPU/GPU/memória | Registrar FPS e gargalos; não presumir meta antes da medição |

## Perfil inicial conservador para o primeiro teste
- Resolução de renderização: 0,65–0,75 da resolução nativa.
- Qualidade de sombras: baixa ou desativada.
- Efeitos pós-processamento: baixo.
- Vegetação e pedestres: população reduzida.
- Iluminação dinâmica e efeitos volumétricos: desativados inicialmente.
- Testar primeiro estabilidade; depois aumentar qualidade gradualmente.

## Bloqueios atuais
A ausência de conteúdo inicial e de configuração completa de empacotamento impede declarar o jogo pronto para APK. A compilação precisa ocorrer em uma máquina com Unreal Engine 5.4 e toolchain Android configurados. Este documento é um plano de QA, não um relatório de teste executado.
