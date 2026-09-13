## Introdução

A priorização de requisitos é uma etapa essencial no processo de desenvolvimento de software, pois permite identificar quais funcionalidades são mais importantes e devem ser implementadas primeiro. Esta técnica ajuda a alinhar as expectativas com as capacidades da equipe de desenvolvimento, garantindo que os recursos sejam alocados de maneira eficiente. Para realizar a priorização, utilizamos a técnica de MoSCoW, que se mostrou eficaz para o nosso contexto.

## Metodologia

<!-- o motivo da escolha da técnica

objetivo

passos de como foi realizado a técnica (ex: citar sobre as "regras", sobre a quantidade de participante e os nomes deles, sobre quem ficou responsavel por ser facilitador, os materiais utilizado etc...) -->

A técnica de priorização MoSCoW foi escolhida devido à sua simplicidade e eficácia em categorizar requisitos em quatro grupos distintos: Must have (Deve ter), Should have (Deveria ter), Could have (Poderia ter) e Won't have (Não terá). O objetivo principal é garantir que os requisitos mais críticos sejam atendidos primeiro, enquanto os menos importantes podem ser adiados ou descartados.

A técnica MoSCoW funciona por meio de uma sessão colaborativa, onde requisito é discutido e classificado de acordo com sua importância. Durante a sessão, foram estabelecidas regras claras para garantir que todos os participantes tivessem voz e que as decisões fossem baseadas em consenso. Antes do início da sessão um dos participantes foi designado como facilitador, responsável por conduzir a discussão e garantir que o processo fosse seguido corretamente.

<font size="3"><p style="text-align: center">**Tabela 1 - Envolvidos na Priorização** </p></font>

| **Membros**                       | **Função**    |
| --------------------------------- | ------------- |
| Rodrigo de Andrade Lima Orlandi | Facilitador |
| Samuel Campos Rocha              | Participante  |
| Felipe Amorim de Araújo | Participante |
| Brunna Louise Martins Rocha      | Participante  |
| Raphael Mendes da Silva | Participante  |
| Maria Eduarda Barbosa Santos      | Participante  |
| Laís Cecília Soares Paes         | Participante  |
| Ian Lima da Costa                | Participante  |
| Julio Roberto | Participante  |

<center>

Fonte: O. Rodrigo; A. Felipe. 2026.

</center>

## Legenda dos Requisitos Priorizados

**Legenda das Tabelas 2 a 7:**

- RFx: Requisito funcional nº x
- RFNx: Requisito não funcional nº x
- BSRF1-x: Requisitos funcionais elicitados pelo BRrainstorming do dia 22/08/2026.
- BSRN1-x: Requisitos não funcionais elicitados pelo Brainstorming do dia 22/08/2026.
- BSRF2-x: Requisitos funcionais elicitados pelo Brainstorming do dia 26/08/2026.
- BSRN2-x: Requisitos não funcionais elicitados pelo Brainstorming do dia 26/08/2026.
- BSRF3-x: Requisitos funcionais elicitados pelo Brainstorming do dia 28/08/2026.
- BSRN3-x: Requisitos não funcionais elicitados pelo Brainstorming do dia 28/08/2026.
- ADRFx: Requisitos funcionais elicitados pela Análise de Documento.
- ADRNFx: Requisitos não funcionais elicitados pela Análise de Documento.
- ADTRFx: Requisitos funcionais elicitados pela Análise de Documento e Tarefas.
- ADTRNFx: Requisitos não funcionais elicitados pela Análise de Documento e Tarefas.
- BMRFx: Requisitos funcionais elicitados pelo Benchmarking.
- BMRNFx: Requisitos não funcionais elicitados pelo Benchmarking.


## Requisitos Funcionais Priorizados

<font size="3"><p style="text-align: center">**Tabela 2 - Requisitos funcionais priorizados** </p></font>

| ID | Rastreabilidade | Descrição | Prioridade |
| ------ | ------ | --- | --- |
| RF01 | ADRF05 | O robô deve utilizar sensores ópticos (ex: TCRT5000) para detectar a linha branca do dojô. | MUST |
| RF02 | BMRF05 | O controlador de tração deve aplicar frenagem ativa no exato instante de detecção da linha branca. | MUST |
| RF03 | BSRF3-8 | O robô deve priorizar ações de prevenção de saída da arena sobre ações de ataque. | MUST |
| RF04 | ADRF06 | O software embarcado deve interpretar a leitura do sensor de linha para inverter a rotação dos motores imediatamente. | MUST |
| RF05 | ADRF11 | O microcontrolador deve converter os tempos de resposta do sensor ultrassônico em distância. | SHOULD |
| RF06 | ADRF17 | O software embarcado deve ter uma rotina de busca (ex: giro constante) em caso de falha de detecção no sensor central. | SHOULD |
| RF07 | BMRF22 | O sistema ativará um protocolo de evasão ao computar avarias no sensor frontal durante a colisão. | COULD |
| RF08 | BMRF02 | O microcontrolador deve processar dados do sensor ToF (Time-of-Flight) para mensurar distâncias exatas em longos alcances. | MUST |
| RF09 | BMRF07 | O sistema de controle deve calcular a velocidade relativa do alvo cruzado pelos sensores oblíquos. | SHOULD |
| RF10 | BMRF14 | O sistema deve fundir a leitura espacial (Sensor Fusion) de múltiplos sensores cruzados para rastrear alvos velozes. | SHOULD |
| RF11 | BMRF21 | O circuito precisa identificar quedas abruptas de tensão para blindar sensores sensíveis contra panes lógicas temporárias. | MUST |
| RF12 | BSRF3-3,<br> BSRF1-2 | O robô deve movimentar-se para aumentar seu escopo de informações e procurar o inimigo quando esse não estiver sendo detectado. | MUST |
| RF13 | BSRF1-1,<br> BSRF3-1,<br> ADRF08,<br> ADTRF10 | O robô deve possuir sensores (Ex.: Ultrassônico HC-SR04 ou Óptico JS40F) para medir a distância, rastrear o oponente e detectar limites. | MUST |
| RF14 | BSRF2-1 | O software embarcado deverá executar autonomamente a sequência de inicialização, detecção de oponente, movimentação, detecção de limites e estratégia de combate. | MUST |
| RF15 | BSRF2-4,<br> BSRF3-4 | O robô deve avançar em direção ao inimigo quando ele for identificado. | MUST |
| RF16 | BSRF3-2,<br> BSRF3-7 | O robô deve identificar a posição relativa do inimigo durante a batalha. | MUST |
| RF17 | BSRF3-14 | O robô deve retornar à busca pelo inimigo após concluir uma ação de evasão da borda. | MUST |
| RF18 | BMRF04,<br> BSRF3-5 | A lógica do robô deve ativar um protocolo de recuo ao identificar a borda e o oponente na mesma direção. | SHOULD |
| RF19 | ADRF02,<br> BSRF2-2,<br> BSRF3-11,<br> ADTRF01,<br> ADTRF09,<br> ADTRF12,<br> ADTRF13 | O software deve paralisar o sistema em "estado de espera" com um temporizador por exatos 5 ± 0,2 segundos antes de qualquer movimento. | MUST |
| RF20 | ADRF01 | O robô deve iniciar a contagem de tempo apenas após a ativação por um botão de largada manual. | MUST |
| RF21 | BSRF1-3,<br> BSRF2-3,<br> BSRF3-9 | O robô deve acionar automaticamente a descida da rampa frontal expansível apenas após o término da temporização obrigatória de 5 segundos. | MUST |
| RF22 | BSRF2-3 | O retorno da rampa à posição inicial (recolhida) ao final da partida será feito manualmente.  | MUST |
| RF23 | BSRF1-5,<br> BSRF1-4 | O sistema do robô deve ser capaz de identificar que está sendo empurrado e reagir com mecanismos de defesa para evitar ser jogado para fora do limite do campo de batalha. | SHOULD |
| RF24 | BSRF1-7 | O robô deve empurrar o adversário, com a rampa, para derrubá-lo ou tombá-lo. | MUST |
| RF25 | BSRF1-6 | O robô deve assumir estratégias diferentes para lidar com diferentes situações. | WON'T |
| RF26 | BSRF1-8 | O sistema deve detectar situações em que a rampa não desça e executar medidas de segurança previamente definidas. | COULD |
| RF27 | BMRF24 | O algoritmo base deve registrar as falhas de aderência dos pneus para alertar o operador ao término do round. | COULD |
| RF28 | BSRF3-6 | O robô deve reposicionar-se quando detectar um ataque vindo pelas laterais ou pela traseira. | SHOULD |
| RF29 | BSRF3-10 | O robô deve controlar os LEDs de sinalização de acordo com o estado inicial da batalha. | MUST |
| RF30 | ADRF03,<br> ADTRF03,<br> ADTRF14 | O sistema eletrônico deve acionar um LED vermelho contínuo durante os 5 segundos de espera inicial. | MUST |
| RF31 | ADTRF19  | Caso sejam utilizados sistemas de sucção por bomba de vácuo, o código deve prever o acionamento sincronizado desses atuadores junto com o estado de combate ou de ataque. | WON'T |
| RF32 | ADRF04,<br> ADTRF03,<br> ADTRF14 | O software deve desligar o LED vermelho e acionar um LED verde imediatamente após o término do delay de 5s. | MUST |
| RF33 | ADRF09,<br> ADTRF04,<br> ADTRF06,<br> BSRF3-13,<br> ADTRF15 | O robô deve possuir estados distintos para busca, ataque, empurrão, reposicionamento e fuga da borda. | MUST |
| RF34 | BMRF01 | O robô deve comutar entre rotinas de combate a partir da leitura de chaves seletoras antes do início da partida. | WON'T |
| RF35 | ADRF18 | Os atuadores devem receber potência simultânea com torque suficiente para empurrar no mínimo 3kg continuamente. | MUST |
| RF36 | ADRF14 | A programação deve travar a máquina de estados após um reset de queda de energia momentânea. | SHOULD |
| RF37 | ADRF23 | O painel de controle físico deve separar nitidamente o botão de *start* de um botão de *reset* global. | MUST |
| RF38 | BSRF3-12 | O robô deve ajustar a atuação dos motores conforme o estado atual de combate. | MUST |
| RF39 | ADRF20 | A lógica de controle deve registrar a última posição conhecida do oponente em variáveis de estado. | COULD |
| RF40 | BMRF15 | A máquina de estados deve prever rotinas fáceis de calibrar na arena via Monitor Serial para teste de contraste de luz. | WON'T |
| RF41 | ADTRF11  | A arquitetura elétrica deve contar com um kill switch (chave mecânica de segurança) de acionamento direto, desprovido de dependência de software, posicionado de forma visível e acessível no exterior do chassi para corte total da energia. | MUST |
| RF42 | ADTRF18  | O software deve incluir uma rotina de controle nos motores (como um controlador PID simples) para corrigir desvios no alinhamento e garantir movimentação retilínea. | MUST |
| RF43 | BMRF23 | A arquitetura lógica exporá portas para conexão fácil de receptores de Rádio Controle (RC) para testes motores puros. | WON'T |
| RF44 | ADRF07 | O sistema de controle (Ponte H) deve inverter a polaridade da corrente entregue aos motores (frente/ré). | MUST |
| RF45 | ADRF15 | O circuito elétrico deve dispor de um módulo Step-Up (ex: XL6009) para elevar a tensão enviada aos motores, se necessário. | SHOULD |
| RF46 | ADRF10,<br> ADTRF13 | O software deve implementar o controle PWM (Pulse Width Modulation) para variar a velocidade dos motores nas curvas. | SHOULD |
| RF47 | ADRF13 | O circuito de potência deve interromper instantaneamente a corrente dos motores ao acionamento da chave geral. | MUST |
| RF48 | BMRF11 | O sistema eletrônico deve utilizar controladores ESC para a operação de motores *Brushless*. | WON'T |
| RF49 | ADRF12,<br> ADTRF16 | O sistema deve possuir filtro via software (debounce ou média móvel) contra falsos positivos nos sensores. | MUST |
| RF50 | ADRF16 | O robô deve acionar o módulo de aumento de aderência (bomba de vácuo, se houver) apenas via software após o tempo de espera. | WON'T |
| RF51 | ADRF19 | O sistema deve permitir a calibração prévia dos limiares de luz dos sensores de refletância no próprio código ou em botões auxiliares. | MUST |
| RF52 | ADRF21 | O circuito deve aferir a tensão da bateria e acionar alertas visuais caso a carga atinja níveis críticos. | COULD |
| RF53 | BMRF18 | A programação deve compensar a perda de tensão da bateria via multiplicação interna no valor base do PWM. | COULD |
| RF54 | ADRF22 | O software embarcado deve gravar registros operacionais básicos (ex: interrupções acionadas) em memória EEPROM. | MUST |
| RF55 | BMRF06 | O software embarcado deve interpretar dados de uma Unidade Inercial (IMU) para avaliar derrapagens. | WON'T |
| RF56 | BMRF09 | O código precisa impedir qualquer comportamento de "giro infinito" no mesmo eixo por meio de lógica condicional. | MUST |
| RF57 | BMRF08 | A programação deve acionar um giro forçado em baixa velocidade se o sensor lateral detectar o oponente dentro de uma certa distância. | SHOULD |
| RF58 | BMRF13 | A lógica autônoma deve executar manobras em arco em vez de paradas com giros de 90 graus secos. | SHOULD |
| RF59 | BMRF16 | O microcontrolador deve disparar um padrão de busca em polígono (avanço e giro) após varreduras circulares infrutíferas. | SHOULD |
| RF60 | BMRF10 | O robô deve possuir lógica de ataque bidirecional em espelho para aproveitar a presença de rampas em ambas as extremidades. | WON'T |
| RF61 | BMRF12 | O robô deve acionar módulos transmissores de telemetria de maneira restrita aos treinos para ajuste de parâmetros. | MUST |
| RF62 | BMRF17 | O sistema acionará eletroímãs dinâmicos na base para elevar a força normal ao pressentir contato direto iminente. | WON'T |
| RF63 | BMRF19 | O software precisará modular a curva de aceleração de forma gradativa para anular o risco de "empinada" frontal. | SHOULD |
| RF64 | BMRF20 | O software embarcado deve reportar via Monitor Serial os valores exatos de resposta (Ping) durante a calibração de bancada. | WON'T |
| RF65 | ADTRF02 |  Qualquer ativação de motor antes de 5 ± 0,2 segundos deve ser travada via firmware. | COULD |
| RF66 | ADTRF05,<br> BSRN2-17,<br> ADRNF01 | O sistema não pode depender ou aceitar qualquer tipo de comunicação sem fio (Wi-Fi, Bluetooth, RF) ou por cabo durante a disputa. | MUST |
| RF67 | ADTRF08,<br> ADTRF17  | Caso ocorra queda de tensão, reinicialização acidental do microcontrolador ou restauração de energia, o robô deve entrar obrigatoriamente em estado de bloqueio e não poderá acionar os motores até que seja dado um novo comando manual de ativação. | WON'T |

<center>

Fonte: A. Felipe; O. Rodrigo. 2026.

</center>

## Requisitos não funcionais priorizados

<font size="3"><p style="text-align: center">**Tabela 3 - Requisitos não funcionais priorizados** </p></font>

| ID | Rastreabilidade | Descrição | Prioridade |
| ------ | ------ | --- | --- |
| RNF01 | BSRN1-1,<br> BSRN3-1,<br> BSRN3-4,<br> ADTRNF13 | O sistema deve processar novas leituras dos sensores e atualizar suas decisões em intervalos de até **100 ms**, mantendo a atualização da posição do oponente em pelo menos **10 Hz** quando detectado. | MUST |
| RNF02 | BSRN1-2,<br> BSRN3-3 | O sistema deve detectar falhas na descida da rampa em até **1 segundo** após seu acionamento. | COULD |
| RNF03 | BSRN1-3,<br> BSRN3-6 | O software deve respeitar a capacidade de memória do microcontrolador e manter pelo menos **20% da memória RAM disponível** durante a execução normal. | MUST |
| RNF04 | BSRN1-4 | A linguagem e as tecnologias utilizadas no firmware devem ser compatíveis com o microcontrolador, os atuadores e demais componentes utilizados pelo robô. | MUST |
| RNF05 | BSRN2-1,<br> ADRNF11,<br> ADTRNF18,<br> ADTRNF06 | O robô, incluindo seus mecanismos recolhidos, deve permanecer dentro de uma base máxima de **20 × 20 cm** no início da partida. | MUST |
| RNF06 | BMRF25 | A central lógica deve executar a transição de estado "Ocioso" para "Ataque Total" em fração inferior a 15 milissegundos. | MUST |
| RNF07 | BSRN2-3 | O sistema de direção deve suportar os esforços mecânicos decorrentes de impactos, acelerações e manobras bruscas durante a batalha. | MUST |
| RNF08 | BSRN2-4 | O chassi deve manter o alinhamento dos eixos de tração de modo a evitar desvios involuntários durante deslocamentos retilíneos. | MUST |
| RNF09 | BSRN2-5,<br> ADRNF12 | A estrutura do robô deve resistir aos impactos da batalha sem deformações permanentes que comprometam sua operação e sem desprendimento significativo de componentes. | MUST |
| RNF10 | BSRN2-6 | A geometria da rampa deve evitar obstruções significativas no campo de visão dos sensores frontais, tanto recolhida quanto expandida. | MUST |
| RNF11 | BSRN2-7 | A rampa deve possuir geometria capaz de elevar o eixo de tração frontal do oponente durante um confronto. | MUST |
| RNF12 | BSRN2-8 | O chassi deve ser construído utilizando ligas metálicas, como alumínio ou aço. | MUST |
| RNF13 | BSRN2-9 | Os componentes eletrônicos internos devem possuir mecanismos adequados de fixação e organização, podendo utilizar suportes confeccionados por impressão 3D. | MUST |
| RNF14 | BSRN2-10 | O robô deve utilizar quatro rodas motrizes, permitindo rotações rápidas em torno de seu eixo central. | MUST |
| RNF15 | BSRN2-11,<br> ADRNF08 | O sistema de alimentação deve fornecer autonomia contínua mínima de **5 minutos** sob condições de carga elevada. | MUST |
| RNF16 | BSRN2-12,<br> ADRNF02,<br> ADTRNF03 | As conexões elétricas devem utilizar soluções definitivas, como PCBs e conexões soldadas, não sendo permitido o uso de protoboards ou fiação solta. | MUST |
| RNF17 | BSRN2-13,<br> BMRNF07,<br> ADTRFN20 | O circuito de potência deve suportar a corrente de operação e de travamento dos motores, tolerando a corrente de stall por pelo menos **3 segundos** sem sofrer danos térmicos. | MUST |
| RNF18 | BSRN2-14 | O sistema sensorial frontal deve utilizar aproximadamente **7 sensores** (3 sensores frontais, 2-4 laterais e 2-4 inferiores), posicionados de forma a proporcionar cobertura adequada da região frontal do robô. | MUST |
| RNF19 | BSRN2-15 | O software de controle deve possuir uma máquina de estados claramente definida. | SHOULD |
| RNF20 | BSRN2-16,<br> BSRN3-9,<br> ADTRF07 | O sistema deve detectar a indisponibilidade ou leitura inválida de sensores essenciais em até **1 segundo** e possuir tratamento adequado para essas falhas. | SHOULD |
| RNF21 | BMRF26 | Dois sensores ultrassônicos devem apresentar configuração paralela com ligeiro ângulo convergente para centralizar o alvo no ataque. | MUST |
| RNF22 | BSRN3-2 | O sistema deve iniciar uma ação de recuo em até **150 ms** após detectar o limite da arena. | MUST |
| RNF23 | BSRN3-5 | O processamento relacionado à detecção dos limites da arena deve possuir prioridade superior aos processos de busca e ataque. | MUST |
| RNF24 | BSRN3-7 | O software deve operar continuamente por pelo menos **5 minutos**, sem reinicializações ou travamentos. | SHOULD |
| RNF25 | BSRN3-8,<br> ADRNF13 | A inicialização dos subsistemas essenciais deve ser concluída em até **1 segundo** após o acionamento do robô. | MUST |
| RNF26 | BSRN3-10,<br> BMRNF09,<br> ADRNF16 | O software deve possuir arquitetura modular, separando sensoriamento, tomada de decisão, atuação e acesso ao hardware, de modo que modificações em um módulo tenham impacto mínimo sobre os demais. | MUST |
| RNF27 | BSRN3-11 | O temporizador dos **5 segundos iniciais** da batalha deve apresentar variação máxima de **±100 ms**. | MUST |
| RNF28 | BSRN3-12 | Falhas em processos secundários não devem interromper os processos essenciais de detecção de borda e controle dos motores. | MUST |
| RNF29 | BMRNF01 | A PCB customizada deve possuir dimensões máximas de **5 × 5 cm**. | MUST |
| RNF30 | BMRNF03 | A lâmina frontal de ataque deve ser construída preferencialmente em peça única, sem emendas ou pontos estruturais frágeis. | MUST |
| RNF31 | BMRNF04 | A rampa frontal deve possuir inclinação ajustada de modo a manter contato adequado com o piso da arena sem provocar o levantamento do próprio robô. | MUST |
| RNF32 | BMRNF05,<br> ADRNF18 | As rodas motrizes devem utilizar revestimento com elevado coeficiente de atrito para maximizar a tração sobre a arena. | MUST |
| RNF33 | BMRNF06 | O projeto elétrico e mecânico deve ser compatível com os motores selecionados para o sistema de locomoção. | MUST |
| RNF34 | BMRNF08 | As baterias devem suportar taxa de descarga contínua compatível com os motores, considerando como referência capacidade superior a **30C**. | MUST |
| RNF35 | BMRNF10 | O chassi deve permitir, caso adotada essa solução, a instalação segura de ímãs de neodímio em sua base. | WON'T |
| RNF36 | BMRNF11  | Os suportes dos sensores devem permitir posicionamento que amplie a cobertura de detecção ao redor do robô. | MUST |
| RNF37 | BMRNF12 | O layout da PCB deve manter separação adequada entre trilhas de potência e trilhas de sinais lógicos, reduzindo interferências elétricas. | MUST |
| RNF38 | BMRNF13,<br> ADRNF17 | A distribuição de massa deve manter o centro de gravidade baixo e favorecer a região próxima ao eixo dianteiro de tração, aumentando a estabilidade contra capotamentos. | MUST |
| RNF39 | BMRNF14 | A estrutura deve permitir a montagem dos mecanismos de ataque definidos sem violar a dimensão inicial máxima de **20 × 20 cm**. | MUST |
| RNF40 | BMRNF15,<br> ADRNF05 | O código-fonte deve ser mantido em repositório de controle de versão online e possuir documentação técnica suficiente para permitir entendimento e colaboração no projeto. | SHOULD |
| RNF41 | BMRNF16  | O contorno externo do robô deve evitar saliências e elementos decorativos que possam facilitar o encaixe da rampa do adversário. | SHOULD |
| RNF42 | BMRNF17,<br> ADRNF14 | O circuito eletrônico deve utilizar mecanismos de proteção contra ruído elétrico e EMI, como capacitores de desacoplamento ou optoacopladores. | COULD |
| RNF43 | BMRNF18 | Os arquivos de modelagem CAD devem ser armazenados em plataforma online que permita acesso e continuidade do projeto pela equipe. | SHOULD |
| RNF44 | ADRNF03,<br> ADTRNF04 | As conexões sujeitas a esforços mecânicos devem utilizar terminais firmes, como XT60, JST ou bornes parafusados. | MUST |
| RNF45 | ADRNF04  | O microcontrolador selecionado deve possuir capacidade de processamento compatível com os requisitos temporais do sistema, considerando frequência superior a **16 MHz** como referência. | MUST |
| RNF46 | ADRNF06  | O circuito de potência deve possuir proteção contra sobrecorrente entre a bateria e os atuadores, utilizando fusível, Poly-switch ou solução equivalente. | MUST |
| RNF47 | ADRNF07 | O robô não deve utilizar dispositivos destinados a interferir ou ofuscar deliberadamente os sensores do adversário. | MUST |
| RNF48 | ADRNF09  | A bateria deve possuir isolamento e fixação adequados para reduzir riscos decorrentes de impactos e aquecimento durante a operação. | MUST |
| RNF49 | ADRNF15 | A estrutura do robô deve permitir acesso aos principais componentes elétricos para manutenção entre as partidas. | MUST |
| RNF50 | ADTRNF19 | O chassi deve ser dotado de proteções sacáveis cobrindo rampas afiadas, quinas e pontas que só poderão ser removidas pelos operadores na arena após a permissão formal do juiz. | MUST |
| RNF51 | ADTRNF20 | O circuito de potência deve conter fusíveis dimensionados para o pico de corrente travada dos motores e ter isolamento térmico/mecânico na célula das baterias contra impactos diretos ou curtos-circuitos. | MUST |
| RNF52 | BSRN2-2,<br> ADRNF10,<br> ADTRNF01 | A massa total do robô, incluindo baterias, estruturas, fluidos e componentes, não pode exceder 3 kg antes da partida. | MUST |
| RNF53 | ADTRNF02 | A integridade construtiva deve garantir que, durante colisões e empurrões bruscos, a soma do peso de componentes involuntariamente soltos na arena não ultrapasse 10 g para evitar penalização instantânea. | MUST |
| RNF54 | ADTRNF05 | O dimensionamento das baterias deve assegurar a operação contínua do robô por no mínimo 5 minutos operando sob carga máxima (com motores e atuadores em travamento nominal). | MUST |
| RNF55 | ADTRNF07 | A montagem mecânica dos eixos de tração deve ser alinhada com tolerância precisa para evitar desvios involuntários em linha reta que levem o robô diretamente às paredes da arena. | MUST |
| RNF56 | ADTRNF08 | O projeto das rodas e materiais da banda de rodagem deve levar em conta o piso real do tablado, garantindo atrito suficiente sem prender em imperfeições do solo. | MUST |
| RNF57 | ADTRNF09 | Nenhuma peça, lâmina, garra ou componente do robô pode causar perfurações, riscos profundos ou danos à pintura e estrutura do anfiteatro. | MUST |
| RNF58 | ADTRNF10 | É estritamente vedado o uso de substâncias químicas, pós, sprays, chamas, armas de impacto (martelos, tambores rotativos) ou emissores de luz focada (como LEDs IR potentes) que visem inutilizar a eletrônica do oponente. | MUST |
| RNF59 | ADTRNF11 | O desenvolvimento deve obrigatoriamente seguir a metodologia em 3 fases descrita no fluxograma, garantindo que o congelamento do CAD ocorra em conjunto pelos líderes de Integração, Análise Estrutural, Dinâmica e Fabricação. | SHOULD |
| RNF60 | ADTRNF12 | A equipe deve fornecer a documentação contendo o código-fonte sob controle de versão, os diagramas funcionais do circuito elétrico e relatórios de testes práticos comprovando a leitura correta do sensor de borda, o start delay de 5 s e o comportamento seguro do sistema. | SHOULD |
| RNF61 | ADTRNF14 | A lógica de leitura de sensores e alteração dos estados do robô não deve utilizar funções de delay travantes durante o combate, permitindo interrupções imediatas ao detectar a borda da arena. | MUST |
| RNF62 | ADTRNF15 | O código-fonte deve ser gerenciado por meio de controle de versão em repositório (ex: GitHub/GitLab), com commits organizados que permitam rastrear a evolução das estratégias de combate. | SHOULD |
| RNF63 | ADTRNF16 | A equipe precisa fornecer um manual passo a passo indicando as bibliotecas, compiladores, versões da IDE e procedimentos necessários para gravar o código no microcontrolador. | SHOULD |
| RNF64 | ADTRNF17 | Devem ser entregues evidências e registros do código comprovando os testes de temporização de 5 s, comportamento diante de leituras inválidas de sensores e rotinas de prevenção de colisões. | MUST |
| RNF65 | ADTRNF21 | O robô pode acionar sistemas de otimização de aderência ao piso, como turbinas para efeito solo (vácuo) ou conjuntos magnéticos de neodímio, desde que operem integrados à alimentação elétrica do robô. | WON'T |
| RNF66 | BMRF03 | O sistema precisa isolar a leitura de sensores de alta latência para evitar atrasos na execução do laço principal. | SHOULD |

<center>

Fonte: A. Felipe; O. Rodrigo. 2026.

</center>

## Requisitos Must Have

<font size="3"><p style="text-align: center">**Tabela 4 - Requisitos Must Have** </p></font>

| ID | Rastreabilidade | Descrição |
| ------ | ------ | --- |
| RF01 | ADRF05 | O robô deve utilizar sensores ópticos (ex: TCRT5000) para detectar a linha branca do dojô. |
| RF02 | BMRF05 | O controlador de tração deve aplicar frenagem ativa no exato instante de detecção da linha branca. |
| RF03 | BSRF3-8 | O robô deve priorizar ações de prevenção de saída da arena sobre ações de ataque. |
| RF04 | ADRF06 | O software embarcado deve interpretar a leitura do sensor de linha para inverter a rotação dos motores imediatamente. |
| RF08 | BMRF02 | O microcontrolador deve processar dados do sensor ToF (Time-of-Flight) para mensurar distâncias exatas em longos alcances. |
| RF11 | BMRF21 | O circuito precisa identificar quedas abruptas de tensão para blindar sensores sensíveis contra panes lógicas temporárias. |
| RF12 | BSRF3-3,<br> BSRF1-2 | O robô deve movimentar-se para aumentar seu escopo de informações e procurar o inimigo quando esse não estiver sendo detectado. |
| RF13 | BSRF1-1,<br> BSRF3-1,<br> ADRF08,<br> ADTRF10 | O robô deve possuir sensores (Ex.: Ultrassônico HC-SR04 ou Óptico JS40F) para medir a distância, rastrear o oponente e detectar limites. |
| RF14 | BSRF2-1 | O software embarcado deverá executar autonomamente a sequência de inicialização, detecção de oponente, movimentação, detecção de limites e estratégia de combate. |
| RF15 | BSRF2-4,<br> BSRF3-4 | O robô deve avançar em direção ao inimigo quando ele for identificado. |
| RF16 | BSRF3-2,<br> BSRF3-7 | O robô deve identificar a posição relativa do inimigo durante a batalha. |
| RF17 | BSRF3-14 | O robô deve retornar à busca pelo inimigo após concluir uma ação de evasão da borda. |
| RF19 | ADRF02,<br> BSRF2-2,<br> BSRF3-11,<br> ADTRF01,<br> ADTRF09,<br> ADTRF12,<br> ADTRF13 | O software deve paralisar o sistema em "estado de espera" com um temporizador por exatos 5 ± 0,2 segundos antes de qualquer movimento. |
| RF20 | ADRF01 | O robô deve iniciar a contagem de tempo apenas após a ativação por um botão de largada manual. |
| RF21 | BSRF1-3,<br> BSRF2-3,<br> BSRF3-9 | O robô deve acionar automaticamente a descida da rampa frontal expansível apenas após o término da temporização obrigatória de 5 segundos. |
| RF22 | BSRF2-3 | O retorno da rampa à posição inicial (recolhida) ao final da partida será feito manualmente. |
| RF24 | BSRF1-7 | O robô deve empurrar o adversário, com a rampa, para derrubá-lo ou tombá-lo. |
| RF29 | BSRF3-10 | O robô deve controlar os LEDs de sinalização de acordo com o estado inicial da batalha. |
| RF30 | ADRF03,<br> ADTRF03,<br> ADTRF14 | O sistema eletrônico deve acionar um LED vermelho contínuo durante os 5 segundos de espera inicial. |
| RF32 | ADRF04,<br> ADTRF03,<br> ADTRF14 | O software deve desligar o LED vermelho e acionar um LED verde imediatamente após o término do delay de 5s. |
| RF33 | ADRF09,<br> ADTRF04,<br> ADTRF06,<br> BSRF3-13,<br> ADTRF15 | O robô deve possuir estados distintos para busca, ataque, empurrão, reposicionamento e fuga da borda. |
| RF35 | ADRF18 | Os atuadores devem receber potência simultânea com torque suficiente para empurrar no mínimo 3kg continuamente. |
| RF37 | ADRF23 | O painel de controle físico deve separar nitidamente o botão de *start* de um botão de *reset* global. |
| RF38 | BSRF3-12 | O robô deve ajustar a atuação dos motores conforme o estado atual de combate. |
| RF41 | ADTRF11 | A arquitetura elétrica deve contar com um kill switch (chave mecânica de segurança) de acionamento direto, desprovido de dependência de software, posicionado de forma visível e acessível no exterior do chassi para corte total da energia. |
| RF42 | ADTRF18 | O software deve incluir uma rotina de controle nos motores (como um controlador PID simples) para corrigir desvios no alinhamento e garantir movimentação retilínea. |
| RF44 | ADRF07 | O sistema de controle (Ponte H) deve inverter a polaridade da corrente entregue aos motores (frente/ré). |
| RF47 | ADRF13 | O circuito de potência deve interromper instantaneamente a corrente dos motores ao acionamento da chave geral. |
| RF49 | ADRF12,<br> ADTRF16 | O sistema deve possuir filtro via software (debounce ou média móvel) contra falsos positivos nos sensores. |
| RF51 | ADRF19 | O sistema deve permitir a calibração prévia dos limiares de luz dos sensores de refletância no próprio código ou em botões auxiliares. |
| RF54 | ADRF22 | O software embarcado deve gravar registros operacionais básicos (ex: interrupções acionadas) em memória EEPROM. |
| RF56 | BMRF09 | O código precisa impedir qualquer comportamento de "giro infinito" no mesmo eixo por meio de lógica condicional. |
| RF61 | BMRF12 | O robô deve acionar módulos transmissores de telemetria de maneira restrita aos treinos para ajuste de parâmetros. |
| RF66 | ADTRF05,<br> BSRN2-17,<br> ADRNF01 | O sistema não pode depender ou aceitar qualquer tipo de comunicação sem fio (Wi-Fi, Bluetooth, RF) ou por cabo durante a disputa. |
| RNF01 | BSRN1-1,<br> BSRN3-1,<br> BSRN3-4,<br> ADTRNF13 | O sistema deve processar novas leituras dos sensores e atualizar suas decisões em intervalos de até **100 ms**, mantendo a atualização da posição do oponente em pelo menos **10 Hz** quando detectado. |
| RNF03 | BSRN1-3,<br> BSRN3-6 | O software deve respeitar a capacidade de memória do microcontrolador e manter pelo menos **20% da memória RAM disponível** durante a execução normal. |
| RNF04 | BSRN1-4 | A linguagem e as tecnologias utilizadas no firmware devem ser compatíveis com o microcontrolador, os atuadores e demais componentes utilizados pelo robô. |
| RNF05 | BSRN2-1,<br> ADRNF11,<br> ADTRNF18,<br> ADTRNF06 | O robô, incluindo seus mecanismos recolhidos, deve permanecer dentro de uma base máxima de **20 × 20 cm** no início da partida. |
| RNF06 | BMRF25 | A central lógica deve executar a transição de estado "Ocioso" para "Ataque Total" em fração inferior a 15 milissegundos. |
| RNF07 | BSRN2-3 | O sistema de direção deve suportar os esforços mecânicos decorrentes de impactos, acelerações e manobras bruscas durante a batalha. |
| RNF08 | BSRN2-4 | O chassi deve manter o alinhamento dos eixos de tração de modo a evitar desvios involuntários durante deslocamentos retilíneos. |
| RNF09 | BSRN2-5,<br> ADRNF12 | A estrutura do robô deve resistir aos impactos da batalha sem deformações permanentes que comprometam sua operação e sem desprendimento significativo de componentes. |
| RNF10 | BSRN2-6 | A geometria da rampa deve evitar obstruções significativas no campo de visão dos sensores frontais, tanto recolhida quanto expandida. |
| RNF11 | BSRN2-7 | A rampa deve possuir geometria capaz de elevar o eixo de tração frontal do oponente durante um confronto. |
| RNF12 | BSRN2-8 | O chassi deve ser construído utilizando ligas metálicas, como alumínio ou aço. |
| RNF13 | BSRN2-9 | Os componentes eletrônicos internos devem possuir mecanismos adequados de fixação e organização, podendo utilizar suportes confeccionados por impressão 3D. |
| RNF14 | BSRN2-10 | O robô deve utilizar quatro rodas motrizes, permitindo rotações rápidas em torno de seu eixo central. |
| RNF15 | BSRN2-11,<br> ADRNF08 | O sistema de alimentação deve fornecer autonomia contínua mínima de **5 minutos** sob condições de carga elevada. |
| RNF16 | BSRN2-12,<br> ADRNF02,<br> ADTRNF03 | As conexões elétricas devem utilizar soluções definitivas, como PCBs e conexões soldadas, não sendo permitido o uso de protoboards ou fiação solta. |
| RNF17 | BSRN2-13,<br> BMRNF07,<br> ADTRFN20 | O circuito de potência deve suportar a corrente de operação e de travamento dos motores, tolerando a corrente de stall por pelo menos **3 segundos** sem sofrer danos térmicos. |
| RNF18 | BSRN2-14 | O sistema sensorial frontal deve utilizar aproximadamente **7 sensores** (3 sensores frontais, 2-4 laterais e 2-4 inferiores), posicionados de forma a proporcionar cobertura adequada da região frontal do robô. |
| RNF21 | BMRF26 | Dois sensores ultrassônicos devem apresentar configuração paralela com ligeiro ângulo convergente para centralizar o alvo no ataque. |
| RNF22 | BSRN3-2 | O sistema deve iniciar uma ação de recuo em até **150 ms** após detectar o limite da arena. |
| RNF23 | BSRN3-5 | O processamento relacionado à detecção dos limites da arena deve possuir prioridade superior aos processos de busca e ataque. |
| RNF25 | BSRN3-8,<br> ADRNF13 | A inicialização dos subsistemas essenciais deve ser concluída em até **1 segundo** após o acionamento do robô. |
| RNF26 | BSRN3-10,<br> BMRNF09,<br> ADRNF16 | O software deve possuir arquitetura modular, separando sensoriamento, tomada de decisão, atuação e acesso ao hardware, de modo que modificações em um módulo tenham impacto mínimo sobre os demais. |
| RNF27 | BSRN3-11 | O temporizador dos **5 segundos iniciais** da batalha deve apresentar variação máxima de **±100 ms**. |
| RNF28 | BSRN3-12 | Falhas em processos secundários não devem interromper os processos essenciais de detecção de borda e controle dos motores. |
| RNF29 | BMRNF01 | A PCB customizada deve possuir dimensões máximas de **5 × 5 cm**. |
| RNF30 | BMRNF03 | A lâmina frontal de ataque deve ser construída preferencialmente em peça única, sem emendas ou pontos estruturais frágeis. |
| RNF31 | BMRNF04 | A rampa frontal deve possuir inclinação ajustada de modo a manter contato adequado com o piso da arena sem provocar o levantamento do próprio robô. |
| RNF32 | BMRNF05,<br> ADRNF18 | As rodas motrizes devem utilizar revestimento com elevado coeficiente de atrito para maximizar a tração sobre a arena. |
| RNF33 | BMRNF06 | O projeto elétrico e mecânico deve ser compatível com os motores selecionados para o sistema de locomoção. |
| RNF34 | BMRNF08 | As baterias devem suportar taxa de descarga contínua compatível com os motores, considerando como referência capacidade superior a **30C**. |
| RNF36 | BMRNF11 | Os suportes dos sensores devem permitir posicionamento que amplie a cobertura de detecção ao redor do robô. |
| RNF37 | BMRNF12 | O layout da PCB deve manter separação adequada entre trilhas de potência e trilhas de sinais lógicos, reduzindo interferências elétricas. |
| RNF38 | BMRNF13,<br> ADRNF17 | A distribuição de massa deve manter o centro de gravidade baixo e favorecer a região próxima ao eixo dianteiro de tração, aumentando a estabilidade contra capotamentos. |
| RNF39 | BMRNF14 | A estrutura deve permitir a montagem dos mecanismos de ataque definidos sem violar a dimensão inicial máxima de **20 × 20 cm**. |
| RNF44 | ADRNF03,<br> ADTRNF04 | As conexões sujeitas a esforços mecânicos devem utilizar terminais firmes, como XT60, JST ou bornes parafusados. |
| RNF45 | ADRNF04 | O microcontrolador selecionado deve possuir capacidade de processamento compatível com os requisitos temporais do sistema, considerando frequência superior a **16 MHz** como referência. |
| RNF46 | ADRNF06 | O circuito de potência deve possuir proteção contra sobrecorrente entre a bateria e os atuadores, utilizando fusível, Poly-switch ou solução equivalente. |
| RNF47 | ADRNF07 | O robô não deve utilizar dispositivos destinados a interferir ou ofuscar deliberadamente os sensores do adversário. |
| RNF48 | ADRNF09 | A bateria deve possuir isolamento e fixação adequados para reduzir riscos decorrentes de impactos e aquecimento durante a operação. |
| RNF49 | ADRNF15 | A estrutura do robô deve permitir acesso aos principais componentes elétricos para manutenção entre as partidas. |
| RNF50 | ADTRNF19 | O chassi deve ser dotado de proteções sacáveis cobrindo rampas afiadas, quinas e pontas que só poderão ser removidas pelos operadores na arena após a permissão formal do juiz. |
| RNF51 | ADTRNF20 | O circuito de potência deve conter fusíveis dimensionados para o pico de corrente travada dos motores e ter isolamento térmico/mecânico na célula das baterias contra impactos diretos ou curtos-circuitos. |
| RNF52 | BSRN2-2,<br> ADRNF10,<br> ADTRNF01 | A massa total do robô, incluindo baterias, estruturas, fluidos e componentes, não pode exceder 3 kg antes da partida. |
| RNF53 | ADTRNF02 | A integridade construtiva deve garantir que, durante colisões e empurrões bruscos, a soma do peso de componentes involuntariamente soltos na arena não ultrapasse 10 g para evitar penalização instantânea. |
| RNF54 | ADTRNF05 | O dimensionamento das baterias deve assegurar a operação contínua do robô por no mínimo 5 minutos operando sob carga máxima (com motores e atuadores em travamento nominal). |
| RNF55 | ADTRNF07 | A montagem mecânica dos eixos de tração deve ser alinhada com tolerância precisa para evitar desvios involuntários em linha reta que levem o robô diretamente às paredes da arena. |
| RNF56 | ADTRNF08 | O projeto das rodas e materiais da banda de rodagem deve levar em conta o piso real do tablado, garantindo atrito suficiente sem prender em imperfeições do solo. |
| RNF57 | ADTRNF09 | Nenhuma peça, lâmina, garra ou componente do robô pode causar perfurações, riscos profundos ou danos à pintura e estrutura do anfiteatro. |
| RNF58 | ADTRNF10 | É estritamente vedado o uso de substâncias químicas, pós, sprays, chamas, armas de impacto (martelos, tambores rotativos) ou emissores de luz focada (como LEDs IR potentes) que visem inutilizar a eletrônica do oponente. |
| RNF61 | ADTRNF14 | A lógica de leitura de sensores e alteração dos estados do robô não deve utilizar funções de delay travantes durante o combate, permitindo interrupções imediatas ao detectar a borda da arena. |
| RNF64 | ADTRNF17 | Devem ser entregues evidências e registros do código comprovando os testes de temporização de 5 s, comportamento diante de leituras inválidas de sensores e rotinas de prevenção de colisões. |

<center>

Fonte: A. Felipe; O. Rodrigo; R. Brunna. 2026.

</center>

## Requisitos Should Have

<font size="3"><p style="text-align: center">**Tabela 5 - Requisitos Should Have** </p></font>

| ID | Rastreabilidade | Descrição |
| ------ | ------ | --- |
| RF05 | ADRF11 | O microcontrolador deve converter os tempos de resposta do sensor ultrassônico em distância. |
| RF06 | ADRF17 | O software embarcado deve ter uma rotina de busca (ex: giro constante) em caso de falha de detecção no sensor central. |
| RF09 | BMRF07 | O sistema de controle deve calcular a velocidade relativa do alvo cruzado pelos sensores oblíquos. |
| RF10 | BMRF14 | O sistema deve fundir a leitura espacial (Sensor Fusion) de múltiplos sensores cruzados para rastrear alvos velozes. |
| RF18 | BMRF04,<br> BSRF3-5 | A lógica do robô deve ativar um protocolo de recuo ao identificar a borda e o oponente na mesma direção. |
| RF23 | BSRF1-5,<br> BSRF1-4 | O sistema do robô deve ser capaz de identificar que está sendo empurrado e reagir com mecanismos de defesa para evitar ser jogado para fora do limite do campo de batalha. |
| RF28 | BSRF3-6 | O robô deve reposicionar-se quando detectar um ataque vindo pelas laterais ou pela traseira. |
| RF36 | ADRF14 | A programação deve travar a máquina de estados após um reset de queda de energia momentânea. |
| RF45 | ADRF15 | O circuito elétrico deve dispor de um módulo Step-Up (ex: XL6009) para elevar a tensão enviada aos motores, se necessário. |
| RF46 | ADRF10,<br> ADTRF13 | O software deve implementar o controle PWM (Pulse Width Modulation) para variar a velocidade dos motores nas curvas. |
| RF57 | BMRF08 | A programação deve acionar um giro forçado em baixa velocidade se o sensor lateral detectar o oponente dentro de uma certa distância. |
| RF58 | BMRF13 | A lógica autônoma deve executar manobras em arco em vez de paradas com giros de 90 graus secos. |
| RF59 | BMRF16 | O microcontrolador deve disparar um padrão de busca em polígono (avanço e giro) após varreduras circulares infrutíferas. |
| RF63 | BMRF19 | O software precisará modular a curva de aceleração de forma gradativa para anular o risco de "empinada" frontal. |
| RNF19 | BSRN2-15 | O software de controle deve possuir uma máquina de estados claramente definida. |
| RNF20 | BSRN2-16,<br> BSRN3-9,<br> ADTRF07 | O sistema deve detectar a indisponibilidade ou leitura inválida de sensores essenciais em até **1 segundo** e possuir tratamento adequado para essas falhas. |
| RNF24 | BSRN3-7 | O software deve operar continuamente por pelo menos **5 minutos**, sem reinicializações ou travamentos. |
| RNF40 | BMRNF15,<br> ADRNF05 | O código-fonte deve ser mantido em repositório de controle de versão online e possuir documentação técnica suficiente para permitir entendimento e colaboração no projeto. |
| RNF41 | BMRNF16 | O contorno externo do robô deve evitar saliências e elementos decorativos que possam facilitar o encaixe da rampa do adversário. |
| RNF43 | BMRNF18 | Os arquivos de modelagem CAD devem ser armazenados em plataforma online que permita acesso e continuidade do projeto pela equipe. |
| RNF59 | ADTRNF11 | O desenvolvimento deve obrigatoriamente seguir a metodologia em 3 fases descrita no fluxograma, garantindo que o congelamento do CAD ocorra em conjunto pelos líderes de Integração, Análise Estrutural, Dinâmica e Fabricação. |
| RNF60 | ADTRNF12 | A equipe deve fornecer a documentação contendo o código-fonte sob controle de versão, os diagramas funcionais do circuito elétrico e relatórios de testes práticos comprovando a leitura correta do sensor de borda, o start delay de 5 s e o comportamento seguro do sistema. |
| RNF62 | ADTRNF15 | O código-fonte deve ser gerenciado por meio de controle de versão em repositório (ex: GitHub/GitLab), com commits organizados que permitam rastrear a evolução das estratégias de combate. |
| RNF63 | ADTRNF16 | A equipe precisa fornecer um manual passo a passo indicando as bibliotecas, compiladores, versões da IDE e procedimentos necessários para gravar o código no microcontrolador. |
| RNF66 | BMRF03 | O sistema precisa isolar a leitura de sensores de alta latência para evitar atrasos na execução do laço principal. |

<center>

Fonte: A. Felipe; O. Rodrigo; R. Brunna. 2026.

</center>

## Requisitos Could Have

<font size="3"><p style="text-align: center">**Tabela 6 - Requisitos Could Have** </p></font>

| ID | Rastreabilidade | Descrição |
| ------ | ------ | --- |
| RF07 | BMRF22 | O sistema ativará um protocolo de evasão ao computar avarias no sensor frontal durante a colisão. |
| RF26 | BSRF1-8 | O sistema deve detectar situações em que a rampa não desça e executar medidas de segurança previamente definidas. |
| RF27 | BMRF24 | O algoritmo base deve registrar as falhas de aderência dos pneus para alertar o operador ao término do round. |
| RF39 | ADRF20 | A lógica de controle deve registrar a última posição conhecida do oponente em variáveis de estado. |
| RF52 | ADRF21 | O circuito deve aferir a tensão da bateria e acionar alertas visuais caso a carga atinja níveis críticos. |
| RF53 | BMRF18 | A programação deve compensar a perda de tensão da bateria via multiplicação interna no valor base do PWM. |
| RF65 | ADTRF02 | Qualquer ativação de motor antes de 5 ± 0,2 segundos deve ser travada via firmware. |
| RNF02 | BSRN1-2,<br> BSRN3-3 | O sistema deve detectar falhas na descida da rampa em até **1 segundo** após seu acionamento. |
| RNF42 | BMRNF17,<br> ADRNF14 | O circuito eletrônico deve utilizar mecanismos de proteção contra ruído elétrico e EMI, como capacitores de desacoplamento ou optoacopladores. |

<center>

Fonte: A. Felipe; O. Rodrigo; R. Brunna. 2026.

</center>

## Requisitos Won't Have

<font size="3"><p style="text-align: center">**Tabela 7 - Requisitos Won't Have** </p></font>

| ID | Rastreabilidade | Descrição |
| ------ | ------ | --- |
| RF25 | BSRF1-6 | O robô deve assumir estratégias diferentes para lidar com diferentes situações. |
| RF31 | ADTRF19 | Caso sejam utilizados sistemas de sucção por bomba de vácuo, o código deve prever o acionamento sincronizado desses atuadores junto com o estado de combate ou de ataque. |
| RF34 | BMRF01 | O robô deve comutar entre rotinas de combate a partir da leitura de chaves seletoras antes do início da partida. |
| RF40 | BMRF15 | A máquina de estados deve prever rotinas fáceis de calibrar na arena via Monitor Serial para teste de contraste de luz. |
| RF43 | BMRF23 | A arquitetura lógica exporá portas para conexão fácil de receptores de Rádio Controle (RC) para testes motores puros. |
| RF48 | BMRF11 | O sistema eletrônico deve utilizar controladores ESC para a operação de motores *Brushless*. |
| RF50 | ADRF16 | O robô deve acionar o módulo de aumento de aderência (bomba de vácuo, se houver) apenas via software após o tempo de espera. |
| RF55 | BMRF06 | O software embarcado deve interpretar dados de uma Unidade Inercial (IMU) para avaliar derrapagens. |
| RF60 | BMRF10 | O robô deve possuir lógica de ataque bidirecional em espelho para aproveitar a presença de rampas em ambas as extremidades. |
| RF62 | BMRF17 | O sistema acionará eletroímãs dinâmicos na base para elevar a força normal ao pressentir contato direto iminente. |
| RF64 | BMRF20 | O software embarcado deve reportar via Monitor Serial os valores exatos de resposta (Ping) durante a calibração de bancada. |
| RF67 | ADTRF08,<br> ADTRF17 | Caso ocorra queda de tensão, reinicialização acidental do microcontrolador ou restauração de energia, o robô deve entrar obrigatoriamente em estado de bloqueio e não poderá acionar os motores até que seja dado um novo comando manual de ativação. |
| RNF35 | BMRNF10 | O chassi deve permitir, caso adotada essa solução, a instalação segura de ímãs de neodímio em sua base. |
| RNF65 | ADTRNF21 | O robô pode acionar sistemas de otimização de aderência ao piso, como turbinas para efeito solo (vácuo) ou conjuntos magnéticos de neodímio, desde que operem integrados à alimentação elétrica do robô. |

<center>

Fonte: A. Felipe; O. Rodrigo; R. Brunna. 2026.

</center>

## Bibliografia

> International Institute of Business Analysis. (2009). *A Guide to the Business Analysis Body of Knowledge (2 ed.)*. ISBN 978-0-9811292-1-1.

> Wiegers, Karl Eugene (2013). Software Requirements, 3nd Edition. Disponível em https://www.booksfree.org/wp-content/uploads/2022/03/Software_Requirements_3rd_Edition_compressed.pdf. Acesso em: 31 de julho.

> Software & Systems Requirements Engineering: In Practice - Brian Berenbach, Daniel Paulish, Juergen Kazmeier, Arnold Rudorfer



## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 05/09/2026 | Criação da estrutura inicial e preenchimento da tabela | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | Brunna Louise Martins Rocha |
| 1.1 | 05/09/2026 | Atualizando tabela de requisitos e adicionando tabela de participantes | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | Brunna Louise Martins Rocha | 
| 1.2 | 06/09/2026 | Criação das tabelas de compilação por categoria MoSCoW (Must, Should, Could, Won't) | Brunna Louise Martins Rocha | [Maria Barbosa](https://gitlab.com/m4dud01) e [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) |
| 1.3 | 13/09/2026 | Correções nos requisitos | [Maria Barbosa](https://gitlab.com/m4dud01) e [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) | |