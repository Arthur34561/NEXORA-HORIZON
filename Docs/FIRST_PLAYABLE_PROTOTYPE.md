# NEXORA: HORIZON — primeiro protótipo de inicialização

## O que esta etapa prepara
- O GameMode cria um piso temporário com colisão ao iniciar a partida.
- O GameMode gera um pequeno distrito greybox: 2 × 2 quadras, sem postes para reduzir o custo inicial.
- O GameMode cria um PlayerStart em runtime, antes de existir um mapa de conteúdo.
- A configuração Android habilita o joystick virtual padrão da Unreal e mantém o alvo ARM64.
- Os mapeamentos de teclado continuam disponíveis; foram acrescentados eixos básicos de natação e a ação de interação.

## Limites conhecidos
- Esta é uma cena temporária gerada por C++, não um mapa artístico final.
- O personagem ainda não tem malha, esqueleto ou animações atribuídos; câmera e cápsula servem para validar inicialização e movimento.
- O joystick virtual padrão precisa ser verificado no dispositivo; câmera, corrida e interação ainda não têm botões táteis personalizados.
- Não há assets próprios, materiais finais, áudio ou streaming de mundo aberto nesta etapa.
- Nenhuma compilação Unreal, cook, APK ou instalação foi executada nesta alteração. O runner GitHub comum não possui Unreal Engine 5.4 configurada.

## Próxima validação
1. Compilar o módulo no Unreal Engine 5.4.
2. Abrir em Standalone e verificar spawn, colisão do piso e geração da cidade.
3. Empacotar Android Development para ARM64 em um runner autorizado com UE 5.4 e toolchain Android compatível.
4. Instalar no Galaxy A16 e verificar joystick, câmera, desempenho e estabilidade.
