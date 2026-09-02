## Introdução

## Requisitos Elicitados

**Legenda das Tabelas 1 e 2:**

- BSRF1-x: Requisitos funcionais elicitados pelo BRrainstorming do dia 22/08/2026.
- BSRN1-x: Requisitos não funcionais elicitados pelo Brainstorming do dia 22/08/2026.
- BSRF2-x: Requisitos funcionais elicitados pelo Brainstorming do dia 26/08/2026.
- BSRN2-x: Requisitos não funcionais elicitados pelo Brainstorming do dia 26/08/2026.
- BSRF3-x: Requisitos funcionais elicitados pelo Brainstorming do dia 28/08/2026.
- BSRN3-x: Requisitos não funcionais elicitados pelo Brainstorming do dia 28/08/2026.
- ADRFx: Requisitos funcionais elicitados pela Análise de Documento.
- ADRNFx: Requisitos não funcionais elicitados pela Análise de Documento.
- BMRFx: Requisitos funcionais elicitados pelo Benchmarking.
- BMRNFx: Requisitos não funcionais elicitados pelo Benchmarking.



<font size="3"><p style="text-align: center">**Tabela 1 - Requisitos funcionais** </p></font>

| Tipo | Rastreabilidade | Descrição |
| --- | --- | --- |
| RF02 | BSRF1-2 | O robô deve movimentar-se para aumentar seu escopo de informações. |
| RF01 | BSRF1-1, BSRF3-1 | O robô deve comunicar-se com os seus sensores para reconhecer inimigos e detecção de limites. |
| RF0X | BSRF2-1 | O software embarcado deverá executar autonomamente a sequência de inicialização, detecção de oponente, movimentação, detecção de limites e estratégia de combate. |
| RF04 | BSRF1-4 | O sistema do robô deve ser capaz de identificar quando estiver sendo empurrado para reagir de acordo. |
| RFX | ADRF05 | O robô deve utilizar sensores ópticos (ex: TCRT5000) para detectar a linha branca do dojô. | 
| RFX | ADRF06 | O software embarcado deve interpretar a leitura do sensor de linha para inverter a rotação dos motores imediatamente. | 
| RFX | ADRF08 | O robô deve possuir sensores (Ultrassônico HC-SR04 ou Óptico JS40F) para medir a distância e rastrear o oponente. |
| RFX | ADRF11 | O microcontrolador deve converter os tempos de resposta do sensor ultrassônico em centímetros. |
| RFX | ADRF17 | O software embarcado deve ter uma rotina de busca cega (ex: giro constante) em caso de falha de detecção no sensor central. |
| RFX | BMRF02 | O microcontrolador deve processar dados do sensor ToF (Time-of-Flight) para mensurar distâncias exatas em longos alcances. |
| RFX | BMRF03 | O sistema precisa isolar a leitura de sensores de alta latência para evitar atrasos na execução do laço principal. |
| RFX | BMRF07 | O sistema de controle deve calcular a velocidade relativa do alvo cruzado pelos sensores oblíquos. |
| RFX | BMRF14 | O sistema deve fundir a leitura espacial (Sensor Fusion) de múltiplos sensores cruzados para rastrear alvos velozes. | 
| RFX | BMRF21 | O circuito precisa identificar quedas abruptas de tensão para blindar sensores sensíveis contra panes lógicas temporárias. | 
| RFX | BMRF22 | O sistema ativará um protocolo cego de evasão ao computar avarias no sensor frontal durante a colisão. |
| RFX | BMRF26 | Dois sensores ultrassônicos devem apresentar configuração paralela com ligeiro ângulo convergente para centralizar o alvo no ataque. |
||||
| RF0X | BSRF3-1 | O robô deve comunicar-se com seus sensores para identificar o inimigo e os limites da arena. |
| RF0X | BSRF3-3 | O robô deve movimentar-se para procurar o inimigo quando ele não estiver sendo detectado. |
| RF0X | <> BSRF2-4 | O robô deve realizar a leitura contínua dos sensores para identificar o inimigo rapidamente e avançar em sua direção de forma agressiva, pois a estratégia adotada é focada em velocidade. |
| RF0X | BSRF3-2 | O robô deve identificar a posição relativa do inimigo durante a batalha. |
| RF0X | BSRF3-14 | O robô deve retornar à busca pelo inimigo após concluir uma ação de evasão da borda. |
| RF0X | BSRF3-4 | O robô deve avançar em direção ao inimigo quando ele for identificado. |
| RF0X | BSRF3-7 | O robô deve manter o rastreamento do inimigo durante a batalha sempre que possível. |
| RFX | BMRF04 | A lógica do robô deve ativar um protocolo de recuo ao identificar a borda e o oponente na mesma direção. |
||||
| RF0X | BSRF2-2 | O robô deve aguardar um tempo de 5 ± 0,2 segundos antes de iniciar qualquer movimento. Qualquer deslocamento antes de transcorridos esses 5 ± 0,2 segundos resultará em penalidade. |
| RF0X | BSRF3-11 | O robô deve controlar um temporizador para respeitar os 5 segundos iniciais antes de iniciar suas ações. |
| RFX | ADRF02 | O software deve paralisar o sistema em "estado de espera" por exatos 5 ± 0,2 segundos antes de qualquer movimento. | 
| RF0X | ADRF01 | O robô deve iniciar a contagem de tempo apenas após a ativação por um botão de largada manual. |
||||
| RF03 | BSRF1-3 | O robô deve descer a rampa logo após o início da batalha para poder reagir rápido caso necessário. |
| RF0X | BSRF2-3 | O robô deve acionar automaticamente a descida da rampa frontal expansível apenas após o término da temporização obrigatória de 5 segundos. O retorno da rampa à posição inicial (recolhida) ao final da partida será feito manualmente. |
| RF0X | BSRF3-9 | O robô deve controlar a descida da rampa após o período inicial da batalha. |
||||
| RF05 | BSRF1-5 | O sistema do robô deve ser capaz de reagir ao ser empurrado com mecanismos de defesa para evitar ser jogado para fora do limite do campo de batalha. |
| RF06 | BSRF1-6 | O robô deve assumir estratégias diferentes para lidar com diferentes situações. |
| RF07 | BSRF1-7 | O robô deve empurrar o adversário, com a rampa, para derrubá-lo ou tombá-lo. |
||||
| RF08 | BSRF1-8 | O sistema deve detectar situações em que a rampa não desça e executar medidas de segurança previamente definidas. |
| RFX | BMRF24 | O algoritmo base deve registrar as falhas de aderência dos pneus para alertar o operador ao término do round. | 
||||
| RF0X | BSRF3-5 | O robô deve recuar ao detectar a linha de limite da arena. |
||||
| RF0X | BSRF3-6 | O robô deve reposicionar-se quando detectar um ataque vindo pelas laterais ou pela traseira. |
||||
| RF0X | BSRF3-8 | O robô deve priorizar ações de prevenção de saída da arena sobre ações de ataque. |
||||
| RF0X | BSRF3-10 | O robô deve controlar os LEDs de sinalização de acordo com o estado inicial da batalha. |
| RFX | ADRF03 | O sistema eletrônico deve acionar um LED vermelho contínuo durante os 5 segundos de espera inicial. | 
| RFX | ADRF04 | O software deve desligar o LED vermelho e acionar um LED verde imediatamente após o término do delay de 5s. |
||||
| RF0X | BSRF3-13 | O robô deve possuir estados distintos para busca, ataque, empurrão, reposicionamento e fuga da borda. |
| RFX | ADRF09 | O código deve abrigar uma máquina de estados com divisões claras entre "Busca", "Ataque" e "Borda". | 
| RFX | ADRF14 | A programação deve travar a máquina de estados após um reset de queda de energia momentânea. | 
| RF0X | BSRF3-12 | O robô deve ajustar a atuação dos motores conforme o estado atual de combate. |
| RFX | ADRF20 | A lógica de controle deve registrar a última posição conhecida do oponente em variáveis de estado. | 
| RFX | BMRF15 | A máquina de estados deve prever rotinas fáceis de calibrar na arena via Monitor Serial para teste de contraste de luz. | 
| RFX | BMRF25 | A central lógica deve executar a transição de estado "Ocioso" para "Ataque Total" em fração inferior a 15 milissegundos. | 
||||
| RFX | BMRF23 | A arquitetura lógica exporá portas para conexão fácil de receptores de Rádio Controle (RC) para testes motores puros. | 
| RFX | ADRF07 | O sistema de controle (Ponte H) deve inverter a polaridade da corrente entregue aos motores (frente/ré). | 
| RFX | ADRF15 | O circuito elétrico deve dispor de um módulo Step-Up (ex: XL6009) para elevar a tensão enviada aos motores, se necessário. | 
| RFX | ADRF10 | O software deve implementar o controle PWM (Pulse Width Modulation) para variar a velocidade dos motores nas curvas. | 
| RFX | ADRF13 | O circuito de potência deve interromper instantaneamente a corrente dos motores ao acionamento da chave geral. | 
| RFX | BMRF11 | O sistema eletrônico deve utilizar controladores ESC para a operação de motores *Brushless*, caso ocorra a adoção desse formato. | 
||||
| RFX | ADRF12 | O sistema deve possuir filtro via software (debounce ou média móvel) contra falsos positivos nos sensores. |
||||
| RFX | ADRF16 | O robô deve acionar o módulo de aumento de aderência (bomba de vácuo, se houver) apenas via software após o tempo de espera. |
||||
| RFX | ADRF18 | Os atuadores devem receber potência simultânea com torque suficiente para empurrar 3kg continuamente. | 
||||
| RFX | ADRF19 | O sistema deve permitir a calibração prévia dos limiares de luz dos sensores de refletância no próprio código ou em botões auxiliares. |
||||
| RFX | ADRF21 | O circuito deve aferir a tensão da bateria e acionar alertas visuais caso a carga atinja níveis críticos. | 
| RFX | BMRF18 | A programação deve compensar a perda de tensão da bateria via multiplicação interna no valor base do PWM. | 
||||
| RFX | ADRF22 | O software embarcado deve gravar registros operacionais básicos (ex: interrupções acionadas) em memória EEPROM. |
||||
| RFX | ADRF23 | O painel de controle físico deve separar nitidamente o botão de *start* de um botão de *reset* global. | 
||||
| RFX | BMRF01 | O robô deve comutar entre rotinas de combate a partir da leitura de chaves seletoras antes do início da partida. |
||||
| RFX | BMRF05 | O controlador de tração deve aplicar frenagem ativa no exato instante de detecção da linha branca. | 
||||
| RFX | BMRF06 | O software embarcado deve interpretar dados de uma Unidade Inercial (IMU) para avaliar derrapagens. | 
||||
| RFX | BMRF09 | O código precisa penalizar qualquer comportamento de "giro infinito" no mesmo eixo por meio de lógica condicional. | 
| RFX | BMRF08 | A programação deve acionar um giro forçado em baixa velocidade ao confirmar contato físico sem visão frontal direta. | 
| RFX | BMRF13 | A lógica autônoma deve executar manobras em arco em vez de paradas com giros de 90 graus secos. | 
| RFX | BMRF16 | O microcontrolador deve disparar um padrão de busca em polígono (avanço e giro) após varreduras circulares infrutíferas. |
||||
| RFX | BMRF10 | O robô deve possuir lógica de ataque bidirecional em espelho para aproveitar a presença de rampas em ambas as extremidades. | 
||||
| RFX | BMRF12 | O robô deve acionar módulos transmissores de telemetria de maneira restrita aos treinos para ajuste de parâmetros. | 
||||
| RFX | BMRF17 | O sistema acionará eletroímãs dinâmicos na base para elevar a força normal ao pressentir contato direto iminente. |
||||
| RFX | BMRF19 | O software precisará modular a curva de aceleração de forma gradativa para anular o risco de "empinada" frontal. | 
||||
| RFX | BMRF20 | O software embarcado deve reportar via Monitor Serial os valores exatos de resposta (Ping) durante a calibração de bancada. | 



<center>

Fonte: M. Raphael; B. Maria; A. Felipe, 2026.

</center>


<font size="3"><p style="text-align: center">**Tabela 2 - Requisitos não funcionais** </p></font>

| Tipo  | Rastreabilidade | Descrição |
| ----- | --------------- | -------------
| RNF01 | BSRN1-1, BSRN3-1, BSRN3-4 | O sistema deve processar novas leituras dos sensores e atualizar suas decisões em intervalos de até **100 ms**, mantendo a atualização da posição do oponente em pelo menos **10 Hz** quando detectado. |
| RNF02 | BSRN1-2, BSRN3-3 | O sistema deve detectar falhas na descida da rampa em até **1 segundo** após seu acionamento. |
| RNF03 | BSRN1-3, BSRN3-6 | O software deve respeitar a capacidade de memória do microcontrolador e manter pelo menos **20% da memória RAM disponível** durante a execução normal. |
| RNF04 | BSRN1-4 | A linguagem e as tecnologias utilizadas no firmware devem ser compatíveis com o microcontrolador, os atuadores e demais componentes utilizados pelo robô. |
| RNF05 | BSRN2-1, ADRNF11 | O robô, incluindo seus mecanismos recolhidos, deve permanecer dentro de uma base máxima de **20 × 20 cm** no início da partida. |
| RNF06 | BSRN2-2, ADRNF10 | A massa total do robô no início da partida deve ser de no máximo **3 kg**. |
| RNF07 | BSRN2-3 | O sistema de direção deve suportar os esforços mecânicos decorrentes de impactos, acelerações e manobras bruscas durante a batalha.|
| RNF08 | BSRN2-4 | O chassi deve manter o alinhamento dos eixos de tração de modo a evitar desvios involuntários durante deslocamentos retilíneos. |
| RNF09 | BSRN2-5, ADRNF12 | A estrutura do robô deve resistir aos impactos da batalha sem deformações permanentes que comprometam sua operação e sem desprendimento significativo de componentes. |
| RNF10 | BSRN2-6 | A geometria da rampa deve evitar obstruções significativas no campo de visão dos sensores frontais, tanto recolhida quanto expandida. |
| RNF11 | BSRN2-7 | A rampa deve possuir geometria capaz de elevar o eixo de tração frontal do oponente durante um confronto. |
| RNF12 | BSRN2-8 | O chassi deve ser construído utilizando ligas metálicas, como alumínio ou aço. |
| RNF13 | BSRN2-9 | Os componentes eletrônicos internos devem possuir mecanismos adequados de fixação e organização, podendo utilizar suportes confeccionados por impressão 3D. |
| RNF14 | BSRN2-10 | O robô deve utilizar duas rodas motrizes, permitindo rotações rápidas em torno de seu eixo central. |
| RNF15 | BSRN2-11, ADRNF08 | O sistema de alimentação deve fornecer autonomia contínua mínima de **5 minutos** sob condições de carga elevada. |
| RNF16 | BSRN2-12, ADRNF02 | As conexões elétricas devem utilizar soluções definitivas, como PCBs e conexões soldadas, não sendo permitido o uso de protoboards ou fiação solta. |
| RNF17 | BSRN2-13, BMRNF07 | O circuito de potência deve suportar a corrente de operação e de travamento dos motores, tolerando a corrente de stall por pelo menos **3 segundos** sem sofrer danos térmicos. |
| RNF18 | BSRN2-14 | O sistema sensorial frontal deve utilizar aproximadamente **7 sensores**, posicionados de forma a proporcionar cobertura adequada da região frontal do robô. |
| RNF19 | BSRN2-15 | O software de controle deve possuir uma máquina de estados claramente definida. |
| RNF20 | BSRN2-16, BSRN3-9  | O sistema deve detectar a indisponibilidade ou leitura inválida de sensores essenciais em até **1 segundo** e possuir tratamento adequado para essas falhas. |
| RNF21 | BSRN2-17, ADRNF01 | O robô deve operar de maneira completamente autônoma durante a partida, sem receber comunicação externa por RF, Bluetooth, Wi-Fi ou tecnologias equivalentes. |
| RNF22 | BSRN3-2 | O sistema deve iniciar uma ação de recuo em até **150 ms** após detectar o limite da arena.|
| RNF23 | BSRN3-5 | O processamento relacionado à detecção dos limites da arena deve possuir prioridade superior aos processos de busca e ataque. |
| RNF24 | BSRN3-7 | O software deve operar continuamente por pelo menos **5 minutos**, sem reinicializações ou travamentos. |
| RNF25 | BSRN3-8, ADRNF13 | A inicialização dos subsistemas essenciais deve ser concluída em até **1 segundo** após o acionamento do robô. |
| RNF26 | BSRN3-10, BMRNF09, ADRNF16 | O software deve possuir arquitetura modular, separando sensoriamento, tomada de decisão, atuação e acesso ao hardware, de modo que modificações em um módulo tenham impacto mínimo sobre os demais. |
| RNF27 | BSRN3-11 | O temporizador dos **5 segundos iniciais** da batalha deve apresentar variação máxima de **±100 ms**. |
| RNF28 | BSRN3-12 | Falhas em processos secundários não devem interromper os processos essenciais de detecção de borda e controle dos motores. |
| RNF29 | BMRNF01 | A PCB customizada deve possuir dimensões máximas de **5 × 5 cm**. |
| RNF30 | BMRNF03 | A lâmina frontal de ataque deve ser construída preferencialmente em peça única, sem emendas ou pontos estruturais frágeis. |
| RNF31 | BMRNF04 | A rampa frontal deve possuir inclinação ajustada de modo a manter contato adequado com o piso da arena sem provocar o levantamento do próprio robô. |
| RNF32 | BMRNF05, ADRNF18 | As rodas motrizes devem utilizar revestimento com elevado coeficiente de atrito para maximizar a tração sobre a arena. |
| RNF33 | BMRNF06 | O projeto elétrico e mecânico deve ser compatível com os motores selecionados para o sistema de locomoção. |
| RNF34 | BMRNF08 | As baterias devem suportar taxa de descarga contínua compatível com os motores, considerando como referência capacidade superior a **30C**. |
| RNF35 | BMRNF10 | O chassi deve permitir, caso adotada essa solução, a instalação segura de ímãs de neodímio em sua base. |
| RNF36 | BMRNF11  | Os suportes dos sensores devem permitir posicionamento que amplie a cobertura de detecção ao redor do robô.|
| RNF37 | BMRNF12 | O layout da PCB deve manter separação adequada entre trilhas de potência e trilhas de sinais lógicos, reduzindo interferências elétricas. |
| RNF38 | BMRNF13, ADRNF17 | A distribuição de massa deve manter o centro de gravidade baixo e favorecer a região próxima ao eixo dianteiro de tração, aumentando a estabilidade contra capotamentos. |
| RNF39 | BMRNF14 | A estrutura deve permitir a montagem dos mecanismos de ataque definidos sem violar a dimensão inicial máxima de **20 × 20 cm**. |
| RNF40 | BMRNF15, ADRNF05 | O código-fonte deve ser mantido em repositório de controle de versão online e possuir documentação técnica suficiente para permitir entendimento e colaboração no projeto. |
| RNF41 | BMRNF16  | O contorno externo do robô deve evitar saliências e elementos decorativos que possam facilitar o encaixe da rampa do adversário.                                                                         |
| RNF42 | BMRNF17, ADRNF14 | O circuito eletrônico deve utilizar mecanismos de proteção contra ruído elétrico e EMI, como capacitores de desacoplamento ou optoacopladores. |
| RNF43 | BMRNF18 | Os arquivos de modelagem CAD devem ser armazenados em plataforma online que permita acesso e continuidade do projeto pela equipe. |
| RNF44 | ADRNF03 | As conexões sujeitas a esforços mecânicos devem utilizar terminais firmes, como XT60, JST ou bornes parafusados. |
| RNF45 | ADRNF04  | O microcontrolador selecionado deve possuir capacidade de processamento compatível com os requisitos temporais do sistema, considerando frequência superior a **16 MHz** como referência.|
| RNF46 | ADRNF06  | O circuito de potência deve possuir proteção contra sobrecorrente entre a bateria e os atuadores, utilizando fusível, Poly-switch ou solução equivalente. |
| RNF47 | ADRNF07 | O robô não deve utilizar dispositivos destinados a interferir ou ofuscar deliberadamente os sensores do adversário.|
| RNF48 | ADRNF09  | A bateria deve possuir isolamento e fixação adequados para reduzir riscos decorrentes de impactos e aquecimento durante a operação. |
| RNF49 | ADRNF15 | A estrutura do robô deve permitir acesso aos principais componentes elétricos para manutenção entre as partidas. |

<center>

Fonte: M. Raphael; B. Maria. 2026.

</center>