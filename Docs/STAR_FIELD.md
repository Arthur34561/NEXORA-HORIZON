# Céu estrelado — Marco 0.6

## Implementação
`AHorizonStarField` distribui pontos de estrela proceduralmente na semiesfera superior usando uma semente fixa. O campo acompanha a posição do jogador e usa instâncias de malha para reduzir o custo de desenho.

## Configuração no Unreal Editor
1. Compile o módulo C++.
2. Coloque um ator `HorizonDayNightCycle` no nível.
3. Adicione `HorizonStarField`.
4. Aponte `DayNightController` para o ciclo dia/noite, caso a busca automática não encontre o ator.
5. Defina um material emissivo simples no campo `StarMaterial`. Use emissive branco/azulado e sem textura complexa.
6. Ajuste StarCount. Para Android, comece com 300–600 estrelas.

## Comportamento
- As estrelas aparecem quando o relógio está entre 18:14 e 05:46 aproximadamente (limiares normalizados 0.76 e 0.24).
- O conjunto acompanha o jogador para manter o céu distante durante a exploração.
- RandomSeed mantém a distribuição reproduzível.

## Limitações
- A primeira versão alterna visibilidade, sem fade gradual.
- Não cria constelações, nebulosas, lua ou nuvens.
- O material emissivo precisa ser atribuído no Editor para obter brilho visual.
- Ainda não foi compilado nem testado no Unreal Engine 5.4 ou Android.
