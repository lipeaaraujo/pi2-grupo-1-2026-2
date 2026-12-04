# Acompanhamento semanal (23/11/2026 a 28/11/2026)

## Identificação

| Campo | Preenchimento |
| --- | --- |
| Período | 23/11/2026 a 28/11/2026 |
| Objetivo da semana | Robô funcional e em conformidade com o regulamento para a apresentação do PC3 em 27/11 |
| Responsável pela consolidação | Brunna |
| Status geral | **Atenção** |

O status geral foi classificado como **Atenção** porque o objetivo central do período, a apresentação do PC3 em 27/11, foi cumprido, com o robô operando no tablado. Permanece aberto, porém, um risco crítico sem mitigação concluída: o conjunto fechou a semana em **3.380 g**, ou 380 g acima do limite regulamentar de 3.000 g (12,7% de excesso), mesmo após furação e lixamento do capacete. A substituição das peças de alumínio por impressão 3D não caberia no prazo da apresentação e foi transferida para o período seguinte, o que mantém a participação na competição condicionada a uma nova redução de massa.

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
| Tarefas originalmente planejadas | 28 |
| Concluídas | 22 |
| Parciais | 6 |
| Não iniciadas | 0 |
| Replanejadas ou canceladas | 0 |
| Não previstas | 4 |
| Cumprimento do planejado | 22 / 28 = 78,6% |

*Nota: O percentual considera apenas as tarefas originalmente planejadas. As quatro atividades não previstas, elevação dos suportes dos sensores de distância, correção do giro contínuo, implementação de OTA e merge da branch `feat/ota-wifi`, foram contabilizadas à parte e não entram no denominador.*

| Frente | Responsável | Concluídas / planejadas | Status | Próxima ação |
| --- | --- | --- | --- | --- |
| Montagem e Mecânica | Samuel | 5/7 | Atenção | Concluir a substituição do capacete e do piso de eletrônica por impressão 3D e aferir a massa por etapa |
| Eletrônica e Energia | Marcos | 4/7 | Atenção | Eliminar o mau contato remanescente na ponte H e validar a leitura de tensão da bateria |
| Software e Integração | Felipe | 5/5 | No prazo | Validar em bancada o OTA e o comportamento corrigido de borda antes da competição |
| Compras e Logística | Rodrigo | 5/5 | No prazo | Acompanhar a aquisição de insumos da reta final e a entrega do banner em 04/12 |
| Qualidade e Documentação | Brunna | 3/4 | No prazo | Publicar este acompanhamento no GitLab e consolidar as evidências do período |

### Bloqueios e dependências ativas

| Frente impactada | Bloqueada por | Descrição do bloqueio | Ação necessária para desbloqueio | Responsável pelo desbloqueio | Previsão |
| --- | --- | --- | --- | --- | --- |
| Todas as frentes | Montagem e Mecânica | Conjunto 380 g acima do limite de 3.000 g impede a inscrição do robô na competição | Substituir capacete e piso de eletrônica por peças impressas em 3D, aferindo a massa após cada troca | Samuel / Kath | 04/12 |
| Software e Integração | Eletrônica e Energia | Mau contato intermitente na ponte H derruba o acionamento de um dos motores sem indicação clara do ponto defeituoso | Refazer soldas, substituir a unidade se necessário e manter reposição em estoque | Marcos | 30/11 |
| Qualidade e Documentação | Montagem e Mecânica | Evidência de conformidade de massa depende da aferição após a troca das peças | Registrar a pesagem por subconjunto comparando alumínio e impressão 3D | Brunna / Samuel | 04/12 |

## Acompanhamento por frente

### Montagem e Mecânica

**Responsável pela frente:** Samuel

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| MEC-01 | 23/11 | Ajustes finais da estrutura e aferição de massa do conjunto | Pesagem parcial registrando 2.713 g sem a tampa; primeiros testes no tablado | Samuel, Ian | Concluída | [Figura 1](#fig-mec-pesagem-23) | A pesagem sem tampa serviu de linha de base para o cálculo de massa do capacete; aguardava definição da capa para compra da trava |
| MEC-02 | 24/11 | Definir, com a frente de Estruturas, a estratégia de redução de peso do chassi | Hierarquia de ações formalizada: furar as peças, substituir o máximo possível por impressão 3D, reduzir bordas, abrir furos com parafusadeira e trocar a chapa por placa impressa | Samuel, Kath | Concluída | - | A ordem coloca a intervenção no metal como primeira tentativa e a impressão 3D como solução de maior custo de tempo |
| MEC-03 | 25/11 | Instalar as travas da rampa nos servomotores e preparar massa de teste para empurrão | Travas instaladas nos servos; carrinho de teste preparado com 4 kg para simulação de empurrão | Samuel, Daniel | Concluída | - | O carrinho de 4 kg antecipou o objeto de teste próprio do grupo usado nos ensaios de sexta |
| MEC-04 | 25/11 | Produzir o modelo explodido da estrutura em CAD para viabilizar o estudo de massa peça a peça | Solicitação registrada às 18h01 e reiterada às 22h28 com a correção do termo técnico | Samuel, Kath | Parcial | - | A modelagem não ficou pronta dentro do período, o que impediu decidir quais peças migrariam para impressão 3D antes da apresentação |
| MEC-05 | 26/11 | Pesagem do robô montado e verificação do centro de massa | Pesagem do conjunto montado realizada, com leitura variável na balança; centro de massa verificado; ações de redução definidas | Samuel, Marcos | Concluída | - | A leitura variável exigiu repetição da medição e reforçou a decisão de substituir peças em vez de apenas furar |
| MEC-06 | 27/11 | Reduzir a massa do capacete do chassi metálico por remoção de material | Furação e lixamento do capacete de alumínio executados com retirada de material | Samuel, Daniel, Ian | Concluída | [Figura 2](#fig-mec-furar-capacete) | Intervenção feita no chassi metálico, ainda em uso na apresentação |
| MEC-07 | 27/11 | Enquadrar o conjunto no limite regulamentar de 3.000 g | Conjunto aferido em 3.380 g após a retirada de material | Samuel | Parcial | [Figura 3](#fig-mec-pesagem-pos-furar) | Excesso de 380 g, equivalente a 12,7% acima do limite; a redução obtida foi insuficiente e a solução migrou para a troca de peças por impressão 3D |
| MEC-08 | 27/11 | Não previsto no planejamento original | Elevação física dos suportes dos sensores de distância para evitar leitura do chão | Samuel | Não prevista | - | Ajuste emergencial no dia da apresentação, decorrente da leitura incorreta do piso |

#### Evidências visuais da frente

<figure id="fig-mec-pesagem-23">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/mec-pesagem-parcial.jpg" alt="Robô sobre balança de precisão durante aferição parcial de massa, sem a tampa superior" width="600">
  <figcaption><em>Figura 1: Aferição parcial de massa do conjunto sem a tampa, registrando 2.713 g, utilizada como linha de base para o cálculo do capacete e das peças a substituir (23/11).</em></figcaption>
</figure>

<figure id="fig-mec-furar-capacete">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/mec-furar-lixar-capacete-01.jpg" alt="Capacete de alumínio do chassi com furos e lixamento em execução na bancada" width="600">
  <figcaption><em>Figura 2: Furação e lixamento do capacete do chassi metálico para retirada de material e redução de massa, com a estrutura ainda em alumínio (27/11).</em></figcaption>
</figure>

<figure id="fig-mec-pesagem-pos-furar">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/mec-pesagem-apos-furar.jpg" alt="Robô completo sobre a balança após a furação do capacete, com leitura de 3.380 gramas" width="600">
  <figcaption><em>Figura 3: Aferição do conjunto completo após a furação e o lixamento do capacete, registrando 3.380 g e confirmando excesso de 380 g sobre o limite regulamentar (27/11).</em></figcaption>
</figure>

### Eletrônica e Energia

**Responsável pela frente:** Marcos

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ELE-01 | 23/11 | Montagem provisória da fiação, teste dos motores no tablado e validação da conexão Wi-Fi | Fiação montada em caráter provisório; motores testados no tablado; conexão Wi-Fi da ESP32 validada | Marcos, Angelo | Concluída | [Figura 4](#fig-ele-painel) | Esquecimento do cabo conector da bateria no dia e fiação ainda com comprimento excessivo |
| ELE-02 | 24/11 | Analisar a autonomia da bateria frente ao regulamento do torneio | Análise refeita considerando o formato de melhor de três rounds de dois minutos | Angelo, Marcos | Concluída | - | O novo formato elevou a exigência de autonomia e reforçou a recomendação de pack reserva |
| ELE-03 | 24/11 | Revisar conectores e soldas da ponte H antes dos testes integrados | Teste de continuidade nos pontos de alimentação e nos bornes de saída; fiação de potência rearranjada para reduzir esforço sobre os terminais | Marcos | Parcial | - | Pontos de mau contato identificados, com interrupção intermitente do acionamento de um dos motores |
| ELE-04 | 25/11 | Adicionar a sinalização por LEDs na placa eletrônica e repor o terminal do porta-fusível | LEDs de sinalização adicionados; busca de terminal de reposição iniciada | Marcos, Rodrigo | Parcial | [Figura 5](#fig-ele-leds) | Quebra de um terminal do porta-fusível durante a intervenção; a reposição ficou pendente no dia |
| ELE-05 | 26/11 | Entregar o robô à equipe para os testes de integração e a avaliação de peso | Robô entregue e acompanhamento dos testes integrados realizado | Marcos | Concluída | - | O isolamento entre bateria e eletrônica seguia dependente da chapa metálica original, incompatível com a meta de massa |
| ELE-06 | 27/11 | Substituir o isolamento metálico das baterias e isolar as trilhas da placa | Chapa metálica substituída por placa de EVA provisória; trilhas isoladas com máscara UV; acionamento dos dois motores verificado antes da demonstração | Marcos | Concluída | [Figura 6](#fig-ele-terminal) | O EVA foi adotado sem ensaio de resistência térmica e precisa ser substituído por peça definitiva antes da competição |
| ELE-07 | 27/11 | Estabilizar a ponte H para a demonstração | Ajustes de mau contato executados na preparação, com persistência intermitente da falha durante a montagem | Marcos | Parcial | - | O mau contato reapareceu durante a preparação para a apresentação e exigiu nova intervenção antes da entrada no tablado |

#### Evidências visuais da frente

<figure id="fig-ele-painel">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/ele-painel-monitoramento.jpg" alt="Painel web de telemetria do robô exibindo corrente, temperatura, estado dos sensores e logs" width="600">
  <figcaption><em>Figura 4: Painel Wi-Fi de telemetria em operação, com leitura de corrente dos motores, temperatura da seção inferior, estado dos sensores de borda e terminal de logs exportável (23/11).</em></figcaption>
</figure>

<figure id="fig-ele-leds">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/ele-leds-sinalizacao.jpg" alt="Placa eletrônica do robô com os LEDs de sinalização de estado já soldados" width="600">
  <figcaption><em>Figura 5: LEDs de sinalização de estado adicionados à placa eletrônica, permitindo identificar em bancada o modo de operação do robô sem acesso ao terminal serial (25/11).</em></figcaption>
</figure>

<figure id="fig-ele-terminal">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/ele-terminal-porta-fusivel.jpg" alt="Detalhe do terminal do porta-fusível danificado durante a intervenção na placa" width="600">
  <figcaption><em>Figura 6: Terminal do porta-fusível rompido durante a intervenção na placa, ocorrência que motivou a busca por componente de reposição junto à frente de Compras (25/11).</em></figcaption>
</figure>

### Software e Integração

**Responsável pela frente:** Felipe

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| SW-01 | 23/11 | Testar busca, fuga, motores e desligamento ao sair da arena, e implementar o painel de telemetria | Testes de busca, fuga, motores e desligamento por saída da arena executados; painel Wi-Fi implementado e validado | Felipe, Matheus | Concluída | [Figura 7](#fig-sw-robo-teste) | Motores invertidos, com o robô girando como pião ao detectar alvo; levantada a dúvida sobre o impacto dos logs Wi-Fi no tempo de resposta |
| SW-02 | 24/11 | Corrigir a pinagem dos sensores de borda e a inversão de acionamento | GPIOs dos sensores de borda corrigidos; motor direito invertido; controle de motores adicionado ao painel | Felipe | Concluída | - | A inversão era a causa do giro descontrolado observado em 23/11 |
| SW-03 | 25/11 | Refatorar constantes de busca, corrigir a pinagem dos LEDs e implementar o LED de erro | Constantes de busca refatoradas; GPIOs dos LEDs corrigidos; LED de erro implementado; testes de velocidade executados | Felipe | Concluída | - | - |
| SW-04 | 26/11 | Integrar o LED de erro na branch `dev` e testar a detecção de borda no tablado | LED de erro integrado; testes de borda executados no tablado | Felipe | Parcial | [Figura 8](#fig-sw-busca-tablado) | Robô ainda apresentava falhas parciais de contenção em bordas, o que antecipava o problema visto na apresentação |
| SW-05 | 27/11 | Ajustes finais de firmware e suporte à demonstração | Acompanhamento da demonstração e correções aplicadas no dia | Felipe | Concluída | - | A falha de giro contínuo foi corrigida ainda em 27/11, com novo teste na arena |
| SW-06 | 27/11 | Não previsto no planejamento original | Correção do erro de interpretação da leitura dos sensores de borda que mantinha o robô no estado de giro | Felipe | Não prevista | - | Correção validada em novo teste na arena, com giros mais controlados |
| SW-07 | 27/11 | Não previsto no planejamento original | Implementação de OTA, permitindo gravação de firmware por Wi-Fi | Felipe | Não prevista | - | Recurso implementado após a apresentação e ainda não validado em bancada |
| SW-08 | 28/11 | Não previsto no planejamento original | Merge da branch `feat/ota-wifi` na `dev` e devolução do robô no UED | Felipe | Não prevista | - | - |

#### Evidências visuais da frente

<figure id="fig-sw-robo-teste">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/sw-robo-teste-tablado.jpg" alt="Robô montado sobre o tablado durante os testes de busca e fuga conduzidos pela frente de software" width="600">
  <figcaption><em>Figura 7: Robô em teste no tablado durante a validação dos estados de busca, fuga e desligamento por saída de arena, com o painel de telemetria ativo (23/11).</em></figcaption>
</figure>

<figure id="fig-sw-busca-tablado">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/sw-busca-tablado.jpg" alt="Robô em deslocamento no tablado durante teste de busca e detecção de borda" width="600">
  <figcaption><em>Figura 8: Registro do comportamento de busca e de contenção de borda em tablado, etapa em que foram mapeadas as falhas parciais de contenção corrigidas no dia seguinte (23/11).</em></figcaption>
</figure>

### Compras e Logística

**Responsável pela frente:** Rodrigo

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| LOG-01 | 23/11 | Apoiar logisticamente os testes e registrar evidências dos ensaios | Apoio aos testes no LDTEA e registro de fotos e vídeos do dia | Rodrigo | Concluída | - | - |
| LOG-02 | 24/11 | Divulgar as regras do torneio e as datas de entrega, e adquirir os LEDs de sinalização | Regras e datas divulgadas no grupo e no Drive (pitch em 27/11, banner em 04/12); LEDs adquiridos | Rodrigo | Concluída | - | Pedido de adiamento das entregas não foi aceito pela disciplina |
| LOG-03 | 25/11 | Apoiar a reposição de componentes e organizar a agenda de testes | Busca de terminal de porta-fusível em andamento; organização dos testes e cobrança da revisão da documentação técnica | Rodrigo | Concluída | - | Chuva forte dificultou o deslocamento de parte da equipe |
| LOG-04 | 26/11 | Apoiar a retirada do robô para testes e o registro das pesagens | Retirada do robô para o LDTEA, registro das pesagens e alinhamento do plano de redução de peso | Rodrigo, Samuel | Concluída | - | - |
| LOG-05 | 27/11 | Adquirir o material de isolamento provisório e coordenar o dia da apresentação | Folha de EVA e material de apoio (tesoura) adquiridos e entregues no LDTEA; organização do espaço e comunicação do horário de 16h | Rodrigo | Concluída | - | A concentração dos ajustes na manhã do dia reduziu a margem para correções após a pesagem |

#### Aquisições e entregas de materiais

| Item / Serviço | Fornecedor | Custo (R$) | Data compra | Data chegada | Responsável | Evidência (Nota / Comprovante) |
| --- | --- | --- | --- | --- | --- | --- |
| LEDs de sinalização de estado | Comércio local | A confirmar | 24/11 | 24/11 | Rodrigo | [Figura 5](#fig-ele-leds) |
| Terminal do porta-fusível | Comércio local | A confirmar | 25/11 | A confirmar | Rodrigo / Marcos | [Figura 6](#fig-ele-terminal) |
| Folha de EVA para isolamento provisório | Comércio local | A confirmar | 27/11 | 27/11 | Rodrigo | - |

### Qualidade e Documentação

**Responsável pela frente:** Brunna

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DOC-01 | 23/11 | Publicar o acompanhamento semanal do período anterior e organizar as evidências | Acompanhamento de 16 a 21/11 complementado e publicado no GitLab; estrutura de pastas do novo período criada | Brunna, Larissa | Concluída | - | Parte dos registros foi complementada até as 11h do dia 23/11, exigindo conferência posterior da versão publicada |
| DOC-02 | 24/11 a 26/11 | Registrar diariamente as atividades das frentes | Registros diários de testes de bancada e tablado, pesagens, correções de pinagem e ocorrências de hardware | Brunna, Larissa | Concluída | Figuras 1, 4, 7 e 8 | - |
| DOC-03 | 27/11 | Documentar os ajustes de última hora e a apresentação do robô em funcionamento | Registro dos ajustes finais, do isolamento provisório, das correções na ponte H e da demonstração no tablado | Brunna, Larissa | Concluída | Figuras 2, 3, 9 a 12 | O conjunto permaneceu 380 g acima do limite, condição que impede a competição sem nova redução de massa |
| DOC-04 | 28/11 | Consolidar a documentação da semana e publicar no repositório | Consolidação em andamento, com organização das evidências por frente e por dia | Brunna | Parcial | - | Publicação no GitLab concluída após o encerramento do período |

## Desvios e decisões da semana

| ID | Data | Desvio ou decisão | Motivo | Impacto | Tarefas afetadas | Solicitado por | Aprovado por | Evidência |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| D-01 | 24/11 | Adoção de hierarquia de redução de peso iniciando pela intervenção no chassi metálico | Excesso de massa aparente e inviabilidade de modelar e imprimir peças em 3D dentro do prazo da apresentação | Prazo: a solução definitiva foi transferida para depois de 27/11 | MEC-02, MEC-06, MEC-07 | Samuel | Samuel / Kath | - |
| D-02 | 25/11 | Solicitação do modelo explodido da estrutura em CAD | Necessidade de analisar a massa peça a peça para decidir quais componentes migrariam para impressão 3D | Escopo: a análise de massa ficou concentrada no fim da semana | MEC-04, MEC-07 | Samuel | Samuel | - |
| D-03 | 27/11 | Substituição provisória da chapa metálica de isolamento das baterias por placa de EVA | Incompatibilidade da chapa original com a meta de redução de massa e risco de curto na apresentação | Qualidade: solução paliativa sem ensaio de resistência térmica | ELE-06, MEC-07 | Marcos | Marcos / Rodrigo | [Figura 6](#fig-ele-terminal) |
| D-04 | 27/11 | Ajuste da matriz de campo de visão dos sensores VL53 no driver | Sensores de distância lendo o chão e comprometendo a detecção de oponente | Comportamento: exigiu também elevação física dos suportes | SW-05, MEC-08 | Felipe | Felipe | - |
| D-05 | 27/11 | Reorganização da pinagem das pontes H e correção da inversão do motor direito | Acionamento assimétrico e giro descontrolado ao detectar alvo | Comportamento: restabeleceu a tração dos dois lados | SW-02, ELE-03 | Felipe | Felipe / Marcos | - |
| D-06 | 27/11 | Implementação de OTA após a apresentação | Eliminar a necessidade de conexão física para gravação de firmware | Escopo: recurso novo ainda sem validação em bancada | SW-07, SW-08 | Felipe | Felipe | - |

## Teste de campo e apresentação do PC3 — sexta-feira (27/11)

A sexta-feira concentrou o resultado da semana: o robô precisava estar funcional para a apresentação do PC3, prevista para as 16h no LDTEA. A equipe chegou ao dia com a montagem fechada, mas com pendências de eletrônica e com a massa do conjunto acima do limite, o que transformou a manhã em uma sequência de aberturas e correções no robô.

### Dificuldades e motivo das aberturas

| Intervenção | Motivo | Resultado |
| --- | --- | --- |
| Troca do isolamento das baterias | Substituição da chapa metálica por placa de EVA provisória, incompatível com a meta de redução de massa | Isolamento provisório aplicado para a apresentação |
| Correção da ponte H | Mau contato prejudicava o funcionamento de um dos motores de forma intermitente | Reaperto dos terminais e refazimento de soldas |
| Máscara UV nas trilhas | Risco de curto por contato com a carcaça metálica, agravado pela vibração | Trilhas isoladas antes dos testes em movimento |
| Retirada de material do chassi | Redução de massa do capacete por furação e lixamento | Pesagem do conjunto completo em 3.380 g |
| Elevação dos suportes dos sensores | Sensores de distância lendo o chão e comprometendo a detecção de oponente | Suportes elevados fisicamente e matriz de campo de visão ajustada no driver |

A pesagem do robô completo registrou 3.380 g, ou 380 g acima do limite de 3.000 g, equivalente a 12,7% de excesso. O resultado gerou alarme na equipe por ter sido obtido com o conjunto completo e a poucas horas da apresentação. A substituição das peças por impressão 3D não caberia no prazo disponível e foi transferida para depois da apresentação.

### Resultado dos testes

| Teste | Resultado |
| --- | --- |
| Empurrão nos blocos de teste | Aprovado |
| Cubo de madeira mais pesado | Aprovado |
| Carrinho de brinquedo carregado de pesos, utilizado como objeto de teste próprio do grupo | Aprovado |
| Tração e deslocamento no ringue | Aprovado após remanejamento da estratégia de giro parafuso |

A apresentação não começou no horário planejado. Os ajustes de eletrônica, as aberturas no robô e a pesagem fizeram o horário escorregar, e a equipe comunicou o atraso ao grupo. A demonstração ocorreu mais tarde do que o previsto, mas com o robô em condições de operar no tablado, o que era o objetivo central do dia.

### Ocorrência na demonstração aos professores

Na apresentação aos professores, o robô girou sem parar no tablado. A causa foi identificada como um erro de codificação combinado a uma interpretação incorreta da leitura dos sensores de borda, que mantinha o robô no estado de giro em vez de seguir para a busca ou para o ataque. A equipe de software corrigiu a falha no mesmo dia e realizou novo teste na arena, desta vez com giros mais controlados e com resposta coerente às leituras dos sensores. O ciclo completo de detecção, correção e revalidação ocorreu dentro do período, o que sustenta a classificação positiva da semana apesar do ocorrido.

### Avaliação da equipe

A apresentação e os testes foram avaliados como positivos. A equipe ficou animada com os resultados, especialmente pela resposta do robô aos testes de empurrão com os alvos disponíveis e com o carrinho carregado de pesos, objeto de teste desenvolvido pelo próprio grupo. Ao final dos testes, o grupo registrou uma fotografia da equipe reunida com o robô, como marco do encerramento da etapa de integração.

### Evidências do teste de campo

O teste de campo está registrado em vídeo e disponível em [https://youtu.be/muPZvS4G2Uk](https://youtu.be/muPZvS4G2Uk). O material mostra o robô no ringue, os componentes que fazem parte da montagem, os testes de tração e empurrão, a simulação com carrinho carregado de peso e o remanejamento da estratégia de giro parafuso até o resultado final.

<figure id="fig-teste-01">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/teste-robo-tablado-01.jpg" alt="Robô posicionado no ringue durante a sequência de testes de campo em 27 de novembro" width="600">
  <figcaption><em>Figura 9: Robô posicionado no ringue para o início da sequência de testes de campo, com a rampa frontal e a barra de sensores infravermelhos visíveis (27/11).</em></figcaption>
</figure>

<figure id="fig-teste-02">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/teste-robo-tablado-02.jpg" alt="Robô em deslocamento durante teste de tração e empurrão no ringue" width="600">
  <figcaption><em>Figura 10: Teste de tração e empurrão no ringue, etapa em que foram verificados os alvos de bloco e o cubo de madeira de maior massa (27/11).</em></figcaption>
</figure>

<figure id="fig-teste-03">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/teste-robo-tablado-03.jpg" alt="Robô após o remanejamento da estratégia de giro parafuso, em teste no ringue" width="600">
  <figcaption><em>Figura 11: Robô em teste após o remanejamento da estratégia de giro parafuso, com deslocamento mais controlado e resposta coerente aos sensores de borda (27/11).</em></figcaption>
</figure>

<figure id="fig-teste-04">
  <img src="../../assets/acompanhamento/2026-11-23-a-28/teste-equipe-robo.jpg" alt="Equipe reunida com o robô após a conclusão dos testes de campo" width="600">
  <figcaption><em>Figura 12: Registro da equipe com o robô ao final dos testes de campo, encerrando a etapa de integração que antecedeu a apresentação do PC3 (27/11).</em></figcaption>
</figure>

### Caracterização do sistema testado

O Bumblebee Ambrósio é o robô de sumô autônomo desenvolvido pelo Grupo 1 no Projeto Integrador 2. A arquitetura do protótipo é composta por chassi de alumínio em caixa, rampa frontal encurvada e móvel presa em dobradiças com mola de tensão, barra de sensores infravermelhos na frente, quatro rodas de pneu dentado para tração e sinalização por LEDs que indica o estado do sistema. A proposta do projeto é competir de forma autônoma, detectando a borda do dohyo e o oponente sem uso de controle remoto.

## Fechamento semanal

### Principais conquistas

- Robô funcional na apresentação do PC3, realizada em 27/11 no LDTEA, com demonstração de operação real no tablado e apresentação do pitch de venda.
- Correção do erro de interpretação dos sensores de borda que provocava giro contínuo, com revalidação em novo teste na arena no mesmo dia.
- Estabilização do acionamento dos dois motores por meio da correção do mau contato na ponte H, refazimento de soldas e reaperto de terminais.
- Isolamento das trilhas da placa eletrônica com máscara UV e substituição provisória da chapa metálica de isolamento das baterias por EVA.
- Implementação de OTA após a apresentação, permitindo gravação de firmware por Wi-Fi e eliminando a necessidade de conexão física para atualização.
- Painel de telemetria Wi-Fi consolidado, com corrente dos motores, temperatura, estado dos sensores, diagnóstico de inicialização e logs exportáveis.
- Registro completo das evidências do período, com fotografias de bancada, pesagens, painel de telemetria e testes de campo.

### Lições aprendidas

- **Aferição de massa com o conjunto completo, e não por partes:** a pesagem parcial de 23/11, sem a tampa, registrou 2.713 g e criou a expectativa de que haveria margem confortável. A aferição do conjunto completo em 27/11 revelou 3.380 g e transformou o que parecia confortável em um problema crítico a poucas horas da apresentação. A partir deste período, a aferição deve ser sempre do conjunto montado, com os mesmos componentes da competição.
- **Diagnóstico de falha elétrica exige medição, não hipótese:** o mau contato na ponte H foi tratado como causa provável em repetidas ocasiões e reapareceu durante a preparação para a apresentação. A investigação precisa incluir medição com multímetro e teste isolado do componente antes de atribuir a falha a conectores.
- **Validação em simulador não substitui teste físico em borda:** a lógica de borda e fuga foi extensamente validada em simulador, mas a falha de giro contínuo só apareceu no tablado diante dos professores. O teste físico de borda precisa entrar no roteiro antes do dia da entrega, não no dia.
- **Prazo de modelagem e impressão 3D é maior do que parece:** a substituição das peças de alumínio por impressão 3D foi descartada em 24/11 por falta de tempo, e a modelagem explodida solicitada em 25/11 também não ficou pronta. Peças impressas precisam ser decididas com pelo menos uma semana de antecedência.
- **Solução paliativa exige registro explícito de risco:** o EVA foi adotado sem ensaio de resistência térmica. Registrar a limitação no momento da decisão evita que a solução provisória se consolide como definitiva por esquecimento.

### Pendências e plano da próxima semana

| ID | Pendência ou nova tarefa | Origem | Responsável | Nova data | Critério de conclusão |
| --- | --- | --- | --- | --- | --- |
| MEC-09 | Enquadrar o robô no limite regulamentar de 3.000 g | Parcial (MEC-07) | Samuel | 04/12 | Conjunto aferido abaixo de 3.000 g com a configuração de competição |
| MEC-10 | Substituir capacete e piso de eletrônica de alumínio por peças impressas em 3D | Parcial (MEC-07) | Samuel, Kath | 04/12 | Peças impressas instaladas e massa aferida após cada troca |
| MEC-11 | Concluir o modelo explodido da estrutura no CAD | Parcial (MEC-04) | Kath | 30/11 | Modelo disponibilizado no repositório para análise de massa |
| ELE-08 | Eliminar o mau contato remanescente na ponte H | Parcial (ELE-07) | Marcos | 30/11 | Dois motores acionando de forma contínua por ciclo completo de teste |
| ELE-09 | Substituir a placa de EVA por isolamento definitivo com resistência térmica | Parcial (ELE-06) | Marcos | 04/12 | Peça instalada com ensaio de temperatura registrado |
| ELE-10 | Validar a leitura de tensão da bateria no painel de telemetria | Não iniciada | Marcos | 02/12 | Tensão da bateria exibida no painel com erro menor que 0,1 V |
| SW-09 | Validar o OTA em bancada antes da competição | Não prevista (SW-07) | Felipe | 01/12 | Gravação de firmware por Wi-Fi concluída com sucesso em bancada |
| SW-10 | Revalidar a lógica de borda sob as regras do torneio | Parcial (SW-04) | Felipe | 02/12 | Comportamento de contenção validado em tablado com três rounds simulados |
| DOC-05 | Publicar este acompanhamento no GitLab | Parcial (DOC-04) | Brunna | 29/11 | Documento revisado e disponível no repositório |
| DOC-06 | Consolidar as evidências do período em `docs/assets/acompanhamento/` | Parcial (DOC-04) | Brunna, Larissa | 30/11 | Arquivos renomeados no padrão e referenciados neste documento |
| LOG-06 | Confirmar a entrega do banner do PC3 | Não iniciada | Rodrigo | 04/12 | Banner produzido e entregue na data da disciplina |

### Riscos e pontos de atenção

| ID | Risco | Probabilidade | Impacto | Resposta planejada | Responsável | Situação |
| --- | --- | --- | --- | --- | --- | --- |
| R-01 | Desclassificação por excesso de massa, com o conjunto em 3.380 g frente ao limite de 3.000 g | Alta | Alto | Concluir a substituição do capacete e do piso de eletrônica por impressão 3D, aferindo a massa após cada troca | Samuel | Ocorrido |
| R-02 | Insuficiência de tempo para modelagem e impressão 3D antes da competição | Alta | Alto | Iniciar a montagem pela peça de maior massa, aferir o ganho e decidir sobre as demais em sequência | Samuel / Kath | Aberto |
| R-03 | Peças impressas em 3D com resistência insuficiente para a carga de combate | Média | Alto | Prever reforço estrutural nos pontos de fixação e testar a peça em esforço antes da competição | Samuel | Aberto |
| R-04 | Falha intermitente recorrente na ponte H durante a competição | Média | Alto | Manter unidade de reposição em estoque e revisar as soldas antes de cada confronto | Marcos | Aberto |
| R-05 | Repetição do giro contínuo em combate por interpretação incorreta dos sensores de borda | Média | Alto | Revalidar a lógica de borda em tablado sob as regras de três rounds antes da competição | Felipe | Mitigado |
| R-06 | Sobreaquecimento ou dano por proximidade entre bateria e eletrônica, agravado pelo isolamento em EVA | Média | Alto | Substituir o EVA por peça definitiva com resistência térmica e folga de ventilação | Marcos | Aberto |
| R-07 | Impacto da telemetria Wi-Fi no tempo de resposta do robô durante a luta | Média | Médio | Medir a latência com o painel ativo e desabilitar o Wi-Fi em compilação durante as partidas | Felipe | Aberto |
| R-08 | Autonomia insuficiente da bateria para o formato de melhor de três rounds de dois minutos | Média | Alto | Adquirir segundo pack reserva idêntico e manter recarga a 2C entre confrontos | Angelo / Rodrigo | Aberto |
| R-09 | Entrega do banner do PC3 não concluída até 04/12 | Média | Médio | Designar responsável e definir o conteúdo na primeira metade da semana | Rodrigo | Aberto |

## Registro do documento

| Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- |
| 29/11/2026 | Consolidação do acompanhamento semanal referente ao período 23 a 28/11 | [Larissa Stéfane](https://gitlab.com/LarissaStefane)| |