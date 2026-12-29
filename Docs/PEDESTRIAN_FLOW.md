# NEXORA: HORIZON — Fluxo de pedestres (Marco 2.8)

## Recursos
- Rotas alternativas: o pedestre pode escolher uma spline alternativa ao terminar uma rota aberta.
- Seguimento local: pedestres reduzem a velocidade ao alcançar outro pedestre no mesmo sentido.
- Verificação frontal de obstáculos: obstáculos bloqueadores fazem o pedestre parar.
- Spawner de grupos: cria até 40 pedestres por instância, distribuídos ao longo de uma spline, com espaçamento e variação lateral configuráveis.
- Semente aleatória configurável para distribuição reproduzível.

## Configuração
1. Compile o módulo no Unreal Engine 5.4.
2. Em uma Blueprint de pedestre, atribua o mesh e configure colisão para responder a Visibility.
3. Configure `Alternative Routes` com splines válidas para permitir escolha de caminhos no fim de uma rota.
4. Coloque `AHorizonPedestrianSpawner` na cena, atribua `Spawn Route` e `Pedestrian Class`.
5. Ajuste `Pedestrian Count` (máximo 40 por spawner), `Spawn Spacing`, `Lateral Jitter` e `Random Seed`.
6. Evite sobrepor rotas e configure faixas laterais com largura suficiente para os offsets.
7. Para travessias, associe o sinal de pedestres e controle seu estado a partir da lógica do cruzamento.

## Otimização e limites
- Spawner é executado uma vez no BeginPlay; não há despawn, pooling, streaming por distância ou LOD de IA.
- Cada pedestre ainda executa Tick e uma varredura de colisão por frame. Mantenha contagens baixas em dispositivos móveis e faça profiling.
- A evasão é frontal e simples: não calcula trajetórias laterais nem usa NavMesh.
- A escolha de rota ocorre apenas ao terminar uma spline aberta; não existe planejamento global.
- A distribuição lateral é pequena e aleatória, não uma simulação de multidão.
- A integração automática com semáforos de veículos ainda não existe.
- Código foi enviado ao GitHub; compilação e testes no Unreal Engine 5.4 permanecem pendentes.
