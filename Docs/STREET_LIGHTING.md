# Iluminação funcional das ruas — Marco 0.5

## O que foi adicionado
`AHorizonStreetLighting` cria Point Lights reais em posições alinhadas à grade do gerador de cidade. As luzes ficam apagadas durante o dia e acendem à noite usando o relógio de `AHorizonDayNightCycle`.

## Como configurar no mapa
1. Compile o módulo C++.
2. Mantenha um ator `HorizonDayNightCycle` no nível.
3. Adicione um ator `HorizonStreetLighting`.
4. Configure BlocksPerSide, BlockSize e StreetWidth com os mesmos valores do `HorizonCityGenerator`.
5. Se necessário, arraste o ator de ciclo dia/noite para `DayNightController`. Se ficar vazio, o controlador tenta localizar um automaticamente.
6. Ajuste LampSpacing, MaxActiveLights, LightIntensity e AttenuationRadius.

## Desempenho
- O número de luzes é limitado por `MaxActiveLights` (1 a 64; padrão 48).
- As luzes não projetam sombras dinâmicas.
- A verificação do horário ocorre em intervalos, não a cada frame.
- Para Android, comece com 8–16 luzes e valide o desempenho no dispositivo.

## Limitações
- As posições usam a mesma grade e dimensões configuráveis do gerador. Os valores precisam coincidir.
- O controlador não altera o material emissivo das cabeças geométricas dos postes.
- A iluminação depende de suporte a luzes móveis no perfil de renderização do projeto.
- Ainda não foi compilado nem testado no Unreal Engine 5.4 ou Android.
