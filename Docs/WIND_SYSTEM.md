# Sistema global de vento — Marco 1.0

## Implementado
- Novo ator `AHorizonWindController`.
- Publica direção, intensidade-base e rajadas em uma Material Parameter Collection (MPC).
- Intensidade do vento aumenta gradualmente com RainStrength do controlador meteorológico.
- Rajadas variam com uma onda senoidal leve.
- Atualização limitada por intervalo configurável (padrão: 0,1 s), sem depender de Niagara.
- Busca automaticamente um `AHorizonWeatherController` no nível, se a referência não for atribuída.

## Configuração no Unreal Engine 5.4
1. Crie uma Material Parameter Collection chamada, por exemplo, `MPC_NEXORA_Wind`.
2. Adicione um Vector Parameter `NEXORA_WindDirection`.
3. Adicione Scalar Parameters `NEXORA_WindStrength` e `NEXORA_WindGust`.
4. Coloque um ator `HorizonWindController` no nível e atribua a MPC.
5. Nos materiais de folhas/grama, leia os parâmetros com nós Collection Parameter.
6. Use a direção e a intensidade para deslocar vértices no World Position Offset, com deslocamento menor na base da planta e maior nas pontas.
7. Ajuste os parâmetros do controlador e mantenha deslocamentos modestos para evitar deformações excessivas.

## Integração com clima
- Sem referência meteorológica, o controlador usa apenas BaseWindStrength.
- Com `HorizonWeatherController`, RainStrength acrescenta vento durante chuva e tempestade.
- A interpolação de clima do Marco 0.9 alimenta o vento sem acoplamento direto entre os atores.

## Limitações
- O ator apenas publica parâmetros globais; não altera automaticamente materiais existentes.
- A vegetação só balança depois que seus materiais consomem a MPC e aplicam World Position Offset.
- Não há simulação física de árvores, colisão, vento localizado entre edifícios ou áudio.
- Ainda não foi compilado nem testado no Unreal Engine 5.4 ou Android.
- Para Android, começar com atualização a cada 0,1–0,2 s e deslocamento de vértices conservador.
