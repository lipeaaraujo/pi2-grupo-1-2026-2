# Acompanhamento semanal (16/11/2026 a 21/11/2026)

## Identificação

| Campo | Preenchimento |
| --- | --- |
| Período | 16/11/2026 a 21/11/2026 |
| Objetivo da semana | Corrigir falhas de motorização e ponte H, concluir a montagem eletromecânica e o documento técnico da bateria, implementar telemetria e iniciar testes de integração do robô |
| Responsável pela consolidação | Diego Carlito |
| Status geral | Atenção |

O status geral da semana é classificado como **Atenção**: a assimetria mecânica dos motores e a falha de acionamento do motor direito foram resolvidas, a análise energética da bateria foi entregue e o painel de monitoramento Wi-Fi foi consolidado na `main`, viabilizando os primeiros testes autônomos com os dois lados tracionando. Contudo, tarefas críticas — testes na arena oficial, tensionamento da corrente de transmissão, integração/calibração da trava da rampa nos servomotores e validação em hardware real dos sensores de telemetria — seguem pendentes a poucos dias do PC3 (27/11).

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
| Parciais | 5 |
| Não iniciadas | 1 |
| Replanejadas ou canceladas | 0 |
| Não previstas | 0 |
| Cumprimento do planejado | 12 concluídas / 18 planejadas = 66,7% |

*Nota: O percentual considera apenas as tarefas originalmente planejadas.*

| Frente | Responsável | Concluídas / planejadas | Status | Próxima ação |
| --- | --- | --- | --- | --- |
| Montagem e Mecânica | Samuel | 2/4 | Atenção | Tensionar a corrente de transmissão, integrar a trava da rampa nos servos e testar na arena oficial |
| Eletrônica e Energia | Marcos | 4/5 | Atenção | Isolar capacitores das pontes H, verificar carga completa da bateria (>= 11,60 V) e validar pinos `TODO` em hardware |
| Software e Integração | Felipe | 3/4 | Atenção | Reduzir PWM de Busca para 20%–25%, adicionar leitura de tensão da bateria e validar telemetria em hardware na arena |
| Compras e Logística | Rodrigo | 1/2 | Atenção | Confirmar requisitos/confecção do banner do PC3, avaliar 2º pack LiPo reserva e agendar testes na arena |
| Qualidade e Documentação | Brunna | 2/3 | Atenção | Fechar documentação e banner do PC3 e acompanhar a validação final para 27/11 |

### Bloqueios e dependências ativas

| Frente impactada | Bloqueada por | Descrição do bloqueio | Ação necessária para desbloqueio | Responsável pelo desbloqueio | Previsão |
| --- | --- | --- | --- | --- | --- |
| Software e Integração | Eletrônica e Energia | Até quarta (18/11), placa eletrônica estava em 88% de solda, adiando testes embarcados | Finalizar conexões restantes da placa principal | Marcos | 19/11 (resolvido) |
| Montagem / Software | Eletrônica e Software | Entre quinta (19/11) e sexta (20/11), apenas um lado tracionava (falha na ponte H + conflito do GPIO 13), impedindo testes retos e em arena | Reparar ponte H, reorganizar pinagem em `board.h` e consolidar `dev` na `main` | Marcos / Felipe | 21/11 (resolvido) |
| Software / Eletrônica | Regulamento da disciplina | Necessidade de confirmar com o professor se o Wi-Fi do painel pode operar pré-luta ou deve ser desabilitado no combate | Validar regra com o professor e gerar build com `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` desligado se exigido | Felipe / Marcos | 24/11 |
| Qualidade / Logística | Coordenação da disciplina | Requisitos de formato e obrigatoriedade do banner do PC3 permanecem em aberto | Confirmar especificações do banner com os professores/colegas | Rodrigo / Brunna | 24/11 |

## Acompanhamento por frente

### Montagem e Mecânica

**Responsável pela frente:** Samuel

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| MEC-01 | 17/11 | Diagnosticar divergência entre motores e equalizar conjunto motriz | Desmontagem e inspeção da caixa planetária antiga (danificada); substituição pelo conjunto novo e validação em bancada (20%, 40% e 100% PWM) | Samuel | Concluída | Testes de bancada em 16/11 e 17/11 | Troca da caixa planetária eliminou a assimetria mecânica entre os dois lados |
| MEC-02 | 18/11 | Adaptar carcaça metálica para pontes H e instalar sensores de borda | Cortes e encaixes na estrutura de alumínio para passagem/fixação dos pinos e dissipadores das pontes H; instalação dos sensores de borda (TCRT5000 / HW-870) nas diagonais | Samuel | Concluída | [Figura 1](#fig-mec-01), [Figura 2](#fig-mec-02) | Identificada necessidade de isolar os capacitores das pontes H em relação à carcaça metálica para evitar curto-circuito |
| MEC-03 | 21/11 | Consolidar montagem mecânica e validar locomoção completa com os dois lados em pista de teste | Montagem física finalizada; ajuste da inclinação dos sensores ToF para cima; validação da locomoção com ambos os motores tracionando em pista improvisada com fita isolante | Samuel | Parcial | Testes no piso (19/11) e pista improvisada (21/11) | Corrente de transmissão está encostando no chão durante o movimento (requer tensionamento); teste na arena oficial segue pendente |
| MEC-04 | 21/11 | Integrar trava da rampa nos servomotores | Não executado fisicamente | Samuel | Não iniciada | - | Controle de 2 servos já preparado no firmware (GPIOs 16 e 17), faltando acoplamento e calibração mecânica |

#### Evidências visuais da frente

<figure id="fig-mec-01">
  <img src="../../assets/acompanhamento/2026-11-16-a-21/mec-sensores-borda-diagonais.jpeg" alt="Sensores de borda HW-870 / TCRT5000 instalados nos cantos da estrutura de alumínio ao lado do motor RS550" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 1: Instalação e posicionamento dos sensores ópticos de borda (TCRT5000 / HW-870) nas diagonais da estrutura metálica ao lado do conjunto motriz RS550. 18/11/2026.</em></figcaption>
</figure>

<figure id="fig-mec-02">
  <img src="../../assets/acompanhamento/2026-11-16-a-21/mec-encaixe-dissipadores-ponte-h.jpeg" alt="Chassi de alumínio recortado com os dissipadores pretos das duas pontes H BTS7960 encaixados" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 2: Cortes e encaixes na carcaça de alumínio para acomodação dos dissipadores e pinos das pontes H BTS7960, com chicotes dos servomotores visíveis. 18/11/2026.</em></figcaption>
</figure>

### Eletrônica e Energia

**Responsável pela frente:** Marcos

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ELE-01 | 16/11 | Avançar no controlador físico de teste e consolidar análise técnica da bateria | Controlador físico (~75%) usado em bancada (10% a 100% PWM) equalizando correntes (~1,66 A vs ~1,75 A a 40% e ~2,46 A vs ~2,57 A a 100%); entrega do estudo técnico da bateria por Angelo (3 rounds de 2 min, LiPo 3S 2200 mAh, recarga 2C e semáforo de tensão) | Marcos, Angelo | Concluída | [Análise da Bateria](../eletroenergia/analise-bateria-combate.md) | Documento adotado como referência para operação em arena e otimização de PWM |
| ELE-02 | 17/11 | Testar consumo após troca da caixa planetária e especificar sensores de telemetria | Medições de corrente em 20%, 40% e 100% PWM (~2,34 A e ~2,25–2,45 A a 100%); especificação dos sensores ACS712 (corrente), AHT10 (temperatura inferior) e monitoramento de tensão da bateria | Marcos | Concluída | Especificação repassada para Software | Levantada necessidade de confirmar regras sobre uso de Wi-Fi pré-luta |
| ELE-03 | 19/11 | Concluir conexões da placa principal, integrar pontes H e reforçar fiação de potência | Montagem eletrônica finalizada após evolução em 18/11 (~88%); troca da fiação de alimentação e do suporte do fusível de ~2 mm para 4 mm (até 32 A) | Marcos | Concluída | [Figura 3](#fig-ele-01), [Figura 4](#fig-ele-02), [Figura 5](#fig-ele-03) | Necessário isolar fisicamente os capacitores (330 µF 50 V) das pontes H próximo à carcaça metálica |
| ELE-04 | 21/11 | Diagnosticar e corrigir falha de acionamento do motor direito com a eletrônica embarcada | Diagnóstico de tensão nas pontes H (~6 V vs 0 V em 19/11), ressolda/retrabalho (20/11), reparo na ponte H e correção do conflito de pinagem no código (pino 13 compartilhado; pontes H reorganizadas em 10/11 e 13/14 e servo movido para GPIO 16) | Marcos | Concluída | MR `!75` (`fix/motor_direito_nao_funciona`) | Acionamento simultâneo dos dois motores restabelecido |
| ELE-05 | 21/11 | Validar carregamento da bateria e sensores de telemetria em hardware | Carregamento rápido testado em 18/11 (registrou 11 V após carga); parâmetros provisórios definidos em `board.h` | Marcos | Parcial | `embarcado/components/board/include/board.h` | Bateria abaixo do mínimo seguro (11,55–11,60 V) em 18/11; pendente validar leitura de tensão, servos (16/17), LEDs (18/21), ACS712 (ADC1 1/2, divisor 2/3) e AHT10 (`0x38`) em hardware |

#### Evidências visuais da frente

<figure id="fig-ele-01">
  <img src="../../assets/acompanhamento/2026-11-16-a-21/ele-placa-eletronica-conexoes.jpg" alt="Placa eletrônica perfurada com ESP32-S3-N16R8, multiplexador PCA9548A, regulador de tensão e conectores JST" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 3: Avanço da montagem da placa eletrônica principal no LDTEA (~88% concluída), com ESP32-S3, multiplexador I2C PCA9548A e chicotes com conectores JST. 18/11/2026.</em></figcaption>
</figure>

<figure id="fig-ele-02">
  <img src="../../assets/acompanhamento/2026-11-16-a-21/ele-ponte-h-capacitor-carcaca.jpg" alt="Módulo ponte H BTS7960 conectado aos fios azul e preto com capacitor eletrolítico de 330 uF próximo ao recorte metálico do chassi" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 4: Integração da ponte H BTS7960 na estrutura metálica, evidenciando a proximidade do capacitor de 330 µF / 50 V com a chapa de alumínio (ponto crítico para isolamento). 18/11/2026.</em></figcaption>
</figure>

<figure id="fig-ele-03">
  <img src="../../assets/acompanhamento/2026-11-16-a-21/ele-troca-fio-fusivel-4mm.jpeg" alt="Suporte de fusível automotivo com fusível roxo e novo cabo vermelho de bitola 4 mm" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 5: Substituição do cabeamento do suporte do fusível de ~2 mm para 4 mm (capacidade até 32 A) para suportar a corrente dos motores. 18/11/2026.</em></figcaption>
</figure>

### Software e Integração

**Responsável pela frente:** Felipe

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| SW-01 | 17/11 | Integrar estratégias de combate na `dev` e evoluir simulador e atuadores | Merge de `fix/busca` (`!72`), `refactor/borda-fuga` (`!73`) e `feat/estrategia`; simulador com `torneio.py` e sensores laterais a 24°; controle de 2 servos da rampa (GPIOs 16 e 17), rampa de velocidade com testes unitários e refatorações | Felipe | Concluída | Commits `939fc13`, `6e8c1e2`, `e6a8b15`, `0f186df` | Base de estratégia e simulação unificada na `dev` |
| SW-02 | 20/11 | Desenvolver e disponibilizar painel de monitoramento/log via Wi-Fi | Implementação do painel web (`bumblebee-painel`, `http://192.168.4.1`) no core 0 isolando controle no core 1; drivers ACS712 e AHT10, visualização de bordas/ToF, diagnóstico de boot, logs exportáveis em `.txt` e chave `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` | Matheus, Felipe | Concluída | MR `!74` (`painel`), [Figura 6](#fig-sw-01) | Previsto inicialmente para 19/11 e entregue em 20/11; testado inicialmente com dados simulados |
| SW-03 | 21/11 | Corrigir conflito de pinagem e consolidar `dev` e `painel` na `main` | Revisão/merge da correção de pinos das pontes H e saída do servo do pino 13 (`!75`); merge da `dev` na `main` (`!76`) consolidando servos (16/17), borda diagonal, rampa de aceleração, simulador, painel e atualizações em `docs/software/testes/` | Marcos, Felipe | Concluída | MR `!75` (`b9ebb02`), MR `!76` (`9f76e2f`) | Repositório `main` atualizado e pronto para testes integrados |
| SW-04 | 21/11 | Validar firmware integrado em pista/arena e telemetria com sensores reais | Validação dos ToF e sensores de borda em piso e pista improvisada com os dois motores tracionando (aceleração ao detectar alvo frontal e desvio de borda) | Felipe | Parcial | Pista improvisada (21/11) | Pendente validar na arena oficial, calibrar limites de alerta (`telemetry_task.c`), validar ACS712/AHT10 reais, reduzir PWM de Busca para 20%–25% e incluir leitura de tensão da bateria no painel |

#### Evidências visuais da frente

<figure id="fig-sw-01">
  <img src="../../assets/acompanhamento/2026-11-16-a-21/sw-painel-monitoramento-wifi.jpeg" alt="Interface web do painel de monitoramento Wi-Fi exibindo estado ATAQUE, correntes dos motores em 12,71 A e 12,72 A, temperatura 34,4 °C, sensores e console de logs" width="600" loading="lazy" style="max-width: 100%; height: auto;">
  <figcaption><em>Figura 6: Captura de tela do painel de monitoramento Wi-Fi (rede bumblebee-painel) exibindo status ATAQUE, corrente individual dos motores (ACS712), temperatura da seção inferior (AHT10), leituras de borda/ToF, diagnóstico de inicialização e logs exportáveis em .txt. 20/11/2026.</em></figcaption>
</figure>

### Compras e Logística

**Responsável pela frente:** Rodrigo

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| LOG-01 | 18/11 | Comprar carregador de bateria e componentes solicitados para eletrônica | Compra do carregador de bateria e de materiais/componentes para a eletrônica | Rodrigo | Concluída | Registro financeiro em 18/11 | Atraso pontual no dia devido às compras e ausência de parte da equipe |
| LOG-02 | 21/11 | Apoiar testes presenciais, transporte do robô e alinhar logística do PC3 | Organização de horários no laboratório, acompanhamento dos testes no UED/LDTEA, transporte do robô entre faculdade e casa de Marcos e consulta inicial sobre banner do PC3 | Rodrigo | Parcial | Comunicação no grupo Geral | Faltam definição/confecção do banner do PC3, avaliação de compra do 2º pack LiPo 3S 2200 mAh e agendamento de testes na arena oficial |

#### Aquisições e entregas de materiais

| Item / Serviço | Custo (R$) | Data compra | Data chegada | Responsável |
| --- | --- | --- | --- | --- |
| Carregador da bateria | R$ 299,99 | 18/11/2026 | 18/11/2026 | Rodrigo de Andrade Lima Orlandi |

### Qualidade e Documentação

**Responsável pela frente:** Brunna

| ID | Prazo | Planejado | Realizado | Executor(es) | Status | Evidência | Observações |
| --- | --- | --- | --- | --- | --- | --- | --- |
| DOC-01 | 16/11 | Receber e incorporar documento técnico da bateria | Recebimento do documento técnico elaborado por Angelo e incorporação como referência energética para o PC3 | Brunna, Angelo, Diego Carlito | Concluída | [Análise da Bateria](../eletroenergia/analise-bateria-combate.md) | Conteúdo portado para Markdown no repositório |
| DOC-02 | 21/11 | Registrar evidências da semana e consolidar acompanhamento no repositório | Registro fotográfico e audiovisual das bancadas e testes de 16/11 a 21/11 e consolidação deste acompanhamento semanal | Brunna, Diego Carlito | Concluída | Este documento | Imagens otimizadas e padronizadas no repositório |
| DOC-03 | 21/11 | Alinhar documentação e banner do PC3 | Alinhamento com a equipe sobre pendências documentais do PC3 | Brunna | Parcial | - | Pendência de confirmação sobre formato e obrigatoriedade do banner do PC3 para 27/11 |

## Desvios e decisões da semana

| ID | Data | Desvio ou decisão | Motivo | Impacto | Tarefas afetadas | Solicitado por | Aprovado por | Evidência |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| D-01 | 17/11 | Substituição do conjunto motor/caixa planetária antiga por conjunto novo | Caixa planetária antiga danificada gerava assimetria entre os dois lados | Qualidade / Prazo | `MEC-01`, `ELE-02` | Samuel | Samuel / Marcos | Testes comparativos em 17/11 |
| D-02 | 17/11 | Uso do painel Wi-Fi apenas para monitoramento pré-luta com flag `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` para desligamento em competição | Possível restrição de comunicação externa durante a luta no plano de ensino | Escopo / Qualidade | `ELE-02`, `SW-02` | Felipe / Marcos | Felipe / Marcos | MR `!74` (`embarcado/README.md`) |
| D-03 | 17/11 | Adoção de 2 servomotores na trava da rampa (GPIOs 16 e 17) | Garantir travamento simétrico nas duas hastes da rampa | Escopo | `SW-01`, `MEC-04` | Felipe | Felipe / Samuel | Commit `6e8c1e2` |
| D-04 | 18/11 | Upgrade da fiação de alimentação e do suporte do fusível de ~2 mm para 4 mm (até 32 A) | Suportar com margem de segurança a corrente dos motores de tração | Qualidade / Segurança | `ELE-03` | Marcos | Marcos | [Figura 5](#fig-ele-03) |
| D-05 | 19/11 | Postergação da entrega do painel Wi-Fi de quinta (19/11) para sexta (20/11) | Semana apertada e priorização do suporte remoto aos testes no UED/LDTEA | Prazo | `SW-02` | Felipe | Felipe | MR `!74` |
| D-06 | 21/11 | Reorganização da pinagem das pontes H (`10/11` e `13/14`) e realocação do servo de `GPIO 13` para `GPIO 16` | Conflito de pino (`GPIO 13`) na `main` impedia o acionamento do motor direito | Qualidade / Prazo | `ELE-04`, `SW-03` | Marcos | Marcos / Felipe | MR `!75`, MR `!76` |

## Fechamento semanal

### Principais conquistas

- Identificação da causa raiz da assimetria dos motores (caixa planetária antiga danificada) e equalização após substituição, validada em testes de 20%, 40% e 100% de PWM.
- Elaboração e publicação do estudo técnico [Análise da Bateria em Combate](../eletroenergia/analise-bateria-combate.md) com balanço energético para 3 rounds de 2 min, tempos de recarga a 2C (4,4 A) e semáforo de tensão segura.
- Finalização da placa eletrônica principal, usinagem/encaixe dos dissipadores das pontes H na carcaça, instalação dos sensores de borda diagonais e upgrade do fio do suporte do fusível para 4 mm (32 A).
- Consolidação na `main` (MR `!76`) do painel de monitoramento Wi-Fi (`painel`, MR `!74`, rodando no core 0 com ACS712, AHT10, ToF, bordas e logs em `.txt`), controle dos 2 servos da trava da rampa (GPIOs 16 e 17), rampa de aceleração, lógica diagonal de borda e simulador com modo torneio.
- Resolução da falha do motor direito no sábado (21/11) após reparo na ponte H e correção do conflito de pinagem no código (MR `!75`), viabilizando os primeiros testes autônomos de busca e desvio de borda com ambos os motores tracionando.

### Lições aprendidas

- Testes em bancada com branch desatualizada (`main` antes do merge da `dev`) podem mascarar ou gerar conflitos já tratados em outra branch — manter o controle de qual branch está gravada na placa evita retrabalho de diagnóstico.
- Falta de ferramentas básicas durante testes noturnos no laboratório (como chave de fenda para reaperto de conectores) atrasa a triagem de falhas elétricas em campo; um kit mínimo de ferramentas deve acompanhar o robô em todo teste.
- Medições elétricas após recarga (11 V observados em 18/11) reforçam a necessidade de aplicar rigorosamente o semáforo de tensão antes de qualquer teste ou combate.

### Pendências e plano da próxima semana

| ID | Pendência ou nova tarefa | Origem | Responsável | Nova data | Critério de conclusão |
| --- | --- | --- | --- | --- | --- |
| MEC-03 | Tensionar corrente de transmissão que está encostando no chão e testar na arena oficial | Parcial | Samuel | 24/11 | Corrente sem atrito com o piso e robô operando normalmente no dohyo oficial |
| MEC-04 | Integrar e calibrar fisicamente a trava da rampa nos 2 servomotores (GPIOs 16 e 17) | Não iniciada | Samuel / Felipe | 24/11 | Trava acionando e liberando a rampa sem folgas (0°/90° calibrados) |
| ELE-05 | Isolar capacitores das pontes H, verificar carga completa da bateria (>= 11,60 V) e validar pinos `TODO` em `board.h` | Parcial | Marcos | 24/11 | Capacitores isolados contra curto, pack carregado (>= 12,20 V ideal) e pinagem de LEDs/ACS712/AHT10 confirmada |
| SW-04 | Validar ACS712/AHT10 reais no painel, calibrar alertas, adicionar tensão da bateria e reduzir PWM de Busca para 20%–25% | Parcial | Felipe / Matheus | 25/11 | Painel exibindo leituras reais corretas na arena e Busca limitada a 20%–25% PWM |
| LOG-02 | Confirmar/confeccionar banner do PC3, avaliar 2º pack LiPo 3S 2200 mAh e confirmar regra do Wi-Fi com o professor | Parcial | Rodrigo / Brunna / Felipe | 25/11 | Definição fechada sobre Wi-Fi e banner pronto para entrega em 27/11 |

### Riscos e pontos de atenção

| ID | Risco | Probabilidade | Impacto | Resposta planejada | Responsável | Situação |
| --- | --- | --- | --- | --- | --- | --- |
| R-01 | Trava da rampa ainda não integrada/calibrada nos 2 servos próximo ao PC3 | Alta | Alto | Mitigar: acoplar hastes nos servos (GPIOs 16 e 17) e calibrar pulsos em bancada antes dos testes na arena | Samuel / Felipe | Aberto |
| R-02 | Curto-circuito ou dano por contato dos capacitores das pontes H com a carcaça metálica | Média | Alto | Evitar: aplicar isolamento elétrico definitivo nos terminais/capacitores antes de fechar o chassi | Marcos | Aberto |
| R-03 | Corrente de transmissão encostando no piso comprometendo tração e integridade mecânica | Alta | Médio | Mitigar: realizar tensionamento mecânico da corrente antes da ida à arena oficial | Samuel | Aberto |
| R-04 | Degradação ou queda de tensão crítica da bateria LiPo (11 V observados após carga em 18/11) durante sequência de 3 rounds | Alta | Alto | Mitigar: checar balanceamento/recarga (>= 11,60 V; ideal 12,20–12,60 V), respeitar >= 15 min de carga a 2C e avaliar 2º pack reserva idêntico | Marcos / Rodrigo | Aberto |
| R-05 | Incerteza sobre permissão de recarga entre rounds e uso do Wi-Fi pré-luta na competição | Média | Alto | Mitigar: confirmar regras com o professor; se Wi-Fi for vedado, desativar via `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` no build final | Felipe / Rodrigo | Aberto |
| R-06 | Prazo crítico até a luta e entrega do PC3 em 27/11 com testes na arena oficial ainda pendentes | Alta | Alto | Mitigar: priorizar agendamento imediato de testes no dohyo oficial entre 23/11 e 25/11 | Todas as frentes | Aberto |

## Registro do documento

| Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- |
| 22/11/2026 | Consolidação do acompanhamento semanal de 16/11/2026 a 21/11/2026 | [DiegoCarlito](https://gitlab.com/DiegoCarlito) | [Larissa Stéfane](https://gitlab.com/LarissaStefane) |
| 04/12/2026 | Revisão de padronização dos títulos e elementos visuais; adequação de imagens e players para exibição responsiva no MkDocs/GitLab Pages, preservando os caminhos originais e sem alteração do conteúdo das atividades. | [Brunna Louise](https://gitlab.com/brunna-martins) | - |
