# Chuva e tempestade — Marco 0.7

## O que foi implementado
- O controlador climático agora oferece Clear, Overcast, Fog, Rain e Storm.
- Rain e Storm ajustam neblina, cor atmosférica e intensidade de iluminação.
- `AHorizonRainEffect` cria uma reserva limitada de gotas usando instâncias de malha.
- A chuva acompanha o jogador e aumenta a quantidade ativa conforme RainStrength.

## Configuração no Unreal Editor
1. Compile o módulo C++.
2. Mantenha um `HorizonWeatherController` no nível.
3. Adicione `HorizonRainEffect` ao nível.
4. Se necessário, associe o campo WeatherController ao ator climático.
5. Atribua um material translúcido/emissivo simples em RainMaterial.
6. Escolha Rain ou Storm no campo Weather do controlador e pressione ApplyWeather.
7. Para Android, comece com MaxRainStreaks entre 150 e 350.

## Limitações desta primeira versão
- A chuva usa instâncias de malha, não Niagara.
- Ainda não há colisão, respingos no chão, poças, áudio, trovões ou relâmpagos.
- A chuva não altera a física nem a dirigibilidade.
- O material deve ser configurado no Editor para uma aparência adequada.
- Ainda não foi compilado nem testado no Unreal Engine 5.4 ou Android.
