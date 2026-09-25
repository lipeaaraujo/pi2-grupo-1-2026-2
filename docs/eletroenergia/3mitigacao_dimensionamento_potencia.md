# Mitigação de Ruído Eletromagnético e Dimensionamento do Estágio de Potência

## Introdução

O projeto elétrico de um robô sumô autônomo da classe de 3,0 kg requer um dimensionamento de potência preciso e a implementação de estratégias ativas de proteção contra transientes de tensão. Desde modo, este documento apresenta a análise matemática e teórica para a homologação do módulo de ponte H BTS7960, da bateria operando em sub-tensão (meta de 6,0 V efetivos) e dos capacitores de filtro, submetidos às altas cargas de um motor DC da classe RS-550. 

## Contexto

Como o combate autônomo de robôs impõe desafios técnicos ao hardware, durante as partidas, a máquina sofre colisões e picos de força que exigem o máximo dos motores e da estrutura. Dessa forma, a malha de potência lida com correntes elevadas que, por sua natureza, geram interferência eletromagnética. Sem um isolamento adequado, essas perturbações invadem os circuitos lógicos, o que causa falhas no processamento de decisões do robô.

## Objetivos

O objetivo é atestar a viabilidade técnica e a segurança do estágio de potência do chassi. Portanto, busca-se demonstrar, por meio de cálculos elétricos, que a arquitetura suporta as correntes de motor bloqueado (stall current) e atenua interferências de alta frequência, o que assegura a estabilidade do microcontrolador durante os embates.

## Supressão de Ruído Eletromagnético (EMI)

O ruído eletromagnético consiste em uma interferência elétrica indesejada que se propaga pelos cabos do circuito. Em motores de corrente contínua, essa variação surge do centelhamento gerado pelo atrito constante entre as escovas metálicas e o comutador giratório do eixo. Conforme abordado no material didático Motor elétrico [[2]](#referencias) (páginas 23 e 24) e na apostila Eletrônica de Potência e Acionamentos Elétricos [[1]](#referencias) (Páginas 18), essas faíscas mecânicas criam perturbações que podem produzir ruídos eletromagnéticos de interferência em circuitos eletrônicos.

Caso essa variação alcance a placa principal do projeto, o desempenho operacional do robô fica comprometido. Com isso, o microcontrolador interpreta esses picos de tensão como comandos falsos. Sendo assim, ocorrem travamentos no sistema e leituras incorretas dos sensores de borda. Conforme a apostila Eletrônica de Potência e Acionamentos Elétricos [[1]](#referencias) (páginas 54 e 55), a comutação de cargas requer estratégias de isolamento para manter a confiabilidade do hardware.

### Cálculo 1: Dinâmica de Carga dos Capacitores Cerâmicos (Motores)

Para atenuar os efeitos de ruído na origem, o projeto estipula a instalação de *6 capacitores cerâmicos de disco de 100 nF (50 V), distribuídos de forma simétrica: **3 capacitores para cada motor*. O primeiro componente irá conectar-se diretamente em paralelo, entre os terminais positivo e negativo. Os outros dois componentes posicionarão-se entre cada um dos terminais e a carcaça metálica do motor.

Conforme o artigo O que é um capacitor e qual a sua função? [[11]](#referencias), os capacitores consistem em elementos reativos que respondem à passagem de corrente através do acúmulo de cargas elétricas. A capacidade de armazenamento define-se como capacitância ($C$), cuja fórmula fundamental relaciona a carga máxima ($Q$) e a tensão ($V$), com unidade de medida em Farads (F):

$$C=\frac{Q}{V}\implies Q=C\cdot V$$

*Aplicação dos Dados do Robô (Armazenamento de Carga):*

*   *$C$*: Capacitância do componente ($100\text{ nF}$ ou $100\times10^{-9}\text{ F}$).
*   *$V$*: Tensão elétrica real da bateria LiPo 2S ($7,4\text{ V}$).

$$Q=(100\times10^{-9})\cdot7,4=0,74\times10^{-6}(\text{ C 0,74 }\mu\text{C})$$

Durante o período de carga transitório, a tensão no capacitor ($Vc$) aumenta de forma exponencial até estabilizar. O modelo matemático que rege este aumento de tensão apresenta-se a seguir:

$$Vc(t)=E\cdot\left(1-e^{-\frac{t}{T}}\right)$$

*Onde:*

*   *$Vc(t)$*: Tensão no capacitor no instante analisado (Volts, V).
*   *$E$*: Tensão total da fonte ($7,4\text{ V}$).
*   *$t$*: Instante de tempo em análise (segundos, s).
*   *$T$*: Constante de tempo do circuito (Tau).

A constante de tempo ($T$) torna-se essencial para calcular o instante exato em que o componente atinge a carga máxima. Com isso, o modelo matemático obtém-se pela multiplicação da capacitância pela resistência total do circuito ($T=R\cdot C$). Considera-se o capacitor completamente carregado no instante de $5T$.

*Aplicação dos Dados do Robô (Tempo e Tensão):*

Com a resistência intrínseca dos cabos e contatos estimada em $0,1\ \Omega$:

$$T=0,1\cdot(100\times10^{-9})=10\text{ ns}$$

Ao calcular a tensão exata no capacitor no instante $t=10\text{ ns}$ ($1T$):

$$Vc(10\text{ns})=7,4\cdot(1-e^{-1})=7,4\cdot(1-0,367)=7,4\cdot0,633\approx4,68\text{ V}$$

Ao calcular a tensão exata no instante de estabilização $t=50\text{ ns}$ ($5T$):

$$Vc(50\text{ns})=7,4\cdot(1-e^{-5})=7,4\cdot(1-0,0067)=7,4\cdot0,993\approx7,35\text{ V}$$

Em contrapartida, no exato instante em que o capacitor absorve a tensão, a corrente do circuito ($I(t)$) diminui proporcionalmente, visto que o componente drena a carga do pico de ruído:

$$I(t)=I\cdot\left(e^{-\frac{t}{T}}\right)$$

*Onde:*

*   *$I(t)$*: Corrente instantânea que flui no circuito (Amperes, A).
*   *$I$*: Corrente teórica inicial de pico ($I=\frac{7,4}{0,1}=74\text{ A}$).

Ao calcular a atenuação de corrente no instante $5T$ (50 ns):

$$I(50\text{ns})=74\cdot(e^{-5})=74\cdot0,0067\approx0,50\text{ A}$$

Dessa forma, a tensão remanescente espúria na carga ($Vr$) sofre uma queda complementar e desaparece, modelada pela equação abaixo:

$$Vr=E\cdot\left(e^{-\frac{t}{T}}\right)$$

*Conclusão do Cálculo 1:* Os cálculos atestam que, em apenas 50 nanossegundos ($5T$), a corrente de interferência decai de 74 A para aproximadamente 0,5 A, e a tensão se estabiliza. Essa velocidade de reação neutraliza as perturbações eletromagnéticas instantaneamente. Ademais, como os capacitores ligados à carcaça formam uma associação em série, a capacitância total equivalente entre os terminais e o terra é de $50\text{ nF}$ ($CT=\frac{100\cdot100}{100+100}$), o que drena os ruídos de modo comum diretamente para o isolamento.

### Cálculo 2: Filtro Passa-Baixa e Frequência de Corte

Além do armazenamento de carga, o conjunto atua como um filtro. Os circuitos dos filtros passivos passa-baixa são compostos por uma resistência e um capacitor conectados em série. A frequência na qual o filtro começa a atuar efetivamente recebe o nome de frequência de corte ($f_c$). De acordo com o documento Passive Low Pass Filter, o ponto de corte ocorre quando a reatância capacitiva iguala o valor da resistência do circuito.

A fórmula para encontrar a frequência de corte é:

$$f_c=\frac{1}{2\pi RC}$$

*Aplicação no Projeto do Robô:*

Ao adotar a resistência intrínseca dos cabos ($R=0,1\ \Omega$) e o capacitor cerâmico ($C=100\text{ nF}$):

$$f_c=\frac{1}{2\cdot3,1415\cdot0,1\cdot(100\times10^{-9})}$$

$$f_c=\frac{1}{6,283\times10^{-8}}\approx15,9\text{ MHz}$$

*Conclusão do Cálculo 2:* O sistema permite que a tensão contínua da bateria (0 Hz) passe para o motor sem interrupções. No entanto, o ruído gerado pelo centelhamento, que atua em frequências superiores a 15,9 MHz, sofre forte atenuação ("Stop Band"). Sendo assim, o filtro protege o microcontrolador contra as perturbações de alta frequência geradas pela tração.

### Cálculo 3: Estabilização de Tensão na Ponte H (Capacitores Eletrolíticos)
Para complementar a blindagem elétrica, o projeto utiliza *2 capacitores eletrolíticos de 2200 µF (um para cada módulo ponte H BTS7960), instalados diretamente nos terminais de alimentação de cada placa. O objetivo desses capacitores de alta capacidade é atuar como reservatórios locais de energia. Durante arranques abruptos ou impactos do robô, a resistência interna da bateria pode causar pequenas quedas de tensão (*voltage sags).

A energia total armazenada em Joules ($W$) por cada capacitor eletrolítico calcula-se pela fórmula de energia potencial elétrica:

$$W=\frac{1}{2}C\cdot V^2$$

*Aplicação dos Dados do Robô:*

*   *$C$*: Capacitância do capacitor eletrolítico ($2200\times10^{-6}\text{ F}$).
*   *$V$*: Tensão real da bateria LiPo 2S ($7,4\text{ V}$).

$$W=0,5\cdot(2200\times10^{-6})\cdot(7,4)^2$$

$$W=0,0011\cdot54,76\approx0,060\text{ Joules}$$

*Conclusão do Cálculo 3:* Cada ponte H dispõe de 0,060 Joules de energia imediata e $16,28\text{ mC}$ de carga de reserva ($Q=2200\mu\text{F}\cdot7,4\text{V}$). Essa reserva supre a demanda de corrente instantânea solicitada pelo motor nas frações de segundo iniciais do acionamento. Portanto, os capacitores eletrolíticos impedem que a tensão do barramento principal caia bruscamente, evitando a reinicialização (reset) do microcontrolador por falta de alimentação.

## Proteção contra Força Contra-Eletromotriz (Back-EMF)

A interrupção de energia do motor, controlada pela modulação PWM, causa o colapso do campo magnético interno. Esse evento induz um pico de tensão reversa capaz de danificar semicondutores. Conforme o artigo Diodo de Roda Livre na Supressão de Surtos [[6]](#referencias), a adoção de caminhos de fuga torna-se necessária para desenergizar indutores de maneira segura.

Em vez de adicionar componentes externos extras, o projeto apoia-se na arquitetura interna do controlador. Conforme os esquemáticos do fabricante no NovalithIC™ BTS7960 Datasheet [[7]](#referencias), os transistores do circuito integram diodos de corpo intrínsecos (body diodes) projetados para atuar como roda livre. Sendo assim, a corrente reversa retorna à bateria sem causar danos físicos ao driver.

## Dimensionamento Analítico da Malha de Potência

O cenário de maior demanda de potência ocorre no embate frontal, momento em que o robô empurra o adversário e as rodas travam contra o piso. Esse estado mecânico recebe o nome de "Motor Bloqueado" ou Stall.

### Cálculo 4: Corrente de Travamento (Stall Current)
Nesse instante de contato, a rotação do eixo zera, o que anula a força contra-eletromotriz que aliviava o circuito. A demanda de energia passa a obedecer à resistência dos fios de cobre do motor. Conforme o documento Lei de Ohm [[8]](#referencias), a corrente elétrica é diretamente proporcional à tensão e inversamente proporcional à resistência.

$$I_{stall}=\frac{V_{efetiva}}{R_a}$$

*Onde:*

*   *$I_{stall}$*: Corrente máxima de travamento (Amperes).
*   *$V_{efetiva}$*: Tensão efetiva subdimensionada no motor ($\approx 6,0\text{ V}$).
*   *$R_a$*: Resistência interna do motor. Padronizado com base na proporção do datasheet oficial do RS-550 ($12\text{ V} / 56,5\text{ A}$), a resistência fixa adotada em todo o projeto é de $0,212\ \Omega$.

*Aplicação no Projeto:*

$$I_{stall}=\frac{6,0}{0,212}\approx28,3\text{ A}$$

(A corrente total do robô, considerando os dois eixos travados simultaneamente, atinge $28,3 \times 2 = 56,6\text{ A}$.)

### Cálculo 5: Dissipação de Potência (Estresse Térmico)
Para atestar que o módulo de potência suporta esse pico e operará a frio, calcula-se o calor gerado pela sua resistência elétrica interna ($R_{DS(on)}$).

$$P_d=R_{DS(on)}\cdot(I_{pico})^2$$

*Onde:*

*   *$P_d$*: Potência dissipada em calor pelo módulo (Watts, W).
*   *$R_{DS(on)}$: Resistência de condução do módulo. O *datasheet da Infineon aponta o valor de $16\text{ m}\Omega$ ($0,016\ \Omega$).
*   *$I_{pico}$*: Corrente real ajustada que flui no travamento ($\approx28,3\text{ A}$).

*Aplicação no Projeto:*

$$P_d=0,016\cdot(28,3)^2=0,016\cdot800,89\approx12,8\text{ W}$$

Para consolidar essas métricas, a Tabela 1 apresenta o balanço de segurança entre as exigências do projeto e as capacidades nominais do componente escolhido.

| Parâmetro Físico | Demanda do Robô | Limite do Módulo BTS7960 | Justificativa de Segurança |
| :--- | :--- | :--- | :--- |
| *Corrente Máxima* | $\approx28,3\text{ A}$ (em colisão) | $43\text{ A}$ (Contínuo) a $60\text{ A}$ (Pico) | O módulo opera com excelente folga térmica (margem de segurança acima de 30%) durante os períodos curtos de contato. |
| *Dissipação Térmica* | $12,8\text{ W}$ (Gerados em colisão) | Corte automático aos $150^\circ\text{C}$ | O dissipador de alumínio transfere esses $12,8\text{ W}$ ao ar facilmente antes de atingir a temperatura de desligamento. |
/// caption | <
**Tabela 1** - Parâmetros Operacionais e Limites de Segurança do Driver BTS7960
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## Fonte de Energia e Sistema de Corte

A adoção de baterias LiPo 2S (7,4 V nominais, operando a cerca de 6,0 V efetivos médios sob carga PWM) de 2200 mAh e 35C de descarga possui a capacidade adequada para suprir essas demandas operacionais. Conforme a referência O que é uma Bateria LiPo? [[10]](#referencias), a capacidade contínua máxima requer a multiplicação de seus valores:

$$I_{max}=2,2\text{ Ah}\times35\text{C}=77\text{ A}$$

Em taxas de descarga de pico (burst rate), a eletroquímica dessa bateria permite correntes momentâneas superiores a 140 A. Por conseguinte, a fonte energética sustenta o acionamento dos dois motores sem quedas catastróficas de tensão no sistema.

*Discussão sobre o Disjuntor de Proteção (50 A vs 56,6 A de Estol):*

Para proteger o chassi contra curtos-circuitos francos na fiação principal, incorporou-se um Disjuntor Automotivo Rearmável de 50 A. Conforme o Cálculo 4 demonstrou, a corrente total exigida pelo robô durante um estol duplo (ambos os motores travados contra o oponente simultaneamente) atinge $56,6\text{ A}$. Operar com um disjuntor de 50 A introduz um risco consciente de disparo térmico caso o travamento se prolongue por vários segundos ininterruptos. A equipe assume esse risco temporário, aceitando a atuação do disjuntor como um limitador de segurança extra para os motores e a bateria. Caso os testes dinâmicos de arena demonstrem que disparos prematuros prejudicam os empurrões estratégicos do robô, o disjuntor de 50 A será diretamente substituído por um modelo de 60 A, que ainda resguarda os cabos AWG 12 sem estrangular o pico do estol duplo.

## Conclusão

As análises matemáticas apresentadas neste relatório atestam a viabilidade e a segurança do estágio de potência selecionado. A fundamentação teórica, traduzida em valores numéricos, demonstra o comportamento do circuito sob as exigências do combate autônomo. Dessa forma, a aplicação dos resultados no robô evidencia um sistema preparado para as variações elétricas da arena.

Em relação à mitigação de ruídos, os cálculos revelam que o conjunto de seis capacitores cerâmicos reage em apenas 50 nanossegundos e estabelece uma frequência de corte de 15,9 MHz. Esses parâmetros comprovam que as interferências de alta frequência geradas pelas escovas dos motores sofrem atenuação quase imediata, o que preserva a integridade dos sinais lógicos do microcontrolador. Além disso, a adição dos dois capacitores eletrolíticos garante uma reserva de 0,060 Joules por módulo de tração. Sendo assim, o circuito previne quedas de tensão no barramento de potência durante arranques repentinos.

No aspecto da tração térmica e elétrica, o cálculo de corrente indica picos reais próximos a 28,3 A por eixo durante colisões diretas. O driver BTS7960 suporta essa demanda operando isolado de forma segura e dissipa apenas 12,8 W de calor através do seu dissipador de alumínio. Por conseguinte, a bateria LiPo atende ao consumo exigido ao fornecer até 77 A contínuos, apoiada por um disjuntor de 50 A que desliga fisicamente o sistema, aceitando o risco calculado de desarmar apenas em caso de estol duplo muito prolongado (56,6 A).

Para consolidar o estudo, a Tabela 2 apresenta a síntese dos resultados obtidos e a justificativa prática de cada número na operação estrutural da máquina.

| Parâmetro Físico / Componente | Resultado Matemático Obtido | Aplicação e Observação Prática no Chassi |
| :--- | :--- | :--- |
| *Tempo de Carga ($5T$)* | $50\text{ ns}$ | Bloqueia falhas lógicas antes que o ruído afete o microcontrolador. |
| *Frequência de Corte ($f_c$)* | $15,9\text{ MHz}$ | Limpa o sinal e impede que frequências indesejadas retornem ao sistema. |
| *Reserva de Energia ($W$)* | $0,060\text{ Joules / Ponte H}$ | Sustenta o pico inicial de partida dos motores, o que evita o desligamento das placas. |
| *Corrente Prática de *Stall** | $\approx28,3\text{ A / eixo}$ | Exige potência alta, porém firmemente isolada dentro dos limites térmicos dos $43\text{ A}$ do módulo BTS7960. |
| *Dissipação de Calor ($P_d$)* | $12,8\text{ W}$ | O calor gerado cai substancialmente, sendo plenamente refrigerado pelo uso do dissipador original da placa. |
| *Corrente Total de Estol* | $56,6\text{ A}$ (Motores somados) | Aceita-se o risco temporário do disjuntor de 50 A atuar como fusível térmico lento em empurrões longos. |
/// caption | <
**Tabela 2** - Síntese dos Parâmetros Calculados e Impacto Operacional no Robô
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

Portanto, os cálculos validam a escolha de todos os componentes da lista de aquisição. O projeto atende aos parâmetros técnicos solicitados e consolida uma base eletrônica funcional e segura.

## Referências {#referencias}

* [1] IFMG. Eletrônica de Potência e Acionamentos Elétricos. Instituto Federal de Minas Gerais (IFMG). Apostila Técnica de graduação sobre semicondutores, comutação de cargas e transitórios de energia. 

* [2] SENAI / PORTAL DA INDÚSTRIA.*Motor elétrico. Confederação Nacional da Indústria. Material didático sobre a estrutura mecânica, centelhamento de escovas e ruídos eletromagnéticos em motores. 

* [3] TEXAS INSTRUMENTS. Understanding Bypass Capacitors. Dallas: TI Application Report, 2000. Referência acadêmica sobre reatância capacitiva aplicada à supressão de harmônicas. 

* [4] MUNDO DA ELÉTRICA. Capacitor: O que é e como funciona?. Mundo da Elétrica. Consulta teórica para embasamento prático da filtragem de ruídos elétricos na fonte geradora. 

* [5] INSTITUTO NEWTON C. BRAGA. Conheça as pontes H. Artigo de fundamentação teórica para o uso bidirecional de motores e chaves de estado sólido. 

* [6] BRASILTEC. Diodo de Roda Livre na Supressão de Surtos originados pela Desenergização de Indutores. Comunidade Brasiltec. Explicação técnica sobre caminhos de fuga (Flyback) e preservação de transistores MOSFET. 

* [7] INFINEON TECHNOLOGIES. NovalithIC™ BTS7960 - High Current PN Half Bridge Datasheet. Rev 1.1. Munique: Infineon AG, 2004. Documento base contendo o dimensionamento oficial dos transistores, limites de corrente e resistência real. 

* [8] INBRAEP. Lei de Ohm. Instituto Brasileiro de Ensino Profissionalizante. Publicado em 31 mar. 2026. Documento que descreve de forma matemática o comportamento da tensão, corrente e resistência de armadura. 

* [9] FIRST ROBOTICS COMPETITION. 2017 FIRST Robotics Competition Motor Information. Documentação oficial contendo os dados empíricos de consumo, torque e corrente de stall (travamento) do motor classe RS-550. 

* [10] PKNERGY. O que é uma Bateria LiPo?. Pknergy News. Artigo de referência química e de taxa C de descarga (Burst e Contínua) para o armazenamento de energia cinética em robótica.

* [11] MUNDO DA ELÉTRICA. O que é um capacitor e qual a sua função?. Mundo da Elétrica. Artigo de conceitos elétricos sobre armazenamento de energia eletrostática e cálculo de constante de tempo (Tau).

## Histórico de versão

| Versão | Data | Descrição | Autor | Revisor | 
| --- | --- | --- | --- | --- |
|1.0| 23/09/2026 | Elaboração do documento | Larissa Stéfane | Laís Soares |
|2.0| 24/09/2026 | Atualização tensão (7,4V) e padronização $R_a$ | Ian Lima | Laís Soares |
|2.1| 25/09/2026 | Correções de formatação | Laís Soares | |