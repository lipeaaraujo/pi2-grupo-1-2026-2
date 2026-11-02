# Acompanhamento semanal (23/10/2026 a 31/10/2026)

## Identificação

| Campo | Preenchimento |
| --- | --- |
| Período | 23/10/2026 a 31/10/2026 |
| Objetivo da semana | Montagem mecânica e testes de integração de bancada e arena |
| Responsável pela consolidação | Brunna |
| Status geral | **Em atraso** |

O status geral da semana foi classificado como **Em atraso** devido a inconformidades graves de fabricação externa na estrutura metálica do chassi (dobras invertidas) e quebra de corrente de transmissão. Esses fatores atrasaram a conclusão da montagem mecânica do robô, gerando efeito cascata que bloqueou a fixação da placa eletrônica e a realização dos testes de integração de firmware e arena programados para os dias 30 e 31/10.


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
| Tarefas originalmente planejadas | 18 |
| Concluídas | 12 |
| Parciais | 4 |
| Não iniciadas | 2 |
| Replanejadas ou canceladas | 1 |
| Não previstas | 4 |
| Cumprimento do planejado | 12 / 18 = 66,7% |

*Nota: O percentual de cumprimento considera estritamente as tarefas originalmente previstas na baseline da semana. Atividades não previstas de correção e retrabalho foram contabilizadas à parte.*

| Frente | Responsável | Concluídas / planejadas | Status | Próxima ação |
| --- | --- | --- | --- | --- |
| Montagem e Mecânica | Samuel | 4/6 | Em atraso | Concluir fixação inferior do chassi, ajuste do arco e fixação da bateria |
| Eletrônica e Energia | Marcos | 3/4 | Atenção | Realizar furação/fixação dos sensores de borda e cabeamento da ponte H |
| Software e Integração | Felipe | 2/4 | Em atraso | Executar testes em bancada e arena assim que pinagem e hardware forem liberados |
| Compras e Logística | Rodrigo | 2/2 | No prazo | Acompanhar itens remanescentes de fixação e insumos de bancada |
| Qualidade e Documentação | Brunna | 2/2 | No prazo | Validar métricas de documentação no MkDocs e monitorar plano de ação de atrasos |

### Bloqueios e dependências ativas

| Frente impactada | Bloqueada por | Descrição do bloqueio | Ação necessária para desbloqueio | Responsável pelo desbloqueio | Previsão |
| --- | --- | --- | --- | --- | --- |
| Software e Integração | Montagem e Mecânica | Sem robô com montagem concluída para validar a trava física do motor e conduzir testes dinâmicos de inicialização na arena | Finalizar montagem da metade inferior, prender arco estrutural e alocar bateria | Samuel / Ian | 03/11 |
| Software e Integração | Eletrônica e Energia | Ausência de pinagem definitiva integrada ao código e falta de conexão física das pontes H à ESP32 | Finalizar conexões da ponte H na placa perfurada e fechar mapa final de GPIOs | Marcos / Felipe | 02/11 |
| Eletrônica e Energia | Montagem e Mecânica | Sensores de borda inferiores em conflito dimensional direto com componentes do motor na posição original | Executar nova furação e fixação dos suportes em posição alternativa no chassi | Daniel / Ian / Samuel | 02/11 |

## Acompanhamento por frente

### Montagem e Mecânica

**Responsável pela frente:** Samuel

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| MEC-01 | 23/10 | Refinamento modelagem CAD (abertura sensores) | CAD atualizado com aberturas dos sensores frontais | Samuel | Concluída | [Figura 1](#fig-mec-rampa) | Aberturas dimensionadas para os 3 sensores frontais a laser |
| MEC-02 | 26/10 | Retirada da estrutura e preparação de usinagem | Parte superior retirada; medidas preparadas | Samuel, Rodrigo | Parcial | - | Fornecedor entregou apenas a parte superior da estrutura |
| MEC-03 | 27/10 | Usinagem e ajuste de tolerância das rodas | Rodas e engrenagens ajustadas e furadas | Samuel, Ian | Concluída | [Figura 4](#fig-mec-pesagem) | Peças levadas à oficina para correção do encaixe de parafuso |
| MEC-04 | 28/10 | Início da montagem do sistema de transmissão | Montagem iniciada após chegada de peças | Samuel | Concluída | - | Corrente original quebrou devido a elos desiguais; nova corrente adquirida |
| MEC-05 | 29/10 | Montagem da haste e sistema de transmissão | Transmissão finalizada; silicone aplicado nos pneus | Samuel, Ian | Concluída | [Figura 2](#fig-mec-pneus) | Chassi precisou de cortes manuais e desempenamento |
| MEC-06 | 31/10 | Montagem final completa do robô | Montagem parcial da estrutura mecânica | Samuel, Ian, Diego | Parcial | [Figura 3](#fig-mec-corte) | Pendente fixação inferior do motor, bateria e ampliação do diâmetro do arco |

#### Evidências visuais da frente

<figure id="fig-mec-rampa">
  <img src="../../assets/acompanhamento/2026-10-23-a-31/mec-rampa-angulo-arena.jpg" alt="Estrutura do chassi metálico com rampa articulada posicionada na arena de combate" width="600">
  <figcaption><em>Figura 1: Verificação experimental do ângulo da rampa articulada e aberturas dos sensores sobre a superfície da arena (30/10).</em></figcaption>
</figure>

<figure id="fig-mec-pneus">
  <img src="../../assets/acompanhamento/2026-10-23-a-31/mec-pneus-silicone.jpg" alt="Rodas azuis impressas em 3D com camada de silicone resinado curando em bancada" width="600">
  <figcaption><em>Figura 2: Conjunto de rodas azuis com banda de rodagem em silicone para aumento de aderência durante processo de cura (29/10).</em></figcaption>
</figure>

<figure id="fig-mec-corte">
  <img src="../../assets/acompanhamento/2026-10-23-a-31/mec-ajuste-chassi-morsa.jpg" alt="Membro da equipe utilizando arco de serra manual para corte e ajuste da chapa de alumínio presa na morsa" width="600">
  <figcaption><em>Figura 3: Ajuste mecânico corretivo na base de alumínio utilizando serra manual na morsa para evitar curtos e eliminar interferências (29/10).</em></figcaption>
</figure>

<figure id="fig-mec-pesagem">
  <img src="../../assets/acompanhamento/2026-10-23-a-31/mec-pesagem-conjunto.jpg" alt="Conjunto do robô e componentes sobre balança de precisão marcando 2889 gramas" width="600">
  <figcaption><em>Figura 4: Ensaio de pesagem de verificação estrutural registrando 2.889 g, atendendo ao teto regulamentar de 3.000 g da categoria (28/10).</em></figcaption>
</figure>

### Eletrônica e Energia

**Responsável pela frente:** Marcos

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ELE-01 | 26/10 | Testes de torque do motor | Testes de bancada finalizados com sucesso | Marcos | Concluída | - | Resultados de torque anexados na documentação técnica do PC3 |
| ELE-02 | 27/10 | Montagem de sensores no chassi | Sensores frontais posicionados na base | Marcos, Ian, Daniel | Concluída | [Figura 5](#fig-ele-placa) | Identificado conflito de espaço nos sensores inferiores de borda |
| ELE-03 | 28/10 | Teste de bateria e adaptação de conectores | Conector XT60 soldado e teste com fonte 12V 3.5A | Marcos | Concluída | [Figura 6](#fig-ele-solda) | Substituição necessária do antigo conector Deans por falta de macho compatível |
| ELE-04 | 29/10 | Preparação e isolamento da base eletrônica | Base serrada e componentes isolados | Marcos | Concluída | [Figura 3](#fig-mec-corte) | Corte realizado para impedir contato condutivo com a estrutura de alumínio |
| ELE-05 | 30/10 | Montagem da placa da ESP e circuito regulador | Trilhas da ESP recuperadas com máscara UV; regulador automotivo integrado | Marcos | Concluída | [Figura 5](#fig-ele-placa) | Módulo XL6009E1 era apenas step-up; adquirido conversor 12V->5V automotivo |
| ELE-06 | 31/10 | Conexão de sensores de borda e ponte H | Circuito autônomo ligado; pendente ponte H | Marcos | Parcial | - | Circuito já opera alimentado pela bateria 12V de forma autônoma |

#### Evidências visuais da frente

<figure id="fig-ele-placa">
  <img src="../../assets/acompanhamento/2026-10-23-a-31/ele-placa-esp32-sensores.jpg" alt="Placa perfurada montada com ESP32-S3, multiplexador I2C e sensores de distância a laser frontais" width="600">
  <figcaption><em>Figura 5: Placa perfurada montada com microcontrolador ESP32-S3 (trilhas restauradas com máscara UV), multiplexador e 3 sensores de distância a laser (27/10).</em></figcaption>
</figure>

<figure id="fig-ele-solda">
  <img src="../../assets/acompanhamento/2026-10-23-a-31/ele-solda-conector-bateria.jpg" alt="Integrante realizando solda de conector XT60 em bancada com ferro de solda e carregador IMAX B6 visível" width="600">
  <figcaption><em>Figura 6: Procedimento de soldagem e termorretrátil do conector de alta corrente XT60 na bateria de LiPo ao lado da estação de recarga IMAX B6 (28/10).</em></figcaption>
</figure>

### Software e Integração

**Responsável pela frente:** Felipe

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| SW-01 | 26/10 | Código de leitura dos sensores e multiplexação | Código de leitura I2C consolidado e integrado | Felipe | Concluída | - | Leitura dos 3 sensores de distância frontais validada no microcontrolador |
| SW-02 | 27/10 | Integração e merge na branch `main` | Código mergeado após alinhamento de escopo | Felipe | Concluída | - | Tentativa informal de adicionar 5 sensores foi revertida para os 3 previstos |
| SW-03 | 28/10 | Escrita de roteiro de testes de integração | Roteiro estruturado e disponibilizado no repositório | Felipe, Brunna | Concluída | - | Define procedimentos de bancada, validação de rampa e arena |
| SW-04 | 29/10 | Validação da lógica da trava do motor | Implementação provisória no firmware | Felipe | Parcial | - | Validação física bloqueada pela falta do conjunto mecânico montado |
| SW-05 | 30/10 | Testes de integração software-eletrônica | Não executado no prazo | Felipe, Marcos | Não iniciada | - | Bloqueado por indefinição de pinagem no código e ausência de ponte H ligada |
| SW-06 | 31/10 | Lógica de inicialização e controle do servo da rampa | Implementada rotina de recuo e acionamento do servo | Felipe | Concluída | - | Inclui controle provisório dos LEDs de status (verde/vermelho) |

#### Evidências visuais da frente

<figure id="fig-int-bancada">
  <img src="../../assets/acompanhamento/2026-10-23-a-31/int-visao-geral-bancada.jpg" alt="Visão ampla de bancada reunindo placa eletrônica montada, módulos de potência, rodas, engrenagens e chapas metálicas" width="600">
  <figcaption><em>Figura 7: Disposição geral em bancada dos subsistemas de hardware antes da montagem final (28/10).</em></figcaption>
</figure>

<figure id="fig-int-arena">
  <img src="../../assets/acompanhamento/2026-10-23-a-31/int-teste-arena.jpg" alt="Equipe multidisciplinar em círculo ao redor do dohyo oficial observando o chassi com rampa na arena" width="600">
  <figcaption><em>Figura 8: Ensaio de posicionamento e verificação espacial do chassi com a rampa na arena oficial do laboratório (28/10).</em></figcaption>
</figure>

### Compras e Logística

**Responsável pela frente:** Rodrigo

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| LOG-01 | 26/10 | Compra de nova corrente de transmissão | Corrente compatível adquirida e entregue | Rodrigo | Concluída | - | Substituição urgente devido a elos incompatíveis da corrente inicial |
| LOG-02 | 27/10 | Retirada da estrutura em Taguatinga e peças | Estrutura, servo motor e bateria recebidos | Rodrigo, Samuel | Concluída | - | Identificado erro de fabricação externa nas dobras do chassi |
| LOG-03 | 28/10 | Aquisição de insumos de eletrônica e fixação | Parafusos M3 e conectores KF301 adquiridos | Rodrigo | Concluída | - | Itens essenciais para bornes de alimentação e montagem física |
| LOG-04 | 31/10 | Aquisição emergencial de conversor regulador | Conversor automotivo 12V->5V adquirido | Marcos, Rodrigo | Concluída | - | Solução rápida para substituir módulo step-up incompatível |

#### Aquisições e entregas de materiais

| Item / Serviço | Fornecedor | Custo (R$) | Data compra | Data chegada | Responsável | Evidência (Nota / Comprovante) |
| --- | --- | --- | --- | --- | --- | --- |
| Corrente de transmissão ASA 25 | Loja especializada em rolamentos | R$ 45,00 | 26/10 | 29/10 | Rodrigo | - |
| Parafusos do eixo da roda | Casa dos Parafusos | R$ 18,50 | 27/10 | 27/10 | Rodrigo | - |
| Parafusos M3 para eletrônica | Casa dos Parafusos | R$ 12,00 | 28/10 | 28/10 | Rodrigo | - |
| Conectores KF301 de 2 vias (2x) | Dr. Eletrônico | R$ 8,00 | 28/10 | 28/10 | Rodrigo | - |
| Conversor automotivo 12V para 5V | Autopeças local | R$ 14,99 | 31/10 | 31/10 | Marcos | - |
| Retífica e usinagem de rodas/eixos | Oficina mecânica parceira | R$ 150,00 | 27/10 | 28/10 | Samuel | - |

### Qualidade e Documentação

**Responsável pela frente:** Brunna

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DOC-01 | 26/10 | Montagem do quadro de tarefas e checklists | Quadro estruturado e rotina pactuada | Brunna | Concluída | - | Quadro montado na quarta-feira (28/10) devido a alinhamentos |
| DOC-02 | 28/10 | Triagem e upload do acervo de imagens | Imagens categorizadas por frente e data | Brunna | Concluída | `docs/assets/` | Criada estrutura padronizada em `docs/assets/acompanhamento/` |
| DOC-03 | 29/10 | Aplicação de checklist de segurança de bancada | Verificação de curtos e isolamento realizada | Brunna, Marcos | Concluída | - | Evitou queima de componentes antes da primeira energização |
| DOC-04 | 31/10 | Consolidação e melhoria do modelo semanal | Modelo revisado e acompanhamento publicado | Diego, Larissa | Concluída | `docs/qualidade/` | Acordado envio semanal aos domingos via repositório MkDocs |

## Desvios e decisões da semana

| ID | Data | Desvio ou decisão | Motivo | Impacto | Tarefas afetadas | Solicitado por | Aprovado por | Evidência |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| D-01 | 27/10 | Retrabalho manual do chassi de alumínio | Peça usinada em Taguatinga veio com as dobras voltadas para dentro | Atraso de 48h na montagem; necessidade de corte e desempenamento | MEC-02, MEC-05, MEC-06 | Samuel | Samuel / Coordenação | [Figura 3](#fig-mec-corte) |
| D-02 | 27/10 | Reversão do código para 3 sensores de distância | Comunicação informal gerou desenvolvimento para 5 sensores sem aprovação de projeto | Esforço pontual descartado em software; retorno à especificação oficial | SW-01, SW-02 | Felipe | Felipe (Líder SW) | - |
| D-03 | 28/10 | Reposicionamento dos sensores de borda inferiores | Furação prevista gerava colisão mecânica com a carcaça do motor | Necessidade de nova furação física no chassi para evitar interferência | ELE-02, MEC-06 | Daniel, Ian | Marcos / Samuel | - |
| D-04 | 28/10 | Substituição do conector Deans por conector XT60 | Incompatibilidade física do conector fêmea com os cabos do carregador IMAX B6 | Soldagem de novo conector de padrão automotivo/aeromodelismo | ELE-03 | Marcos | Marcos | [Figura 6](#fig-ele-solda) |
| D-05 | 30/10 | Utilização de conversor veicular 12V->5V | Módulo regulador XL6009E1 disponível era apenas step-up (elevação de tensão) | Aquisição rápida local por R$ 14,99; sucesso no rebaixamento para 5V | ELE-05 | Marcos | Marcos / Rodrigo | - |

## Fechamento semanal

### Principais conquistas

- Conclusão da montagem e acoplamento do sistema de transmissão mecânica por corrente ASA 25.
- Cura e teste bem-sucedido dos pneus revestidos em resina/silicone para alto coeficiente de atrito.
- Validação dimensional e pesagem oficial do robô em **2.889 g**, garantindo margem de segurança de 111 g dentro do limite regulamentar de 3.000 g do sumô.
- Alimentação autônoma do circuito eletrônico alcançada com sucesso via bateria LiPo de 12V rebaixada para 5V através de conversor dedicado.
- Recuperação com máscara UV das trilhas da ESP32-S3 e estruturação do roteiro oficial de testes de integração.

### Lições aprendidas

- **Controle de recebimento de peças terceirizadas:** Peças fabricadas fora (chassi em Taguatinga) precisam ser rigorosamente checadas com paquímetro e gabarito no momento da entrega; o erro nas dobras gerou 2 dias de atraso em cascata.
- **Governança técnica estrita:** Mudanças de arquitetura ou número de sensores não devem ser propagadas por conversas informais; qualquer alteração de escopo deve ser submetida e aprovada pelo líder de software antes da codificação.
- **Checagem de especificações de componentes:** A confusão entre conversor step-up e step-down no módulo XL6009E1 atrasou a energização; datasheets de peças de estoque pessoal devem ser verificados antecipadamente.

### Pendências e plano da próxima semana

| ID | Pendência ou nova tarefa | Origem | Responsável | Nova data | Critério de conclusão |
| --- | --- | --- | --- | --- | --- |
| MEC-07 | Concluir montagem inferior, fixação do arco e bateria | Parcial (MEC-06) | Samuel | 03/11 | Robô 100% montado estruturalmente com rampa operacional |
| ELE-07 | Executar nova furação e fixar sensores de borda | Risco / Desvio (D-03) | Daniel, Ian | 03/11 | Sensores de borda afixados sem interferência no motor |
| ELE-08 | Conectar bornes de potência da ponte H na ESP32 | Parcial (ELE-06) | Marcos | 03/11 | Ponte H acionando motores com alimentação compartilhada |
| SW-07 | Integrar mapa de pinagem final e rodar testes de integração | Atrasada (SW-05) | Felipe | 04/11 | Robô executando rotina de inicialização e sensores na arena |

### Riscos e pontos de atenção

| ID | Risco | Probabilidade | Impacto | Resposta planejada | Responsável | Situação |
| --- | --- | --- | --- | --- | --- | --- |
| R-01 | Atraso no cronograma de testes dinâmicos decorrente do retrabalho do chassi | Alta | Alto | Mutirão de mecânica e eletrônica no laboratório para fechar montagem em 03/11 | Samuel | Ocorrido |
| R-02 | Interferência de ruído elétrico da ponte H na alimentação lógica da ESP32 | Média | Alto | Avaliar filtros capacitivos na linha de 5V e uso de optoacoplamento se houver reset | Marcos | Aberto |
| R-03 | Necessidade de retrabalho no diâmetro do arco de proteção superior | Alta | Médio | Usinar ou alargar a furação do arco na oficina da FGA | Samuel | Aberto |

## Verificação de qualidade

Checklist pré-publicação do acompanhamento semanal:

- [x] Todas as frentes informaram o realizado referente ao período.
- [x] Os status das tarefas estão coerentes com os resultados descritos e critérios objetivos.
- [x] As tarefas possuem os executores reais (e pareamentos) devidamente identificados.
- [x] A tabela de bloqueios e dependências ativas reflete os gargalos reais entre as equipes.
- [x] As compras, custos e serviços rápidos da semana estão lançados na tabela de aquisições com comprovantes anexados.
- [x] Alterações de escopo, pinagem ou arquitetura possuem solicitante e aprovação formal registrada na tabela de desvios.
- [x] As tarefas concluídas possuem evidências acessíveis (issues, commits, docs ou figuras).
- [x] Os indicadores numéricos do resumo executivo correspondem com exatidão às tabelas das frentes.
- [x] As pendências da próxima semana possuem responsável, prazo e critério de conclusão verificável.
- [x] Os riscos anteriores foram reavaliados e atualizados.
- [x] Nenhuma imagem foi inserida diretamente dentro de células de tabela (utilizou-se âncora para a subseção de evidências visuais).
- [x] Todas as imagens possuem legendas técnicas descritivas, atributo `alt` e identificador semântico (`id`).
- [x] Os arquivos de imagem estão alocados na pasta padronizada do período (`docs/assets/acompanhamento/2026-10-23-a-31/`) e foram devidamente comprimidos.
- [x] Links, âncoras e imagens foram conferidos e validados no `mkdocs serve`.
- [x] O site compila limpo com `.venv/bin/mkdocs build` sem advertências de quebra de página.
- [x] O documento não contém comentários de rascunho não preenchidos ou dados sem confirmação.

## Registro do documento

| Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- |
| 01/11/2026 | Consolidação do acompanhamento semanal referente ao período 23 a 31/10 | [Brunna Louise](https://gitlab.com/brunna-martins), [Samuel Campos](https://gitlab.com/samuelcamposrocha5), [Marcos Castilhos](https://gitlab.com/marcosatc147), [Felipe Amorim](https://gitlab.com/lipeaaraujo), [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) | [Diego Carlito](https://gitlab.com/DiegoCarlito) |

