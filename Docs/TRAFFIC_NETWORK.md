# NEXORA: HORIZON — Coordenação de rede viária (Marco 2.6)

## Recursos
- `AHorizonTrafficNetworkCoordinator` aplica offsets de tempo a vários controladores de cruzamento.
- Cada cruzamento pode iniciar em um ponto diferente do mesmo ciclo semafórico.
- O offset é calculado sobre a sequência completa: A verde → A amarelo → todos vermelhos → B verde → B amarelo → todos vermelhos.
- Os controladores continuam executando seus ciclos localmente após a sincronização inicial.
- Isso permite configurar uma onda verde simples em corredores com cruzamentos espaçados.

## Configuração
1. Compile o módulo no Unreal Engine 5.4.
2. Coloque um `AHorizonTrafficNetworkCoordinator` na cena.
3. Adicione cada `AHorizonIntersectionController` à lista `Intersections`.
4. Defina `Offset Seconds` para cada cruzamento. Use offsets progressivos conforme o tempo estimado de deslocamento entre cruzamentos.
5. Todos os cruzamentos da mesma coordenação devem usar durações de verde, amarelo e intervalo vermelho compatíveis.
6. Verifique manualmente se os grupos A/B representam movimentos seguros em cada cruzamento.

## Limitações
- Sincronização por offsets fixos, aplicada uma vez no início; não há comunicação adaptativa em tempo real.
- Não estima velocidade média do tráfego nem calcula offsets automaticamente a partir da distância.
- Não coordena fases de geometria arbitrária: cada cruzamento continua limitado a dois grupos de movimentos.
- Mudanças posteriores nas durações de um cruzamento podem desalinhar a rede.
- Requer configuração e teste no Editor; ainda não foi compilado no Unreal Engine 5.4.
