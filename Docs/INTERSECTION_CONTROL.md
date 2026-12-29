# NEXORA: HORIZON — Cruzamentos coordenados (Marco 2.5)

## O que foi adicionado
- `AHorizonIntersectionController` coordena dois grupos de semáforos de um cruzamento.
- Sequência segura: Grupo A verde → amarelo → todos vermelhos (limpeza) → Grupo B verde → amarelo → todos vermelhos.
- Semáforos controlados externamente deixam de executar seus ciclos individuais.
- Durações de verde, amarelo e intervalo totalmente vermelho são configuráveis.
- Os veículos existentes continuam consultando `ShouldStopForTraffic`; portanto, respeitam os estados coordenados sem alteração no sistema de rota.

## Configuração no Unreal Editor
1. Compile o módulo C++.
2. Coloque um ator `AHorizonIntersectionController` no cruzamento.
3. Adicione as referências dos semáforos da primeira direção em `Group A` e da direção conflitante em `Group B`.
4. Cada veículo deve continuar apontando para o semáforo correspondente à sua aproximação.
5. Ajuste os tempos do controlador e valide o cruzamento em baixa velocidade antes de aumentar o tráfego.
6. Não coloque movimentos conflitantes no mesmo grupo. Agrupe apenas aproximações que possam receber verde simultaneamente com segurança.

## Limitações e validação
- O controlador coordena dois grupos por cruzamento; não calcula tempos adaptativos nem detecta filas.
- Não há detecção automática de cruzamentos, pedestres, prioridade de emergência ou coordenação entre vários cruzamentos.
- Os meshes e indicadores visuais dos semáforos ainda precisam ser configurados na Blueprint.
- Semáforos atribuídos diretamente aos veículos devem ser os mesmos controlados pelo ator de interseção.
- Requer compilação e teste no Unreal Engine 5.4; não foi compilado neste ambiente.
