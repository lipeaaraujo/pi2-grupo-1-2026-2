---
title: Relatório - PC3
toc_depth: 5
---

# Relatório - Ponto de Controle 3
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

## Sumário

[TOC]

## 1. Introdução

O presente relatório consolida as atividades desenvolvidas pelo Grupo 1 da disciplina de Projeto Integrador II (PI2) durante o período de 23 de outubro a 4 de dezembro de 2026, correspondente à etapa final de desenvolvimento do robô autônomo de sumô Bumblebee, da categoria de 3 kg. A partir dos conhecimentos adquiridos e das soluções propostas nos Pontos de Controle anteriores, esta etapa teve como principal objetivo a concretização do projeto, por meio da montagem física, integração dos subsistemas e validação do funcionamento do robô em condições de competição.

Ao longo desse período, as frentes de trabalho atuaram conjuntamente na montagem mecânica, no desenvolvimento do software embarcado, na integração dos componentes eletrônicos e energéticos, na gestão de recursos e no acompanhamento da qualidade do projeto. O desenvolvimento envolveu sucessivos ciclos de testes, identificação de falhas e aplicação de soluções corretivas, exigindo adaptações tanto no planejamento quanto nas decisões técnicas inicialmente estabelecidas. Destacam-se os desafios relacionados ao sistema de transmissão, à integração eletromecânica, à adequação da massa do robô aos limites regulamentares e ao aprimoramento de seu comportamento autônomo.

O relatório apresenta, em ordem cronológica, a evolução das atividades realizadas até a entrega final do projeto, contemplando o acompanhamento semanal, as evidências de funcionamento, as atualizações da documentação técnica e os resultados obtidos na apresentação do Ponto de Controle 3 (PC3) e na competição. São apresentados também o levantamento dos custos finais, o plano de restituição financeira e as autoavaliações dos integrantes. Dessa forma, busca-se registrar não somente o produto desenvolvido, mas também as decisões, dificuldades, aprendizados e contribuições individuais e coletivas que fundamentaram sua construção.


## 2. Divisão Semanal - Desenvolvimento e Organização

Após feedbacks quanto à progressão do desenvolvimento do robô fornecidos no PC2, as equipes foram divididas em 5 frentes para o PC3:

1. Qualidade e Documentação;
2. Software e Integração;
3. Montagem e Mecânica;
4. Eletrônica e Energia;
5. Compras e Logística.

Cada uma das quais possui objetivos pré-definidos em reuniões realizadas nas segundas-feiras a serem atingidos. As seções a seguir são dedicadas a uma visão geral de cada período, com detalhes quanto à construção do robô começando na quarta semana.


### 2.1 Semana 1: 23/10 - 31/10

Durante esse período, as atividades foram concentradas na montagem mecânica e eletrônica do robô Bumblebee. Foram realizados ajustes na modelagem CAD, usinagem das rodas e engrenagens, montagem do sistema de transmissão e aplicação de silicone nos pneus. Na eletrônica, foram concluídos os testes de torque dos motores, o posicionamento dos sensores frontais, a recuperação das trilhas da ESP32-S3 e a integração do circuito de alimentação, permitindo seu funcionamento autônomo por bateria.

Entretanto, inconformidades na fabricação externa do chassi e a quebra da corrente de transmissão comprometeram o cronograma. A montagem incompleta da estrutura, juntamente com as dificuldades de posicionamento dos sensores de borda e conexão das pontes H, impossibilitou a realização dos testes de integração em bancada e arena. A semana foi encerrada com **66,7% de cumprimento do planejamento**, sendo classificada como **Em atraso**.

O acompanhamento em detalhes da semana 1 pode ser visto no link a seguir: [https\://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-10-23-a-31.md?ref\_type=heads](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-10-23-a-31.md?ref_type=heads)


### 2.2 Semana 2: 02/11 - 07/11

A semana teve como objetivo preparar o robô para os primeiros testes na arena. Foram realizados ajustes na rampa articulada, instalação dos suportes dos motores, adequações no chassi e fabricação de novos componentes por impressão 3D. Na frente de software, foram aprimoradas as estratégias de movimentação e leitura dos sensores, reduzindo o tempo do ciclo de leitura de aproximadamente 500 ms para 300 ms.

Os testes preliminares identificaram uma falha no acionamento de um dos motores, além da necessidade de aumentar o diâmetro dos pneus e melhorar a fixação e o isolamento térmico da bateria. Esses problemas impediram a realização do teste na arena previsto para 06/11, transferindo-o para a semana seguinte. O período apresentou **56% de cumprimento do planejamento**, sendo classificado como **Atenção**.

O acompanhamento em detalhes da semana 2 pode ser visto no link a seguir: [https\://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-02-a-07.md?ref\_type=heads](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-02-a-07.md?ref_type=heads)


### 2.3 Semana 3: 09/11 - 14/11

O período foi marcado pela continuidade da montagem física, adequação das rodas, instalação das correntes de transmissão e posicionamento dos quatro sensores de borda nas diagonais do robô. Também foram realizadas verificações dimensionais, confirmando a conformidade com os limites regulamentares. Na frente de software, foi desenvolvido um simulador integrado ao código de estratégia, permitindo validar comportamentos de busca, fuga e detecção de borda independentemente da disponibilidade do robô físico.

Apesar dos avanços, problemas de vibração dos motores, fixação da trava da rampa, dificuldades de acesso ao laboratório e a queima de uma ponte H impediram novamente os testes de integração na arena. Além disso, alterações no regulamento da competição exigiram a revisão do planejamento e das estratégias de combate. A semana apresentou **20% de cumprimento do planejamento**, o menor percentual registrado entre os períodos analisados, sendo classificada como **Em atraso**.

O acompanhamento em detalhes da semana 3 pode ser visto no link a seguir: [https\://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-09-a-14.md?ref\_type=heads](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-09-a-14.md?ref_type=heads)


### 2.4 Semana 4: 16/11 - 21/11

Nesta semana, foram solucionados importantes problemas relacionados à motorização, incluindo a substituição de uma caixa planetária danificada, o reparo da ponte H e a correção de conflitos na pinagem da ESP32. Também foram concluídas a montagem da placa eletrônica principal e a análise técnica da bateria para utilização em combate. No software, foram implementados e integrados à branch `main` o painel de telemetria via Wi-Fi, o controle dos servomotores, a rampa de aceleração e as melhorias nas estratégias de combate.

Com essas correções, foram realizados os primeiros testes autônomos com ambos os motores funcionando simultaneamente, validando comportamentos de busca, detecção de adversários e desvio de borda em uma pista improvisada. Entretanto, permaneceram pendentes os testes na arena oficial, o tensionamento das correntes, a calibração da trava da rampa e a validação completa da telemetria em hardware. A semana apresentou **66,7% de cumprimento do planejamento**, sendo classificada como **Atenção**.

O acompanhamento em detalhes da semana 4 pode ser visto no link a seguir: [https\://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-16-a-21.md?ref\_type=heads](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-16-a-21.md?ref_type=heads)


#### 2.4.1 Acompanhamento do Desenvolvimento - 21/11

O desenvolvimento do robô começou a dar frutos ao final desta semana, onde a eletrônica, estrutura e software começaram a ser testados juntos, visando o funcionamento completo do robô. Os vídeos a seguir demonstram o robô sem o capacete e placa de alumínio nos seus primeiros dias de funcionamento.

<iframe
  width="560"
  height="315"
  src="https://www.youtube.com/embed/jCb1HBkfNYI"
  title="YouTube video player"
  frameborder="0"
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture"
  allowfullscreen>
</iframe>

<iframe
  width="560"
  height="315"
  src="https://www.youtube.com/embed/VqZkEZbkd48"
  title="YouTube video player"
  frameborder="0"
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture"
  allowfullscreen>
</iframe>

Um elemento importante testados na semana foram implementação de programa acessível por Wi-Fi que forneça todos os dados que o robô percebe:

1. Quais sensores frontais estão ativos,
2. Estado atual do robô (ataque, fuga, etc).
3. RPM do motor,
4. Quais sensores de borda estão ativos.

A foto a seguir ilustra o site funcional.

![Painel Wi-Fi de monitoramento em funcionamento](../assets/imagens_relatorio/21nov_wifi_funcional.jpeg){: .center}

/// caption | <
**Figura 1** — Painel Wi-Fi de monitoramento em funcionamento.
///

/// caption
Fonte: Autores
///

Com a estrutura aproximando finalização, o robô foi pesado na maneira em que estava, e retornou aproximadamente 2,7 quilos, como retratado na imagem a seguir. Considerando que ainda faltavam o capacete e a rampa, ambos de impressão 3D, um brainstorming para a perda de peso resultou em dois possíveis planos:

* realizarmos mais furos no capacete sem comprometer a estrutura e realizar a impressão 3D da placa intermediária de alumínio,
* um plano alternativo de fazer a impressão 3D do capacete junto com a placa intermediária de alumínio.

A equipe eventualmente optou pela segunda opção.

![Pesagem do robô sem o capacete](../assets/imagens_relatorio/21nov_peso.jpeg){: .center}

/// caption | <
**Figura 2** — Pesagem do robô sem o capacete.
///

/// caption
Fonte: Autores
///


### 2.5 Semana 5: 23/11 - 28/11 (Semana PC3)

As atividades foram direcionadas à preparação do robô para a apresentação do Ponto de Controle 3 (PC3), realizada em 27/11. Foram instaladas as travas da rampa, aprimorado o isolamento dos componentes eletrônicos e realizados testes de tração e empurrão no tablado. No software, foram efetuadas correções na lógica de movimentação e interpretação dos sensores de borda, além da implementação da atualização de firmware via Wi-Fi (OTA) e consolidação do painel de telemetria.

O objetivo de apresentar o robô em funcionamento no PC3 foi alcançado. Contudo, durante a demonstração, foi identificado um erro que mantinha o robô em estado de giro contínuo, corrigido e revalidado no mesmo dia. A semana apresentou **78,6% de cumprimento do planejamento**, sendo classificada como **Atenção**.

O acompanhamento em detalhes da semana 5 pode ser visto no link a seguir: [https\://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-23-a-28.md?ref\_type=heads](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-23-a-28.md?ref_type=heads)


#### 2.5.1 Acompanhamento do Desenvolvimento


##### 2.5.1.1 - Dia 26/11
Aproximando-se da data limite, os testes do robô foram consolidados. Destacam-se testes relacionados ao comportamento do robô no código, como no vídeo a seguir, o robô estava utilizando força em excesso na hora de avançar, o quê causava que não tivesse tempo de analisar a borda branca e avançasse por ela.

<iframe
  width="560"
  height="315"
  src="https://www.youtube.com/embed/XX3wVM0FHow"
  title="YouTube video player"
  frameborder="0"
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture"
  allowfullscreen>
</iframe>

Outros ajustes incluem utilização do conhecimento proveniente pelo Wi-Fi embutido para alinhar os sensores de borda e frontais corretamente com os que estavam sendo utilizados no código, ajustes na eletrônica quanto aos conectores criados para serem usados ao invés de conexão direta, aplicação dos furos na estrutura, entre outros.


##### 2.5.1.2 - Dia 27/11 - PC3

Antecipando a apresentação, os furos para redução de peso foram concluídos, faltando apenas trocar a placa intermediária de alumínio por impressão 3D. Seu peso total ainda passava do limite aos 3,283 quilogramas, como ilustrado na imagem a seguir após os furos aplicados.

![Pesagem após a furação do capacete](../assets/imagens_relatorio/25nov_peso.jpeg){: .center}

/// caption | <
**Figura 3** — Pesagem após a furação do capacete.
///

/// caption
Fonte: Autores
///

A apresentação no PC3 foi a primeira demonstração de Bumblebee funcionando completamente, com o novo sistema de tranca de rampa por ferrolho e mola funcionando. O vídeo anexado a seguir demonstra a apresentação do pitch sugerido pelos professores, seguido do robô empurrando todos os obstáculos para fora da arena.

<iframe
  width="560"
  height="315"
  src="https://www.youtube.com/embed/JiGYJXVC6BU"
  title="YouTube video player"
  frameborder="0"
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture"
  allowfullscreen>
</iframe>


##### 2.5.1.3 - Dias 27/11 - 04/12

Após a apresentação do PC3, o robô foi desmontado para ajustes quanto à eletrônica e para instalar o capacete impresso por impressão 3D, o que infelizmente resultou em não funcionar no dia do torneio, 02 de dezembro de 2026\. O peso final de Bumblebee, no entanto, ficou dentro do esperado após o ajuste, ficando abaixo de 3kg com 2,95kg, ilustrado na imagem a seguir.



![Pesagem final do robô](../assets/imagens_relatorio/peso_final.jpeg){: .center}

/// caption | <
**Figura 4** — Pesagem final do robô.
///

/// caption
Fonte: Autores
///

O vídeo a seguir demonstra uma das partidas em que participou no torneio, depois da qual a equipe eventualmente decidiu retirá-lo do combate.

<iframe
  width="560"
  height="315"
  src="https://www.youtube.com/embed/h4V-WN2h13M"
  title="YouTube video player"
  frameborder="0"
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture"
  allowfullscreen>
</iframe>

Durante e depois da duração do torneio, foi identificado que o conector realizado pela equipe para conectar uma Ponte H com sua alimentação parou de funcionar. A equipe de eletrônica realizou uma conexão direta, após a qual o robô funcionou completamente, como ilustrado no vídeo a seguir.

<iframe
  width="560"
  height="315"
  src="https://www.youtube.com/embed/HzRF_FJ46H4"
  title="YouTube video player"
  frameborder="0"
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture"
  allowfullscreen>
</iframe>

O acompanhamento em detalhes desse último período pode ser visto no link a seguir [https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-30-a-12-04.md?ref_type=heads](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/qualidade/acompanhamento-2026-11-30-a-12-04.md?ref_type=heads).

### 2.7 Resumo das tarefas cumpridas

A figura a seguir demonstra o cumprimento do planejamento cruzado com a realização para cada semana.

![Cumprimento do planejamento semanal](../assets/imagens_relatorio/planejado_realizado.png){: .center}

/// caption | <
**Figura 5** — Cumprimento do planejamento semanal.
///

/// caption
Fonte: Autores
///


## 3. Atualizações da documentação técnica


### 3.1 Estrutura: CAD

* Sem paralamas, por causa do peso e erros de fabricação
* Impressão 3D do capacete
* Posicionamento da bateria
* Tirado servo motor, trocado por travamento de rampa com mola e ferrolho (não ilustrado no CAD, visível em full\_frontal.jpeg e vídeo de apresentação PC3)

![Vista explodida do CAD final](../assets/imagens_relatorio/final_explodido.jpeg){: .center}

/// caption | <
**Figura 6** — Vista explodida do CAD final.
///

/// caption
Fonte: Autores
///
![Vista em perspectiva do CAD final](../assets/imagens_relatorio/final_perspectiva.jpeg){: .center}

/// caption | <
**Figura 7** — Vista em perspectiva do CAD final.
///

/// caption
Fonte: Autores
///
![Vista frontal do CAD final](../assets/imagens_relatorio/final_frente.jpeg){: .center}

/// caption | <
**Figura 8** — Vista frontal do CAD final.
///

/// caption
Fonte: Autores
///
![Vista traseira do CAD final](../assets/imagens_relatorio/final_tras.jpeg){: .center}

/// caption | <
**Figura 9** — Vista traseira do CAD final.
///

/// caption
Fonte: Autores
///
![Vista frontal do robô montado](../assets/imagens_relatorio/full_frontal.jpeg){: .center}

/// caption | <
**Figura 10** — Vista frontal do robô montado.
///

/// caption
Fonte: Autores
///

#### 3.1.1 Desenhos técnicos

Desenhos técnicos cotados do CAD final, elaborados no SolidWorks:

1. [Robô montado](../assets/imagens_relatorio/desenhos-tecnicos/01-robo-montado.pdf)
2. [Vista explodida e tabela de componentes](../assets/imagens_relatorio/desenhos-tecnicos/02-vista-explodida.pdf)
3. [Chassi](../assets/imagens_relatorio/desenhos-tecnicos/03-chassi.pdf)
4. [Superior eletrônica](../assets/imagens_relatorio/desenhos-tecnicos/04-superior-eletronica.pdf)
5. [Capa](../assets/imagens_relatorio/desenhos-tecnicos/05-capa.pdf)
6. [Rampa](../assets/imagens_relatorio/desenhos-tecnicos/06-rampa.pdf)

### 3.2 Eletroenergia


#### 3.2.1 Diagrama unifilar e de blocos

Adição de Leds, botão de ligar e desligar, retirado servo motor

![Diagrama unifilar final](../assets/imagens_relatorio/diagrama_unifilar_final.jpeg){: .center}

/// caption | <
**Figura 11** — Diagrama unifilar final.
///

/// caption
Fonte: Autores
///
![Diagrama de blocos final](../assets/imagens_relatorio/diagrama_blocos_final.jpeg){: .center}

/// caption | <
**Figura 12** — Diagrama de blocos final.
///

/// caption
Fonte: Autores
///

#### 3.2.2 Subsistema de Energia

O relatório de subsistema de energia pode ser visto em [GitLab](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/main/docs/eletroenergia/subs-energia.md?ref_type=heads).


### 3.3 Software

O software embarcado, desenvolvido em C com ESP-IDF e FreeRTOS para a ESP32-S3, deu continuidade à arquitetura apresentada no PC2, baseada em tarefas de aquisição e controle e em uma máquina de estratégias de fuga, ataque, reposicionamento e busca. Durante o PC3, foram integradas as estratégias de combate, adaptada a lógica de leitura aos quatro sensores de borda posicionados nas diagonais e refinado o acionamento dos motores por PWM, incluindo a rampa de aceleração. Também foram corrigidos conflitos de pinagem entre os atuadores e implementados os recursos de sinalização por LEDs e acionamento por botão.

Para reduzir a dependência da disponibilidade do hardware, foi desenvolvido um simulador integrado ao arquivo `strategy.c`, possibilitando a avaliação de diferentes cenários de busca, ataque e fuga. A integração do firmware à montagem física permitiu complementar os testes simulados com ensaios de movimentação e detecção de borda no tablado, nos quais foram identificados problemas de calibração, velocidade de avanço e giro contínuo. As correções realizadas durante o período permitiram demonstrar o comportamento autônomo do robô na apresentação do PC3, evidenciando a importância da validação em condições reais.

Como recurso de diagnóstico, foi consolidado um painel de telemetria via Wi-Fi, destinado ao monitoramento durante os testes, com informações sobre os sensores, estados da estratégia e registros de execução. Após a apresentação do PC3, foi implementada a atualização de firmware por Wi-Fi (OTA), reduzindo a necessidade de acesso físico ao microcontrolador para novas gravações. Entretanto, os registros do período não comprovam a validação final do OTA em bancada nem de todas as medições de telemetria, permanecendo essas verificações como limitações da documentação apresentada.


## 4. Financeiro


### 4.1 Custos finais

Os custos totais do robô foram contabilizados e congelados no dia 04 de dezembro, totalizando R\$3.424,85. Este valor está consideravelmente acima do orçamento estimado durante o PC1. A discrepância pode ser atribuída à uma série de fatores:

1. Falha em considerar custos da bateria no orçamento inicial.
2. Destruição de componentes durante testes e montagem.
3. A estrutura planejada ter excedido o peso máximo de 3kg, necessitando esforço considerável para correção antes da competição.
4. Custos de componentes eletrônicos e hardware subestimados.
5. Necessidade de refazer as rodas.
6. Custos de ferramentas não considerados inicialmente.
7. Proposta de projeto mais complexa do que o esperado, em comparação a semestres passados da matéria de PI2.

Até o momento de submissão deste relatório, R\$302,31 foram coletados como doações de membros da equipe, não fatorados na vaquinha, o que traz o valor a ser dividido entre os 25 integrantes para R\$3.122,54, ou R\$124,90 por pessoa.


### 4.2 Plano de Restituição

Após a entrega final do projeto, e externamente ao escopo da disciplina, daremos início a etapa de restituição de custo. Nessa etapa, todos os componentes extra, materiais não utilizados, e ferramentas serão contabilizados, seus estados avaliados, para que o grupo possa decidir o que pode ser vendido. Possíveis compradores incluem os próprios integrantes do grupo, estudantes de engenharia que ainda não realizaram a(s) disciplina(s) de Projeto Integrador 1/2, professores ou clientes terceiros.


#### 4.2.1 Componentes íntegros e ferramentas

Componentes como a ESP-32, bateria, motores, rolamentos não usados, engrenagens, pontes-H, sensores e componentes eletrônicos são de alta demanda aos cursos de engenharia. Tornando possível a venda à integrantes da equipe, colegas, ou professores. Ferramentas não danificadas como o fazedor de rosca, tesoura e serras também entram nesta categoria

Pode ser destacada também a possibilidade de remontar as furadeiras (motores) e vendê-las a terceiros.

|Nome | Valor  |
|--------|--------|
| Motores | R\$139,80 |
| Engrenagens | R\$136,00|
| Esp32 | R\$77,78|
| Pneus para teste | R\$39,60|
| Rodas para teste | R\$71,60|
| Sensores tof | R\$296,25|
| Multiplexador | R\$9,95|
| Fazedor de rosca | R\$69,00|
| Pontes-H | R\$126,66|
| Sensores IR | R\$28,00|
| Bateria | R\$289,49|
| Carregador da bateria | R\$299,99|
| Sensores de corrente | R\$34,00|
| Fresa | R\$55,00|
| Parafusos, porcas, arruelas | R\$17,00 + R\$22,24 + R\$9,20 + R\$50,00 + R\$ 26,00 + R\$2,68|
| Capacitores |R\$12,00 |
| Resistor | R\$1,75|
| Mola da trava da rampa | R\$19,00|
| Tesoura | R\$24,99|
| Serra copo | R\$35,00|
| Suporte serra copo | R\$25,00|
| Sensores reserva | R\$40,50 + R\$25,00|
| Fonte da bateria | R\$10,00|
| Fusíveis | R\$6,00|
| Interruptor | R\$15,00|
| Trava de ferrolho | R\$47,00|
| Leds e resistores | R\$11,70|
| **Total** | **R\$2073,18**|
/// caption | <
**Tabela 1** — Componentes Íntegros e Ferramentas
///
/// caption
Fonte: Autores
///


#### 4.2.2 Componentes danificados, modificados e materia prima

A viabilidade de recuperação de custo de componentes danificados, \*mas não destruidos\*, modificados e materia prima parcialmente utilizada deve ser feita caso a caso.

|Nome | Valor  |
|--------|--------|
| Corrente | R\$79,90 |
| Emenda | R\$21,00 |
| Placa perfurada | R\$8,64 |
| Poliacetal | R\$111,82 |
| Rolamentos | R\$38,40 |
| Jumpers | R\$14,00 |
| Servo motores | R\$37,78 |
| Corrente extra | R\$90,66 |
| Fios e conectores | R\$26,00 + R\$13,40 + R\$5,70 + R\$21,57|
| Fita | R\$20,99 |
| Plug banana, terminal fêmea | R\$5,20 |
| Solda estanho | R\$22,00 |
| Cegueta | R\$10,00 |
| **Total** | **R\$527,06**|
/// caption | <
**Tabela 2** — Componentes danificados, modificados e materia prima
///
/// caption
Fonte: Autores
///


#### 4.2.3 Feitos sob medida

As rodas finais, chassi, rampa, capa são específicos ao projeto do robô e, por isso, alunos de PI2 de próximos semestres são o público com maior chance de ter interesse em comprá-los.

|Nome | Valor  |
|--------|--------|
| Molde das rodas | R\$80,00 + R\$99,00 |
| Chassi, capa, assoalho metálicos| R\$300,00 |
| Assoalho 3d | R\$20,00 |
| Suportes dos motores | R\$25,00 |
| Capa e assoalho novo 3d | R\$50,00 |
| **Total** | **R\$574,00** |
/// caption | <
**Tabela 3** — Componentes feitos sob medida
///
/// caption
Fonte: Autores
///


#### 4.2.4 Perdas irrecuperáveis

Valores relacionados a fretes, componentes destruídos e materiais consumidos devem ser considerados como irrecuperáveis.

|Nome | Valor  |
|--------|--------|
|Silicone | R\$64,87 |
|Pontes-H | R\$84,44 |
|Fretes | R\$33,66 + R\$11,10 + R\$12,99 |
|Serra copo | R\$48,50 |
|Vaselina | R\$11,50 |
|Encaixe dos servos motores | R\$5,00 |
|EVA | R\$5,99 |
| **Total** | **R\$278,05**|
/// caption | <
**Tabela 4** — Perdas irrecuperáveis
///
/// caption
Fonte: Autores
///


#### 4.2.5 Estimativas de restituição

Utilizando valores aproximados e atribuindo um percentual de restituição para cada categoria, obtemos os cenários a seguir

*Cenário pessimista*

Assumindo que somente são recuperados 50% do valor dos componentes integros, temos:

$$C_{\text{íntegros}} \cdot 0.5 \Rightarrow \text{R\$}2073,18 \times 0.5 = \text{R\$}1036,59$$

*Cenário médio*

Assumindo que são recuperados 70% do valor dos componentes integros, 40% dos modificados e materia prima:

$$C_{\text{íntegros}} \cdot 0.7 + C_{\text{modificados}} \cdot 0.4$$

$$\Rightarrow \text{R\$} 2073,18 \times 0.7 + \text{R\$}527,06 \times 0.4  = \text{R\$}1662,05$$

*Cenário Otimista*

Assumindo que são recuperados 80% do valor dos componentes integros, 60% dos modificados e 50% dos feitos sob medida temos:

$$C_{\text{íntegros}} \cdot 0.8 + C_{\text{modificados}} \cdot 0.6 + C_{\text{sob\_medida}} \cdot 0.5$$

$$\Rightarrow \text{R\$} 2073,18 \times 0.8 + \text{R\$}527,06 \times 0.6 + \text{R\$}574,00 \times 0.5 = \text{R\$}2261,78$$


### 4.3 Planilha de Tesouraria

Para o acompanhamento de despesas, estoque, e pagamentos à vaquinha, a equipe utilizou uma planilha pelo Google Sheets ao longo do semestre, acessível a todos os integrantes do grupo. Por ela foi possível registrar despesas, acompanhar dívidas individuais e movimentação da verba do grupo. Um template para essa planilha pode ser acessado em [https://docs.google.com/spreadsheets/d/1he7vv9QAUrh6G4PF8HUG9g6H2JC1aIxuiYlH95J6PKo/edit?usp=sharing](https://docs.google.com/spreadsheets/d/1he7vv9QAUrh6G4PF8HUG9g6H2JC1aIxuiYlH95J6PKo/edit?usp=sharing).

![Visão geral](../assets/tesouraria/geral.png){: .center}

/// caption | <
**Figura 13** — Visão geral.
///

/// caption
Fonte: Autores
///


#### 4.3.1 Funcionalidades

1.  **Vaquinha do grupo**: Valores de gastos são divididos igualmente à todos os integrantes. Valor de dívida/créditor são dispostos ao lado de seu nome.
2.  **Rastreamento de estoque**: Planilha para controle dos componentes em estoque.
3.  **Acompanhamento de despesas**: Tabela para acompanhar todas as despesas realizadas. Com data, responsável, descrição e valor
4.  **Previsão de despesas**: Tabela para acompanhar despesas previstas. Estas permitem ver valores estimados na aba geral.
5.  **Contribuição de membros**: Valores de contribuição de membros podem ser alterados por meio de pagamentos à caixa, ou automaticamente quando o membro realiza uma despesa.
6.  **Caixa**: Valor disponível na caixa que pode ser distribuido a membros.
7.  **Saídas da caixa**: Tabela para acompanhar sempre que um valor sai da caixa. Pode ser usado para ressarcir membros com crédito ou fornecer valor para uma despesa.
8.  **Doações**: Valores de contribuição opcional de membros. Descontam do total a ser dividido.


#### 4.3.2 O que a planilha não tem

Como não houveram problemas com membros saindo do projeto, ou deixando de pagar a vaquinha, não foi feita funcionalidade de ajuste dinâmico do número de membros.


#### 4.3.3 Configuração

1.  Na aba geral, adicione as informações de pix da caixa/responsável pela caixa.

![Informações do pix](../assets/tesouraria/infopix.png){: .center}

/// caption | <
**Figura 14** — Informações do pix.
///

/// caption
Fonte: Autores
///

2.  Na aba geral, adicione os nomes de cada integrante.

![Nomes dos integrantes](../assets/tesouraria/nomes.png){: .center}

/// caption | <
**Figura 15** — Nomes dos integrantes.
///

/// caption
Fonte: Autores
///

3.  Na aba geral, nas fórmulas "valor por pessoa" e "valor por pessoa previsto (approx.)", substitua o denominador pelo número de integrantes.

![Número de integrantes](../assets/tesouraria/num-de-pessoas.png){: .center}

/// caption | <
**Figura 16** — Número de integrantes.
///

/// caption
Fonte: Autores
///

4.  Nas abas "despesas" e "movimentação", adicione os nomes dos integrantes como opções dos drop-downs das colunas "responsável", "nome" e "receptor". As opções devem ser iguais aos nomes na aba geral.

![Nomes dos integrantes nos dropdowns](../assets/tesouraria/nomes-dropdown.png){: .center}

/// caption | <
**Figura 17** — Nomes dos integrantes nos dropdowns.
///

/// caption
Fonte: Autores
///

5.  Adicione proteções às planilhas. Para evitar edições acidentais ou maliciosas.


## 5. Auto-avaliação dos integrantes

Foram coletadas as autoavaliações e contribuições individuais \- como declaradas pelos próprios integrantes \- por meio de formulário Google Forms. As submissões podem ser acessadas diretamente por [planilha Google Sheets](https://docs.google.com/spreadsheets/d/1Hnc94iuj3U99yFW3UUvN0uHm9iPEmGDSpyERl7hbmuU/edit?usp=sharing), ou por meio da Tabela 5, a seguir.

| Nome | Nota | Formas como contribuiu |
| :---- | ----: | :---- |
| André João Cordeiro Gomes | 10 | Contribui com a licitação de requisitos, na documentação, e na parte de código, fiquei responsável pela parte de reposicionamento do carrinho. |
| Angelo Gabriel | 9 | Cuidei de toda a parte de energia do projeto, com os testes de bateria, relatórios e as simulações energéticas. Também contribuí em alguns momentos ajudando a parte de eletrônica. |
| Brunna Louise Martins Rocha | 9 | Documentei tudo o que foi feito ao longo das semanas de trabalho por meio de fotos, vídeos e relatórios de atividades, consolidando as informações em reportes semanais no GitLab. Suportei as outras frentes no que elas precisavam. |
| DANIEL RIBEIRO GONCALVES | 10 | No PC3 eu me dediquei ao máximo\! Fui o responsável pela montagem de toda a estrutura do robô, coloquei todas as ideias do papel na prática, conseguindo deixar ele conforme o planejado. Fiquei feriados, finais de semana nessa montagem para dar tempo. |
| Davi Pierre | 8 | No pc 3 eu participei principalmente nos ajustes relacionados a rampa do robô que estava com a trava com problemas e a curvatura estava errada, além disso participei na locomoção para a compra de peças necessárias para o robô. Também participei de forma mais superficial na área de software ajudando com alguns poucos ajustes |
| Diego Carlito Rodrigues de Souza | 8 | Contribuí nos relatórios semanais, auxiliei no registro de evidências para os relatórios e na montagem do robô. |
| Felipe Amorim de Araújo | 10 | \- Revisão, manutenção e calibração da estratégia final do robô \- Manutenção geral do código embarcado, revisão e aprovação de merge requests do time \- Suporte na montagem e testes do circuito eletrônico \- Testes fisicos e calibração individual dos sensores \- Criação do simulador para testar o comportamento do robô sem depender do robô físico \- Iteração de testes no simulador com ajustes na lógica de comportamento do robô \- Testes físicos no tablado, incluindo ajustes na estratégia conforme resultado dos testes \- Adição de métricas no painel wifi e compilação a distância do software embarcado via OTA \- Documentação técnica de software atualizada para o PC3 |
| Gabryel Nicolas Soares de Sousa | 9 | Com a continuação do desenvolvimento dos código, e com decisão de estratégias e avaliação de riscos |
| Guilherme Silva Dutra | 7 | Atuei na construção das estratégias de funcionamento do robô, mais precisamente na estratégia de fuga e ajudei a fazer alguns ajustes gerais. |
| Ian Lima | 9 | Verificação e montagem do circuito final |
| Igor Justino | 10 | Participação na Usinagem e Documentação |
| Julio Roberto da Silva Neto | 7 | paticipei dos testes e aprimoramento do comportamento do robô. |
| KATHARYNA LISBOA DIAS | 10 | CAD, desenho técnico, soluções para problemas encontrados e ajuda no que era possível. |
| Laís Cecília Soares Paes | 7 | Acompanhamento e registro de despesas, acompanhamento de processos (fotos, relatórios semanais), comunicação entre os grupos, relatório e plano de restituição. |
| Larissa Stéfane Barboza Santos | 9 | • Fiquei no grupo de documentação e qualidade, então praticamente tudo que aconteceu na montagem passou por mim em algum momento, pelo menos no registro. • Fui tirando foto de tudo durante a construção do robô, das peças soltas até ele montado, e depois subi tudo no Google Drive organizado por etapa, pra não virar um monte de imagem perdida no celular. • Documentei o que acontecia em cada dia no Google Docs, juntando o que cada área ia produzindo, e no fim subi a documentação em Markdown no GitLab, no formato que foi pedido. • Acompanhei a montagem inteira, do começo ao fim, inclusive os dias em que a gente saiu da faculdade depois das 22h. Fiquei junto até o pessoal terminar, porque alguém tinha que registrar e porque eu queria entender o que estava sendo feito. • Na eletrônica eu não sei muito, então não dava pra assumir parte técnica, mas fiz o que estava ao meu alcance. Ajudei a montar os jumpers que o Marcos usava nas conexões, por exemplo, seguindo o que ele explicava. • Gravei os vídeos dos testes, editei o material e subi no YouTube, e coloquei os links dentro da documentação pra complementar o que estava escrito. • Como eu estava presente em tudo, acabei conseguindo conferir se o que a gente documentava batia com o que estava realmente acontecendo no robô, que é meio o papel do grupo de qualidade. |
| Marcos Antonio Teles de Castilhos | 10 | Contribuí com toda parte elétrica e eletrônica do robô. Contribuí também com a parte de software e testes de software. |
| Maria Eduarda Barbosa Santos | 8 | Ajudei no software com programação em par com minha dupla, ajustamos a integração com o código do sensor de distância, desenvolvemos o código dos leds da primeira versão e também do botão. Ajudei também na montagem do robô, passei ideias de soluções ou apoio físico encapando fios, lixando partes, segurando ou secando algo do robô. Também desenvolvi o banner do robô junto com minha dupla e corrijimos de acordo com os feedbacks recebidos. |
| MATHEUS BARROS DO NASCIMENTO | 7 | Contribui no ajuste dos comportamentos do robô e desenvolvi o painel de monitoramento para o robô |
| Matheus Sales | 6 | Construção do robô e suporte de ideias |
| NATHAN BENIGNO PONCE DE ABREU | 9 | Ajudei na usinagem; Ajudei na documentação; Ajudei na elaboração dos estados do robô; Ajudei também na elaboração dos testes; Ajudei nos custos do robô. |
| PEDRO CABECEIRA DE FREITAS | 8 | Ajudei mais na parte de estrutura, fazendo a rampa, os furos dos parafusos, montagem da rampa, encaixe dos rodas, ajuste das correntes e em alguns testes de motor. |
| Raphael Mendes da Silva | 8 | Fiz com a Maria Eduarda Barbosa Santos o código dos LEDs e do botão de start e restart. Adaptei o código do sensor de distância do PC2 e participei na testagem dessa e de outras versões posteriores desse código. Ajudei o grupo de montagem ao montar o servo-motor. Ajudei o grupo de eletrônica a encapar os fios. Participei diversas vezes das sessões de montagem e conexão de fios tentando ajudar esporadicamente ao menos. No final do PC3, realizei o banner com a Maria Eduarda Barbosa Santos. |
| Rodrigo | 8 | 1\. Compras \- Transporte e dinheiro 2\. Auxílio na montagem \- Presença toda semana e decisões 3\. Feedback \- Quanto à organização, documentos elaborados pela equipe 4\. Coordenação \- Membros responsáveis pelo quê, focos necessários no trabalho e qual membro faz 5\. Elaboração do Pitch 6\. Desenvolvimento do relatório \- Com base em documentos elaborado pela equipe e na montagem 7\. Vídeo editado final do Robô |
| Samuel Campos Rocha | 10 | Liderei a área de Estruturas, ajudei no alinhamento da transmissão e projetei o sistema de trava da rampa. |
| Valentina Brigido Gibson | 8 | Achar uma solução para a trava da rampa, medição da distância entre os centros das rodas para dimensionamento da corrente, tensionamento do sistema de transmissão. |

/// caption | <
**Tabela 5** — Autoavaliação dos integrantes.
///

/// caption
Fonte: Autores
///


## 6. Conclusão

O desenvolvimento do Bumblebee possibilitou a aplicação integrada dos conhecimentos adquiridos ao longo da disciplina de Projeto Integrador II, resultando na construção de um robô autônomo de sumô funcional. A etapa final consolidou a integração dos subsistemas mecânico, eletrônico e de software, permitindo a demonstração do robô no PC3 e a adequação da massa ao limite regulamentar, com 2,95 kg após a substituição de componentes metálicos por peças impressas em 3D.

Embora o funcionamento tenha sido demonstrado em testes e na apresentação do PC3, o objetivo de competir plenamente no torneio oficial não foi alcançado em razão de uma falha de conexão na alimentação de uma ponte H. A correção realizada no mesmo dia restabeleceu o funcionamento do robô. Em 4 de dezembro, no duelo extra contra o Grupo 2, o Bumblebee venceu os dois rounds, evidenciando a recuperação do sistema sem alterar o resultado do torneio oficial. A experiência demonstrou que a capacidade de tração e o comportamento autônomo precisam ser acompanhados de confiabilidade elétrica, facilidade de manutenção e testes de integração após cada intervenção na montagem.

Do ponto de vista organizacional, a divisão em frentes de trabalho contribuiu para o acompanhamento das atividades, embora a concentração de responsabilidades, especialmente na equipe de Eletroenergia, e os retrabalhos tenham comprometido o cronograma e elevado os custos. Como lições aprendidas, destacam-se a necessidade de antecipar os testes físicos integrados, prever margens de massa e orçamento, aprimorar a acessibilidade dos componentes e distribuir as responsabilidades de forma mais equilibrada.

Apesar das dificuldades, o projeto proporcionou aprendizado técnico e prático, além de experiências de colaboração entre as diferentes áreas de engenharia. O Grupo 1 reconhece o empenho dos integrantes que contribuíram para transformar as soluções concebidas ao longo do semestre em um protótipo funcional, bem como a importância das limitações identificadas para o aprimoramento de projetos futuros.


## Histórico de Versões
| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
|0.1| 04/12/2026| Versão Inicial, port do docs |  [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |  [Laís Soares](https://gitlab.com/Laisczt) |
|1.0| 04/12/2026| Table of contents, Link do relatório de energia, fixes de latex |  [Laís Soares](https://gitlab.com/Laisczt) |  |

