# Compilação Android pela nuvem — situação e limites

## O que foi configurado
O workflow `.github/workflows/android-preflight.yml` executa automaticamente no GitHub Actions para verificar:
- Descriptor do projeto Unreal Engine 5.4 e módulo NexoraHorizon.
- Configuração Android ARM64.
- Estrutura básica do módulo C++.

## O que este workflow NÃO faz
O runner Ubuntu padrão do GitHub não inclui Unreal Engine 5.4 nem o toolchain Android configurado para essa versão. A licença e a distribuição do Unreal Engine também impedem presumir que seja possível instalar o engine de forma automática e irrestrita no runner.
Por isso, este workflow não compila o C++, não faz cook e não gera APK. Ele é apenas uma pré-verificação automatizada do repositório.

## O que falta para uma compilação real
1. Um runner remoto autorizado com Unreal Engine 5.4 instalado e configurado.
2. Android SDK, NDK e JDK nas versões compatíveis com UE 5.4.
3. Acesso autorizado ao engine e configuração de ambiente.
4. Conteúdo inicial do jogo: mapa, assets, materiais e Blueprints. A pasta `Content/` ainda não está presente no repositório.
5. Build/cook/package ARM64 e instalação para teste em dispositivo.

## Como acompanhar
Abra a aba **Actions** do repositório e consulte **Android readiness preflight**. O workflow pode confirmar a estrutura/configuração, mas um resultado verde não significa que um APK foi criado.
