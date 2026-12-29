# Tempestades avançadas — Marco 0.8

## Implementado
- Clarões de relâmpago usando uma luz direcional móvel independente.
- Intervalo aleatório configurável entre clarões.
- Duração e intensidade do clarão configuráveis.
- Reprodução opcional de som de trovão, com atraso aleatório após o clarão.
- O sistema só dispara enquanto Weather = Storm.

## Configuração
1. Compile o projeto no Unreal Engine 5.4.
2. Selecione o ator HorizonWeatherController.
3. Defina Weather como Storm.
4. Opcionalmente, atribua um Sound Wave ou Sound Cue ao campo ThunderSound.
5. Ajuste MinSecondsBetweenLightning, MaxSecondsBetweenLightning, LightningFlashIntensity e LightningFlashDuration.
6. Execute o nível para observar os clarões. Sem ThunderSound atribuído, os clarões funcionam sem áudio.

## Limitações
- O clarão é uma iluminação global simplificada, não um raio geométrico visível no céu.
- O som de trovão depende de um áudio fornecido/atribuído no Editor; nenhum áudio externo foi incluído.
- Ainda não há raio atingindo objetos, incêndios, dano, trovões posicionais realistas ou sincronização meteorológica.
- Não compilado nem testado no Unreal Engine 5.4 ou Android.
