# Acompanhamento semanal (09/11/2026 a 14/11/2026)

## Identificação

| Campo | Preenchimento |
| --- | --- |
| Período | 09/11/2026 a 14/11/2026 |
| Objetivo da semana | Conduzir os testes de integração do robô na arena (tentativa 2) |
| Responsável pela consolidação | Brunna |
| Status geral | **Em atraso** |

O status geral da semana foi classificado como **Em atraso** porque a meta central do período — o teste de integração na arena, previsto para sexta-feira (13/11), em segunda tentativa — não foi realizada. O bloqueio decorre de três fatores encadeados: a queima de uma das pontes H durante os testes de eletrônica na sexta-feira, o queima do motor por consequência; a trava da rampa que permaneceu frouxa e se soltava dos servomotores; e a indisponibilidade de acesso ao laboratório em parte dos dias, que impediu a desmontagem das rodas e a obtenção de peças necessárias ao teste em tablado. A montagem física do robô foi finalizada em 12/11 e considerada apta para teste, mas a integração completa não pôde ser validada em condições de arena.

## Critérios de status das tarefas

| Status | Critério |
| --- | --- |
| Concluída | Finalizada e com evidência verificável. |
| Parcial | Iniciada, mas com parte do resultado pendente. |
| Não iniciada | Sem execução até o término do período. |
| Replanejada | Transferida para outra data, com justificativa registrada. |
| Cancelada | Deixou de ser necessária, com decisão técnica registrada. |
| Não prevista | Fora do planejamento original, mas executada durante a semana. |

## Resumo executivo

| Indicador | Quantidade |
| --- | --- |
| Tarefas originalmente planejadas | 26 |
| Concluídas | 13 |
| Parciais | 7 |
| Não iniciadas | 4 |
| Replanejadas ou canceladas | 2 |
| Não previstas | 9 |
| Cumprimento do planejado | 13 / 26 = 50,0% |

*Nota: O percentual de cumprimento considera estritamente as tarefas originalmente previstas na baseline da semana. Atividades não previstas — como a reformulação completa da navegação no simulador, a correção do reposicionamento dos sensores de borda e os ajustes emergenciais de fixação — foram contabilizadas à parte e não entram no denominador.*

| Frente | Responsável | Concluídas / planejadas | Status | Próxima ação |
| --- | --- | --- | --- | --- |
| Montagem e Mecânica | Samuel | 3/6 | Em atraso | Reimprimir a trava da rampa em material mais resistente e fixar os sensores de borda definitivamente |
| Eletrônica e Energia | Marcos | 2/5 | Em atraso | Substituir a ponte H queimada e entregar o documento técnico da bateria para o PC3 |
| Software e Integração | Felipe | 5/6 | Atenção | Aprovar os merge requests da nova navegação e validar os comportamentos em hardware |
| Compras e Logística | Rodrigo | 2/3 | Atenção | Adquirir as pontes H de reposição e o álcool isopropílico para limpeza das rodas |
| Qualidade e Documentação | Brunna | 1/6 | Em atraso | Consolidar a documentação do período e registrar o insucesso do teste na arena |

### Bloqueios e dependências ativas

| Frente impactada | Bloqueada por | Descrição do bloqueio | Ação necessária para desbloqueio | Responsável pelo desbloqueio | Previsão |
| --- | --- | --- | --- | --- | --- |
| Todas as frentes | Eletrônica e Energia | Uma das pontes H queimou durante os testes de sexta-feira (13/11), interrompendo o acionamento dos motores e impedindo qualquer teste dinâmico | Substituir a ponte H queimada por unidade de reposição | Marcos / Rodrigo | 16/11 |
| Montagem e Mecânica | Montagem e Mecânica | A trava da rampa permanece frouxa e se solta do servomotor, o que impede a fixação definitiva do conjunto | Reimprimir a trava em material mais resistente e revisar o dimensionamento no CAD | Samuel | 17/11 |
| Eletrônica e Energia | Montagem e Mecânica | O posicionamento da ponte H pode ultrapassar os limites externos da estrutura, exigindo extensores para reposicionamento interno | Validar dimensionalmente o posicionamento da ponte H e projetar extensores se necessário | Samuel / Marcos | 16/11 |
| Qualidade e Documentação | Eletrônica e Energia | O documento técnico de desempenho da bateria, exigido pelo PC3, não foi produzido no período | Elaborar o documento com medições de corrente, tensão e curva de descarga | Marcos | 18/11 |
| Software e Integração | Software e Integração | Toda a validação de navegação foi feita em simulador; não houve validação em hardware com o robô funcional | Validar em bancada os comportamentos aprovados no simulador, após a substituição da ponte H | Felipe | 17/11 |

## Acompanhamento por frente

### Montagem e Mecânica

**Responsável pela frente:** Samuel

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| MEC-01 | 09/11 | Aumentar o diâmetro dos pneus por meio de resina e dimensionar a trava da rampa no CAD para impressão 3D | Moldes novos dos pneus confeccionados e utilizados; medições da trava da rampa realizadas | Samuel, Ian | Parcial | - | O fechamento do laboratório impossibilitou a desmontagem das rodas, o que impediu a conclusão do aumento de diâmetro no prazo |
| MEC-02 | 11/11 | Configurar testes com as rodas novas e o motor corrigido | Rodas desmoldadas e verificadas; novas medições da trava da rampa; testes com o motor corrigido | Samuel, Ian | Parcial | [Figura 1](#fig-mec-rodas) | As rodas ficaram grudentas por excesso de vaselina no molde. Não há avaliação consolidada sobre o efeito no coeficiente de atrito, e é necessário álcool isopropílico para limpeza |
| MEC-03 | 11/11 | Medir a diferença de output entre os dois motores e avaliar necessidade de desmontagem | Diferença de output entre os motores medida; avaliada a desmontagem de um deles para verificação e correção do defeito | Samuel, Equipe | Concluída | - | Definido que, caso a desmontagem não resolva, os motores serão calibrados por software |
| MEC-04 | 12/11 | Finalizar a montagem da estrutura física, validar dimensões e posicionar sensores de borda nas diagonais | Trava da rampa instalada nos servomotores; montagem do robô finalizada e apta para testes; medição dimensional concluída, confirmando conformidade com os limites máximos permitidos; quatro sensores de borda posicionados nas diagonais | Samuel, Daniel, Ian | Concluída | [Figura 2](#fig-mec-montagem) | Avaliado que, caso a ponte H interfira nos limites externos da estrutura, será necessária a utilização de extensores para reposicionamento interno |
| MEC-05 | 13/11 | Testar o robô na arena e verificar a integração completa | Nova instalação da trava da rampa nos servomotores; testes de montagem da estrutura com as pontes H instaladas, verificando posicionamento e encaixe; testes dos motores sem um dos moldes | Samuel, Daniel, Ian | Parcial | - | A trava da rampa permanece frouxa e se solta do servomotor, o que impede a fixação definitiva. O teste na arena não foi realizado |
| MEC-06 | 14/11 | Aplicar correções nos sistemas, se necessário | Sem registro de atividade consolidada | - | Não iniciada | - | Dia reservado para correções não foi utilizado pela frente |

#### Evidências visuais da frente

<figure id="fig-mec-rodas">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/mec-rodas-desmoldadas.jpg" alt="Rodas do robô desmoldadas em bancada com verificação dimensional do diâmetro" width="600">
  <figcaption><em>Figura 1: Rodas desmoldadas e submetidas a verificação dimensional após o processo de aumento de diâmetro por resina (11/11).</em></figcaption>
</figure>

<figure id="fig-mec-montagem">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/mec-montagem-final.jpg" alt="Robô montado com os quatro sensores de borda posicionados nas diagonais da estrutura" width="600">
  <figcaption><em>Figura 2: Montagem final do robô com os quatro sensores de borda posicionados nas diagonais e a trava da rampa instalada nos servomotores (12/11).</em></figcaption>
</figure>

### Eletrônica e Energia

**Responsável pela frente:** Marcos

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ELE-01 | 09/11 | Testes de bancada dos motores e validação da pinagem das pontes H na placa | Testes de acionamento dos motores executados em conjunto com Software; verificação do alinhamento da pinagem das pontes H entre o circuito físico e o código | Marcos, Felipe | Parcial | - | Os motores apresentaram travamento contínuo durante o acionamento, com comportamento análogo ao de uma parafusadeira. Definida prioridade máxima para identificação da causa raiz |
| ELE-02 | 10/11 | Entender e resolver o erro do motor, em conjunto com Software e Integração | Acionamento conjunto dos dois motores validado com o sistema lógico em operação | Marcos, Felipe | Concluída | - | O motor recuperado apresentou movimento mínimo e vibração em velocidade alta, comportamento compatível com fixação incompleta |
| ELE-03 | 11/11 | Testar o motor corrigido e gerar o documento técnico da bateria para envio à Qualidade e Documentação (entrega do PC3) | Solda das conexões definitivas das placas e acompanhamento do teste de transmissão | Marcos | Parcial | - | Não houve teste com o motor corrigido, pois a causa raiz da falha seguia sem confirmação. O documento técnico da bateria não foi produzido nem iniciado, deixando a frente de Qualidade e Documentação sem o material previsto |
| ELE-04 | 12/11 | Testar o motor corrigido | Motores funcionando normalmente; acompanhamento dimensional da disposição das placas e pontes H na carcaça, verificando isolamento, encaixe seguro e conformidade com as dimensões regulamentares | Marcos | Concluída | [Figura 3](#fig-ele-placas) | Primeira validação bem-sucedida do acionamento dos dois motores sem falha |
| ELE-05 | 13/11 | Testar o robô na arena e verificar a integração completa | Refazimento das conexões na nova placa eletrônica; correção de mau-contato nos 5 V da ponte H | Marcos | Parcial | - | O mau-contato investigado não era a causa: uma das pontes H queimou. O teste na arena não foi realizado |
| ELE-06 | 14/11 | Aplicar correções nos sistemas, se necessário | Sem registro de atividade consolidada | - | Não iniciada | - | A substituição da ponte H depende da aquisição de unidade de reposição |

#### Evidências visuais da frente

<figure id="fig-ele-placas">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/ele-disposicao-placas-carcaca.jpg" alt="Disposição das placas eletrônicas e pontes H no interior da carcaça do robô" width="600">
  <figcaption><em>Figura 3: Verificação dimensional da disposição das placas e das pontes H no interior da carcaça, para garantir isolamento e encaixe sem ultrapassar os limites regulamentares (12/11).</em></figcaption>
</figure>

### Software e Integração

**Responsável pela frente:** Felipe

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| SW-01 | 09/11 | Ajustar a lógica de leitura dos sensores e as prioridades de movimentação; atualizar o código para integração de duas pontes H; testar motores | Código atualizado para suporte a duas pontes H; implementada nova lógica nos sensores laterais, com leitura em 50 mm executando giro no próprio eixo com força média em direção ao oponente; resolvidos conflitos entre leitura lateral e estado de busca; mantida a hierarquia de estados (Fuga > Ataque > Reposiciona > Busca); apoio prestado aos testes de bancada dos motores | Felipe | Concluída | Commits em `main` (09/11) | Os motores travavam nos comandos de teste, o que gerou dependência da identificação da falha de acionamento junto à Eletrônica |
| SW-02 | 10/11 | Entender e resolver o erro do motor | Erro do motor resolvido, com prioridade máxima atribuída ao item; desenvolvimento de um simulador que permite validação sem dependência da montagem física | Felipe | Concluída | Simulador no repositório | O simulador foi determinante para o avanço da semana, pois desacoplou a validação lógica da bancada física |
| SW-03 | 11/11 | Realizar testes com o motor corrigido | Alterações no simulador e adição de novos cenários de teste | Felipe | Parcial | - | Os testes com o motor corrigido não puderam ser executados em hardware, pois o motor ainda apresentava vibração em velocidade alta e a fixação seguia pendente. A validação foi redirecionada para o ambiente simulado |
| SW-04 | 12/11 | Realizar testes com o motor corrigido | Correções nos estados de fuga, busca e sensores de borda; disponibilização do simulador como aplicação própria no repositório, integrada diretamente ao `strategy.c` para testes lógicos desacoplados da bancada; documentação de uso; refatoração para leitura dos quatro sensores de borda diagonais e tratamento de borda simultânea na fuga; mapeamento de falhas na busca | Felipe | Concluída | [Figura 4](#fig-sw-simulador) | Identificada necessidade de refatoração no `strategy.c` para suportar a nova disposição física dos sensores diagonais; bugs mapeados na rotina de busca, exigindo ampliação dos tempos de avanço e correção do rastreio angular em distâncias maiores |
| SW-05 | 13/11 | Testar o robô na arena e verificar a integração completa | Correções de estado de fuga, busca e sensores de borda; execução de testes no simulador para mapear melhorias, com envio de resumo dos testes executados e das melhorias apontadas | Felipe, Equipe | Parcial | [Figura 4](#fig-sw-simulador) | O teste na arena não foi realizado. A validação foi integralmente realizada em simulador, com 18 de 18 cenários aprovados |
| SW-06 | 14/11 | Aplicar correções nos sistemas, se necessário | Sem registro de atividade consolidada | - | Não iniciada | - | Os merge requests das correções seguem aguardando revisão e aprovação |

#### Evidências visuais da frente

<figure id="fig-sw-simulador">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/sw-simulador-cenarios.png" alt="Interface do simulador de navegação exibindo os cenários de teste e o resultado de validação" width="600">
  <figcaption><em>Figura 4: Aplicação de simulação integrada ao `strategy.c`, utilizada para validação lógica dos estados de fuga, busca e ataque sem dependência da bancada física (13/11).</em></figcaption>
</figure>

### Compras e Logística

**Responsável pela frente:** Rodrigo

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| LOG-01 | 09/11 a 12/11 | Suportar as demais frentes | Deslocamento ao comércio da 109 Sul para aquisição de conectores | Rodrigo | Concluída | [Figura 5](#fig-log-conectores) | Item cotado: conector RJ45 fêmea e macho, R$ 53,04. A reunião de acompanhamento do dia 10/11 foi adiada por indisponibilidade do responsável |
| LOG-02 | 11/11 | Suportar as demais frentes | Aquisição de parafusos e chaves | Rodrigo | Concluída | - | Itens necessários aos ajustes de fixação da frente de mecânica |
| LOG-03 | 13/11 | Testar o robô na arena e verificar a integração completa | Compra de parafusos | Rodrigo | Parcial | - | Não há registro de aquisição de pontes H de reposição nem de álcool isopropílico, ambos demandados pela equipe ao longo da semana |
| LOG-04 | 14/11 | Aplicar correções nos sistemas, se necessário | Sem registro de atividade consolidada | - | Não iniciada | - | -

#### Evidências visuais da frente

<figure id="fig-log-conectores">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/log-conector-rj45.jpg" alt="Etiqueta de preço de conector RJ45 fêmea e macho em expositor de loja de componentes eletrônicos" width="600">
  <figcaption><em>Figura 5: Etiqueta do conector RJ45 fêmea e macho cotado no comércio da 109 Sul, registrando o valor de R$ 53,04 (10/11).</em></figcaption>
</figure>

#### Aquisições e entregas de materiais

| Item / Serviço | Fornecedor | Custo (R$) | Data compra | Data chegada | Responsável | Evidência (Nota / Comprovante) |
| --- | --- | --- | --- | --- | --- | --- |
| Conector RJ45 fêmea e macho | Comércio da 109 Sul | R$ 53,04 | 10/11 | 10/11 | Rodrigo | [Figura 5](#fig-log-conectores) |
| Parafusos e chaves | Comércio local | A confirmar | 11/11 | 11/11 | Rodrigo | - |
| Parafusos de fixação | Comércio local | A confirmar | 13/11 | 13/11 | Rodrigo | - |

### Qualidade e Documentação

**Responsável pela frente:** Brunna

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DOC-01 | 09/11 | Documentar todas as ocorrências do dia | Registro das atividades de teste de bancada dos motores e da verificação de pinagem das pontes H | Brunna, Larissa | Concluída | - | Primeiro registro da nova integrante no ciclo de documentação semanal |
| DOC-02 | 10/11 | Documentar todas as ocorrências do dia | Registro e comunicação do teste de acionamento dos dois motores à equipe | Brunna | Concluída | - | Documentado o comportamento do motor recuperado e a causa provável da vibração |
| DOC-03 | 11/11 | Documentar todas as ocorrências do dia e receber o documento técnico da bateria da frente de Energia | Registro das atividades de conexão, soldagem, montagem das rodas e teste de transmissão | Brunna, Larissa | Parcial | - | O documento técnico da bateria não foi recebido, por não ter sido produzido pela frente de Energia |
| DOC-04 | 12/11 | Documentar todas as ocorrências do dia | Registro da montagem final do robô, da medição dimensional e do posicionamento dos sensores nas diagonais | Brunna | Concluída | [Figura 2](#fig-mec-montagem) | Registrada a conformidade dimensional com os limites máximos permitidos |
| DOC-05 | 13/11 | Documentar o resultado do teste na arena, resumindo principais falhas e acertos | Registro da atualização do regulamento da competição e das atividades de correção eletrônica do dia | Brunna | Parcial | - | O teste na arena não foi realizado, portanto não houve resultado a documentar. O novo regulamento foi recebido e precisa ser incorporado à documentação |
| DOC-06 | 14/11 | Aplicar correções nos sistemas, se necessário | Sem registro de atividade consolidada | - | Não iniciada | - | A consolidação do acompanhamento semanal permanece pendente |

## Desvios e decisões da semana

| ID | Data | Desvio ou decisão | Motivo | Impacto | Tarefas afetadas | Solicitado por | Aprovado por | Evidência |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| D-01 | 10/11 | Desenvolvimento de simulador próprio para validação da navegação | O motor apresentava falha de acionamento e a bancada física não permitia validar a lógica de estados no prazo da semana | Mudança de método de validação: a navegação passou a ser testada em ambiente simulado, desacoplada do hardware | SW-02, SW-03, SW-04, SW-05 | Felipe | Felipe (Líder SW) | Commits do simulador |
| D-02 | 10/11 | Adoção de calibração por software como alternativa à correção física dos motores | Identificada diferença de output entre os dois motores; a desmontagem nem sempre resolve o defeito | Se a correção física não for suficiente, os motores serão compensados por software, alterando a camada de acionamento | MEC-03, SW-01 | Samuel | Samuel / Felipe | - |
| D-03 | 12/11 | Reposicionamento dos quatro sensores de borda nas diagonais da estrutura | A disposição anterior não tratava adequadamente a detecção simultânea por múltiplos sensores na fuga | Refatoração completa da lógica de sensores de borda em `strategy.c` e reformulação da rotina de fuga | SW-01, SW-04, MEC-04 | Samuel / Felipe | Felipe (Líder SW) / Samuel | [Figura 2](#fig-mec-montagem) |
| D-04 | 12/11 | Refatoração da rotina de busca com ampliação dos tempos de avanço no polígono | O robô não localizava oponente lateral e distante e ficava preso no centro por avanços muito curtos | Correção de dois defeitos mapeados e ampliação dos deslocamentos no polígono de busca | SW-04, SW-05 | Felipe | Felipe (Líder SW) | [Figura 4](#fig-sw-simulador) |
| D-05 | 13/11 | Manutenção do empurrão quando a linha está à frente e o oponente está em contato | A lógica anterior recuava ao detectar borda, mesmo com o oponente em contato, perdendo vantagem de combate | Nova regra de prioridade na rotina de fuga, alterando o comportamento em situação de contato | SW-05 | Felipe | Felipe (Líder SW) | [Figura 4](#fig-sw-simulador) |
| D-06 | 13/11 | Incorporação das novas regras da competição ao planejamento de testes | Regulamento atualizado pela organização passou a prever três rounds de dois minutos, morte súbita e critério de derrota por 3/5 juízes | A validação já realizada em simulador foi feita sob regras anteriores e precisa ser reavaliada sob as novas condições | SW-05, DOC-05 | Laisc FCTE | Coordenação do PC3 | Mensagem registrada em 13/11 |
| D-07 | 13/11 | Substituição da ponte H queimada durante os testes de integração | O mau-contato identificado nos 5 V não era a causa real da falha: uma das pontes H havia queimado | Interrupção do acionamento dos motores e bloqueio do teste na arena; demanda aquisição emergencial de reposição | ELE-05, LOG-03 | Marcos | Marcos | - |

## Fechamento semanal

### Principais conquistas

- Montagem física do robô finalizada e considerada apta para testes em 12/11, com medição dimensional concluída e confirmada a conformidade com os limites máximos regulamentares.
- Implementação e disponibilização do simulador de navegação como aplicação própria no repositório, integrado diretamente ao `strategy.c`, com documentação de uso e validação de 18 de 18 cenários — solução que desacoplou a validação lógica da bancada física.
- Correção dos dois defeitos mapeados na rotina de busca: localização de oponente lateral e distante, e travamento no centro do polígono por avanços curtos.
- Reposicionamento dos quatro sensores de borda nas diagonais da estrutura, com refatoração da lógica de fuga para tratar a detecção simultânea por múltiplos sensores.
- Validação bem-sucedida do funcionamento dos dois motores em 12/11, com acompanhamento dimensional da disposição das placas e pontes H na carcaça.
- Confeição dos moldes novos de pneus e das rodas para aumento do diâmetro, com verificação dimensional concluída.

### Lições aprendidas

- **Desacoplamento entre simulação e bancada como estratégia de contingência:** O motor apresentou falha de acionamento desde a segunda-feira (09/11), com travamento contínuo durante os comandos. Em vez de bloquear toda a frente de software, a equipe desenvolveu um simulador integrado ao `strategy.c`, o que permitiu avançar em uma frente completa de navegação enquanto a eletrônica investigava a causa raiz. Esse precedente deve ser considerado nas próximas semanas, com validação sistemática em simulação antes dos testes físicos.
- **Verificação de hipóteses antes de assumir a causa da falha:** O mau-contato nos 5 V da ponte H foi tratado como causa provável da falha de acionamento em 13/11, quando na realidade uma das pontes H havia queimado. A investigação de falhas elétricas deve incluir medição com multímetro e teste isolado do componente antes de atribuir o problema a conectores, evitando refazimento desnecessário de conexões.
- **Fixação de componentes por impressão 3D exige margem de resistência:** A trava da rampa, reimpressa na semana anterior, permaneceu frouxa e continuou se soltando dos servomotores durante todos os testes do período. O dimensionamento de peças de fixação sujeitas a esforço cíclico precisa prever folga negativa e reforço estrutural, não apenas encaixe.
- **Critério de limpeza dos moldes de resina:** As rodas desmoldadas em 11/11 ficaram grudentas por excesso de vaselina, e não há avaliação consolidada sobre o efeito disso no coeficiente de atrito. O processo de moldagem precisa estabelecer quantidade e tipo de desmoldante antes da produção dos conjuntos definitivos.
- **Acesso ao laboratório como variável de planejamento:** O fechamento do laboratório em 09/11 e 11/11 impediu a desmontagem das rodas e a obtenção de peças necessárias ao teste em tablado. O cronograma precisa prever dias alternativos de bancada ou antecipar a retirada de materiais.

### Pendências e plano da próxima semana

| ID | Pendência ou nova tarefa | Origem | Responsável | Nova data | Critério de conclusão |
| --- | --- | --- | --- | --- | --- |
| INT-01 | Realizar o teste de integração na arena (tentativa 2) | Replanejada (MEC-05, ELE-05, DOC-05) | Todas as frentes do PC3 | 17/11 | Teste na arena executado e documentado com resumo de falhas e acertos |
| MEC-07 | Reimprimir a trava da rampa em material mais resistente e garantir fixação aos servomotores | Parcial (MEC-05) | Samuel | 17/11 | Trava instalada e validada em teste dinâmico sem se soltar |
| MEC-08 | Adquirir álcool isopropílico e limpar as rodas, avaliando o efeito da vaselina no atrito | Parcial (MEC-02) | Samuel / Rodrigo | 17/11 | Rodas limpas e coeficiente de atrito avaliado em bancada |
| ELE-07 | Substituir a ponte H queimada por unidade de reposição | Bloqueio ativo (D-07) | Marcos / Rodrigo | 16/11 | Motor acionando normalmente com a nova ponte H |
| ELE-08 | Elaborar o documento técnico de desempenho da bateria para o PC3 | Não iniciada (ELE-03) | Marcos | 18/11 | Documento entregue à Qualidade e Documentação, com medições de corrente, tensão e curva de descarga |
| ELE-09 | Validar dimensionalmente o posicionamento da ponte H e projetar extensores se necessário | Risco identificado em 12/11 | Marcos / Samuel | 16/11 | Ponte H posicionada internamente sem ultrapassar os limites regulamentares |
| SW-07 | Aprovar os merge requests das correções de navegação | Parcial (SW-06) | Felipe | 17/11 | Merge requests revisados e integrados à `main` |
| SW-08 | Validar em hardware os comportamentos aprovados em simulador | Parcial (SW-05) | Felipe | 18/11 | Comportamentos validados em bancada com o robô funcional |
| SW-09 | Reavaliar a estratégia sob as novas regras da competição | Desvio (D-06) | Felipe | 19/11 | Simulação executada sob as regras de três rounds e morte súbita |
| DOC-07 | Consolidar e publicar a documentação do período 09 a 14/11 | Não iniciada (DOC-06) | Brunna | 16/11 | Acompanhamento semanal publicado no MkDocs |
| DOC-08 | Incorporar o regulamento atualizado aos documentos de requisitos e estratégia | Parcial (DOC-05) | Brunna | 18/11 | Regras registradas na documentação de requisitos e refletidas no planejamento de testes |

### Riscos e pontos de atenção

| ID | Risco | Probabilidade | Impacto | Resposta planejada | Responsável | Situação |
| --- | --- | --- | --- | --- | --- | --- |
| R-01 | Atraso na conclusão da entrega do PC3 por não realização do teste de integração na arena | Alta | Alto | Priorizar a substituição da ponte H e a fixação da trava da rampa para viabilizar o teste na semana seguinte | Todas as frentes | Aberto |
| R-02 | Queima de componentes de potência durante os testes de integração | Média | Alto | Revisar a proteção do circuito de potência e instalar fusível antes dos testes com bateria; manter unidade de reposição em estoque | Marcos | Ocorrido |
| R-03 | Divergência entre o comportamento validado em simulador e o comportamento real do robô em arena | Alta | Alto | Reservar dia de bancada para validação em hardware antes do teste oficial; tratar o resultado de 18 de 18 como referência lógica, não como validação física | Felipe | Aberto |
| R-04 | Perda da rampa em combate por soltura da trava durante o acionamento dos servomotores | Alta | Médio | Reimprimir a trava com reforço estrutural e validar em teste dinâmico antes da arena | Samuel | Aberto |
| R-05 | Efeito desconhecido da vaselina residual nas rodas sobre o coeficiente de atrito e o desempenho de tração | Média | Médio | Limpar as rodas com álcool isopropílico e comparar desempenho de tração em bancada antes e depois | Samuel | Aberto |
| R-06 | Funcionamento desigual dos motores em regime contínuo, com um motor exigindo mais esforço que o outro | Média | Alto | Documentar corrente e tensão dos motores na montagem final por PWM e, se necessário, aplicar calibração por software | Marcos / Samuel | Aberto |
| R-07 | Necessidade de recarga entre rounds não esclarecida no novo regulamento | Média | Médio | Consultar a organização sobre a permissão de recarga entre rounds e dimensionar a autonomia da bateria conforme a resposta | Brunna | Aberto |
| R-08 | Sobrecarga da frente de Qualidade e Documentação por concentração de entregas no fim do período | Média | Médio | Distribuir registros diários entre os membros das frentes, mantendo a consolidação semanal sob responsabilidade da líder | Brunna | Aberto |

## Registro do documento

| Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- |
| 16/11/2026 | Consolidação do acompanhamento semanal referente ao período 09 a 14/11 | [Larissa Stefane](https://gitlab.com/LarissaStefane) |  |