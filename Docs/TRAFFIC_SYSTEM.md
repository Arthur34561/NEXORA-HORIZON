# NEXORA: HORIZON — Tráfego urbano (Marco 2.3)

## Sistemas incluídos
- `AHorizonTrafficVehicle`: veículo de tráfego leve, sem física simulada, seguindo uma Spline Route.
- Velocidade de cruzeiro e aceleração/frenagem configuráveis.
- `AHorizonTrafficLight`: ciclo temporizado verde → amarelo → vermelho.
- Veículo consulta o semáforo atribuído e reduz a velocidade até parar antes dele.
- Rotas abertas param no final; splines fechadas permitem circulação contínua.

## Configuração no Unreal Editor
1. Crie uma Blueprint baseada em `AHorizonTrafficVehicle` e atribua um Static Mesh de carro com colisão simples.
2. Adicione um ator com `Spline Component` à cena e desenhe a rota sobre a faixa da rua.
3. No veículo, atribua a referência `Route` à spline. Configure `Route Start Distance` para distribuir carros em posições diferentes.
4. Coloque uma Blueprint baseada em `AHorizonTrafficLight` no ponto de parada e atribua um modelo visual de semáforo.
5. Atribua esse ator ao campo `Traffic Light` do veículo.
6. Duplique veículos com rotas e distâncias iniciais diferentes para criar tráfego.

## Limitações atuais
- Protótipo inicial: cada veículo segue uma única spline e consulta um semáforo atribuído manualmente.
- Não há detecção automática de cruzamentos, troca de faixa, ultrapassagem, prevenção de colisões entre veículos, pedestres ou planejamento de rotas.
- O semáforo possui ciclo lógico, mas materiais/luzes visuais precisam ser configurados na Blueprint.
- O veículo de tráfego usa movimento cinemático por spline, não simulação de rodas.
- Requer compilação e teste no Unreal Engine 5.4; não foi executado neste ambiente.

## Desempenho
- Comece com poucos veículos e aumente após perfil no dispositivo.
- Use meshes e colisões simples.
- Para Android, mantenha a quantidade de veículos e a frequência de atualização reduzidas.
