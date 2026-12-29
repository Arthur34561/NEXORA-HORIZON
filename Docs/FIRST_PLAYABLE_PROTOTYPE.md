# NEXORA: HORIZON — protótipo inicial e controles móveis

## Cena de inicialização
- O GameMode cria um piso temporário com colisão ao iniciar.
- O distrito greybox usa 2 × 2 quadras, sem postes para reduzir o custo inicial.
- Um PlayerStart é criado em runtime.
- O mapa de entrada é o mapa básico da Unreal; a cena de teste é montada pelo GameMode.

## Perfil de desempenho Android
- O perfil Android começa em qualidade geral baixa, distância de visão baixa, sombras baixas e limite de 30 FPS; o jogador pode elevar as opções no menu.
- `Config/DefaultDeviceProfiles.ini` desativa Mobile HDR e MSAA por padrão e reduz distância de visão e anisotropia para priorizar compatibilidade e estabilidade em aparelhos móveis.
- As preferências do HUD são gravadas em `GameUserSettings.ini`, separado das configurações padrão do projeto.

## Controles Android
- Joystick virtual padrão da Unreal: movimento e direção.
- HUD UMG criado em C++ depois do login do jogador.
- JUMP: pressionar/saltar.
- RUN: correr enquanto o botão estiver pressionado.
- CAM: alternar primeira e terceira pessoa.
- USE: tentar entrar em um veículo apontado pela câmera.
- Ao assumir um veículo, o HUD troca automaticamente para BRAKE (pressionar para frear) e EXIT (sair do veículo).
- Joystick esquerdo: MoveForward/MoveRight (mapeados para Gamepad_LeftY/LeftX).
- Joystick direito: câmera (Gamepad_RightX/RightY), com sensibilidades independentes configuráveis no personagem e no veículo.
- O GameMode usa o modo de entrada GameAndUI para permitir interação dos botões UMG sem abandonar o input do jogo.
- A marca NEXORA aparece no canto superior esquerdo.

## Otimização dinâmica de desempenho
- AUTO: ON acompanha FPS médio em janelas de aproximadamente 1 segundo.
- Se a média ficar abaixo de 80% do limite configurado por 8 segundos, reduz um nível de qualidade geral, distância e sombras.
- Se a média ficar acima de 92% do limite por 25 segundos, recupera um nível, até o máximo High.
- A opção AUTO pode ser desligada no menu; os valores ajustados são salvos junto às preferências.
- O mecanismo usa histerese temporal para evitar mudanças a cada oscilação curta; não mede temperatura ou uso de memória.

## Menu de configurações móveis
- SETTINGS abre/fecha ajustes rápidos durante a partida.
- SENS - / SENS + ajusta a sensibilidade da câmera (0,2x a 2,0x) no personagem ou veículo atualmente controlado.
- HUD - / HUD + ajusta o tamanho dos botões de ação (0,7x a 1,4x).
- GFX alterna qualidade geral entre Low, Medium e High via UGameUserSettings.
- DIST alterna distância de visão entre Low, Medium e High.
- SHADOW alterna qualidade de sombras entre Low, Medium e High.
- FPS alterna limite de quadros entre 30, 45 e 60 FPS; o limite efetivo depende do aparelho, do VSync e da configuração gráfica.
- Os três ajustes adicionais são gravados em `GameUserSettings.ini` junto das demais configurações e aplicados pelo `UGameUserSettings`.
- Sensibilidade, escala do HUD e nível gráfico são gravados em `Game.ini` na seção `NEXORA.Mobile` de `GameUserSettings.ini` e recarregados ao criar o HUD.
- O nível gráfico também é aplicado e salvo por `UGameUserSettings`. O impacto real dos níveis gráficos precisa ser medido no aparelho.

## Limites e validação pendente
- O ajuste dinâmico é uma heurística baseada no tempo de quadro observado pelo HUD; precisa de medição em aparelho real e pode ser refinado com telemetria Android.
- A posição e a aparência dos controles precisam ser conferidas em tela real, especialmente em paisagem e em diferentes proporções.
- O joystick padrão, os botões UMG e o movimento da câmera ainda não foram testados em Android.
- Não existe ainda malha/esqueleto/animação final do personagem, veículos posicionados, mapa artístico, materiais ou streaming de mundo.
- O projeto ainda não foi compilado pelo Unreal Engine 5.4. O workflow GitHub é apenas uma verificação estática de arquivos e configuração; não gera APK.

## Próximos passos
1. Compilar no Unreal Engine 5.4 e corrigir erros reais do UHT/C++.
2. Ajustar layout e escala dos botões após teste em dispositivo.
3. Medir no aparelho o custo de distância, sombras e limite de FPS; esses presets não garantem um FPS fixo.
4. Empacotar Android Development para ARM64 em ambiente autorizado com UE 5.4 e toolchain compatível.
5. Instalar no Galaxy A16 e medir inicialização, FPS, temperatura e estabilidade.
