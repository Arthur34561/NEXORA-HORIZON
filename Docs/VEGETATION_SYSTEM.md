# Vegetação procedural — Marco 1.1

## Recursos
- Novo ator `AHorizonVegetationSpawner` com duas camadas HISM: árvores e grupos de grama.
- Malhas e materiais atribuídos pelo Editor; nenhuma malha externa é presumida.
- Distribuição pseudoaleatória reproduzível por RandomSeed.
- Densidade regional radial: área central livre e redução gradual de densidade na borda.
- Contagem limitada: até 500 árvores e 3.000 grupos de grama por ator.
- Opcionalmente procura o chão por trace de visibilidade; se o trace falhar, não posiciona aquela instância.
- Geração manual pelo botão GenerateVegetation e limpeza pelo botão ClearVegetation.
- Geração automática no BeginPlay desativada por padrão.

## Configuração
1. Compile no Unreal Engine 5.4.
2. Coloque `HorizonVegetationSpawner` em uma região de floresta.
3. Atribua TreeMesh e/ou GrassMesh; opcionalmente atribua materiais.
4. Ajuste SpawnRadius, TreeCount, GrassCount, ClearRadius e EdgeDensity.
5. Com bTraceGround ativo, garanta que o terreno bloqueie o canal Visibility.
6. Use GenerateVegetation no painel Details para criar as instâncias.

## Desempenho
- HISM agrupa instâncias e oferece culling hierárquico.
- Sombras de grama ficam desativadas por padrão; colisão das instâncias também.
- Em Android, comece com aproximadamente 30–60 árvores e 200–500 grupos de grama por região e teste no dispositivo.
- Para mapas extensos, use vários atores em células/regiões e carregamento por World Partition ou streaming equivalente, em vez de um único ator gigante.

## Limitações
- O sistema instancia malhas fornecidas pelo projeto; não inclui modelos de árvores ou grama.
- A densidade é radial e uniforme em cada ator, não um sistema de biomas baseado em mapas de calor.
- Não faz pintura automática em Landscape Layers nem verifica sobreposição entre copas.
- A vegetação só balança se os materiais aplicarem os parâmetros da MPC do HorizonWindController ao World Position Offset.
- Ainda não compilado nem testado no Unreal Engine 5.4 ou Android.
