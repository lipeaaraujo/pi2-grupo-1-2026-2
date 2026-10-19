---
title: Relatório - PC2
toc_depth: 5
---

# Relatório - Ponto de Controle 2
<div style="text-align: center">
<p class="vvlarge"><b>Universidade de Brasília - UnB</b></p>

<p class="vlarge"><b>Faculdade de Ciências e Tecnologia - FCTE</b></p>

<br>

<p class="large"><b>PI2 2026/2 - Grupo 1</b></p>

<p class="large"><b>Bumblebee - Robô de Sumô</b></p>

<br><br>

<p class="vlarge"><b>Brasília, DF</b></p>

<p class="vlarge"><b>2026</b></p>
 
</div>

## Sumário  {#sumário}


1. [Introdução](#introducao)
    1. [Detalhamento do problema](#detalhamento-do-problema)

    2. [Levantamento de normas técnicas relacionadas ao problema](#normas-tecnicas)

    3. [Identificação de solução comerciais](#solucoes-comerciais)

    4. [Objetivo geral do projeto](#objetivo-geral)

    5. [Objetivo específicos do projeto](#objetivos-especificos)

2. [Concepção e detalhamento da solução](#concepcao-e-detalhamento)

    1. [Requisitos funcionais e não funcionais](#requisitos)

    2. [Arquitetura geral da solução](#arquitetura-geral)

        1. [Arquitetura do subsistema de Transmissão](#arquitetura-transmissao)

        2. [Arquitetura do subsistema pneu-motor](#arquitetura-pneu-motor)

        3. [Arquitetura do subsistema Chassi e rampa.](#arquitetura-chassi-rampa)

		4. [Arquitetura do subsistema de Eletroenergia](#arquitetura-eletroenergia)

		5. [Arquitetura do *Software*](#arquitetura-do-software)

3. [Termo de abertura do projeto](#tap)

	1. [Organização da equipe](#organização-da-equipe)

	2. [Repositórios](#repositorios)

	3. [EAP (Estrutura Analítica de Projeto) Geral do Projeto](#eap)

	4. [Definição de atividades e cronograma de execução](#cronograma)

	5. [Levantamento de riscos](#levantamento-de-riscos)

	6. [Financeiro](#financeiro)
		1. [Orçamento estimativo](#orcamento-estimativo)

		2. [Gastos](#gastos)

		2. [Plano de restituição](#restituicao)

4. [Projeto e construção de subsistemas da solução proposta](#projeto-e-construcao)

	1. [Projeto do subsistema de Eletroenergia](#projeto-eletroenergia)

		1. [Bateria, Motores e Drivers (Pontes H)](#bateria-motores-e-drivers)

		2. [Capacitores e Fusível](#capacitores-e-fusivel)

		3. [Mapeamento de pinos do microcontrolador](#mapeamento-de-pinos-do-microcontrolador)

5. [Apêndice 01 – Desenhos Técnicos](#append-01)

	1. [Relatório técnico](#relatorio-cad)

	2. [Vista ortográfica](#vista-ortografica)

	3. [Vista planificada](#vista-planificada)

6. [Apêndice 02 – Diagramas elétricos e eletrônicos](#append-02)

7. [Apêndice 03 – Documentação de Software](#append-03)

	1. [Inovação](#inovacao)

	2. [Diagramas](#diagramas)

8. [Apêndice 04 – Autoavaliação dos integrantes](#append-04)

	1. [PC1](#autoavaliacao-pc1)

	2. [PC2](#autoavaliacao-pc2)

09. [Referências Bibliográficas](#referencias-bibliograficas)

10. [Anexo 01 – Catálogo de componentes utilizados no projeto](#annex-01)

## 1. Introdução {#introducao}

O trabalho descrito a seguir visa, principalmente, atender à ementa da disciplina, que comenta em “*Consolidar, em projetos práticos, os conhecimentos adquiridos nas disciplinas dos cursos de engenharia da Faculdade de Ciências e Tecnologias em Engenharia (**FCTE-UnB**): Automotiva, Eletrônica, Energia, Aeroespacial e Software, a fim de solucionar um problema da vida real definido pelos estudantes e professores orientadores da disciplina*”\[[1](#referencias-bibliograficas)\].  

Para atender ao objetivo, foi sugerido o trabalho de montagem e competição de um robô lutador de sumô como tema principal pelos professores, trabalho o qual integra as engenharias da Faculdade de Ciências e Tecnologia (**FCTE**) em três grupos: estrutura, eletroenergia e *Software*.

A competição de robôs de sumô consiste em uma partida seguindo as regras básicas de sumô entre humanos, 2 robôs se enfrentam en um ringue (*dohyo*) com o objetivo de forçar o oponente para fora do dohyo, barrado o uso de armas e instrumentos que possam causar danos ao robô adversário ou ao dohyo [[8](#referencias-bibliograficas)].


### 1.1 Detalhamento do problema {#detalhamento-do-problema}

O desenvolvimento deste trabalho consiste no processo de planejamento, desenho, montagem e implementação de uma plataforma autônoma de **Sumô** **de Robôs**. Para isso, devem ser seguidas as seguintes regras gerais:

* **Massa total**: A massa total do robô no início da partida deve ser estritamente menor ou igual a 3,0 kg (3000 g).  
* **Geometria da partida**: No momento da largada, o robô deve caber completamente dentro de uma área de 20 cm (largura) × 20 cm (comprimento). A altura do robô é ilimitada.  
* **Mecanismos de expansão**: É permitida a expansão geométrica do robô após o início da partida. Contudo, o robô não pode se separar fisicamente em múltiplas partes operacionais. Se houver desprendimento involuntário de peças cuja soma das massas supere 10 g, o robô sofrerá penalização imediata.  
* **Proteção de quinas**: Todas as quinas afiadas, pontas ou rampas de ataque devem permanecer protegidas até a autorização do juiz para a preparação da partida\[[2](#referencias-bibliograficas)\],

Além de diversas regras específicas detalhadas nas regras do robô \[[2](#referencias-bibliograficas)\] e trabalhadas ao longo do projeto.


### 1.2 Levantamento de normas técnicas relacionadas ao problema {#normas-tecnicas}

Nenhuma norma técnica foi levantada em relação ao problema. Para a elaboração do projeto sobre restrições, foi seguido o documento de regras do robô\[[2](#referencias-bibliograficas)\], e adicionados requisitos referentes à segurança dos participantes.

### 1.3 Identificação de solução comerciais  {#solucoes-comerciais}

Foram efetuadas diversas pesquisas para inspiração quanto à elaboração do robô. Os casos principais pesquisados e levantados para implementar como benchmarking para a decisão de estratégias e construção foram:

1) **Caso 1**: Construção do Robô Nano\[[3](#referencias-bibliograficas)\], como referência para elaboração da rampa;

2) **Caso 2**: Kits comerciais de robô JSumo, em especial *Black Magic Mini Sumo Robot*\[[4](#referencias-bibliograficas)\], como referência para a melhor elaboração da estrutura possível;

3) **Caso 3**: Competição de luta de robôs sumô\[[5](#referencias-bibliograficas)\], como referência para a eficiência necessária de um robô de competição, assim como estratégias escolhidas.

> A partir da escolha dos casos, foram levantadas faixas de preço para escolha de motores e sensores relativos aos implementados nas soluções já existentes. A imagem a seguir detalha uma faixa de preço entre Inferior, Médio e Superior relativo aos motores apresentados pelas soluções.

    
![Quadro 1](../assets/imagens_relatorio/image2.png){: .center}
/// caption | <
**Figura 1**: Detalhamento no quadro das faixas de preço.
/// 
/// caption
Fonte: Elaborado pelos autores em 04/09/2026. 
///   

### 1.4 Objetivo geral do projeto  {#objetivo-geral}

O objetivo do projeto é, primeiramente, comprir com a ementa da disciplina, ao integrar todos os membros de engenharias diferentes em um projeto robô lutador de sumô, de forma que o trabalho seja constante durante e fora o período de aulas. O resultado esperado disto é um robô de sumô capaz de competir contra outros robôs e vencer.

### 1.5 Objetivos específicos do projeto {#objetivos-especificos}

Os objetivos específicos do projeto foram delineados da seguinte forma:

1) Desenvolver um robô que consiga competir, ou seja, seja estruturado e constituído com componentes sólidos que já se provaram em modelos anteriores e contenha uma estratégia eficiente;  
2) Seguir uma faixa de preço moderada, mas assegurando qualidade de forma que atenda ao objetivo **1**;  
3) Pensar em uma estrutura que contenha um mecanismo de expansão interessante e inovador, comentado nas aulas e nas especificações do robô\[[2](#referencias-bibliograficas)\];    
4) Promover a integração entre os grupos de forma concisa e pontual.

## 2. Concepção e detalhamento da solução  {#concepcao-e-detalhamento}

### 2.1 Requisitos funcionais e não funcionais {#requisitos}

> Páginas principais: [Software > Elicitação de requisitos > Junção de Requisitos](../Elicitacao/juncao-requisitos.md) e <br> [Software > Priorização de Requisitos](../Elicitacao/priorizacao.md)

Os requisitos foram desenvolvidos de forma que contemplassem o quê havia sido solicitado pelos professores da disciplina em termos de regras do robô\[[2](#referencias-bibliograficas)\], as decisões de projeto tomadas pelo grupo, a completude das perspectivas do robô (visão geral dos subsistemas) e o ciclo de vida de seu desenvolvimento, incluindo planejamento, consolidação, testes e integração. 

Seguindo os princípios sugeridos pelo *Project Management Body of Knowledge* (PMBOK), os requisitos passaram por um ciclo de vida de\[[6](#referencias-bibliograficas)\]:

1) Elicitação a partir de [*brainstorming*](../Elicitacao/brainstorm/README.md),  
2) Análise de documentação: [1](../Elicitacao/analise-documentos.md) e [2](../Elicitacao/analise-documentos-e-tarefas.md),  
3) [*Benchmarking*](../Elicitacao/benchmarking.md),  
4) [Junção de requisitos](../Elicitacao/juncao-requisitos.md),  
5) [Priorização](../Elicitacao/priorizacao.md).

A tabela 1, a seguir, detalha os requisitos funcionais elicitados, revisados e priorizados para o robô lutador de sumô, e priorizados com a metodologia MoSCoW.


| Requisito  | Descrição  | Priorização |
| ----- | ----- | :---: |
| RF01 | O robô deve utilizar sensores ópticos (ex: TCRT5000) para detectar a linha branca do dojô. |  MUST |
| RF02 | O controlador de tração deve aplicar frenagem ativa no exato instante de detecção da linha branca. |  MUST |
| RF03 | O robô deve priorizar ações de prevenção de saída da arena sobre ações de ataque. |  MUST |
| RF04 | O *software* embarcado deve interpretar a leitura do sensor de linha para inverter a rotação dos motores imediatamente. |  MUST |
| RF05 | O microcontrolador deve converter os tempos de resposta do sensor ultrassônico em distância. |  SHOULD |
| RF06 | O *software* embarcado deve ter uma rotina de busca (ex: giro constante) em caso de falha de detecção no sensor central. |  SHOULD  |
| RF07 | O sistema ativará um protocolo de evasão ao computar avarias no sensor frontal durante a colisão. |  COULD |
| RF08 | O microcontrolador deve processar dados do sensor ToF (Time-of-Flight) para mensurar distâncias exatas em longos alcances. |  MUST |
| RF09 | O sistema de controle deve calcular a velocidade relativa do alvo cruzado pelos sensores oblíquos. |  SHOULD  |
| RF10 | O sistema deve fundir a leitura espacial (Sensor Fusion) de múltiplos sensores cruzados para rastrear alvos velozes. |  SHOULD  |
| RF11 | O circuito precisa identificar quedas abruptas de tensão para blindar sensores sensíveis contra panes lógicas temporárias. |  MUST |
| RF12 | O robô deve movimentar-se para aumentar seu escopo de informações e procurar o inimigo quando esse não estiver sendo detectado. |  MUST |
| RF13 | O robô deve possuir sensores (Ex.: Ultrassônico HC-SR04 ou Óptico JS40F) para medir a distância, rastrear o oponente e detectar limites. |  MUST |
| RF14 | O *software* embarcado deverá executar autonomamente a sequência de inicialização, detecção de oponente, movimentação, detecção de limites e estratégia de combate. |  MUST |
| RF15 | O robô deve avançar em direção ao inimigo quando ele for identificado. |  MUST |
| RF16 | O robô deve identificar a posição relativa do inimigo durante a batalha. |  MUST |
| RF17 | O robô deve retornar à busca pelo inimigo após concluir uma ação de evasão da borda. |  MUST |
| RF18 | A lógica do robô deve ativar um protocolo de recuo ao identificar a borda e o oponente na mesma direção. |  SHOULD |
| RF19 | O *software* deve paralisar o sistema em "estado de espera" com um temporizador por exatos 5 ± 0,2 segundos antes de qualquer movimento. |  MUST |
| RF20 | O robô deve iniciar a contagem de tempo apenas após a ativação por um botão de largada manual. |  MUST |
| RF21 | O robô deve acionar automaticamente a descida da rampa frontal expansível apenas após o término da temporização obrigatória de 5 segundos. |  MUST |
| RF22 | O retorno da rampa à posição inicial (recolhida) ao final da partida será feito manualmente. |  MUST |
| RF23 | O sistema do robô deve ser capaz de identificar que está sendo empurrado e reagir com mecanismos de defesa para evitar ser jogado para fora do limite do campo de batalha. |  SHOULD |
| RF24 | O robô deve empurrar o adversário, com a rampa, para derrubá-lo ou tombá-lo. |  MUST |
| RF25 | O robô deve assumir estratégias diferentes para lidar com diferentes situações. |  WON’T |
| RF26 | O sistema deve detectar situações em que a rampa não desça e executar medidas de segurança previamente definidas. |  COULD |
| RF27 | O algoritmo base deve registrar as falhas de aderência dos pneus para alertar o operador ao término do round. |  COULD |
| RF28 | O robô deve reposicionar-se quando detectar um ataque vindo pelas laterais ou pela traseira. |  SHOULD |
| RF29 | O robô deve controlar os LEDs de sinalização de acordo com o estado inicial da batalha. |  MUST |
| RF30 | O sistema eletrônico deve acionar um LED vermelho contínuo durante os 5 segundos de espera inicial. |  MUST |
| RF31 | O código deve prever o acionamento sincronizado aos sistemas de sucção por bomba de vácuo junto com o estado de combate ou de ataque. |  WON’T |
| RF32 | O *software* deve desligar o LED vermelho e acionar um LED verde imediatamente após o término do delay de 5s. |  MUST |
| RF33 | O robô deve possuir estados distintos para busca, ataque, empurrão, reposicionamento e fuga da borda. |  MUST |
| RF34 | O robô deve comutar entre rotinas de combate a partir da leitura de chaves seletoras antes do início da partida. |  WON’T |
| RF35 | Os atuadores devem receber potência simultânea com torque suficiente para empurrar no mínimo 3kg continuamente. |  MUST |
| RF36 | A programação deve travar a máquina de estados após um reset de queda de energia momentânea. |  SHOULD |
| RF37 | O painel de controle físico deve separar nitidamente o botão de *start* de um botão de *reset* global. |  MUST |
| RF38 | O robô deve ajustar a atuação dos motores conforme o estado atual de combate. |  MUST |
| RF39 | A lógica de controle deve registrar a última posição conhecida do oponente em variáveis de estado. |  COULD |
| RF40 | A máquina de estados deve prever rotinas fáceis de calibrar na arena via Monitor Serial para teste de contraste de luz. |  WON’T |
| RF41 | A arquitetura elétrica deve contar com um kill switch (chave mecânica de segurança) de acionamento direto, desprovido de dependência de *software*, posicionado de forma visível e acessível no exterior do chassi para corte total da energia. |  MUST |
| RF42 | O *software* deve incluir uma rotina de controle nos motores (como um controlador PID simples) para corrigir desvios no alinhamento e garantir movimentação retilínea. |  MUST |
| RF43 | A arquitetura lógica exporá portas para conexão fácil de receptores de Rádio Controle (RC) para testes motores puros. |  WON’T |
| RF44 | O sistema de controle (Ponte H) deve inverter a polaridade da corrente entregue aos motores (frente/ré). |  MUST |
| RF45 | O circuito elétrico deve dispor de um módulo Step-Up (ex: XL6009) para elevar a tensão enviada aos motores. |  SHOULD |
| RF46 | O *software* deve implementar o controle PWM (Pulse Width Modulation) para variar a velocidade dos motores nas curvas. |  SHOULD |
| RF47 | O circuito de potência deve interromper instantaneamente a corrente dos motores ao acionamento da chave geral. |  MUST |
| RF48 | O sistema eletrônico deve utilizar controladores ESC para a operação de motores *Brushless*. |  WON’T |
| RF49 | O sistema deve possuir filtro via *software* (debounce ou média móvel) contra falsos positivos nos sensores. |  MUST |
| RF50 | O robô deve acionar o módulo de aumento de aderência (bomba de vácuo) apenas via software após o tempo de espera. |  WON’T |
| RF51 | O sistema deve permitir a calibração prévia dos limiares de luz dos sensores de refletância no próprio código ou em botões auxiliares. |  MUST |
| RF52 | O circuito deve aferir a tensão da bateria e acionar alertas visuais caso a carga atinja níveis críticos. |  COULD |
| RF53 | A programação deve compensar a perda de tensão da bateria via multiplicação interna no valor base do PWM. |  COULD |
| RF54 | O *software* embarcado deve gravar registros operacionais básicos (ex: interrupções acionadas) em memória EEPROM. |  MUST |
| RF55 | O *software* embarcado deve interpretar dados de uma Unidade Inercial (IMU) para avaliar derrapagens. |  WON’T |
| RF56 | O código precisa impedir qualquer comportamento de "giro infinito" no mesmo eixo por meio de lógica condicional. |  MUST |
| RF57 | A programação deve acionar um giro forçado em baixa velocidade se o sensor lateral detectar o oponente dentro de uma certa distância. |  SHOULD |
| RF58 | A lógica autônoma deve executar manobras em arco em vez de paradas com giros de 90 graus secos. |  SHOULD |
| RF59 | O microcontrolador deve disparar um padrão de busca em polígono (avanço e giro) após varreduras circulares infrutíferas. |  SHOULD |
| RF60 | O robô deve possuir lógica de ataque bidirecional em espelho para aproveitar a presença de rampas em ambas as extremidades. |  WON’T |
| RF61 | O robô deve acionar módulos transmissores de telemetria de maneira restrita aos treinos para ajuste de parâmetros. |  MUST |
| RF62 | O sistema acionará eletroímãs dinâmicos na base para elevar a força normal ao pressentir contato direto iminente. |  WON’T |
| RF63 | O *software* precisará modular a curva de aceleração de forma gradativa para anular o risco de "empinada" frontal. |  SHOULD |
| RF64 | O *software* embarcado deve reportar via Monitor Serial os valores exatos de resposta (Ping) durante a calibração de bancada. |  WON’T |
| RF65 | Qualquer ativação de motor antes de 5 ± 0,2 segundos deve ser travada via firmware. |  COULD |
| RF66 | O sistema não pode depender ou aceitar qualquer tipo de comunicação sem fio (Wi-Fi, Bluetooth, RF) ou por cabo durante a disputa. |  MUST |
| RF67 | Caso ocorra queda de tensão, reinicialização acidental do microcontrolador ou restauração de energia, o robô deve entrar obrigatoriamente em estado de bloqueio e não poderá acionar os motores até que seja dado um novo comando manual de ativação. |  WON’T |
/// caption | <
**Tabela 1**: Requisitos funcionais para o produto*.* 
///
/// caption
Fonte: Autores
///

A tabela 2, a seguir, detalha os requisitos não funcionais elicitados, revisados e priorizados para o robô lutador de sumô.

| Requisito  | Descrição  | Priorização  |
| ----- | ----- | :---: |
| RNF01 | O sistema deve processar novas leituras dos sensores e atualizar suas decisões em intervalos de até **100 ms**, mantendo a atualização da posição do oponente em pelo menos **10 Hz** quando detectado. |  MUST |
| RNF02 | O sistema deve detectar falhas na descida da rampa em até **1 segundo** após seu acionamento. |  COULD |
| RNF03 | O *software* deve respeitar a capacidade de memória do microcontrolador e manter pelo menos **20% da memória RAM disponível** durante a execução normal. |  MUST |
| RNF04 | A linguagem e as tecnologias utilizadas no firmware devem ser compatíveis com o microcontrolador, os atuadores e demais componentes utilizados pelo robô. |  MUST |
| RNF05 | O robô, incluindo seus mecanismos recolhidos, deve permanecer dentro de uma base máxima de **20 × 20 cm** no início da partida. |  MUST |
| RNF06 | A central lógica deve executar a transição de estado "Ocioso" para "Ataque Total" em fração inferior a 15 milissegundos. |  MUST |
| RNF07 | O sistema de direção deve suportar os esforços mecânicos decorrentes de impactos, acelerações e manobras bruscas durante a batalha. |  MUST |
| RNF08 | O chassi deve manter o alinhamento dos eixos de tração de modo a evitar desvios involuntários durante deslocamentos retilíneos. |  MUST |
| RNF09 | A estrutura do robô deve resistir aos impactos da batalha sem deformações permanentes que comprometam sua operação e sem desprendimento significativo de componentes. |  MUST |
| RNF10 | A geometria da rampa deve evitar obstruções significativas no campo de visão dos sensores frontais, tanto recolhida quanto expandida. |  MUST |
| RNF11 | A rampa deve possuir geometria capaz de elevar o eixo de tração frontal do oponente durante um confronto. |  MUST |
| RNF12 | O chassi deve ser construído utilizando ligas metálicas, como alumínio ou aço. |  MUST |
| RNF13 | Os componentes eletrônicos internos devem possuir mecanismos adequados de fixação e organização, podendo utilizar suportes confeccionados por impressão 3D. |  MUST |
| RNF14 | O robô deve utilizar quatro rodas motrizes, permitindo rotações rápidas em torno de seu eixo central. |  MUST |
| RNF15 | O sistema de alimentação deve fornecer autonomia contínua mínima de **5 minutos** sob condições de carga elevada. |  MUST |
| RNF16 | As conexões elétricas devem utilizar soluções definitivas, como PCBs e conexões soldadas, não sendo permitido o uso de protoboards ou fiação solta. |  MUST |
| RNF17 | O circuito de potência deve suportar a corrente de operação e de travamento dos motores, tolerando a corrente de stall por pelo menos **3 segundos** sem sofrer danos térmicos. |  MUST |
| RNF18 | O sistema sensorial frontal deve utilizar aproximadamente **7 sensores** (3 sensores frontais, 2-4 laterais e 2-4 inferiores), posicionados de forma a proporcionar cobertura adequada da região frontal do robô. |  MUST |
| RNF19 | O *software* de controle deve possuir uma máquina de estados claramente definida. |  SHOULD |
| RNF20 | O sistema deve detectar a indisponibilidade ou leitura inválida de sensores essenciais em até **1 segundo** e possuir tratamento adequado para essas falhas. |  SHOULD |
| RNF21 | Dois sensores ultrassônicos devem apresentar configuração paralela com ligeiro ângulo convergente para centralizar o alvo no ataque. |  MUST |
| RNF22 | O sistema deve iniciar uma ação de recuo em até **150 ms** após detectar o limite da arena. |  MUST |
| RNF23 | O processamento relacionado à detecção dos limites da arena deve possuir prioridade superior aos processos de busca e ataque. |  MUST |
| RNF24 | O *software* deve operar continuamente por pelo menos **5 minutos**, sem reinicializações ou travamentos. |  SHOULD |
| RNF25 | A inicialização dos subsistemas essenciais deve ser concluída em até **1 segundo** após o acionamento do robô. |  MUST |
| RNF26 | O *software* deve possuir arquitetura modular, separando sensoriamento, tomada de decisão, atuação e acesso ao hardware, de modo que modificações em um módulo tenham impacto mínimo sobre os demais. |  MUST |
| RNF27 | O temporizador dos **5 segundos iniciais** da batalha deve apresentar variação máxima de **±100 ms**. |  MUST |
| RNF28 | Falhas em processos secundários não devem interromper os processos essenciais de detecção de borda e controle dos motores. |  MUST |
| RNF29 | A PCB customizada deve possuir dimensões máximas de **5 × 5 cm**. |  MUST |
| RNF30 | A lâmina frontal de ataque deve ser construída preferencialmente em peça única, sem emendas ou pontos estruturais frágeis. |  MUST |
| RNF31 | A rampa frontal deve possuir inclinação ajustada de modo a manter contato adequado com o piso da arena sem provocar o levantamento do próprio robô. |  MUST |
| RNF32 | As rodas motrizes devem utilizar revestimento com elevado coeficiente de atrito para maximizar a tração sobre a arena. |  MUST |
| RNF33 | O projeto elétrico e mecânico deve ser compatível com os motores selecionados para o sistema de locomoção. |  MUST |
| RNF34 | As baterias devem suportar taxa de descarga contínua compatível com os motores, considerando como referência capacidade superior a **30C**. |  MUST |
| RNF35 | O chassi deve permitir a instalação segura de ímãs de neodímio em sua base. |  WON’T |
| RNF36 | Os suportes dos sensores devem permitir posicionamento que amplie a cobertura de detecção ao redor do robô. |  MUST |
| RNF37 | O layout da PCB deve manter separação adequada entre trilhas de potência e trilhas de sinais lógicos, reduzindo interferências elétricas. |  MUST |
| RNF38 | A distribuição de massa deve manter o centro de gravidade baixo e favorecer a região próxima ao eixo dianteiro de tração, aumentando a estabilidade contra capotamentos. |  MUST |
| RNF39 | A estrutura deve permitir a montagem dos mecanismos de ataque definidos sem violar a dimensão inicial máxima de **20 × 20 cm**. |  MUST |
| RNF40 | O código-fonte deve ser mantido em repositório de controle de versão online e possuir documentação técnica suficiente para permitir entendimento e colaboração no projeto. |  SHOULD |
| RNF41 | O contorno externo do robô deve evitar saliências e elementos decorativos que possam facilitar o encaixe da rampa do adversário. |  SHOULD |
| RNF42 | O circuito eletrônico deve utilizar mecanismos de proteção contra ruído elétrico e EMI, como capacitores de desacoplamento ou optoacopladores. |  COULD |
| RNF43 | Os arquivos de modelagem CAD devem ser armazenados em plataforma online que permita acesso e continuidade do projeto pela equipe. |  SHOULD |
| RNF44 | As conexões sujeitas a esforços mecânicos devem utilizar terminais firmes, como XT60, JST ou bornes parafusados. |  MUST |
| RNF45 | O microcontrolador selecionado deve possuir capacidade de processamento compatível com os requisitos temporais do sistema, considerando frequência superior a **16 MHz** como referência. |  MUST |
| RNF46 | O circuito de potência deve possuir proteção contra sobrecorrente entre a bateria e os atuadores, utilizando fusível, Poly-switch ou solução equivalente. |  MUST |
| RNF47 | O robô não deve utilizar dispositivos destinados a interferir ou ofuscar deliberadamente os sensores do adversário. |  MUST |
| RNF48 | A bateria deve possuir isolamento e fixação adequados para reduzir riscos decorrentes de impactos e aquecimento durante a operação. |  MUST |
| RNF49 | A estrutura do robô deve permitir acesso aos principais componentes elétricos para manutenção entre as partidas. |  MUST |
| RNF50 | O chassi deve ser dotado de proteções sacáveis cobrindo rampas afiadas, quinas e pontas que só poderão ser removidas pelos operadores na arena após a permissão formal do juiz. |  MUST |
| RNF51 | O circuito de potência deve conter fusíveis dimensionados para o pico de corrente travada dos motores e ter isolamento térmico/mecânico na célula das baterias contra impactos diretos ou curtos-circuitos. |  MUST |
| RNF52 | A massa total do robô, incluindo baterias, estruturas, fluidos e componentes, não pode exceder 3 kg antes da partida. |  MUST |
| RNF53 | A integridade construtiva deve garantir que, durante colisões e empurrões bruscos, a soma do peso de componentes involuntariamente soltos na arena não ultrapasse 10 g para evitar penalização instantânea. |  MUST |
| RNF54 | O dimensionamento das baterias deve assegurar a operação contínua do robô por no mínimo 5 minutos operando sob carga máxima (com motores e atuadores em travamento nominal). |  MUST |
| RNF55 | A montagem mecânica dos eixos de tração deve ser alinhada com tolerância precisa para evitar desvios involuntários em linha reta. |  MUST |
| RNF56 | O projeto das rodas e materiais da banda de rodagem deve levar em conta o piso real do tablado, garantindo atrito suficiente sem prender em imperfeições do solo. |  MUST |
| RNF57 | Nenhuma peça, lâmina, garra ou componente do robô pode causar perfurações, riscos profundos ou danos à pintura e estrutura do anfiteatro. |  MUST |
| RNF58 | É estritamente vedado o uso de substâncias químicas, pós, sprays, chamas, armas de impacto (martelos, tambores rotativos) ou emissores de luz focada (como LEDs IR potentes) que visem inutilizar a eletrônica do oponente. |  MUST |
| RNF59 | O desenvolvimento deve obrigatoriamente seguir a metodologia em 3 fases descrita no fluxograma, garantindo que o congelamento do CAD ocorra em conjunto pelos líderes de Integração, Análise Estrutural, Dinâmica e Fabricação. |  SHOULD |
| RNF60 | A equipe deve fornecer a documentação contendo o código-fonte sob controle de versão, os diagramas funcionais do circuito elétrico e relatórios de testes práticos comprovando a leitura correta do sensor de borda, o start delay de 5 s e o comportamento seguro do sistema. |  SHOULD |
| RNF61 | A lógica de leitura de sensores e alteração dos estados do robô não deve utilizar funções de delay travantes durante o combate, permitindo interrupções imediatas ao detectar a borda da arena. |  MUST |
| RNF62 | O código-fonte deve ser gerenciado por meio de controle de versão em repositório (ex: GitHub/GitLab), com commits organizados que permitam rastrear a evolução das estratégias de combate. |  SHOULD |
| RNF63 | A equipe precisa fornecer um manual passo a passo indicando as bibliotecas, compiladores, versões da IDE e procedimentos necessários para gravar o código no microcontrolador. |  SHOULD |
| RNF64 | Devem ser entregues evidências e registros do código comprovando os testes de temporização de 5 s, comportamento diante de leituras inválidas de sensores e rotinas de prevenção de colisões. |  MUST |
| RNF65 | O robô pode acionar sistemas de otimização de aderência ao piso, como turbinas para efeito solo (vácuo) ou conjuntos magnéticos de neodímio, desde que operem integrados à alimentação elétrica do robô. |  WON’T |
| RNF66 | O sistema precisa isolar a leitura de sensores de alta latência para evitar atrasos na execução do laço principal. |  SHOULD |
/// caption | <
**Tabela 2**: Requisitos não funcionais para o produto
///
/// caption
Fonte: Autores
///
 

### 2.2 Arquitetura geral da solução {#arquitetura-geral}


![Diagrama arquitetura](../assets/imagens_relatorio/image1.png){: .center}
/// caption | <
**Figura 2** — Diagrama de arquitetura da solução
///
/// caption
Fonte: Autores
///    

A arquitetura geral do robô foi concebida como um fluxo único que conecta as três frentes de engenharia envolvidas no projeto: Estrutura, Eletroenergia e Software em torno de um objetivo comum: perceber o oponente, decidir uma ação e converter essa decisão em força de tração aplicada no piso do dohyo.

Esse fluxo pode ser descrito em cinco etapas, que correspondem diretamente aos subsistemas detalhados nas subseções seguintes:

1. **Percepção**: três sensores de distância ToF (VL53L1X), lidos via barramento I2C multiplexado (TCA9548A) para contornar o conflito de endereço de fábrica entre eles, fornecem ao sistema a posição relativa do adversário dentro do dohyo; enquanto 4 sensores de borda (TCRT5000) nas extremidades inferiores do robô, lidos diretamente na ESP, localizam o robô dentro do dohyo.
2. **Decisão**: o microcontrolador ESP32-S3 processa as leituras dos sensores segundo uma máquina de estados (busca, ataque, contenção de borda, fuga) e determina o comando de movimento a ser enviado aos motores.  
3. **Potência**: o comando lógico do ESP32 é convertido em corrente de acionamento pelos módulos de Ponte H (BTS7960), que fazem a interface entre a linha de controle de baixa tensão (5V/3,3V) e a linha de alta corrente que alimenta os motores, mantendo as duas fisicamente isoladas para preservar a estabilidade lógica durante impactos.  
4. **Atuação mecânica**: os motores - extraídos de parafusadeiras comerciais de 12V - entregam torque à transmissão por engrenagens e corrente, que multiplica a rotação priorizando velocidade angular na roda, conforme a estratégia de combate adotada pelo grupo.  
5. **Resultado físico**:  a força é finalmente transferida ao piso pelas rodas, limitadas pelo atrito pneu-solo, e sustentada pelo chassi de dois níveis (locomoção no nível inferior, eletrônica no nível superior) e pela rampa frontal, que juntos definem a capacidade real de empurrar o adversário.

Essa arquitetura reflete diretamente os requisitos levantados na etapa de problematização: o limite de massa de 3,0 kg e a proibição de comunicação sem fio (regra de autonomia total) exigem que todo o processamento e a energia estejam embarcados e otimizados; o critério de derrota ao cair do tablado torna a etapa de percepção tão crítica quanto a de potência; e a exigência de demonstração de funcionamento integrado (PC2) reforça a necessidade de que os subsistemas sejam projetados desde o início para se comunicarem por interfaces bem definidas: elétricas (barramentos de tensão), mecânicas (encaixe motor-transmissão-roda) e lógicas (pinagem do ESP32) em vez de como blocos isolados que serão "encaixados" apenas no fim do projeto.

A integração entre áreas fica evidente no isolamento físico do chassi (mecânica separando calor e vibração da eletrônica) e no isolamento elétrico da fonte de energia (eletroenergia protegendo o processamento lógico), ambos concebidos em conjunto com a lógica de controle do software de modo que nenhum subsistema foi dimensionado de forma isolada das exigências dos demais.

 

#### 2.2.1 Arquitetura do subsistema de Transmissão {#arquitetura-transmissao}

A transmissão foi projetada priorizando a redução do número de componentes independentes, já que cada peça adicional na cadeia cinemática (engrenagem, eixo, mancal) é uma fonte potencial de folga e desalinhamento, um risco crítico em um robô sujeito a impactos frequentes.

Em vez de quatro conjuntos de transmissão independentes (um por roda), a solução adotada acopla fisicamente a roda dianteira e a traseira de cada lado por 2 eixos rígidos, que atravessam o chassi de um lado a outro. Isso garante que as duas rodas do mesmo lado girem sempre em perfeita sincronia, eliminando a possibilidade de desalinhamento relativo entre elas.

O robô continua sendo efetivamente 4x4 (as quatro rodas recebem tração), mas o número de pontos de acionamento independentes cai de até 4 para apenas 2, um eixo por lado, cada um acionado por um motor via corrente (configuração *skid-steer*). Dois eixos rígidos também é mais simples de fabricar com precisão do que múltiplas correntes/engrenagens separadas, cada uma acumulando seu próprio erro de tolerância, o que reduz o risco de desvio de trajetória, especialmente relevante dado que colidir com a parede do dohyo resulta em derrota imediata. As figuras a seguir demonstra o subsistema de transmissão.



![Diagrama arquitetura](../assets/imagens_relatorio/image16-diag.drawio.png){: .center}
/// caption | <
**Figura 3** — Diagrama simplificado da transmissão do veículo.
///  
/// caption
Fonte: Elaborado pelos autores em 18/10/2026. 
///

![Diagrama arquitetura](../assets/imagens_relatorio/cad_transmissão.jpg){: .center}
/// caption | <
**Figura 4** — Transmissão do veículo em CAD.
///  
/// caption
Fonte: Elaborado pelos autores em 18/10/2026. 
///

#### 2.2.2 Arquitetura do subsistema pneu-motor {#arquitetura-pneu-motor}

> Páginas principais: [Estruturas > Dimensionamento > Escolha do motor](../estruturas/memorialmotor.md) e <br>[Estruturas > Dimensionamento > Dimensionamento das rodas](../estruturas/relatorio-roda-pneu.md)

Para a definição do subsistema de motor, o ponto de partida não foi buscar o motor "mais potente" disponível, e sim entender qual exigência real o combate impõe sobre o motor e dimensionar a escolha em cima disso, evitando tanto o sobredimensionamento desnecessário quanto o risco de um motor subdimensionado.

<br>

##### **Análise com base na observação de lutas de robôs da mesma categoria**

Em uma luta de sumô de robôs, a capacidade de empurrar o adversário não é limitada pelo torque que o motor consegue produzir, mas sim pelo atrito entre o pneu e o piso do dohyo. Por mais torque que um motor entregue, a partir do momento em que a força nas rodas ultrapassa o limite de aderência, a roda simplesmente patina e nenhuma força adicional é transferida ao chão. Esse limite pode ser calculado a partir da segunda lei de Newton aplicada ao contato roda-piso:

Considerando a massa do robô no limite regulamentar (3,0 kg, conforme especificação do desafio) e um coeficiente de atrito estimado de μ ≈ 0,8 entre o pneu de silicone e o piso do dohyo, a força normal é $N = m·g = 3,0 × 9,81 ≈ 29,4 N$, e a força máxima de tração antes de patinar é $F = μ·N ≈ 23,5 N$. Com rodas de 60 mm de diâmetro (raio de 0,03 m), isso corresponde a um torque total necessário de aproximadamente 0,71 N·m distribuído entre as rodas — ou cerca de 0,35 N·m por motor, considerando uma configuração skid-steer com dois motores, cada um acionando as rodas de um lado.

<br>

##### **Por que o motor escolhido atende e sobra torque**

O motor selecionado, extraído de uma parafusadeira/furadeira The Black Tools TB12A (12 V, bateria Li-ion 1,3 Ah), entrega torque máximo de 19 N·m mesmo sem qualquer redução adicional. Comparado aos 0,35 N·m necessários por motor, isso representa uma margem de aproximadamente 54 vezes o mínimo exigido pela física do contato roda-piso. Essa folga não é desperdício: ela existe porque o motor já vem de fábrica com uma caixa de redução planetária embutida, característica típica de motores de parafusadeira, que os torna uma opção de baixo custo (aproximadamente R$65 por unidade) para obter alto torque sem a necessidade de projetar ou adquirir separadamente um redutor.

<br>

##### **Convertendo o excesso de torque em velocidade**

Como o requisito mínimo de torque é amplamente atendido, o excedente disponível pode ser deliberadamente "trocado" por velocidade angular na etapa de definição da transmissão (engrenagens e corrente), configurando uma relação de overdrive em vez de uma redução. Essa decisão é sustentada por uma análise histórica de competições de sumô de robôs realizada previamente pelo grupo, na qual se observou que os robôs vencedores tendiam a utilizar motores com maior velocidade de rotação, garantindo resposta mais rápida no combate, enquanto a baixa velocidade figurou entre os motivos mais frequentes de derrota. Dessa forma, a escolha do motor não apenas satisfaz o requisito de tração, como também deixa margem estrutural para priorizar agilidade, um fator identificado como mais decisivo para o desempenho competitivo do que força bruta isolada.

#### 2.2.3 Arquitetura do subsistema Chassi e rampa {#arquitetura-chassi-rampa}

> Página principal: [Estruturas > Dimensionamento > Dimensionamento do Chassi e da Rampa ](../estruturas/calculos-estruturais.md)

<br>

##### **Chassi**

   

A configuração do chassi foi definida principalmente a partir da necessidade de organizar e separar os componentes responsáveis pela locomoção e pelo controle do robô. A estrutura foi concebida em dois níveis, permitindo uma melhor distribuição dos componentes e facilitando a montagem e a manutenção do sistema.

No primeiro nível serão posicionados os motores, rodas e bateria, componentes diretamente relacionados ao sistema de locomoção e que podem apresentar geração de calor durante o funcionamento. No segundo nível serão acomodados os componentes eletrônicos e os sensores, mantendo-os organizados e separados do conjunto de motorização. Além disso, está prevista a utilização de uma cobertura protetora, com a finalidade de proteger os componentes internos durante o combate.

A ventilação também foi considerada desde a concepção do chassi. Para isso, foram previstos furos e aberturas que possibilitem a circulação de ar no interior da estrutura. Essa configuração poderá ser aprimorada à medida que os componentes forem definidos e posicionados no modelo preliminar.

Durante o desenvolvimento do CAD preliminar, estão previstas novas modificações no chassi, incluindo a redução de sua altura, a otimização da disposição e quantidade dos furos de ventilação e alterações na geometria da região frontal, de modo a facilitar o processo de fabricação.

<br>

##### **Rampa**

A rampa frontal foi projetada buscando manter a menor distância possível em relação ao piso do dohyo. Para isso, foi adotado um ângulo de aproximadamente 15° e uma espessura de 1,5 mm.

Essa configuração tem como objetivo permitir que a extremidade da rampa se mantenha próxima ao solo, dificultando que o robô adversário consiga inserir sua estrutura por baixo do robô ou elevar sua parte frontal. Dessa forma, a geometria da rampa contribui para a estratégia defensiva e ofensiva do robô, favorecendo o contato com o adversário e reduzindo a possibilidade de perda de estabilidade durante o confronto.

![Quadro_3](../assets/imagens_relatorio/image11.jpg){: .center}
/// caption | <
**Figura 5** — Planejamento da utilização de rampa. 
///  
/// caption
Fonte: Elaborado pelos autores em 26/08/2026.
///


<br>  

##### **Estratégia de Combate**

A estratégia de combate adotada parte do conceito convencional de robôs de sumô, priorizando o contato frontal e a capacidade de empurrar o adversário para fora do dohyo. Entretanto, foram previstas algumas adaptações na configuração tradicional, principalmente relacionadas às dimensões, ao centro de gravidade e ao sistema de tração.

Uma das principais características é a redução da altura do robô, buscando posicionar o centro de gravidade o mais baixo possível. Essa configuração tende a aumentar a estabilidade durante o confronto e dificultar que o adversário consiga deslocar ou tombar o robô.

Além disso, o sistema de locomoção será dimensionado priorizando maior torque nas rodas, buscando aumentar a capacidade de tração e de aplicação de força durante os confrontos. A combinação entre menor altura, maior estabilidade, maior capacidade de torque e a utilização da rampa frontal constitui a base da estratégia de combate adotada para o projeto.

#### 2.2.4 Arquitetura do subsistema de Eletroenergia  {#arquitetura-eletroenergia}

> Página principal: [Eletroenergia > Subsistema de energia](../eletroenergia/1subsistema_energia.md)

A arquitetura do subsistema de eletroenergia foi concebida para isolar a linha de alta potência da linha de controle lógico, garantindo a estabilidade do sistema durante os embates. A fonte primária de energia é a bateria de 12V (pack de íons de lítio) original da própria parafusadeira, que se divide em dois barramentos principais.

O primeiro barramento alimenta diretamente a seção de potência, enviando 12V para os pinos B+ e B- das pontes H (módulos BTS7960), que são responsáveis por controlar os motores de tração. O segundo barramento é direcionado a um conversor DC-DC Step-Down (módulo LM2596), que reduz a tensão de 12V para 5V, criando uma linha lógica estável. Essa tensão de 5V alimenta o microcontrolador ESP32 e o circuito lógico (buffers) das próprias pontes H, permitindo uma comutação mais rápida e limpa.

Por fim, o ESP32 fornece 3.3V para o sistema de sensoriamento. Para gerenciar a comunicação I2C dos sensores de distância (ToF VL53L1X), que possuem o mesmo endereço físico de fábrica, a arquitetura utiliza um multiplexador TCA9548A para evitar conflitos no barramento de dados.

![Quadro_3](../assets/imagens_relatorio/image10.jpg){: .center}
/// caption | <
**Figura 6** — Diagrama de Blocos.
/// 
/// caption
Fonte: Autores
/// 

#### 2.2.5 Arquitetura do *Software*  {#arquitetura-do-software}

A linguagem Rust está sendo considerada para o desenvolvimento do software embarcado do robô. Um dos principais motivos é sua interoperabilidade com C por meio da FFI (*Foreign Function Interface*), que permite acessar funções e bibliotecas escritas nessa linguagem. Essa característica poderá facilitar a integração com bibliotecas já existentes para o ESP32-S3, embora essas chamadas exijam cuidados adicionais, pois normalmente utilizam blocos `unsafe`.

Outro ponto considerado é o gerenciamento de memória oferecido pelo Rust. A linguagem permite armazenar determinados dados na *heap*, utilizando estruturas como `Box`, `Vec` e `String`, enquanto as chamadas de funções e variáveis locais normalmente continuam utilizando a *stack*. Essa possibilidade pode ajudar a evitar o consumo excessivo da *stack* quando houver estruturas de dados maiores ou de tamanho variável, o que ajuda no caso do processamento do robô ocupar muita memória.

Entretanto, como o robô utilizará um sistema embarcado com recursos limitados, o uso da *heap* deverá ser avaliado com cuidado, pois a alocação dinâmica pode aumentar o consumo de memória e tornar o comportamento do sistema menos previsível. Rust também permite desenvolver aplicações sem alocação dinâmica, usando estruturas com capacidade fixa, o que pode ser mais adequado para rotinas críticas de leitura dos sensores e controle dos motores. Portanto, a escolha definitiva da linguagem dependerá de testes de compatibilidade com o ESP32-S3, desempenho, uso de memória e integração com os componentes do robô

## 3 Termo de abertura do projeto  {#tap}

A seguir, uma versão simplificada dos tópicos do Termo de Abertura do Projeto que não foram descritos até então estão detalhados. A versão completa do Termo de Abertura do Projeto está disponível [aqui](../termo-abertura-projeto.md).

### 3.1 Organização da equipe  {#organização-da-equipe}

A figura a seguir ilustra os membros do grupo e seus cargos, divididos nas três principais representações das engenharias na FCTE: Software, Estrutura e Eletroenergia.

![Estrutura_grupo](../assets/imagens_relatorio/image8.png){: .center}
/// caption | <
**Figura 7** — Estrutura do grupo 1 da disciplina Projeto Integrador 2 \- 2026/2. Elaborado em Draw.IO
///  
/// caption
Fonte: Autores
///


### 3.2 Repositórios  {#repositorios}

Os repositórios do projeto podem ser encontrados em: [https://gitlab.com/groups/unb-esw/fga-pi2/semestre-2026-02/grupo-01](https://gitlab.com/groups/unb-esw/fga-pi2/semestre-2026-02/grupo-01). Até o ponto de controle 2 (PC2), só foi utilizado um único repositório (*Software*).

### 3.3 EAP (Estrutura Analítica de Projeto) Geral do Projeto  {#eap}

> Página principal: [Organizacional > Estrutura Analítica do Projeto](../Modelo_EAP.md)

Um modelo de EAP (Estrutura Analítica do Projeto), é uma representação gráfica/estruturada da decomposição hierárquica do trabalho total de um projeto. Ele é formado pela decomposição do objetivo final(nível 1), em fases principais (nível 2), que por sua vez continuam sendo decompostas até que são alcançados os entregáveis específicos (nível 3 em diante). Ele funciona como o **mapa visual do escopo**, garantindo que 100% do trabalho necessário para a entrega do projeto esteja devidamente mapeado e organizado. 



[![7](../assets/imagens_relatorio/image9.png)](https://canva.link/vh9fqozukoxmvcs){: .center}
/// caption | <
**Figura 8** — Estrutura analítica do projeto.
///  

#### 

### 3.4 Definição de atividades e cronograma de execução {#cronograma}

Por brevidade, o cronograma pode ser visto em [Cronograma](../organizacao/Cronograma-de-Desenvolvimento.md).

### 3.5 Levantamento de riscos  {#levantamento-de-riscos}

> Página principal: [Organizacional > Gerenciamento de Riscos](../gerenciamento-de-riscos.md)

Foram identificadas 10 categorias de riscos relevantes ao projeto, separadas em 3 meta-categorias. Essas estão disponibilizadas na figura 8, a seguir.

![Esrutura_grupo](../assets/imagens_relatorio/image13.png){: .center}
/// caption | <
**Figura 9** — Classificação de categorias de risco.
///  
/// caption
Fonte: Autores
///



A Tabela 3 apresenta o registro dos riscos identificados para a execução deste projeto de pesquisa.  


| Nº  | Risco  | Categoria  |
| :---: | :--- | :---: |
| 1  |  Risco de superaquecimento em geral. | Tolerância a falhas |
| 2  |  Risco da rampa ficar presa ao chão. | Precisão |
| 3 | Risco de corrente muito alta no motor. | Integração |
| 4 | Risco de preço alto. | Fornecedores |
| 5 | Risco de pouca participação no pagamento do valor total do projeto. | Recursos |
| 6 | Risco de evasão dos integrantes do grupo. | Gestão de Pessoas |
| 7 | Risco de poucas pessoas capazes nas tecnologias que possuímos. | Capacitação |
| 8 | Risco de peso acima do esperado. | Recursos |
| 9 | Risco de peso abaixo do esperado. | Recursos |
| 10 | Risco de comprar componentes que não serão utilizados. | Recursos |
| 11 | Risco de participação desigual dos integrantes. | Gestão de Pessoas |
| 12 | Risco de sensores descalibrados. | Precisão |
| 13 | Risco de sensores com baixa qualidade. | Precisão |
| 14 | Riscos de falhas dos subsistemas e componentes por danos físicos. | Tolerância a falhas |
| 15 | Risco de testes pouco compreensíveis. | Tolerância a falhas |
| 16 | Risco da priorização incorreta de atividades. | Priorização |
| 17 | Risco de componentes de diferentes voltagens. | Integração |
| 18 | Risco de alta taxa de amostragem dos sensores, aumentando o processamento. | Desempenho |
| 19 | Risco de softwares exigindo muito tempo de processamento. | Desempenho |
| 20 | Risco de indisponibilidade do componente. | Fornecedores |
| 21 | Risco do componente com defeito de fábrica. | Fornecedores |
| 22 | Risco na falha da comunicação entre as pessoas. | Gestão de Pessoas |
| 23 | Risco de falta de planejamento prévio nos prazos. | Prazos |
| 24 | Risco de atrasos da equipe. | Prazos |
| 25 | Risco de atrasos nas entregas do fornecedor. | Fornecedores |
| 26 | Risco de mudanças repentinas prejudiciais para os prazos. | Prazos |
| 27 | Risco de falta de planejamento para treinamentos. | Capacitação |
| 28 | Risco de falta de organização prévia nas atividades. | Gestão de Pessoas |
| 29 | Risco de conflito de horários. | Gestão de Pessoas |
| 30 | Risco do conjunto roda/pneu terem pouca aderência (baixo coeficiente de atrito). | Desempenho |
| 31 | Risco de GPIOs insuficientes no microcontrolador. | Integração |
| 32 | Risco de estrutura além do limite de dimensões. | Integração |
| 33 | Risco das correntes soltarem ou arrebentarem. | Integração |
| 34 | Risco da roda não aguentar o torque do motor. | Integração |
| 35 | Risco de incompatibilidade entre subsistemas. | Integração |
| 36 | Risco no alinhamento das rodas. | Integração |
| 37 | Risco de não desenvolverem o chassi no prazo. | Prazos |
| 38 | Risco de falha na instalação do motor. | Integração |
| 39 | Risco na fabricação da roda | Tolerância a falhas |
| 40 | Risco na fabricação do pneu | Tolerância a falhas |
| 41 | Risco do material escolhido ser indevido para a impressão 3D da peça. | Fornecedores |
/// caption | <
**Tabela 3** — Registro de riscos 
///
/// caption
Fonte: Autores
///

 

 

Nesse contexto, a Tabela 4 apresenta a classificação dos riscos desta proposta, juntamente com as medidas mitigatórias. 



| Risco  | Risco de ocorrência  | Impacto junto ao projeto  | Plano de contingência |
| :---: | :---: | :---: | ----- |
| 1  | Média | Alta  |  Realização de cálculos prévios para evitar o risco. Caso queime será realizado a compra de um novo componente ou estrutura. |
| 2  | Baixa  |  Alta |  Aumentar a altura mínima da rampa. |
| 3 | Média  | Alta | Desenvolver circuito de proteção para evitar queimar. |
| 4 | Média  | Média | Fabricação de estruturas e utilização de componentes mais em conta. |
| 5 | Média  | Média | Agiotagem e cobrança com spam de mensagem de pagamento. |
| 6 | Média  | Média | Replanejamento de atividades e redistribuição de responsáveis. |
| 7 | Baixa  | Média | Planejamento de capacitação e treinamento. |
| 8 | Baixa  | Alta | Fatiar o robô, serrando peças e carcaças. |
| 9 | Baixa  | Baixa | Inserir materiais extras que sejam pesados. |
| 10 | Baixa  | Média | Guardar as notas fiscais para devolução. |
| 11 | Alta | Média | Replanejamento e reprovação para os que não querem participar. |
| 12 | Média | Baixa | Recalibrar ou compensar descalibração via software. |
| 13 | Baixa | Alta | Planejamento prévio das compras, testes dos sensores e, em último caso, a compra alternativa. |
| 14 | Média | Alta | Compactação da estrutura para peças, como rodas, não ficarem expostas e poderem ser danificadas mais facilmente. Além disso, a preparação do chassi para o impacto. |
| 15 | Média | Baixa | Alocar mais tempo para testar e trabalhar com o robô. |
| 16 | Média | Alta | Aumentar a comunicação com os integrantes para alinhamentos e revisão de decisões. |
| 17 | Baixa | Alta | Utilizar módulo step-down de proteção para evitar queimar. |
| 18 | Alta | Alta | Utilizar linguagem Rust para lidar com múltiplos processamentos. |
| 19 | Média | Alta | Otimizar o código. |
| 20 | Baixa | Média | Substituir por um outro componente similar. |
| 21 | Baixa | Alta | Testar previamente, dentro do prazo de devolução, e comprar reposição caso detectado. |
| 22 | Alta | Média | Alinhamentos frequentes. |
| 23 | Média | Alta | Aceitar risco. Caso seja detectado atrasos por isso, juntar time de emergência para realizar atividades pendentes em tempo recorde. |
| 24 | Alta | Alta | Detectar antes do último dia do prazo e realizar plano de realocação de responsáveis nas atividades. |
| 25 | Média | Média | Comprar componentes e materiais do fornecedor mais próximo localmente. |
| 26 | Média | Alta | Aceitar risco e realizar replanejamento caso ocorra. |
| 27 | Baixa | Média | Consulta aos professores e a recursos de internet sobre o conteúdo a ser treinado. |
| 28 | Média | Média | Replanejamento e realocação de pessoas. |
| 29 | Média | Baixa | Priorização da realização das atividades no presencial. |
| 30 | Baixa | Média | Roda desenvolvida especialmente para aumentar o coeficiente de atrito. |
| 31 | Baixa | Média | Reduzir o número de sensores ou comprar mais um microcontrolador. |
| 32 | Baixa | Alta | Uso de motores em posições paralelas ao invés de alinhados e uso de engrenagens para deixar as rodas menos expostas. |
| 33 | Baixa | Alta | Uso de emenda para firmar as correntes. |
| 34 | Média | Alta | O material da roda ser adequada ao motor. |
| 35 | Baixa | Alta | Realizar testes e a escolha compatível entre os componentes e o software. |
| 36 | Média | Alta | Simplificação do eixo de transmissão e inserir corrente para alinhá-las para prevenção. |
| 37 | Média | Alta | Aceitar e realizar o mais rápido possível. |
| 38 | Baixa | Alta | Realização da capacitação dos integrantes responsáveis. |
| 39 | Média | Média | Construção de roda de emergência de policetal não impressas em impressoras 3D. Policetal é um material amplamente disponível. |
| 40 | Média | Média | Realização da capacitação dos integrantes responsáveis. |
| 41 | Baixa | Alta | Capacitação preventiva para a escolha de materiais. Caso ocorra, aceitamos o risco. |
/// caption | <
**Tabela 4** — Análise qualitativa dos riscos e medidas mitigatórias 
///
/// caption
Fonte: Autores
///


![7](../assets/imagens_relatorio/image15.png){: .center}
/// caption | <
**Figura 10** — Diagrama Ishikawa de riscos.
///  
/// caption
Fonte: Autores
///

### 3.6 Financeiro {#financeiro}

#### 3.6.1 Orçamento Estimativo {#orcamento-estimativo}

> Página principal: [Organizacional > Análise Financeira](../organizacao/financeiro.md)

A partir do planejamento provisório feito pela equipe de Estruturas, foi montado um orçamento que inclui os maiores gastos previstos para o projeto, detalhados pela tabela 5, a seguir.

| Componente | Valor estimado |
| ----- | :---- |
| 2x Motor (Inclui bateria, transmissão) | ~R$132.80 |
| 4x Rodas de teste | ~R$68.00 |
| 4x Pneu de teste | ~R$37.00 |
| Silicone para rodas finais | ~R$65.00 |
| 2x Kit Engrenagem | ~R$136.00 |
| Corrente de comando | ~R$75.90 |
| Emenda corrente | ~R$19.00 |
| Microcontrolador | ~R$78.00 |
| 5x Sensor IR de borda | ~R$35.00 |
| 3x Sensores ToF | ~R$281.00 |
| Chassi Metálico | ~R$100.00 |
| Placa frontal Metálica | ~R$40.00 |
| Peças eletrônicas misc. | ~R$125.00 |
| 2X ponte H | ~R$85.00 |
| Fretes | ~R$100.00 |
| Total | ~R$1,367.75 |
| Total por pessoa (25 pessoas) | ~R$54.71 |
/// caption | <
**Tabela 5** — Orçamento e peças levantadas pela equipe.
///
/// caption 
Fonte: Autores
///

#### 3.6.2 Gastos {#gastos}

A tabela 6, a seguir, reune todos os gastos obtidos até o PC2

| Componente | Valor |
| ----- | :---- |
| 2x Motor | R$139.80 |
| 4x Rodas de teste | R$39.60 |
| 4x Pneu de teste | R$37.00 |
| Silicone para rodas finais | R$64.87 |
| 2x Kit Engrenagem | R$136.00 |
| Corrente de comando | R$79.90 |
| Emenda corrente | R$21.00 |
| Microcontrolador | R$77.78 |
| 4x Sensor IR de borda | R$28.00 |
| 3x Sensores ToF | R$296.25|
| Chassi Metálico | R$100.00 |
| Rampa Metálica | R$40.00 |
| Capa Metálica | R$100.00 |
| 3X ponte H | R$126.66 |
| Bateria | R$289.49 |
| Placa perfurada | R$8.64 |
| Kit 10x rolamentos | R$38.40|
| Poliacetal para rodas | R$111.82 |
| Multiplexador| R$9.95|
| Fretes | R$44.76 |
| Total | R$1,838.52 |
| Total por pessoa (25 pessoas) | R$73.54 |
/// caption | <
**Tabela 6** — Custos obtidos até o PC2
///
/// caption 
Fonte: Autores
///

<br>

**Principais razões pela discrepância com o planejamento**

* Incompatibilidade da bateria da furadeira

	A bateria que veio junto à fusadeira não atendeu as especificações esperadas, tendo uma taxa de descarga muito baixa para fornecer o torque desejado.

* Queima de uma ponte H

	Entre testes de stall do motor, houve uma falha não identificada que levou a queima de uma ponte H.

* Capa metálica

	Não foi considerado inicialmente o custo para a capa metálica da estrutura.

* Materia prima para as rodas finais

	O material escolhido para a fabricação da roda foi o poliacetal, sendo necessário um tarugo de ao menos 130 milímetros. Porém a única opção comercial cabível encontrada foi de 500 milímetros.

Dado esse estouro no orçamento, se faz necessária maior preocupação com gastos futuros, e a implementação de um plano de restituição de custos a ser implementado seguindo o final da disciplina.

#### 3.6.3 Plano de restituição {#restituicao}

[Seção em desenvolvimento. Estará completa para o PC3]

Após a entrega final do projeto, e externamente ao escopo da disciplina, daremos início a fase de restituição de custo, onde o robô será desmontado, e os componentes do robô e materiais não utilizados serão vendidos, o valor obtido sendo distribuido aos integrantes.

<br>

##### **Componentes íntegros**

Componentes como a ESP-32, bateria, motores, rolamentos não usados, engrenagens, ponte-H, sensores e componentes eletrônicos são de alta demanda aos cursos de engenharia. Tornando possível a venda à integrantes da equipe, colegas, ou professores.

Há também a possibilidade de remontar as furadeiras e vendê-las à terceiros, com pequeno desconto.

<br>

##### **Componentes danificados**

A viabilidade de recuperação de custo de componentes danificados, **mas não destruidos**, deve ser feita caso a caso. 

Até o PC2, não foram observados danos à componentes.

<br>

##### **Componentes modificados ou feitos sob medida**

As rodas finais, chassi, rampa e capa são específicos ao projeto do robô e, por isso, alunos de PI2 de próximos semestres são o público com maior chance de ter interesse em comprá-los.

<br>

##### **Matéria prima**

Essa categoria refere-se a material não processado. Até o PC2, somente o poliacetal utilizado para a fabricação das rodas foi identificado como matéria prima.

Cerca de 75% do tarugo de poliacetal comprado não será utilizado, sendo um claro alvo à revenda. Porém por ser um material que precisa ser usinado para uso, e com dimensões específicas, encontrar um comprador pode se provar difícil.


<br>

##### **Perdas irrecuperáveis**

Valores de frete e componentes destruídos devem ser considerados como irrecuperáveis. 

|Nome | Valor  |
|--------|--------|
| Fretes | R$44,76|
| Ponte-H| R$42,22|
| Total  | R$86,98|
/// caption | <
**Tabela 7** — Perdas irrecuperáveis
///
/// caption
Fonte: Autores
///

<br>

##### **Estimativas de restituição**

Utilizando valores aproximados e atribuindo um percentual de restituição para cada categoria, obtemos os cenários a seguir

**Cenário pessimista**

Assumindo que somente são recuperados 60% do valor dos componentes integros, temos:

$$C_{\text{íntegros}} \cdot 0.6 \Rightarrow \text{R\$}1300,00 \times 0.6 = \text{R\$}780,00$$

**Cenário médio**

Assumindo que são recuperados 70% do valor dos componentes integros, 50% da matéria prima e 40% dos componentes modificados temos:

$$C_{\text{íntegros}} \cdot 0.7 + C_{\text{matéria\_prima}} \cdot 0.5 + C_{\text{modificados}} \cdot 0.4$$

$$\Rightarrow \text{R\$} 1300,00 \times 0.7 + \text{R\$}80,00 \times 0.5 + \text{R\$}340 \times 0.4 = \text{R\$}1086,00$$

**Cenário Otimista**

Assumindo que são recuperados 80% do valor dos componentes integros, 50% da matéria prima e 100% dos componentes modificados temos:

$$C_{\text{íntegros}} \cdot 0.8 + C_{\text{matéria\_prima}} \cdot 0.5 + C_{\text{modificados}} \cdot 1.0$$

$$\Rightarrow \text{R\$} 1300,00 \times 0.8 + \text{R\$}80,00 \times 0.5 + \text{R\$}340 \times 1 = \text{R\$}1420,00$$

## 4. Projeto e construção de subsistemas da solução proposta  {#projeto-e-construcao}

### 4.1 Projeto do subsistema de Eletroenergia {#projeto-eletroenergia}

Este tópico detalha o projeto dos elementos que compõem o subsistema de Eletroenergia do robô sumô. A seguir, são apresentadas e justificadas as especificações técnicas e as escolhas de componentes voltadas para o fornecimento de energia, acionamento mecânico de potência, proteção do circuito e controle lógico do sistema.

#### 4.1.1 Bateria, Motores e Drivers (Pontes H)   {#bateria-motores-e-drivers}

O robô utiliza os motores e as baterias de 12V originais de uma parafusadeira comercial. Essa decisão foi tomada visando o melhor custo-benefício e a garantia de que a fonte de energia e os motores já possuem compatibilidade de corrente validada de fábrica. Como os motores de parafusadeira exigem alto torque e podem demandar picos de corrente elevados (corrente de stall) ao empurrar um oponente, optou-se pelo módulo de Ponte H BTS7960, que suporta até 43A contínuos e possui proteção térmica, evitando a queima do circuito de tração. 

#### 4.1.2 Capacitores e Fusível  {#capacitores-e-fusivel}

Foi projetado um sistema de proteção focado em evitar falhas catastróficas e instabilidade lógica. Um fusível automotivo de 30A a 40A foi adicionado em série logo após o terminal positivo da bateria. Este componente é essencial para cortar a corrente imediatamente em caso de curto-circuito ou travamento prolongado (stall) dos motores, prevenindo o risco de superaquecimento e danos irreversíveis às células de íons de lítio do pack da bateria.

Além disso, foram dimensionados capacitores eletrolíticos de 2200uF / 35V, instalados em paralelo na entrada de energia (VCC/GND) de cada ponte H. Esses capacitores atuam filtrando o ruído indutivo e os picos de tensão reversa gerados pela comutação de altas correntes dos motores, impedindo que essas perturbações retornem à placa principal e causem a reinicialização indesejada do ESP32 durante impactos no dohyo

#### 4.1.3 Mapeamento de pinos do microcontrolador (ESP 32) {#mapeamento-de-pinos-do-microcontrolador}

O mapeamento dos pinos (GPIOs) do ESP32 seguiu critérios rígidos de segurança para evitar travamentos durante o boot. Pinos de inicialização, conhecidos como 'Strapping Pins' (como o IO2 e IO15), foram estritamente evitados para os sensores infravermelhos (IR) de borda. Caso um desses sensores estivesse lendo a faixa branca no exato momento da inicialização do robô, ele poderia enviar um sinal HIGH para o pino de boot, impedindo o ESP32 de ligar corretamente no dohyo.

Para otimizar a arquitetura, os sensores IR foram alocados em pinos que funcionam exclusivamente como entrada (como o IO34 e IO35), deixando os pinos de propósito geral totalmente livres e seguros para a geração de sinais PWM (LEDC) destinados ao controle das pontes H.

## 5. Apêndice 01 –  Desenhos Técnicos  {#append-01}

### 5.1 Relatório técnico {#relatorio-cad}

> PDF: [Relatório CAD](../assets/relatorio-cad.pdf)

> GitPages: [Relatório técnico de Modelagem CAD](../estruturas/relatorio-cad-2.md)


### 5.2 Vista ortografica {#vista-ortografica}

> PDF: [Cad Orto](../assets/cad-orto.pdf)

![1](../assets/imagens_relatorio/cad_orto/1.jpg){: .center}
/// caption | <
**Figura 10** — Robô completo em vista ortográfica
///
/// caption
Fonte: Autores
///

![2](../assets/imagens_relatorio/cad_orto/2.jpg){: .center}
/// caption | <
**Figura 11** — Parte superior (eletrônica) em vista ortográfica
///
/// caption
Fonte: Autores
///

![3](../assets/imagens_relatorio/cad_orto/3.jpg){: .center}
/// caption | <
**Figura 12** — Capa em vista ortográfica
///
/// caption
Fonte: Autores
///

![4](../assets/imagens_relatorio/cad_orto/4.jpg){: .center}
/// caption | <
**Figura 13** — Chassi em vista ortográfica
///
/// caption
Fonte: Autores
///

![5](../assets/imagens_relatorio/cad_orto/6.jpg){: .center}
/// caption | <
**Figura 14** — Lateral esquerda em vista ortográfica
///
/// caption
Fonte: Autores
///

![6](../assets/imagens_relatorio/cad_orto/5.jpg){: .center}
/// caption | <
**Figura 15** — Lateral direita em vista ortográfica
///
/// caption
Fonte: Autores
///

![7](../assets/imagens_relatorio/cad_orto/7.jpg){: .center}
/// caption | <
**Figura 16** — Rampa em vista ortográfica
///
/// caption
Fonte: Autores
///

![8](../assets/imagens_relatorio/cad_orto/8.jpg){: .center}
/// caption | <
**Figura 17** — Compartimento para sensor em vista ortográfica
///
/// caption
Fonte: Autores
///

### 5.3 Vista planificada {#vista-planificada}

> PDF: [Cad Plan](../assets/cad-plan.pdf)

![1](../assets/imagens_relatorio/cad_plan/2.jpg){: .center}
/// caption | <
**Figura 18** — Parte superior (eletrônica) em vista planificada
///
/// caption
Fonte: Autores
///

![2](../assets/imagens_relatorio/cad_plan/3.jpg){: .center}
/// caption | <
**Figura 19** — Capa em vista planificada
///
/// caption
Fonte: Autores
///

![3](../assets/imagens_relatorio/cad_plan/4.jpg){: .center}
/// caption | <
**Figura 20** — Chassi em vista planificada
///
/// caption
Fonte: Autores
///

![4](../assets/imagens_relatorio/cad_plan/5.jpg){: .center}
/// caption | <
**Figura 21** — Lateral esquerda em vista planificada
///
/// caption
Fonte: Autores
///

![5](../assets/imagens_relatorio/cad_plan/6.jpg){: .center}
/// caption | <
**Figura 22** — Lateral direita em vista planificada
///
/// caption
Fonte: Autores
///

![6](../assets/imagens_relatorio/cad_plan/1.jpg){: .center}
/// caption | <
**Figura 23** — Rampa em vista planificada
///
/// caption
Fonte: Autores
///

![7](../assets/imagens_relatorio/cad_plan/7.jpg){: .center}
/// caption | <
**Figura 24** — Compartimento para sensor em vista ortográfica
///
/// caption
Fonte: Autores
///






## 6. Apêndice 02 – Diagramas unifilares {#append-02}

> Página principal: [Eletroenergia > Subsistema de Energia](../eletroenergia/1subsistema_energia.md)

![10](../assets/imagens_relatorio/alilog.png){: .center}
/// caption | <
**Figura 25** — Alimentação lógica do circuito
///
/// caption
Fonte: Autores
///
  

![11](../assets/imagens_relatorio/potcirc.png){: .center}
/// caption | <
**Figura 26** — Alimentação de potência do circuito
///  
/// caption
Fonte: Autores
///

![12](../assets/imagens_relatorio/act.png){: .center}
/// caption | <
**Figura 27** — Estrutura dos atuadores no circuito. 
///  
/// caption
Fonte: Autores
///

![12](../assets/imagens_relatorio/sens.png){: .center}
/// caption | <
**Figura 28** — Estrutura dos sensores no circuito. 
///  
/// caption
Fonte: Autores
///



## 7. Apêndice 03 – Documentação de *Software*  {#append-03}

O trabalho da engenharia de Software, neste projeto, será principalmente referente à documentação, desenvolvimento da solução de software e auxílio geral. Pelo maior quantitativo de membros, espera-se desenvolver documentação ampla e relevante ao projeto, de forma que comprove o trabalho integrado entre as engenharias.

### 7.1 Inovação {#inovacao}

No âmbito de Software, além da utilização de IA como possível auxílio a depender da discrepância e maneira de trabalho de cada membro, não foi pensada uma maneira de inovar a construção do robô ao utilizar Software. A equipe escolheu focar em consolidar estratégias de movimento, ataque e recuo do robô e moldar em casos de sucesso anteriores, favorecendo a estabilidade sobre inovação.

### 7.2 Diagramas {#diagramas}

A partir da elicitação de requisitos, a equipe de *Software* desenvolveu 6 diagramas: Estado, Atividade, Decisão, Pacotes, Fluxo de dados e Sequência. Os diagramas de pacote e atividades não puderam ser incluídos neste relatório por seu tamanho. Eles podem ser visualizados em [Diagrama de Pacotes](../diagramas/diagrama-pacotes.md) e [Diagrama de Atividades](../diagramas/diagrama_atividades.md) respectivamente. Os outros diagramas (Figuras 12-15) estão dispostos a seguir:

[![12](../assets/imagens_relatorio/image12.png){: .center}](../diagramas/diagrama-estados.md)
/// caption | <
**Figura 29** — Diagrama de Estados.
/// 
/// caption
Fonte: Autores
/// 

> Página principal: [Diagrama de Estados](../diagramas/diagrama-estados.md)

[![13](../assets/imagens_relatorio/image5.png){: .center}](../diagramas/diagrama-de-decisao.md)
/// caption | <
**Figura 30** — Diagrama de Decisão.
/// 
/// caption
Fonte: Autores
/// 

> Página principal: [Diagrama de Decisão](../diagramas/diagrama-de-decisao.md)


[![14](../assets/imagens_relatorio/image14.png){: .center}](../diagramas/diagrama-sequencia.md)
/// caption | <
**Figura 31** —  Diagrama de Sequência.
///  
/// caption
Fonte: Autores
///

> Página principal: [Diagrama de Sequência](../diagramas/diagrama-sequencia.md)

[![15](../assets/imagens_relatorio/image3.png){: .center}](../diagramas/diagrama-fluxo-dados.md)
/// caption | <
**Figura 32** — Diagrama de Fluxo de dados.
///
/// caption
Fonte: Autores
///

> Página principal: [Diagrama de Fluxo de Dados](../diagramas/diagrama-fluxo-dados.md)


## 8. Apêndice 04 – Autoavaliação dos integrantes  {#append-04}

### 8.1 PC1 {#autoavaliacao-pc1}

Durante o PC1, não foi coletada a autoavaliação dos integrantes a tempo da entrega do relatório. Porém, a tabela 8, a seguir, junta as contribuições individuais. Nenhum dos líderes fez queixa sobre os integrantes

| Integrante | Contribuições |
| :---: | ----- |
| Rodrigo | Guiar reuniões e acompanhamento de membros; Priorização de requisitos; Riscos (Categorização); Resolução de dúvidas de membros; Elaborar relatório de entrega PC1; Gerenciamento do WhatApp;  Comunicação entre equipes; Alinhamentos na concepção do robô; |
| Laís | Gestão de tesouraria, gastos, vaquinha; Revisão, correção e verificação cruzada de artefatos; Acompanhamento de membros Gerenciamento do WhatApp, Gitlab, GitPages; Elicitação de requisitos; Riscos (Categorização); Elaborar relatório de entrega PC1 |
| Samuel | Liderança de Estruturas; Decisões executivas na concepção do robô; Definição de componentes; Elicitação de requisitos Priorização de requisitos; Riscos (Categorização); |
| Davi | Liderança de Software; Divisão de tarefas, definição de prazos; Elicitação de requisitos; Elaboração de diagrama de estados; MD para diagrama; Cronograma |
| Ian | Liderança de Eletroenergia; Definição de componentes e Orçamento; Diagrama unifilar Elicitação de requisitos |
| Angelo | Definição de componentes Cálculos de energia Elicitação de requisitos |
| Matheus Sales | Cálculos de energia Elicitação de requisitos |
| Daniel | Decisões executivas na concepção do robô; Definição de componentes e orçamento; Elicitação de requisitos |
| Katharina | Modelagem em CAD do robô Elicitação de requisitos |
| Valentina | Lista de justificativas de escolhas dos componentes Cálculo de forças no CAD |
| Maria Eduarda | Elicitação e compilação de requisitos; Priorização de requisitos; Levantamento de riscos; Riscos (Categorização) Vários MDs para requisitos e riscos Padronização de requisitos |
| Raphael | Elicitação e compilação de requisitos; Priorização de requisitos; Levantamento de riscos; Riscos (Categorização); Vários MDs para requisitos e riscos Padronização de requisitos |
| Pedro | Elaboração de diagrama de estados; MD para diagrama; TAP Elicitação de requisitos |
| Brunna | TAP Elicitação de requisitos MDs para brainstorm e priorização |
| Guilherme | Redigir atas de reuniões a partir de fotos; Elicitação de requisitos; Diagrama de Sequência; MD para diagrama |
| Gabryel | Redigir atas de reuniões a partir de fotos; Diagrama de Fluxo de Dados; MD para diagrama |
| Diego | Diagrama de Decisão; MD para diagrama; Elicitação de requisitos |
| Marcos | Diagrama de Decisão; MD para diagrama |
| Nathan | Diagrama de Atividades; MD para diagrama |
| Larissa | Diagrama de Atividades; MD para diagrama; MD para benchmarking MD para análise de documentos TAP |
| Felipe | Gerenciamento do GitLab, GitPages; Esqueleto e padronização de diversos artefatos no GitLab Elicitação de requisitos; Correção de requisitos priorizados; MD para documentos. |
| Matheus Barros | Diagrama de Fluxo de Dados; MD para diagrama |
| Igor | Diagrama de Pacotes; MD para diagrama |
| Julio | Diagrama de Sequência; MD para diagrama |
| André | Elicitação de requisitos; EAP; MD para EAP; MD para análise de documentos e tarefas |
/// caption | <
**Tabela 8** — Contribuições ao PC1, por integrante
///
/// caption
Fonte: Autores
///

### 8.2 PC2 {#autoavaliacao-pc2}

Foram coletadas as autoavaliações e contribuições individuais - como declaradas pelos próprios integrantes - por meio de formulário Google Forms. As submissões podem ser acessadas diretamente por [planilha Google Sheets](https://docs.google.com/spreadsheets/d/1DYCvJ67zLzvFla4HZBZ0Hp2c1kDefZV8IMOolO_wrCo/edit?resourcekey=&gid=1986634348#gid=1986634348), ou por meio da tabela 9, a seguir.


| Nome  | Score | Formas como contribuiu |
| :------------------------------ | :---- | :------------------------------------------------------------------------|
| André João Cordeiro Gomes       | 10    | Ajudei na parte da pesquisa e na parte de desenvolvimento do código, mais especificamente, na parte reposicionamento do carrinho quando ele visualizar um inimigo. |
| Angelo Gabriel                  | 8     | Participei dos testes dos componentes do nosso robô e principalmente na parte da escolha da bateria ideal e seu carregador, realizando os cálculos necessários para sabermos se ela dará conta do que precisamos |
| Brunna Louise Martins Rocha     | 8     | No PC2, participei das discussões e das reuniões a respeito do projeto; pesquisei as especificações técnicas e bibliotecas / drivers para o multiplexador escolhido; e desenvolvi o código do driver da ponte h. |
| Daniel Ribeiro Gonçalves        | 8     | Eu sou o responsável pela montagem estrutural do robô, fui atrás de ferramentas, peças e serviços que seriam necessários para a montagem. Fiz o desenho CAD 3D das peças de transmissão, rodas e moldes para confecção dos pneus. Fiz um chassi para montagem de um protótipo e fazer os testes do robô. O tempo utilizado no projeto foi de pelo menos umas 2h diárias, fora os horários de aula. |
| Diego Carlito Rodrigues de Souza| 9     | 1. Capacitação de Markdown e Git para os membros da equipe de Estrutura e Hardware; 2. Auxílio no desenvolvimento do código do driver da ponte H. Contribuí na revisão do código e na criação de testes unitários. |
| Felipe Amorim                   | 9     | 1. Setup do projeto embarcado ESP/IDF no repositório; 2. Definição da arquitetura base e padrões de código do projeto embarcado; 3. Criação e distribuição de issues e tarefas de acordo com as features e módulos que deveriam ser implementados; 4. Revisão e validação dos pull requests de implementação dos demais colegas; 5. Implementação da camada de aplicação, controle de estado e das tasks de controle, sensor de distância e sensor de borda; 6. Implementação do comportamento de FUGA do robô; 7. Breves correções no tema da documentação no pages.|
| Gabryel Nicolas Soares de Sousa | 9     | Contribui com o desenvolvimento do módulo de fuga, testes, decisões de projeto e estratégias, capacitação de git e markdown para os alunos de Estruturas! |
| Ian Lima da Costa               | 9     | 1.Teste e integração dos sensores de distância e de borda no protótipo; 2. Teste dos motores para métrica do RPM|
| Igor Justino                    | 8     | Colaborei na criação de um curso de Markdown para a equipe de estrutura e ajudei a esclarecer dúvidas durante a produção da documentação. Na parte de software, trabalhei na lógica de reposicionamento do robô, implementei e documentei seus testes automatizados e validei a execução no QEMU. |
| Julio Roberto da Silva Neto     | 9     | Desenvolvi a infra FreeRTOS; Implementação do comportamento de busca do robô |
| Katharyna Lisboa                | 10    | Todas possíveis |
| Laís Soares                     | 8     | Divisão de tarefas, acompanhamento entre os grupos, gestão de tesouraria, elaboração do relatório, organização do gitPages, assistência ao líder |
| Marcos Castilhos                | 10    | Contribuí com os testes de ponte H e software da mesma. |
| Maria Eduarda Barbosa Santos    | 10    | Desenvolvi em dupla a pesquisa, os códigos da abstração do drive escolhido e os testes dele, além de correções no git pages. |
| Matheus barros do nascimento    | 8     | Participei no processo de teste e documenta o do comportamento de ataque |
| Nathan Abreu                    | 9     | Ajudei a deixar o código escalável e na integração do mesmo com o hardware físico e na interface de apoio.|
| Pedro Cabeceira de Freitas      | 8     | Ajudei no desenvolvimento da interface dos sensores e na construção do estado de ataque do robô. |
| Raphael Mendes da Silva         | 10    | Participei da organização da pesquisa dos componentes e seus drivers. Realizei a pesquisa do driver do sensor de distância, compreendendo o datasheet e o código do driver e aplicando-os numa abstração mais simples para devs sem conhecimento de embarcados. Realizei testes práticos do sensor conectado a uma ESP, testando a abstração na prática e realizando o ajuste fino dos parâmetros. Também participei da integração da abstração ao código central. Por fim, realizei a revisão e correção de algumas seções do Pages, principalmente referente aos componentes eletrônicos e drivers e seus respectivos testes, e busquei a regularização do registro das informações de estrutura. Todas essas ações foram realizadas junto da Maria Eduarda Barbosa Santos. Sem ela, não conseguiria fazer tudo isso. 
| Samuel Campos Rocha             | 7     | Documentei as decisões do chassi, rampa e conjunto de transmissão. |
| Valentina Brigido Gibson        | 7     | Contribui na tentativa de simulação das forças de reação do robô, contudo, devido ao alto nível de detalhamento da estrutura, apresentou um desafio em gerar uma malha suficientemente pequena afim de fazer as avaliações necessárias. Seguimos buscando um método eficiente. |
/// caption | <
**Tabela 9** — Score de autoavaliação e formas de contribuição de cada integrante ao PC2
///
/// caption
Fonte: Autores
///

## 9. Referências Bibliográficas {#referencias-bibliograficas}

1. VIANA, Rhander. **Plano de Ensino PI2 \- 2026-2**. FCTE, 2026\. Disponível em: [https://unbbr.sharepoint.com/:b:/s/ProjetoIntegrador2-Salageral/IQAZWf2\_6XH6TJGFnHFauCH6ATWbov0j45KAtork21tP\_PE?e=09KuGM](https://unbbr.sharepoint.com/:b:/s/ProjetoIntegrador2-Salageral/IQAZWf2_6XH6TJGFnHFauCH6ATWbov0j45KAtork21tP_PE?e=09KuGM). Acesso em: 13/09/2026;
2. VIANA, Rhander. **Regras \- Desafio Sumô de Robôs**. FCTE, 2026\. Disponível em: [https://unbbr.sharepoint.com/:b:/s/ProjetoIntegrador2-Salageral/IQCM5vm6i1sqSZDh1P1DKil\_ARNyFTtkjvivY4gxDaWDni0?e=HChp5i](https://unbbr.sharepoint.com/:b:/s/ProjetoIntegrador2-Salageral/IQCM5vm6i1sqSZDh1P1DKil_ARNyFTtkjvivY4gxDaWDni0?e=HChp5i). Acesso em: 13/09/2026; 
3. CANAL ENGRENAGENS. **EP4 \- Inclusão das peças de ataque e defesa**. YouTube, , 2 fev. 2021\. Disponível em: [https://www.youtube.com/watch?v=IGbUE9\_YX5Y](https://www.youtube.com/watch?v=IGbUE9_YX5Y). Acesso em: 13/09/2026; 
4. JSUMO \- M5 INDUSTRY MECHATRONICS. **Black Magic Mini Sumo Robot \- Motor & Wheel Assembly**. YouTube, , 21 jan. 2024\. Disponível em: [https://www.youtube.com/watch?v=3vYfPHC02I8](https://www.youtube.com/watch?v=3vYfPHC02I8).  Acesso em: 13/09/2026;
5. OLEG LYAN. **Robotex 2016 | BRS | 3kg Sumo | Official Airing Cut**. YouTube, , 1 abr. 2017\. Disponível em: [https://www.youtube.com/watch?v=KJM0JGKh0E0](https://www.youtube.com/watch?v=KJM0JGKh0E0). Acesso em: 13/09/2026;
6. Project Management Institute. (2017). **A guide to the Project Management Body of Knowledge** *(PMBOK guide)* (6th ed.). Project Management Institute.
7. DIAS, Katharina. **Relatório Técnico de Modelagem CAD \- PI2**. 2026\. Disponível em: [https://drive.google.com/file/d/1QB5PSuXGtVEj9l9CABcEDqCzvjWU7vmg/view?usp=sharing](https://drive.google.com/file/d/1QB5PSuXGtVEj9l9CABcEDqCzvjWU7vmg/view?usp=sharing)
8. RoboGames. **Unified Sumo Robot Rules**. Disponível em: [http://robogames.net/rules/all-sumo.php](http://robogames.net/rules/all-sumo.php). Acesso em 17/10/2026

 

## 10. Anexo 01 – Catálogo de componentes utilizados no projeto  {#annex-01}

A tabela a seguir detalha os componentes e quantitativos do projeto inicial do robô referente ao Ponto de Controle 1\. Com o tempo e desenvolvimento, podem ser necessários componentes e materiais adicionais.  
 

| Nome do Componente  | Quantitativo |
| :--- | ----- |
| Motor e Bateria \- Parafusadeira Furadeira The Black Tools TB12A 3/8 a Bateria Cor Amarelo Frequência 60Hz  | 2x |
| Pneu \- 60mm \- Rodas e Esteiras \- RoboCore |       4x |
| Roda \- HUB V2 \- eixo de 4mm  | 4x |
| Engrenagem \- Engrenagem Simples Asa 25 Passo 1/4 16 Dentes Kit 4 Peças | 2x |
| Corrente Comando Honda Pop 110i Biz 110i Original Did 25h | 1x |
| Módulo Ponte H bts7960 | 2x |
| Sensor de Distância a Laser VL53L1X de Alta Precisão 4 a 400cm | 3x |
| Multiplexador TCA9548A I2C 1 a 8 Canais | 1x |
| Placa de Circuito Perfurada Face Simples 10X10 C/ Borda Cobreada  | 1x |
| Processador ESP32-S3 | 1x |
| 05 Emendas Corrente Norma Asa 25-1 Passo 1/4 6,35mm | 1x |
| Silicone Platina 30 Shore A Mfm-platinum Sh30 Kit 200g | 1x |

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
|0.1| 17/10/2026| Versão Inicial | Laís Soares | | 
|0.2| 18/10/2026| Alterações de formato | Laís Soares | | 
|0.3| 19/10/2026| Add relatório CAD | Laís Soares | | 