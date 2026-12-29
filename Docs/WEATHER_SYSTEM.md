# Sistema inicial de clima — Marco 0.4

## Estados disponíveis
- **Clear:** neblina atmosférica mínima.
- **Overcast:** atmosfera mais densa e redução de intensidade das luzes atribuídas.
- **Fog:** neblina mais intensa e menor alcance visual.

## Instalação
1. Compile o módulo C++ no Unreal Engine 5.4.
2. Adicione um ator `HorizonWeatherController` ao mapa.
3. Escolha `Weather` no painel Details.
4. Ajuste as densidades e cores da neblina.
5. Opcionalmente, atribua referências às componentes de luz direcional e Sky Light no campo `SunToControl` e `SkyToControl`.

## Observações técnicas
- Este controlador não cria chuva, partículas, áudio ou nuvens volumétricas. Esses recursos dependem de assets e sistemas adicionais.
- As referências de luz são opcionais. Para evitar acumular multiplicadores quando `ApplyWeather` é chamado repetidamente, o próximo passo deve guardar as intensidades-base antes de alterar as luzes.
- A aparência final depende de exposição, Sky Atmosphere, materiais e configuração de renderização do mapa.
- Código ainda não compilado nem testado no Unreal Engine 5.4 ou Android.
