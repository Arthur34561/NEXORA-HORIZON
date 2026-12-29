# NEXORA: HORIZON — Direção urbana inteligente (Marco 2.4)

## Novos recursos
- Verificação de obstáculos à frente por varredura de colisão esférica.
- Seguimento de veículos no mesmo sentido, com redução progressiva da velocidade conforme a distância diminui.
- Frenagem diante de obstáculos bloqueadores e veículos em sentido contrário.
- Compatibilidade com a lógica de semáforos já existente.
- Parâmetros ajustáveis por instância: distância de detecção, raio da verificação, distância mínima de seguimento e fator de velocidade.

## Configuração
1. Atualize/compile o módulo C++ no Unreal Engine 5.4.
2. Garanta que os meshes dos veículos tenham colisão habilitada e respondam ao canal Visibility.
3. Mantenha as rotas alinhadas ao eixo frontal dos veículos; a verificação de obstáculos usa o vetor frontal do ator.
4. Ajuste `Obstacle Detection Distance`, `Obstacle Check Radius` e `Minimum Following Distance` conforme o tamanho dos veículos.
5. Para Android, comece com poucos carros e raio/distância de detecção modestos; faça profiling antes de aumentar a frota.

## Limitações
- A prevenção é local e frontal; não há troca de faixa, ultrapassagem, planejamento de cruzamentos ou navegação dinâmica.
- Obstáculos bloqueadores são tratados como motivo para parar; não existe desvio automático.
- A detecção depende das configurações de colisão dos atores.
- A varredura ocorre a cada Tick de cada veículo; uma frota grande pode exigir atualização em intervalos ou escalonamento.
- O comportamento é cinemático e segue splines, sem física de rodas ou suspensão.
- Código ainda precisa ser compilado e validado em uma instalação do Unreal Engine 5.4.
