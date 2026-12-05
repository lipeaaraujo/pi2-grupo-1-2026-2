# Acompanhamento semanal (02/11/2026 a 07/11/2026)

## Identificação

| Campo | Preenchimento |
| --- | --- |
| Período | 02/11/2026 a 07/11/2026 |
| Objetivo da semana | Robô pronto para o teste na arena na sexta-feira (06/11) |
| Responsável pela consolidação | Brunna |
| Status geral | **Atenção** |

O status geral da semana foi classificado como **Atenção** devido à necessidade de reimpressão e substituição dos suportes de alinhamento dos motores, falhas de acionamento em um dos motores durante os testes preliminares de integração no sábado (07/11) e à pendência da peça dedicada de fixação térmica da bateria. Esses fatores impediram a realização do teste de integração na arena na sexta-feira (06/11), postergando a validação do robô para a semana seguinte.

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
| Tarefas originalmente planejadas | 25 |
| Concluídas | 14 |
| Parciais | 6 |
| Não iniciadas | 5 |
| Replanejadas ou canceladas | 2 |
| Não previstas | 4 |
| Cumprimento do planejado | 14 / 25 = 56,0% |

*Nota: O percentual de cumprimento considera estritamente as tarefas originalmente previstas na baseline da semana. Atividades não previstas de correção, impressão 3D e retrabalho foram contabilizadas à parte.*

| Frente | Responsável | Concluídas / planejadas | Status | Próxima ação |
| --- | --- | --- | --- | --- |
| Montagem e Mecânica | Samuel | 2/6 | Atenção | Aumentar diâmetro dos pneus com resina e dimensionar trava da rampa para impressão 3D |
| Eletrônica e Energia | Marcos | 2/5 | Atenção | Entender e resolver erro de acionamento do motor em conjunto com Software |
| Software e Integração | Felipe | 3/5 | Atenção | Entender e resolver erro do motor e executar testes com o motor corrigido |
| Compras e Logística | Rodrigo | 3/4 | No prazo | Acompanhar demandas de compra da equipe ao longo da semana |
| Qualidade e Documentação | Brunna | 4/5 | No prazo | Documentar atividades da semana, desempenho da bateria (PC3) e teste na arena |

### Bloqueios e dependências ativas

| Frente impactada | Bloqueada por | Descrição do bloqueio | Ação necessária para desbloqueio | Responsável pelo desbloqueio | Previsão |
| --- | --- | --- | --- | --- | --- |
| Montagem e Mecânica / Eletrônica | Montagem e Mecânica | Ausência de suporte definitivo com isolamento térmico (>= 70 °C) e folga de ventilação entre bateria LiPo e motores | Dimensionar trava da rampa/suportes internos no CAD e enviar para impressão 3D (sem data prevista para o suporte térmico da bateria no planejamento da Semana 3) | Samuel / Marcos | Não prevista |
| Software e Integração | Eletrônica e Energia / Software | Apenas um dos motores respondeu aos comandos durante os testes preliminares de integração de sábado (07/11) | Entender e resolver o erro do motor (prioridade da semana) e validar em testes corrigidos | Marcos / Felipe | 10/11 |
| Montagem e Mecânica | Montagem e Mecânica | Altura insuficiente do chassi frente às imperfeições da arena e desgaste/inadequação dos pneus atuais | Aumentar diâmetro dos pneus por meio de resina e validar eventuais cortes/furos com Estruturas e técnico Wilber | Samuel | 09/11 |
| Qualidade e Documentação | Software / Mecânica / Eletrônica | Teste oficial na arena previsto para 06/11 não ocorreu por pendências na montagem e integração | Concluir ajustes de pneus, trava da rampa e correção do motor para realizar o teste na arena (tentativa 2) | Todas as frentes | 13/11 |

## Acompanhamento por frente

### Montagem e Mecânica

**Responsável pela frente:** Samuel

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| MEC-01 | 02/11 | Alinhar cronograma semanal do PC3 e diagnosticar altura/alinhamento do chassi | Diagnóstico concluído em reunião e no CAD; definido molde maior de silicone para pneus e corte de alívio nos arcos | Samuel | Concluída | Ata de reunião 02/11 | Identificado risco de o chassi raspar nos desníveis da arena e desalinhamento da roda escrava |
| MEC-02 | 03/11 | Verificar alinhamento/altura da transmissão e deixar rampa pronta para fixação | Não executado; realizado apenas teste de pintura amarela na estrutura | Samuel | Não iniciada | - | Rampa e transmissão ficaram pendentes para a quarta-feira (04/11) |
| MEC-03 | 04/11 | Montar rampa no chassi, ajustar fixação e conferir alinhamento da transmissão | Rampa montada em bancada com dobradiças forçadas; definido critério de 2 pontos de fixação por motor com Prof. Rafael | Samuel, equipe | Parcial | [Figura 1](#fig-mec-rampa-01), [Figura 2](#fig-mec-rampa-02) | Fixação definitiva no chassi travada aguardando suportes dos motores e peça térmica da bateria |
| MEC-04 | 05/11 | Fixar servomotores e fixar a rampa no robô | Suportes de fixação dos motores retirados e iniciada montagem física no chassi; furação para o servomotor executada | Daniel, Samuel | Parcial | [Figura 3](#fig-mec-furo-servo) | Fixação da rampa e servos ficou vinculada à instalação dos suportes de alinhamento |
| MEC-05 | 06/11 | Testar o robô na arena e verificar integração completa | Ajustada articulação da rampa, chassi furado para o servo e montados suportes dos motores | Samuel | Parcial | [Figura 4](#fig-mec-servos-rampa) | Suportes apresentaram falha dimensional; solicitada impressão 3D de novos moldes |
| MEC-06 | 07/11 | Aplicar correções nos sistemas, se necessário | Novos moldes impressos e instalados com os motores no chassi; realizados testes preliminares | Samuel | Concluída | [Figura 5](#fig-mec-moldes-novos) | Identificada necessidade de fabricar novos pneus para elevar altura livre do chassi |

#### Evidências visuais da frente

<figure id="fig-mec-rampa-01">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/montagem-rampa-04-novembro-img01.jpeg" alt="Montagem e ajuste das dobradiças da rampa articulada em bancada" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 1: Montagem em bancada da rampa articulada e ajuste das dobradiças (04/11).</em></figcaption>
</figure>

<figure id="fig-mec-rampa-02">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/montagem-rampa-04-novembro-img09.jpeg" alt="Conferência de alinhamento da rampa articulada em relação ao chassi metálico" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 2: Verificação de alinhamento entre a rampa articulada e a estrutura do chassi (04/11).</em></figcaption>
</figure>

<figure id="fig-mec-furo-servo">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/20261105_furo_chassi_instalacao_servo_motor_05.jpg" alt="Chassi metálico perfurado para acomodação e fixação do servomotor da rampa" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 3: Usinagem e furação da estrutura do chassi para acomodação do servomotores (05/11).</em></figcaption>
</figure>

<figure id="fig-mec-servos-rampa">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/colocação-servos-rampa-06-novembro-img01.png" alt="Posicionamento dos servomotores e articulação da rampa instalados no robô" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 4: Posicionamento e verificação do mecanismo de articulação dos servomotores acoplados à rampa (06/11).</em></figcaption>
</figure>

<figure id="fig-mec-moldes-novos">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/Colocaçao-novos-moldes-motores-07-novembro.jpeg" alt="Novos suportes impressos em 3D instalados para fixação de dois pontos dos motores no chassi" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 5: Instalação dos novos moldes impressos em 3D para fixação em dois pontos e alinhamento dos motores no chassi (07/11).</em></figcaption>
</figure>

### Eletrônica e Energia

**Responsável pela frente:** Marcos

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ELE-01 | 02/11 | Testar sensores de distância, principais componentes e extensão de cabo da bateria | Testes preliminares de energia realizados com documento inicial; alinhada agenda conjunta Energia/Eletrônica | Ângelo, Marcos, Ian | Parcial | Documento preliminar de energia | Testes físicos de bancada não foram concluídos por falta de integração presencial e dispersão de peças |
| ELE-02 | 03/11 | Apoiar preparação da rampa e verificar alinhamento/altura da transmissão | Sem registro de atividade técnica consolidada | Marcos | Não iniciada | - | Dia de baixa execução presencial da equipe |
| ELE-03 | 04/11 | Continuar integração, testes e correções de código | Especificados requisitos térmicos/mecânicos da fixação da bateria (>= 70 °C, folga de ventilação e isolamento) | Marcos | Concluída | Registro técnico 04/11 | Avaliada unificação com a peça de alinhamento da transmissão; fita kapton proposta como paliativo |
| ELE-04 | 05/11 | Continuar integração, testes e correções de código | Teste de mesa integrado concluído (LiPo 3S, ESP32, 2 pontes H BTS7960, motor DC e chicote de sensores) | Marcos | Concluída | [Figura 6](#fig-ele-integracao-05) | Detectado botão de start invertido (ruído/fiação) e suspeita de PWM abaixo de 100% |
| ELE-05 | 06/11 - 07/11 | Testar robô na arena e aplicar correções nos sistemas | Estendidos cabos da bateria, confeccionados jumpers F-F artesanais e testada potência total do motor (horário/anti-horário) | Marcos | Parcial | [Figura 7](#fig-ele-cabo-bateria), [Figura 8](#fig-ele-jumpers-diy) | Nos testes de integração de sábado (07/11), apenas um motor funcionou; suspeita de mau contato ou software |

#### Evidências visuais da frente

<figure id="fig-ele-integracao-05">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/Eletronica-Integracao-05-novembro-img03.jpeg" alt="Montagem eletrônica em bancada com ESP32, bateria LiPo 3S, pontes H BTS7960 e chicote de sensores" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 6: Bancada de integração eletrônica reunindo bateria, ESP32, duas pontes H e sensores de distância (05/11).</em></figcaption>
</figure>

<figure id="fig-ele-cabo-bateria">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/Extensão-cabo-bateria-06-novembro-imag01.jpeg" alt="Soldagem e isolamento da extensão dos cabos de alimentação da bateria LiPo" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 7: Extensão dos cabos de alimentação e carregamento da bateria para adequação ao layout interno do chassi (06/11).</em></figcaption>
</figure>

<figure id="fig-ele-jumpers-diy">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/arrumando-jumpers-diy-06-novembro-img01.jpeg" alt="Confecção artesanal de cabos jumpers fêmea-fêmea em bancada" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 8: Confecção artesanal de conectores jumpers em bancada (06/11).</em></figcaption>
</figure>

### Software e Integração

**Responsável pela frente:** Felipe

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| SW-01 | 02/11 | Finalizar driver do servomotor, roteiro de testes e pinagem principal no firmware | Driver do servo integrado à camada `application`, lógica dos LEDs concluída, roteiro publicado no Pages e pinos 40/41/42 mapeados | Felipe | Concluída | GitLab Pages / Commits (02/11) | Pendente definir comportamento físico/lógico do botão de ativação geral |
| SW-02 | 03/11 | Testar bateria e resolver extensão de cabo para carregamento | Sem registro de atividade técnica consolidada | Felipe | Não iniciada | - | Dia de baixa execução presencial; atividade absorvida por Eletrônica em 06/11 |
| SW-03 | 04/11 | Continuar integração, testes e correções | Documentados parâmetros técnicos de firmware (canais mux 3/5/7/9, R_EN/L_EN compartilhados, 3 amostras ~300 ms) | Felipe | Parcial | Ata técnica (04/11) | Execução física bloqueada pela ausência da peça de fixação da bateria |
| SW-04 | 05/11 | Continuar integração, testes e correções | Firmware gravado na ESP32 com I2C/TCA, BTS7960 em PWM e servo SG90; validado delay de 5s de largada, STANDBY e ataque/recuo | Felipe | Concluída | [Figura 9](#fig-sw-teste-motor), [Figura 10](#fig-sw-logs-esp) | Identificado alerta de conflito no driver LEDC para o GPIO 13 do servomotor |
| SW-05 | 06/11 - 07/11 | Testar robô na arena e aplicar correções nos sistemas | Aumentado logging, revertidas configs obsoletas e alterada lógica de reposicionamento em `strategy.c` (giro se sensor lateral <= 50 mm) | Felipe | Concluída | Commits `strategy.c` (06-07/11) | Solicitada auditoria no código dos motores após apenas um motor girar no teste de sábado |

#### Evidências visuais da frente

<figure id="fig-sw-teste-motor">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/teste-software-motor-ponteH-05-novembro-img02.jpeg" alt="Teste integrado de firmware acionando motor DC via ponte H BTS7960 e sensores" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 9: Ensaio de integração firmware-hardware validando o acionamento PWM da ponte H BTS7960 e resposta dos sensores de distância nas rotinas de ataque e recuo (05/11).</em></figcaption>
</figure>

<figure id="fig-sw-logs-esp">
  <img src="../../assets/acompanhamento/2026-11-02-a-07/teste-motor-sensor-05-novembro-img01.png" alt="Captura de tela do monitor serial ESP-IDF exibindo logs de inicialização e leitura de sensores" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 10: Saída de diagnóstico no terminal do ESP-IDF durante a execução dos testes de inicialização do barramento I2C, temporização de largada e resposta dos motores (05/11).</em></figcaption>
</figure>

### Compras e Logística

**Responsável pela frente:** Rodrigo

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| LOG-01 | 02/11 | Mapear insumos mecânicos e parafusaria para ajustes da rampa | Levantamento fechado (8 parafusos M3 e 2ª dobradiça) e alinhado apoio de Pedro Cabeceira | Rodrigo | Concluída | Lista de compras 02/11 | Feriado impediu compras presenciais no comércio local |
| LOG-02 | 03/11 - 04/11 | Adquirir itens requisitados e suportar montagem das frentes | Sem compras efetivadas; prestado apoio presencial na montagem da rampa, intermediação de peças e repasse de requisitos | Rodrigo | Parcial | - | Compras de dobradiças e fita térmica ficaram pendentes nos dias 03 e 04/11 |
| LOG-03 | 05/11 | Mapear insumos térmicos e gerir recursos financeiros da equipe | Mapeado rolo de fita térmica de poliamida (30 m) e conduzida cobrança da vaquinha da equipe | Rodrigo | Concluída | Registros de controle financeiro | Novo aviso de cobrança emitido com prazo até domingo para fechar caixa |
| LOG-04 | 06/11 - 07/11 | Adquirir componentes mecânicos e suportes 3D para montagem final | Compradas 4 dobradiças para rampa, adquiridos parafusos de fixação e providenciada compra/impressão 3D dos novos suportes de motor | Rodrigo | Concluída | [Figura 5](#fig-mec-moldes-novos) | Viabilizou a montagem dos novos moldes de motor no sábado (07/11) |

#### Aquisições e entregas de materiais

| Item / Serviço | Fornecedor | Custo (R$) | Data compra | Data chegada | Responsável | Evidência (Nota / Comprovante) |
| --- | --- | --- | --- | --- | --- | --- |
| Dobradiças para rampa (4 unidades) | Comércio local | A confirmar | 06/11 | 06/11 | Rodrigo | - |
| Impressão 3D de novos moldes de suporte do motor | Serviço de impressão 3D | A confirmar | 07/11 | 07/11 | Rodrigo | [Figura 5](#fig-mec-moldes-novos) |
| Parafusos de fixação para suportes dos motores | Comércio local | A confirmar | 07/11 | 07/11 | Rodrigo | - |

### Qualidade e Documentação

**Responsável pela frente:** Brunna

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DOC-01 | 02/11 | Documentar reuniões e estruturar integração da frente | Registrada ata integral de alinhamento do PC3 e integrada nova integrante (Larissa) à frente | Brunna, Larissa | Concluída | Ata 02/11 | Estabelecida necessidade de responsáveis nominais e escala presencial fixa |
| DOC-02 | 03/11 - 04/11 | Documentar atividades de bancada e decisões técnicas | Registrado teste de pintura, montagem da rampa, orientação do Prof. Rafael, calibragem das rodas e definições de firmware | Brunna, Larissa | Concluída | [Figura 1](#fig-mec-rampa-01), [Figura 2](#fig-mec-rampa-02) | Baixa atividade presencial em 03/11 registrada formalmente como lacuna de evidência |
| DOC-03 | 05/11 | Registrar testes de integração em bancada e logs | Registradas fotos da montagem eletrônica em bancada e capturados logs de inicialização do ESP-IDF | Brunna | Concluída | [Figura 6](#fig-ele-integracao-05), [Figura 10](#fig-sw-logs-esp) | Pendente consolidar fechamento dos desvios (botão invertido, GPIO 13 e PWM) |
| DOC-04 | 06/11 | Documentar testes realizados na arena (falhas e acertos) | Teste oficial na arena não ocorreu; mantido registro geral das atividades do dia | Brunna | Não iniciada | - | Bloqueada pela não execução do teste na arena devido a ajustes mecânicos |
| DOC-05 | 07/11 | Coletar últimas atualizações e validar documentação com lideranças | Consolidadas informações da semana junto aos líderes de frente | Brunna | Concluída | `docs/qualidade/` | Consolidação semanal concluída e validada com as lideranças |

## Desvios e decisões da semana

| ID | Data | Desvio ou decisão | Motivo | Impacto | Tarefas afetadas | Solicitado por | Aprovado por | Evidência |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| D-01 | 02/11 | Aumento da espessura da banda de silicone dos pneus e corte de alívio nos arcos | Altura livre do chassi insuficiente para desníveis da arena e desalinhamento da roda escrava | Necessidade de confeccionar novos pneus e usinar arcos; possível alteração de torque/velocidade | MEC-01, MEC-06 | Samuel | Samuel / Equipe | Ata 02/11 |
| D-02 | 04/11 | Adoção de 2 pontos de fixação por motor e unificação com suporte da bateria | Evitar desalinhamento do eixo de transmissão e proteger bateria LiPo contra calor (>= 70 °C) | Redesign dos suportes internos; fita kapton definida apenas como paliativo temporário | MEC-03, ELE-03, SW-03 | Prof. Rafael / Marcos | Samuel / Marcos | [Figura 1](#fig-mec-rampa-01) |
| D-03 | 04/11 | Ajuste de parâmetros de firmware (mux canais 3/5/7/9, 3 amostras/sensor e lógica lateral <= 50 mm) | Reduzir tempo de ciclo dos sensores de ~500 ms para ~300 ms e tratar empurrões laterais em `strategy.c` | Melhoria no tempo de resposta e nova rotina de giro defensivo implementada | SW-03, SW-05 | Felipe | Felipe (Líder SW) | Commits `strategy.c` |
| D-04 | 06/11 | Reimpressão 3D de novos moldes de suporte dos motores | Suportes anteriores apresentaram problemas de encaixe e alinhamento durante instalação no chassi | Aquisição emergencial e montagem concluídas apenas no sábado (07/11), adiando teste na arena | MEC-05, MEC-06, LOG-04 | Samuel | Samuel / Rodrigo | [Figura 5](#fig-mec-moldes-novos) |
| D-05 | 06/11 | Confecção artesanal de jumpers F-F e extensão dos cabos da bateria | Indisponibilidade imediata de jumpers fêmea-fêmea em bancada para finalizar ligações | Permitiu executar testes preliminares de integração no sábado sem aguardar nova compra | ELE-05 | Marcos | Marcos | [Figura 7](#fig-ele-cabo-bateria), [Figura 8](#fig-ele-jumpers-diy) |

## Fechamento semanal

### Principais conquistas

- Validação bem-sucedida em bancada do sistema integrado (ESP32, multiplexador I2C, pontes H BTS7960, servomotor SG90, sensores de distância e rotina de largada de 5 segundos).
- Implementação e gravação da nova estratégia defensiva de reposicionamento lateral (`strategy.c`) e otimização do ciclo de leitura dos sensores para ~300 ms.
- Aquisição, impressão 3D e instalação física dos novos suportes de alinhamento de dois pontos para os motores no chassi.
- Execução dos primeiros testes preliminares de integração e potência total dos motores com alimentação autônoma.

### Lições aprendidas

- **Continuidade e presença em bancada:** Dias de baixa execução presencial (como a terça-feira, 03/11) reduzem o ritmo de validação física e geram gargalos acumulados para o fim da semana; manter uma escala fixa de duplas presenciais é essencial.
- **Integração antecipada entre Software e Eletrônica:** Problemas como inversão lógica do botão de largada, conflito de pino PWM (GPIO 13) e falha em um dos motores exigem depuração conjunta e imediata entre hardware e firmware antes da montagem fechada no chassi.
- **Gestão térmica e mecânica integrada:** Projetar suportes que acumulem funções estruturais e de proteção térmica (como alinhamento de motor + berço ventilado para a bateria) economiza espaço interno e evita soluções paliativas de risco.

### Pendências e plano da próxima semana

| ID | Pendência ou nova tarefa | Origem | Responsável | Nova data | Critério de conclusão |
| --- | --- | --- | --- | --- | --- |
| MEC-07 | Aumentar diâmetro dos pneus por meio de resina e dimensionar trava da rampa no CAD para impressão 3D | Desvio (D-01) / Parcial (MEC-03/04) | Samuel | 09/11 | Pneus com maior diâmetro e trava da rampa dimensionada e enviada para impressão 3D |
| ELE-06 / SW-06 | Entender e resolver erro de acionamento do motor (prioridade da semana) | Teste preliminar (07/11) | Marcos, Felipe | 10/11 | Causa da falha identificada e motor corrigido |
| INT-01 | Realizar testes com o motor corrigido | Planejamento Semana 3 | Marcos, Felipe | 11/11 a 12/11 | Testes de bancada com o motor corrigido executados |
| ENE-01 | Gerar documento técnico bem representado para a bateria e enviar para Qualidade e Documentação (parte 1 e 2) | Planejamento Semana 3 | Energia | 11/11 a 12/11 | Documento técnico de desempenho da bateria entregue para o PC3 |
| INT-02 | Testar o robô na arena e verificar a integração completa (tentativa 2) | Atrasada (MEC-05/DOC-04) | Todas as subáreas do PC3 | 13/11 | Teste na arena realizado e documentado com resumo de falhas e acertos |
| INT-03 | Aplicar correções nos sistemas, se for necessário (dia de urgência) | Planejamento Semana 3 | Todas as frentes | 14/11 | Correções pós-teste de arena aplicadas |

### Riscos e pontos de atenção

| ID | Risco | Probabilidade | Impacto | Resposta planejada | Responsável | Situação |
| --- | --- | --- | --- | --- | --- | --- |
| R-01 | Atraso na entrega do robô pronto para o teste oficial na arena | Alta | Alto | Trabalho integrado intensivo entre Software, Eletrônica e Mecânica ao longo da semana para fechar montagem e testes até sexta-feira | Todas as frentes | Aberto |
| R-02 | Superaquecimento ou dano mecânico devido proximidade da bateria e dos motores | Média | Alto | Substituir paliativo de fita kapton por peça estrutural dedicada com resistência >= 70 °C, folga de ventilação e fita de poliamida | Samuel / Marcos | Aberto |
| R-03 | Falha recorrente de acionamento em um dos canais de tração (hardware ou firmware) | Média | Alto | Revisar soldas/conectores da ponte H BTS7960 e auditar mapeamento de pinos e sentidos de rotação no código | Marcos / Felipe | Aberto |

## Registro do documento

| Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- |
| 08/11/2026 | Consolidação do acompanhamento semanal referente ao período 02 a 07/11 | [Brunna Louise](https://gitlab.com/brunna-martins), [Samuel Campos](https://gitlab.com/samuelcamposrocha5), [Marcos Castilhos](https://gitlab.com/marcosatc147), [Felipe Amorim](https://gitlab.com/lipeaaraujo), [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) | [Diego Carlito](https://gitlab.com/DiegoCarlito) |
| 04/12/2026 | Revisão de padronização dos títulos e elementos visuais; adequação de imagens e players para exibição responsiva no MkDocs/GitLab Pages, preservando os caminhos originais e sem alteração do conteúdo das atividades. | [Brunna Louise](https://gitlab.com/brunna-martins) | - |
| 04/12/2026 | Correção de caminhos | [Brunna Louise](https://gitlab.com/brunna-martins) | - |
