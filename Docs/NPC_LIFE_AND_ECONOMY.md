# NEXORA: HORIZON — população, famílias, escola e empresas

## Dados de cada NPC
Cada perfil possui ID persistente planejado, nome, idade, estado civil, cônjuge, pais, filhos, residência, ocupação, empregador, empresas próprias, escola e rotina diária.

Faixas de vida:
- Criança: 0–12 anos.
- Adolescente: 13–17 anos.
- Adulto: 18–59 anos.
- Idoso: 60 anos ou mais.

## Relações familiares
- Estados civis disponíveis: solteiro, casado, divorciado e viúvo.
- O perfil registra o ID do cônjuge e os IDs dos filhos/pais.
- O conjunto demonstrativo contém uma família com dois responsáveis e duas crianças, além de outros adultos e uma segunda família.
- Relações são armazenadas por IDs, não por ponteiros de ator, para permitir persistência e carregamento futuro.

## Escola e trabalho
- NPCs entre 5 e 17 anos podem ter matrícula escolar.
- Crianças e adolescentes do conjunto inicial estão matriculados na Escola Horizonte.
- Adultos podem ter cargo e empresa empregadora.
- Cada perfil pode registrar empresas próprias e rotina diária descritiva.
- O registro da empresa mantém proprietário, funcionários, tipo e endereço.

## Conteúdo demonstrativo incluído
- 7 perfis de NPC com idades entre 10 e 42 anos.
- 4 registros de empresas/serviços: Mercado Silva, Escola Horizonte, Clínica Horizonte e Oficina Costa.
- 3 residências demonstrativas com proprietário associado.
- O mercado e a oficina têm proprietários NPC; escola e clínica são serviços institucionais da cidade.

## Limites desta etapa
- Esta é a camada de dados e relações. Ainda não cria modelos 3D de NPC, navegação, horários simulados em tempo real, aulas, rotinas de trabalho executáveis, economia/folha de pagamento, gravidez ou sistema de crescimento/idade.
- A presença na escola está representada por matrícula e rotina; a ida física à escola exige o sistema de agenda, AI Controller, navegação e prédio escolar.
- Os dados ainda são carregados como população demonstrativa no início da sessão; SaveGame e persistência entre partidas serão implementados em etapa própria.
- A primeira camada visual instancia os 7 moradores demonstrativos como atores leves, com silhueta provisória, nome, idade, ocupação e ID exclusivo exibidos acima do personagem. Ainda não há animação, navegação, agenda executável ou streaming por distância.
- O projeto precisa ser compilado no Unreal Engine 5.4 e testado; o workflow do GitHub apenas verifica arquivos e padrões estáticos.

## Desempenho
O gerenciador de dados não usa Tick. A próxima camada deve simular rotinas por grupos de distância/tempo, mantendo NPCs próximos como atores completos e NPCs distantes como dados leves.


## Primeira camada visual de moradores
- Classe `AHorizonResidentNPC`: ator leve com corpo, cabeça, pernas e placa de identificação.
- O gerenciador associa cada ator ao perfil pelo `NPCId`, sem depender do nome para identificar a pessoa.
- Os 7 moradores iniciais são posicionados próximos às residências demonstrativas.
- A silhueta geométrica é provisória; modelos, roupas, animações e variações visuais serão adicionados depois.
- Esta etapa não simula deslocamento. A próxima camada é agenda por horário e movimentação com navegação, limitada por distância para proteger o desempenho móvel.


## Segunda camada: rotinas e deslocamento inicial
- O gerenciador atualiza agendas em intervalos de 10 segundos, não a cada frame.
- Se existir um `AHorizonDayNightCycle` no mundo, a agenda usa o horário dele. Sem esse ator, usa relógio simulado de 20 minutos por dia (fallback configurável).
- Estudantes matriculados vão ao ponto provisório da Escola Horizonte entre 07:30 e 14:00.
- Adultos com empregador ou empresa própria vão ao ponto provisório do trabalho entre 08:00 e 17:00.
- Fora desses horários, os moradores retornam às coordenadas de suas residências.
- Os atores caminham em linha reta a velocidade constante, atualizam a orientação e mostram a atividade atual na placa.
- Limitação importante: ainda não há NavMesh, desvio de obstáculos, animação de caminhada, calendário semanal, interiores escolares/comerciais funcionais ou streaming por distância. Os destinos são pontos de teste; o movimento pode atravessar prédios e deve ser substituído por navegação real antes de considerar a rotina pronta.
- O protótipo mantém somente os 7 atores demonstrativos ativos. Para dezenas/centenas, será necessário ativação por proximidade e simulação abstrata para moradores distantes.


## Terceira camada: rotas e animação procedural
- O módulo `NavigationSystem` foi adicionado às dependências C++.
- Ao receber um destino, cada morador tenta calcular uma rota completa com `UNavigationSystemV1::FindPathToLocationSynchronously`.
- Quando existe NavMesh e uma rota completa, o NPC percorre os pontos do caminho; caso contrário, mantém o movimento direto provisório.
- Pernas alternam rotação e o tronco recebe pequena oscilação durante a caminhada. É animação procedural temporária, não um rig ou animação final.
- Para habilitar desvio de obstáculos no editor, é necessário colocar um `NavMeshBoundsVolume` cobrindo ruas e calçadas, gerar a navegação e confirmar a área navegável com a tecla P.
- A busca de caminho é feita quando o destino muda, não em todo Tick. O gerenciador continua recalculando agendas em intervalos de 10 segundos.
- Ainda faltam colisão física adequada, prevenção de colisões entre NPCs, rotas de pedestres por calçadas, animações esqueléticas, streaming por proximidade e testes reais de desempenho.


## Quarta camada: convivência e amizades
- O gerenciador procura pares de moradores ativos a cada 6 segundos.
- Dois NPCs disponíveis e a até 350 cm podem iniciar uma conversa curta; ambos param e viram um para o outro.
- Cada par mantém um vínculo identificado pelos dois NPCIds, com familiaridade, amizade e quantidade de conversas.
- A amizade aumenta gradualmente por interações repetidas e tem limite de 100.
- O mesmo par aguarda 30 segundos antes de uma nova conversa automática.
- A interação é social e não romântica; não altera estado civil nem cria parentesco.
- Limite atual: somente atores visíveis participam; não há diálogo por texto/voz, memória de conversas, emoções complexas ou simulação social para NPCs distantes. É uma primeira camada de protótipo.


## Quinta camada: personalidade e diálogos contextuais
- Cada perfil demonstrativo recebe quatro traços estáveis entre 0 e 1: sociabilidade, curiosidade, paciência e humor.
- Os valores são derivados do ID do NPC, portanto permanecem determinísticos entre execuções; ainda não são atributos ajustáveis por jogador.
- Conversas selecionam uma frase curta de um conjunto local de tópicos cotidianos. Curiosidade e humor influenciam a seleção.
- O vínculo social guarda a última frase escolhida, além da familiaridade, amizade e contagem de interações.
- A frase aparece temporariamente na placa do NPC durante a conversa.
- Limite: não existe geração livre de linguagem, árvore de diálogo, escolhas do jogador, memória semântica ou persistência SaveGame. Os traços de personalidade ainda não alteram rotinas nem decisões fora da seleção de tópicos.


## Sexta camada: evolução dos vínculos sociais
- Os vínculos recebem um estágio legível: primeiro contato, conhecidos, amigos ou amizade próxima.
- Os estágios avançam conforme a pontuação de amizade acumulada: 0–19, 20–49, 50–79 e 80–100.
- Sociabilidade influencia o ganho de amizade por conversa; curiosidade, paciência e humor participam da seleção contextual do assunto.
- O estágio e a última frase ficam armazenados no registro do vínculo durante a sessão.
- Limites: não há SaveGame, diálogo ramificado ou efeito permanente sobre moradia, emprego e estado civil. Os estágios não significam parentesco nem relação romântica.


## Sétima camada: memória social persistente
- Os vínculos sociais são gravados localmente com a API SaveGame do Unreal Engine.
- O arquivo de salvamento registra os dois NPCIds, familiaridade, amizade, quantidade de interações, última frase e estágio da relação.
- O carregamento ocorre depois de criar os perfis demonstrativos e valida se os dois NPCIds ainda existem; pontuações são limitadas ao intervalo de 0 a 100.
- Alterações são agrupadas e gravadas após 15 segundos; o gerenciador também tenta salvar ao encerrar a sessão.
- O slot é local ao dispositivo/instalação e não sincroniza automaticamente entre aparelhos. Um encerramento forçado pode perder alterações ainda não gravadas.
- Esta camada persiste somente vínculos sociais; idade, posição, agenda, inventário, economia e estado geral dos NPCs ainda não são salvos.
- O código precisa ser compilado e validado no Unreal Engine 5.4. O preflight do GitHub verifica padrões estáticos, não substitui a execução do jogo.


## Oitava camada: memória de acontecimentos individuais
- Cada NPC mantém uma linha do tempo local de acontecimentos sociais importantes, identificados por NPCId.
- Conversas registram quem participou, o assunto resumido, o tipo de evento e a data/hora UTC do registro.
- Mudanças de estágio da amizade geram um marco separado na memória dos dois participantes.
- Cada NPC conserva no máximo 12 eventos recentes; eventos antigos daquele NPC são descartados para manter o tamanho do SaveGame controlado.
- A memória pode ser consultada pelo ID com GetNPCMemoryEvents; o retorno apresenta os eventos mais recentes primeiro.
- O formato SaveGame foi atualizado para versão 2, mantendo leitura dos salvamentos versão 1 (que continham somente vínculos sociais).
- Esta camada ainda registra acontecimentos sociais, não memórias narrativas livres, decisões, emoções, eventos de trabalho, escola ou vida familiar.


## Nona camada: memória de convivência familiar
- O gerenciador reconhece vínculos familiares usando os IDs de cônjuge, pais e filhos; irmãos são identificados por pais em comum.
- Quando dois familiares estão próximos no mundo, registra um acontecimento individual para cada um, citando o outro participante.
- O registro exige proximidade de até 260 cm e respeita um intervalo de 300 segundos por dupla para evitar repetição contínua.
- A verificação roda em intervalo próprio de 12 segundos e reutiliza a linha do tempo SaveGame versão 2.
- Os registros indicam convivência próxima observada pelo sistema; não representam ainda diálogos familiares específicos, animações, conflitos, aniversários ou decisões narrativas.


## Décima camada: marcos pessoais persistentes
- O gerenciador mantém uma linha de base por NPC com idade, cargo, empregador, escola e nome da instituição.
- Ao detectar aumento sequencial de um ano, registra um aniversário; mudanças de cargo/empregador e matrícula/escola geram eventos próprios.
- A verificação ocorre a cada 20 segundos e grava os estados junto do histórico no SaveGame versão 3.
- Migração compatível: saves versão 1 e 2 continuam carregando vínculos e memórias; a linha de base pessoal começa a ser criada sem inventar acontecimentos retroativos.
- Os eventos só são disparados quando outro sistema altera o perfil do NPC. Ainda não existe calendário de nascimento, progressão automática de idade, sistema de contratação ou calendário escolar autônomo.


## Décima primeira camada: memória da rotina diária
- Cada NPC mantém no SaveGame a última atividade de rotina observada: casa, escola ou trabalho.
- Quando a atividade muda, registra uma única transição no histórico pessoal, como início da rotina escolar, início do trabalho ou retorno para casa.
- O estado é atualizado junto da linha de base pessoal no SaveGame versão 3; não cria eventos repetidos a cada recalculo de destino.
- A primeira rotina observada apenas estabelece a linha de base e não cria uma memória retroativa.
- As rotinas atuais continuam usando os horários e destinos simplificados já existentes; ainda não representam frequência escolar, produtividade, faltas ou turnos de trabalho detalhados.


## Décima segunda camada: economia simulada persistente
- Cada NPC adulto possui saldo individual inicial de 500 créditos; cada empresa começa com 2.500 créditos.
- O relógio do mundo detecta a virada do dia e processa a economia uma vez por dia de jogo.
- Trabalhadores recebem salário diário simulado conforme a função; adultos com profissão e sem empregador recebem renda autônoma simplificada.
- Empresas recebem receita diária por categoria, pagam custos operacionais e folha salarial; proprietários cadastrados recebem 20% do lucro positivo como distribuição.
- Adultos pagam 25 créditos por dia em despesas pessoais. Menores não recebem salário nem pagam despesas individuais neste modelo.
- Saldos e contador de dias são salvos no SaveGame versão 4; versões 1, 2 e 3 continuam aceitas e recebem saldos iniciais ao migrar.
- Consultas Blueprint: GetNPCBalance e GetBusinessBalance.
- Valores são parâmetros fictícios de simulação, não representam preços ou economia real. Ainda não há compras, consumo de inventário, impostos, contas domésticas, contratos, demissões ou falência.


### Livro-caixa da simulação
- As movimentações financeiras ficam em um livro-caixa separado da memória social dos NPCs, evitando que pagamentos diários apaguem conversas e acontecimentos pessoais.
- O livro-caixa registra renda, despesas pessoais, resultado operacional das empresas e distribuição de lucro aos proprietários.
- Cada conta mantém as 20 movimentações mais recentes na consulta Blueprint; o arquivo guarda até 100 transações globais.
- A consulta é feita por GetEconomyTransactions(AccountId, MaxTransactions).


## Décima terceira camada: comércio, estoque e inventário
- Catálogo fictício do Mercado Silva e da Oficina Costa.
- Cada loja mantém estoque inicial de 20 unidades por produto; estoque e inventário dos moradores são persistidos.
- PurchaseProduct valida morador, empresa, categoria do produto, quantidade (1–20), estoque e saldo antes de concluir a compra.
- Uma compra aprovada debita o morador, credita a loja, reduz o estoque e adiciona os itens ao inventário individual.
- O livro-caixa registra a saída do morador e a entrada da empresa.
- SaveGame versão 5; versões anteriores continuam aceitas. Consultas Blueprint: GetShopCatalog, GetNPCItemQuantity e GetBusinessStock.
- A API está pronta para ser conectada a uma interface Blueprint; ainda não existem balcões físicos ou UI final de loja.

## Décima quarta camada: compras autônomas dos moradores
- Moradores adultos podem decidir visitar o Mercado Silva no período simulado entre 17h e 21h, fora do horário de trabalho.
- A decisão usa o inventário persistente: quando a reserva de pão e maçã está abaixo de duas unidades, o morador seleciona uma compra de dois pães.
- O morador recebe um destino de navegação para o mercado e só conclui a compra ao chegar a até 180 cm do ponto comercial.
- A compra usa PurchaseProduct, portanto valida saldo e estoque, atualiza carteira, caixa da empresa, estoque e inventário sem duplicar a lógica financeira.
- Cada morador realiza no máximo uma tentativa por dia simulado; o produto pendente e o último dia de compra são persistidos.
- Uma compra concluída cria um evento na memória individual do morador.
- SaveGame versão 6; versões 1–5 continuam aceitas. Saves antigos inicializam o estado de compras sem criar compras retroativas.
- Limites: o comportamento é uma rotina determinística simples, não uma IA de necessidades completa. Ainda não há consumo automático de alimentos, variedade de lojas, carrinhos, animação de compra, fila, reposição de estoque ou interface visual de comércio.
- A movimentação depende de NavMesh configurada; sem rota navegável, o protótipo mantém o deslocamento direto já existente.

## Décima quinta camada: necessidades básicas dos moradores
- Cada NPC possui fome e energia de 0 a 100, inicializadas em 100 e persistidas no SaveGame versão 7.
- A cada 30 segundos reais de simulação, a fome reduz 2,5 pontos e a energia reduz 1,5 ponto.
- Com fome em 35 ou menos, o morador consome um pão do inventário (recupera 35 pontos) ou uma maçã (recupera 25).
- Em casa, recupera 5 pontos de energia por ciclo.
- GetNPCNeeds expõe fome e energia para interfaces Blueprint.
- Versões 1–6 continuam aceitas; o carregador agora aceita as versões 6 e 7.
- Ainda não há animações de comer/dormir, efeitos de status ou rotina completa de sono.


## Décima sexta camada: sono e descanso noturno
- Horário padrão de recolher às 22h e despertar às 6h, usando o relógio do mundo.
- Durante a noite, cada morador recebe destino para sua própria casa. O estado de atividade muda para "Dormindo" quando chega a até 250 cm da residência.
- O estado bSleeping é salvo por NPC no SaveGame versão 8.
- Enquanto está em casa no período noturno, recupera 12 pontos de energia por ciclo de 30 segundos; acordado, perde 1,5 ponto. Em casa durante o dia, recupera 2 pontos por ciclo.
- A rotina noturna gera evento na memória individual quando muda para o estado de sono.
- A rotina de escola e trabalho tem prioridade durante seus horários; o período noturno substitui as demais atividades quando começa o horário de dormir.
- Ainda não há cama física, animação de deitar, verificação de cama livre, interrupções por eventos ou calendário de dias letivos.


## Décima sétima camada: interiores residenciais funcionais
- As residências usam uma estrutura modular leve, com piso, paredes externas, divisórias internas e entrada frontal central.
- O interior é dividido visualmente em quarto, banheiro, cozinha, sala e área de refeições.
- Móveis são instâncias de malha cúbica agrupadas em HISM; a geometria de mobiliário não bloqueia a movimentação. Estrutura e divisórias mantêm colisão.
- A fachada externa deixou de ser um bloco sólido e passou a ter abertura central para entrada.
- O ponto doméstico dos moradores foi movido para dentro da residência. Durante a noite, cada NPC recebe um destino correspondente à cama da sua casa; o estado de sono só ativa quando chega ao ponto de descanso.
- O interior continua carregado por proximidade do jogador e descarregado com histerese, evitando manter todas as casas detalhadas ao mesmo tempo.
- Limites: móveis ainda são blocos de protótipo sem materiais ou modelos finais; não há interação de abrir portas, usar pia, cozinhar, sentar ou deitar. A navegação dos NPCs dentro das casas depende de NavMesh; o fallback de movimento direto não faz pathfinding real.


## Décima oitava camada: interações domésticas autônomas
- A agenda doméstica direciona os moradores para pontos associados à cozinha, mesa de refeições, sofá e banheiro, usando os móveis instanciados no interior de cada residência.
- Faixas horárias demonstrativas: banheiro ao amanhecer, café da manhã antes da escola/trabalho, preparação do jantar, refeição, descanso na sala e preparação para dormir.
- A rotina noturna usa a interação de sono no ponto de cama individual da residência.
- Os moradores têm estados de interação: sentado, comendo, cozinhando, dormindo e usando o banheiro. O ator aplica poses procedurais leves com transformações de malha, sem Animation Blueprint ou esqueleto.
- O consumo de alimentos do inventário agora só ocorre quando o NPC está no ponto da mesa de refeições e a fome está baixa. A compra autônoma continua sendo a origem dos alimentos para os moradores demonstrativos.
- A agenda de escola, trabalho e compras tem prioridade sobre as atividades domésticas; o horário noturno tem prioridade sobre as demais.
- Limites: cozinhar e usar o banheiro são representações visuais simplificadas; não há utensílios animados, água, fogão funcional, sistema de higiene, pratos ou animação esquelética. A refeição é consumida pelo sistema de necessidades quando o NPC está no local correto.


## Décima nona camada: necessidades e bem-estar
- O estado persistente de cada morador agora inclui fome, energia, higiene, diversão, conforto, saúde e humor, todos normalizados entre 0 e 100.
- A fome, higiene e diversão diminuem gradualmente a cada ciclo de 30 segundos simulados; sono recupera energia e conforto.
- A interação doméstica com o banheiro recupera higiene; sentar no sofá recupera diversão e conforto; permanecer em casa recupera conforto lentamente.
- Saúde diminui quando fome ou higiene permanecem em níveis críticos e recupera lentamente em casa quando alimentação e higiene estão adequadas.
- Humor é calculado como a média dos seis indicadores de bem-estar e fica disponível para consultas.
- Blueprint: GetNPCWellbeing retorna higiene, diversão, conforto, saúde e humor; GetNPCNeeds continua retornando fome e energia.
- SaveGame versão 9; saves anteriores são migrados com valores iniciais seguros para os novos indicadores.
- Limites: ainda não há doenças específicas, lesões, sistema médico funcional, atividades de lazer variadas, higiene detalhada, estados emocionais narrativos ou decisões complexas baseadas em personalidade. Os valores são uma simulação abstrata, não uma avaliação médica.


## Vigésima camada: comportamento adaptativo orientado por personalidade
- A agenda de lazer entre 19h30 e 21h agora considera os traços individuais de curiosidade, humor e paciência, além da necessidade de energia.
- NPCs com curiosidade elevada escolhem uma atividade representada como leitura/aprendizado; humor elevado favorece um passatempo; energia baixa ou paciência elevada favorece descanso.
- Leitura, passatempo e descanso compartilham o ponto do sofá e uma pose sentada leve, mantendo baixo custo de processamento para Android.
- Leitura e passatempo também recuperam diversão em ritmos diferentes; o descanso mantém recuperação de diversão e conforto.
- A seleção acontece na atualização da agenda, não em um loop de IA por NPC. Não adiciona estado persistente novo, portanto mantém o SaveGame versão 9.
- Limites: não há livro ou objeto de hobby, animações específicas, sistema de habilidades, progresso de aprendizagem, nem interação social coletiva nessa camada. As atividades são estados simulados e identificados no texto de atividade.
