# Ciclo dia/noite — Marco 0.3

## Implementação
O ator `AHorizonDayNightCycle` controla uma luz direcional móvel (sol) e uma Sky Light móvel (iluminação ambiente). O relógio é normalizado de 0 a 1 e avança conforme `DayLengthSeconds`.

## Como usar no Unreal Engine 5.4
1. Compile o módulo `NexoraHorizon`.
2. Abra o mapa principal.
3. No painel Place Actors, procure por `HorizonDayNightCycle` e arraste uma instância para o nível.
4. Ajuste `StartTimeOfDay` e `DayLengthSeconds` no Details.
5. Execute o nível para observar a rotação e a intensidade da luz.

## Parâmetros
- `StartTimeOfDay`: 0.00 meia-noite; 0.25 nascer do sol; 0.50 meio-dia; 0.75 pôr do sol.
- `DayLengthSeconds`: duração de um dia completo em segundos.
- `DaySunIntensity`: intensidade máxima da luz direcional.
- `DayAmbientIntensity` / `NightAmbientIntensity`: intensidade ambiente diurna/noturna.
- `SunYaw`: direção horizontal do percurso solar.

## Limitações atuais
- A Sky Light é móvel, mas não faz captura contínua da cena; reflexos e iluminação indireta podem precisar de captura/ajuste adicional.
- Este marco ainda não adiciona lua visível, estrelas, nuvens dinâmicas, exposição automática ou iluminação individual dos postes.
- O código ainda precisa ser compilado e validado no Unreal Engine 5.4, incluindo teste no alvo Android.
