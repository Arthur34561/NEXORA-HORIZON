# Transições graduais de clima — Marco 0.9

## Implementado
- Nova função Blueprint-callable `TransitionToWeather(NewWeather, DurationSeconds)`.
- Interpolação suave entre Clear, Overcast, Fog, Rain e Storm.
- Densidade e cor da neblina, intensidade de chuva e intensidades das luzes Sun/Sky são interpoladas.
- Curva Ease In/Out para evitar mudanças bruscas.
- Duração configurável por chamada; duração zero aplica o estado imediatamente.
- Relâmpagos permanecem bloqueados até a intensidade da chuva atingir aproximadamente 95% durante a entrada em Storm.

## Uso
1. Compile o projeto no Unreal Engine 5.4.
2. Coloque `HorizonWeatherController` no nível e atribua opcionalmente SunToControl e SkyToControl.
3. A partir de Blueprint ou C++, chame, por exemplo:
   `TransitionToWeather(EHorizonWeather::Rain, 18.0f)`
4. Para alternar instantaneamente, use `ApplyWeather()` ou chame a transição com duração zero.

## Limitações e desempenho
- O controlador atualiza a interpolação no Tick já usado pelo sistema de tempestade (intervalo de 0,05 s).
- A transição não cria nuvens, poças, respingos, vento físico ou áudio de chuva.
- O ator de chuva existente acompanha RainStrength e deve estar presente no nível para visualizar a precipitação.
- Se a transição for chamada novamente antes de terminar, ela parte dos valores visuais atuais.
- Código ainda não compilado nem testado no Unreal Engine 5.4 ou Android.
