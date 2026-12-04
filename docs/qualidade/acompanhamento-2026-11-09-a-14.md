# Acompanhamento semanal (09/11/2026 a 14/11/2026)

## Identificação

| Campo | Preenchimento |
| --- | --- |
| Período | 09/11/2026 a 14/11/2026 |
| Objetivo da semana | Conduzir testes de integração do robô na arena |
| Responsável pela consolidação | Larissa Stéfane Barboza Santos |
| Status geral | Em atraso |

O status geral deve seguir estes critérios:

- **No prazo:** nenhuma tarefa crítica está atrasada.
- **Atenção:** existe tarefa crítica parcial ou risco alto aberto sem plano de mitigação imediato.
- **Em atraso:** existe tarefa crítica não concluída bloqueando outra frente ou a entrega do projeto.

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
| Tarefas originalmente planejadas | 10 |
| Concluídas | 2 |
| Parciais | 4 |
| Não iniciadas | 0 |
| Replanejadas ou canceladas | 4 |
| Não previstas | 3 |
| Cumprimento do planejado | 2 concluídas / 10 planejadas = 20% |

*Nota: O percentual considera apenas as tarefas originalmente planejadas. Tarefas não previstas não entram no denominador do cálculo. A tarefa crítica da semana — testes de integração na arena — não foi executada, o que caracteriza o status "Em atraso".*

| Frente | Responsável | Concluídas / planejadas | Status | Próxima ação |
| --- | --- | --- | --- | --- |
| Montagem e Mecânica | Samuel | 0/2 | Em atraso | Corrigir a fixação da trava da rampa no servomotor e desmoldar novas rodas com limpeza adequada |
| Eletrônica e Energia | Marcos | 1/2 | Em atraso | Substituir a ponte H queimada e concluir a documentação técnica da bateria para o PC3 |
| Software e Integração | Felipe | 1/2 | Parcial | Refatorar o strategy.c para os 4 sensores diagonais e corrigir bugs da rotina de busca |
| Compras e Logística | Rodrigo | 0/1 | Não iniciada | Mobilizar compra de álcool isopropílico e parafusos de fixação dos motores |
| Qualidade e Documentação | Brunna | 0/1 | Parcial | Consolidar os registros diários das frentes e publicar este acompanhamento |

### Bloqueios e dependências ativas

| Frente impactada | Bloqueada por | Descrição do bloqueio | Ação necessária para desbloqueio | Responsável pelo desbloqueio | Previsão |
| --- | --- | --- | --- | --- | --- |
| Montagem e Mecânica | Infraestrutura do laboratório | Fechamento do laboratório impediu a desmontagem das rodas em 09/11 e a retirada de peças necessárias para o teste em tablado em 11/11 | Acordar acesso ao laboratório fora do horário de fechamento | Coordenação técnica | 16/11 |
| Software e Integração | Montagem e Mecânica | Sem robô montado e sem fixação definitiva dos motores, os testes de acionamento não puderam ser validados em hardware | Concluir a fixação dos motores e a montagem da estrutura inferior | Samuel | 16/11 |
| Montagem e Mecânica | Compras e Logística | Ausência de álcool isopropílico impede a limpeza das rodas desmoldadas com excesso de vaselina | Adquirir álcool isopropílico em quantidade suficiente para a semana | Rodrigo | 16/11 |
| Eletrônica e Energia | Compras e Logística | Ponte H queimada durante os testes de 13/11 requer peça de reposição | Adquirir ponte H sobressalente | Rodrigo | 18/11 |
| Todas as frentes | Regulamento da competição | Alteração das regras (3 rounds de 2 min, critério de morte súbita, avaliação de saída por 3/5 juízes) ainda não incorporada ao planejamento | Revisar estratégia de software e riscos do projeto à luz do novo regulamento | Felipe / Coordenação técnica | 18/11 |

## Acompanhamento por frente

### Montagem e Mecânica

**Responsável pela frente:** Samuel

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| MEC-01 | 11/11 | Configurar testes com as rodas novas e motor corrigido | Rodas desmoldadas e verificadas; novas medições da trava da rampa; testes do motor corrigido | Samuel | Parcial | [Figura 1](#fig-mec-01), [Figura 2](#fig-mec-02), [Figura 3](#fig-mec-03) | Rodas ficaram grudentas por excesso de vaselina; necessidade de álcool isopropílico para limpeza |
| MEC-02 | 12/11 | Finalizar montagem da estrutura física; validar dimensões e limites do robô; posicionar sensores de borda nas diagonais | Montagem do robô finalizada e apta para testes; medição dimensional concluída, confirmando conformidade com os limites máximos; posicionamento dos 4 sensores de borda nas diagonais | Samuel | Concluída | [Figura 4](#fig-mec-04), [Figura 5](#fig-mec-05), [Figura 6](#fig-mec-06) | Avaliação do posicionamento da ponte H: pode exigir extensores para reposicionamento interno |
| MEC-03 | 09/11 | Aumentar o diâmetro dos pneus com resina e dimensionar a trava da rampa para enviar ao CAD | Moldes novos dos pneus utilizados para aumentar o diâmetro; medições da trava da rampa realizadas | Samuel | Parcial | [Figura 7](#fig-mec-07) | Desmontagem das rodas não executada por fechamento do laboratório |
| MEC-04 | 13/11 | Testar o robô na arena e verificar a integração completa | Instalação das travas da rampa nos servo-motores; testes de montagem da estrutura com as pontes H; testes dos motores sem um dos moldes | Samuel | Parcial | [Figura 8](#fig-mec-08), [Figura 9](#fig-mec-09) | Trava da rampa está ficando frouxa e saindo do servomotor |
| MEC-05 | 10/11 | Não previsto | Apoio ao teste de acionamento dos dois motores | Samuel | Não prevista | [Figura 10](#fig-mec-10), [Figura 11](#fig-mec-11) | Motor recuperado voltou a se movimentar de forma mínima, com vibração em velocidade alta; ausência de um parafuso de fixação identificada como causa provável |

#### Evidências visuais da frente

<figure id="fig-mec-01">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-Estrutura-montagem-definitiva-das-rodas.jpeg" alt="Rodas do robô após desmoldagem, com pneus em resina montados nos eixos" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 1: Rodas desmoldadas e verificadas após a aplicação de resina para aumento de diâmetro, com os pneus montados nos eixos do motor. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-02">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-2026-montagem-definitiva-correntes-img01.jpeg" alt="Montagem definitiva do conjunto de correntes de transmissão" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 2: Montagem definitiva das correntes de transmissão sobre o chassi, com o conjunto posicionado nos eixos dianteiro e traseiro. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-03">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-2026-montagem-definitiva-correntes-img2.jpeg" alt="Detalhe do tensionamento da corrente no eixo de transmissão" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 3: Detalhe do tensionamento e alinhamento da corrente no eixo de transmissão após a montagem definitiva. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-04">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-2026-montagem-definitiva-correntes-img3.jpeg" alt="Estrutura do robô com as correntes instaladas e carcaça fechada" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 4: Estrutura do robô com as correntes de transmissão instaladas e a carcaça fechada, pronta para a etapa de testes. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-05">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-Estrutura-conexao-da-roda-com-o-motor.jpeg" alt="Conexão entre a roda e o eixo do motor, com detalhe do acoplamento" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 5: Conexão da roda com o eixo do motor, evidenciando o acoplamento e a fixação utilizados na montagem final. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-06">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/12-11-2016-medicao-tamanho-robo.jpeg" alt="Medição dimensional do robô com instrumento de precisão sobre a bancada" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 6: Medição dimensional do robô, confirmando conformidade com os limites máximos permitidos pelo regulamento. 12/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-07">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/09-11-2026-aplicacao-vasilina-roda-img01.jpeg" alt="Aplicação de vaselina nos moldes das rodas para facilitar a desmoldagem" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 7: Aplicação de vaselina nos moldes dos pneus, etapa preparatória para a desmoldagem da resina. 09/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-08">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/20261113_instalacao_travas_rampa_servomotor.jpg" alt="Instalação da trava da rampa no servomotor durante a montagem" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 8: Instalação da trava da rampa diretamente no servomotor. A peça apresentou folga e saída do eixo durante os testes. 13/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-09">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-2026-aumentar-rula-fixar-roda-img01.jpeg" alt="Ajuste no diâmetro da roda e fixação no eixo" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 9: Ajuste de dimensionamento e fixação da roda no eixo, com verificação do diâmetro após a desmoldagem. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-10">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/10-11-2026-falha-motor.jpeg" alt="Motor apresentando falha durante o teste de acionamento em bancada" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 10: Motor durante o diagnóstico da falha de acionamento em bancada, com travamento contínuo identificado nos testes. 10/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-11">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/10-11-2026-teste-dos-motores-img01.png" alt="Bancada de teste com os dois motores acionados simultaneamente" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 11: Bancada de teste com os dois motores em acionamento conjunto, etapa de verificação após a recuperação do motor com falha. 10/11/2026.</em></figcaption>
</figure>


### Eletrônica e Energia

**Responsável pela frente:** Marcos

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ELE-01 | 09/11 | Testes de bancada dos motores; validação da pinagem das pontes H na placa | Testes de acionamento dos motores em conjunto com Software; verificação do alinhamento da pinagem das pontes H entre circuito físico e código | Marcos | Parcial | [Figura 12](#fig-ele-01) | Motores apresentaram travamento contínuo durante o acionamento (comportamento similar a parafusadeira); prioridade máxima atribuída à identificação da causa raiz |
| ELE-02 | 10/11 | Entender e resolver o erro do motor em conjunto com Software e Integração | Acionamento conjunto dos dois motores validado com o sistema lógico em operação | Marcos | Concluída | [Figura 13](#fig-ele-02) | Motor recuperado apresentou movimento mínimo e vibração em velocidade alta, compatível com fixação incompleta |
| ELE-03 | 11/11 | Eletrônica: testar o motor corrigido. Energia: gerar documento técnico da bateria para Qualidade e Documentação (insumo do PC3) | Realizada a solda das conexões definitivas das placas e o acompanhamento do teste de transmissão | Marcos | Parcial | [Figura 14](#fig-ele-03), [Figura 15](#fig-ele-04) | Não houve teste com o motor corrigido porque a causa raiz da falha seguia sem confirmação. Documento da bateria não foi entregue |
| ELE-04 | 12/11 | Testar o motor corrigido | Motores funcionando normalmente; acompanhamento dimensional da disposição das placas e pontes H na carcaça para garantir isolamento e encaixe seguro | Marcos | Concluída | [Figura 16](#fig-ele-05) | Encaixe validado sem ultrapassar as dimensões regulamentares |
| ELE-05 | 13/11 | Testar o robô na arena e verificar a integração completa | Refazendo conexões na nova placa eletrônica; correção de mau contato nos 5 V da ponte H | Marcos | Parcial | [Figura 17](#fig-ele-06), [Figura 18](#fig-ele-07) | O mau contato não se confirmou: uma das pontes H queimou durante a verificação |

#### Evidências visuais da frente

<figure id="fig-ele-01">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/10-11-Eletronica-motor-problematico.jpeg" alt="Placa eletrônica com o motor em análise durante o diagnóstico de falha" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 12: Conjunto motor e placa durante a análise do travamento contínuo apresentado nos testes de acionamento. 10/11/2026.</em></figcaption>
</figure>

<figure id="fig-ele-02">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-2026-teste-emparelhamento-motores-img01.png" alt="Teste de emparelhamento dos dois motores com o sistema lógico em operação" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 13: Teste de emparelhamento dos dois motores com o sistema lógico em operação, validando o acionamento conjunto após a recuperação. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-ele-03">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-Eletronica-soldagem-fios-da-esp.jpeg" alt="Soldagem dos fios da ESP nas conexões definitivas da placa" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 14: Soldagem das conexões definitivas dos fios da ESP na placa eletrônica, eliminando os conectores provisórios de bancada. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-ele-04">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-Eletronica-teste-de-transmissao.jpeg" alt="Teste de transmissão com a placa eletrônica já soldada" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 15: Teste de transmissão executado após a soldagem definitiva das conexões, com a placa em operação. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-ele-05">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-2026-teste-transmissao-img01.jpeg" alt="Verificação do acionamento da transmissão durante os testes com o motor corrigido" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 16: Acionamento da transmissão durante os testes com o motor corrigido, com os motores operando normalmente. 11/11/2026.</em></figcaption>
</figure>

<figure id="fig-ele-06">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/20261113_refazendo_conexoes_placa_eletronica_05.jpg" alt="Refazimento das conexões na nova placa eletrônica" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 17: Refazimento das conexões na nova placa eletrônica, com revisão dos pontos de solda e continuidade. 13/11/2026.</em></figcaption>
</figure>

<figure id="fig-ele-07">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/20261113_correcao_mau_contato_ponte_h_03.jpg" alt="Verificação de mau contato nos 5 V da ponte H" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 18: Verificação do mau contato nos 5 V da ponte H. A investigação concluiu que a ponte H havia queimado, e não se tratava de mau contato. 13/11/2026.</em></figcaption>
</figure>

### Software e Integração

**Responsável pela frente:** Felipe

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| SW-01 | 09/11 | Ajustar lógica de leitura dos sensores e prioridades de movimentação; atualizar código para integração de duas pontes H; testar motores | Atualização do código para suporte a duas pontes H; nova lógica nos sensores laterais (leitura a 50 mm executa giro no próprio eixo com força média em direção ao oponente); resolução de conflitos entre leitura lateral e estado de busca; manutenção da hierarquia de estados (Fuga > Ataque > Reposiciona > Busca); apoio nos testes de bancada dos motores | Felipe | Concluída | [Figura 19](#fig-sw-01) | Motores travando nos comandos de teste; dependência da identificação da falha de acionamento junto à Eletrônica |
| SW-02 | 10/11 | Entender e resolver o erro do motor | Erro do motor resolvido com prioridade máxima; desenvolvimento de um simulador para permitir validação sem dependência da montagem física | Felipe | Concluída | [Figura 19](#fig-sw-01) | O simulador se mostrou determinante para o avanço da semana, desacoplando o software da bancada física |
| SW-03 | 11/11 | Fazer testes com o motor corrigido | Alterações no simulador e adição de mais cenários de teste | Felipe | Parcial | [Figura 19](#fig-sw-01) | Testes em hardware não executados porque o motor ainda apresentava vibração em velocidade alta e a fixação seguia pendente; validação redirecionada ao ambiente simulado |
| SW-04 | 12/11 | Fazer testes com o motor corrigido | Correções de estado de fuga, busca e sensores de borda; disponibilização do simulador em aplicação própria no repositório integrado ao strategy.c; documentação de uso; refatoração para leitura dos 4 sensores de borda diagonais e tratamento de borda simultânea na fuga; mapeamento de falhas na busca | Felipe | Parcial | [Figura 19](#fig-sw-01) | Identificada necessidade de refatoração no strategy.c para a nova disposição física dos sensores diagonais; bugs mapeados na rotina de busca exigindo ampliação dos tempos de avanço e correção do rastreio angular em distâncias maiores |
| SW-05 | 13/11 | Testar o robô na arena e verificar a integração completa | Correções de estado de fuga, busca e sensores de borda; testes do simulador do robô para mapear melhorias, com envio de resumo dos testes executados e melhorias apontadas | Felipe | Parcial | [Figura 19](#fig-sw-01) | Testes em arena não executados; validação permaneceu no simulador |

#### Evidências visuais da frente

<figure id="fig-sw-01">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-Software-simulador.jpeg" alt="Tela do simulador de robô desenvolvido pela frente de Software e Integração" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 19: Simulador de robô desenvolvido pela frente de Software e Integração, utilizado para validar lógica de estados, sensores e estratégia sem dependência da bancada física. 11/11/2026.</em></figcaption>
</figure>

### Compras e Logística (seção específica)

**Responsável pela frente:** Rodrigo

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| LOG-01 | 13/11 | Testar o robô na arena e verificar a integração completa | Compra de parafusos | Rodrigo | Concluída | [Recibo de compra] | Atividade de suporte às demais frentes nos dias 09/11 a 12/11, sem registro de aquisições |
| LOG-02 | 16/11 | Não previsto | Não executado | Rodrigo | Não iniciada | [-] | Necessidade identificada em 11/11: aquisição de álcool isopropílico para limpeza das rodas |

#### Aquisições e entregas de materiais

| Item / Serviço | Fornecedor | Custo (R$) | Data compra | Data chegada | Responsável | Evidência (Nota / Comprovante) |
| --- | --- | --- | --- | --- | --- | --- |
| Parafusos de fixação dos motores | [Preencher] | R$ [Preencher] | 13/11 | [DD/MM] | Rodrigo | [Comprovante #Preencher] |
| Álcool isopropílico (limpeza das rodas) | [Preencher] | R$ [Preencher] | [Prev. 16/11] | [-] | Rodrigo | [Comprovante #Preencher] |
| Ponte H de reposição | [Preencher] | R$ [Preencher] | [Prev. 16/11] | [-] | Rodrigo | [Comprovante #Preencher] |

### Qualidade e Documentação

**Responsável pela frente:** Brunna

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DOC-01 | 14/11 | Documentar tudo o que ocorrer ao longo da semana | Registros diários das frentes consolidados no acompanhamento semanal | Brunna | Concluída | Este documento | Publicação do acompanhamento no repositório |
| DOC-02 | 13/11 | Testar o robô na arena e verificar a integração completa | Apoio documental aos testes e registro das ocorrências | Brunna | Parcial | [Figura 20](#fig-doc-01) | Testes em arena não executados |

#### Evidências visuais da frente

<figure id="fig-doc-01">
  <img src="../../assets/acompanhamento/2026-11-09-a-14/11-11-2026-teste-emparelhamento-motores-img02.png" alt="Registro do teste de emparelhamento dos motores documentado pela frente de Qualidade e Documentação" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 20: Registro fotográfico do teste de emparelhamento dos motores, evidência documental da validação de acionamento conjunto. 11/11/2026.</em></figcaption>
</figure>

## Desvios e decisões da semana

| ID | Data | Desvio ou decisão | Motivo | Impacto | Tarefas afetadas | Solicitado por | Aprovado por | Evidência |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| D-01 | 10/11 | Criação de simulador de software para validação sem a montagem física | Motor com vibração em velocidade alta e fixação pendente impediam testes em hardware | Prazo | SW-02, SW-03, SW-04, SW-05 | Felipe | Coordenação técnica | [Figura 19](#fig-sw-01) |
| D-02 | 11/11 | Cálculo de calibração dos motores via software, em vez de desmontagem física | Diferença medida entre o output dos dois motores | Escopo / Prazo | MEC-01, ELE-03 | Samuel / Marcos | Coordenação técnica | [Figura 13](#fig-ele-02) |
| D-03 | 11/11 | Replanejamento dos testes em tablado | Laboratório fechado impediu a retirada de peças necessárias | Prazo | MEC-01, MEC-04 | Samuel | Coordenação técnica | [Figura 2](#fig-mec-02) |
| D-04 | 12/11 | Uso de extensores para reposicionamento interno da ponte H | Ponte H poderia interferir nos limites externos da estrutura e na conformidade dimensional | Escopo / Qualidade | ELE-04, MEC-02 | Marcos / Samuel | Coordenação técnica | [Figura 6](#fig-mec-06) |
| D-05 | 13/11 | Substituição da ponte H queimada | A falha atribuída a mau contato nos 5 V foi descartada; a ponte H havia queimado | Custo / Prazo | ELE-05, LOG-02 | Marcos | Coordenação técnica | [Figura 18](#fig-ele-07) |
| D-06 | 13/11 | Reposicionamento da trava da rampa no servomotor | Trava apresentou folga e saída do eixo durante os testes | Prazo | MEC-04 | Samuel | Coordenação técnica | [Figura 8](#fig-mec-08) |
| D-07 | 13/11 | Padronização de nomenclatura das imagens | Arquivos de 13/11 usam o padrão AAAAMMDD_descricao_NN, divergente do padrão adotado nas demais datas | Qualidade | DOC-01 | Larissa Stéfane Barboza Santos | Coordenação técnica | Este documento |
| D-08 | 13/11 | Padronização do formato de tabela do acompanhamento | Documentos anteriores usavam tabela por dia; este passa a seguir o Modelo de acompanhamento semanal por frentes com IDs de tarefa | Qualidade | DOC-01 | Larissa Stéfane Barboza Santos | Coordenação técnica | Este documento |

## Fechamento semanal

### Principais conquistas

- Montagem definitiva do robô concluída, com as rodas em resina desmoldadas, correntes de transmissão instaladas e estrutura apta para testes de arena.
- Medição dimensional concluída, confirmando conformidade com os limites máximos permitidos pelo regulamento da competição.
- Erro de acionamento dos motores diagnosticado e resolvido em conjunto entre Eletrônica e Software, com os motores operando normalmente ao final da semana.
- Simulador de software desenvolvido e disponibilizado como aplicação integrada ao `strategy.c`, permitindo validação de lógica, sensores e estratégia sem dependência da bancada física.
- Refatoração da lógica de sensores concluída: quatro sensores de borda diagonais, tratamento de borda simultânea na fuga e hierarquia de estados mantida (Fuga > Ataque > Reposiciona > Busca).
- Posicionamento dos quatro sensores de borda nas diagonais da estrutura executado e validado dimensionalmente.

### Lições aprendidas

- O desenvolvimento do simulador foi o fator decisivo da semana: permitiu avanço de software mesmo com o hardware indisponível para testes. Esse recurso deve ser mantido e ampliado nas próximas semanas.
- O fechamento do laboratório impactou duas frentes simultaneamente (Mecânica e Software). O acesso ao laboratório precisa ser planejado com antecedência, não tratado como disponibilidade garantida.
- O excesso de vaselina nos moldes gerou retrabalho na limpeza das rodas. O procedimento de desmoldagem precisa de parâmetro definido de quantidade de desmoldante.
- A hipótese inicial de mau contato nos 5 V da ponte H estava incorreta: a peça havia queimado. Diagnósticos devem ser confirmados com medição antes de orientar a ação corretiva.
- A trava da rampa continua apresentando folga no servomotor, indicando que a solução de fixação atual não é adequada e precisa de redesenho, não de reaperto.
- A mudança do regulamento da competição durante a semana exige revisão formal do planejamento de software e de riscos, não apenas ajuste pontual.

### Pendências e plano da próxima semana

| ID | Pendência ou nova tarefa | Origem | Responsável | Nova data | Critério de conclusão |
| --- | --- | --- | --- | --- | --- |
| MEC-04 | Redesenhar a fixação da trava da rampa no servomotor | Parcial | Samuel | 18/11 | Trava fixada sem folga, validada em teste de acionamento completo |
| MEC-06 | Limpar as rodas desmoldadas com álcool isopropílico | Risco | Samuel / Rodrigo | 17/11 | Rodas sem resíduo de vaselina, validadas em teste de tração |
| MEC-07 | Instalar parafuso de fixação ausente no motor recuperado | Parcial | Samuel | 17/11 | Motor sem vibração em velocidade alta em teste de bancada |
| ELE-06 | Substituir a ponte H queimada | Risco | Marcos / Rodrigo | 18/11 | Placa operando com as duas pontes H validadas em teste de acionamento |
| ELE-07 | Emitir documento técnico da bateria para o PC3 | Não iniciada | Marcos | 20/11 | Documento entregue e revisado pela frente de Qualidade e Documentação |
| SW-06 | Refatorar o `strategy.c` para os 4 sensores de borda diagonais | Parcial | Felipe | 18/11 | Código compilando e validado no simulador com os 4 sensores |
| SW-07 | Corrigir bugs da rotina de busca (ampliação dos tempos de avanço e rastreio angular) | Parcial | Felipe | 19/11 | Rastreio validado em simulação para oponente lateral distante |
| SW-08 | Testar o robô na arena e verificar a integração completa | Não iniciada | Felipe / Samuel | 20/11 | Robô operando em arena com integração completa validada |
| LOG-03 | Adquirir álcool isopropílico e ponte H de reposição | Nova | Rodrigo | 18/11 | Insumos entregues e registrados com comprovante |
| DOC-03 | Revisar o planejamento à luz do novo regulamento da competição | Risco | Larissa / Felipe | 19/11 | Planejamento revisado e registrado na tabela de desvios |

### Riscos e pontos de atenção

| ID | Risco | Probabilidade | Impacto | Resposta planejada | Responsável | Situação |
| --- | --- | --- | --- | --- | --- | --- |
| R-01 | Trava da rampa soltando do servomotor durante a partida | Alta | Alto | Mitigar: redesenho da fixação com novo componente de retenção | Samuel | Aberto |
| R-02 | Ponte H queimando novamente por sobrecorrente | Média | Alto | Mitigar: aquisição de reposição e revisão do dimensionamento de corrente | Marcos | Aberto |
| R-03 | Rodas com resíduo de vaselina comprometendo a tração na arena | Média | Médio | Mitigar: limpeza com álcool isopropílico e teste de tração | Samuel | Aberto |
| R-04 | Alteração do regulamento da competição invalidando a estratégia atual de software | Alta | Alto | Mitigar: revisão formal do planejamento e da lógica de estados | Felipe | Aberto |
| R-05 | Regra de morte súbita (qualquer toque no branco elimina) não tratada no código | Alta | Alto | Mitigar: implementar tratamento de borda prioritário na lógica de fuga | Felipe | Aberto |
| R-06 | Dependência de laboratório com acesso restrito reduzindo janelas de teste físico | Média | Médio | Mitigar: agendamento antecipado do laboratório com a coordenação | Larissa | Aberto |
| R-07 | Incerteza sobre permissão de recarga entre rounds | Média | Médio | Aceitar: aguardar esclarecimento oficial do regulamento | Larissa | Aberto |

## Registro do documento

| Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- |
| 17/11/2026 | Consolidação do acompanhamento semanal de 09/11/2026 a 14/11/2026 | [Larissa Stéfane Barboza Santos](https://gitlab.com/LarissaStefane) |   |
| 04/12/2026 | Revisão de padronização dos títulos e elementos visuais; adequação de imagens e players para exibição responsiva no MkDocs/GitLab Pages, preservando os caminhos originais e sem alteração do conteúdo das atividades. | [Brunna Louise](https://gitlab.com/brunna-martins) | - |
| 04/12/2026 | Corrige caminhos das imagens. | [Brunna Louise](https://gitlab.com/brunna-martins) | - |
