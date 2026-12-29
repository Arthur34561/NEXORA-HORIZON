# NEXORA: HORIZON — Pedestres e travessias (Marco 2.7)

## Componentes
- `AHorizonPedestrian`: personagem de pedestre cinemático que percorre uma Spline Route.
- `AHorizonPedestrianSignal`: sinal lógico com estados Stop, Walk e FlashingClearance.
- O pedestre reduz a velocidade e aguarda quando se aproxima do sinal em Stop ou Flashing Clearance.
- Velocidade, aceleração, distância de detecção e posição inicial são configuráveis.
- Rotas abertas param no fim; rotas fechadas permitem circulação contínua.

## Configuração no Unreal Editor
1. Compile o módulo C++ no Unreal Engine 5.4.
2. Crie uma Blueprint baseada em `AHorizonPedestrian` e atribua um Static Mesh apropriado.
3. Crie uma Spline Component para a calçada e atribua-a em `Walking Route`.
4. Posicione uma Blueprint baseada em `AHorizonPedestrianSignal` junto à faixa e atribua-a em `Crossing Signal`.
5. Configure os estados do sinal por Blueprint usando `SetPedestrianState`. O estado inicial padrão é Stop.
6. Use animação de caminhada em uma Blueprint/Animation Blueprint separada; este protótipo apenas move o ator pela spline.

## Segurança e limitações
- O sinal de pedestres é manual e não sincroniza automaticamente com os semáforos de veículos. Mantenha-o em Stop até que a lógica do cruzamento autorize a travessia.
- Não há detecção de multidões, desvio de obstáculos, grupos, navmesh, animações, colisão física ou travessia adaptativa.
- A verificação de sinal usa distância frontal e lateral simples; alinhe a spline e o sinal cuidadosamente.
- Comece com poucos pedestres no Android e faça profiling.
- Código enviado ao repositório; compilação e testes no Unreal Engine 5.4 ainda pendentes.
