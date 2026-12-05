# Relatório de Especificação Técnica: Subsistema de Eletroenergia \- Robô Zangão

## 1\. Objetivo

Esta revisão técnica visa estruturar e documentar o sistema de propulsão e controle do projeto Zangão, priorizando a confiabilidade operacional e a eficiência térmica do hardware. O foco principal é mitigar riscos de falha por sobrecorrente nos drivers de potência, garantir a imunidade do circuito lógico contra interferências eletromagnéticas (EMI) e quedas de tensão, e simplificar a malha elétrica para reduzir pontos críticos de falha.

## 2\. Decisão Técnica

Fica estabelecida a operação dos motores RS-550 em um regime inicial subdimensionado, com meta de redução para 50% em relação à tensão de projeto original (12V). 

## 2.1 Explicação de 50% da Potência

Usamos um miliohmímetro caseiro com LM1117 ajustável e resistor de $10\ \Omega$, alimentado por uma fonte de bancada ajustada para $3,5\ \text{V}$. Com o motor conectado, medimos $1,25\ \text{V}$ sobre o resistor. A corrente de teste foi:

$$I=\frac{1,25\ \text{V}}{10\ \Omega}=0,125\ \text{A}=125\ \text{mA}$$

Medimos a tensão diretamente nos terminais do motor em diferentes posições do eixo. A menor leitura estável foi $27,3\ \text{mV}$. Assim, a resistência estimada é:

$$R=\frac{27,3\ \text{mV}}{125\ \text{mA}}=0,2184\ \Omega\approx0,218\ \Omega$$

Com uma alimentação de $12\ \text{V}$, a corrente de travamento estimada por motor é:

$$I_{\text{travamento}}=\frac{12\ \text{V}}{0,2184\ \Omega}\approx55\ \text{A}$$

Para dois motores travados simultaneamente:

$$I_{\text{total}}\approx2\cdot55\ \text{A}=110\ \text{A}$$

Considerando que 110A é a corrente máxima do subsistema que conecta os motores, a ponte H e a ESP32, foi decidido na fase de planejamento que **o motor mantenha 50% da potência**, regulado por meio da utilização de software para regular a utilização do motor (PWM, pinos na ponte H destinados para o controle PWM), decisão carregada para o resto do planejamento elétrico.

Esses valores são estimativas de pico, não medições diretas a $12\ \text{V}$ nem correntes contínuas. A corrente real dependerá da queda de tensão da bateria, dos cabos e da ponte H. Para dimensionar o sistema, precisamos verificar a capacidade de pico por canal da ponte H e prever proteção contra travamento prolongado.

O diagrama na figura a seguir representa os testes realizados no motor.

![Mensagem sincrona](diagrama_50.jpeg){: .center}

/// caption | <
**Figura 1** — Diagrama da estrutura de testes. 
///
/// caption
Fonte: elaborado por Marcos Antonio.
///


O vídeo a seguir demonstra testes realizados pela equipe com um motor RS-550.
<iframe 
  width="560" 
  height="315" 
  src="https://www.youtube.com/embed/VkxPquoAJpc" 
  title="YouTube video player" 
  frameborder="0" 
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" 
  allowfullscreen>
</iframe>

Para viabilizar esta arquitetura sem perdas térmicas ou ineficiência de conversão, o sistema adota a ligação direta (*direct drive*) do barramento de energia aos drivers.

## 2.2 Baterias

 O projeto contará com duas baterias idênticas e independentes. Comercialmente, o uso de baterias LiPo 2S (7.4V nominais) satisfaz perfeitamente a premissa de subtensão, atuando como o limitador físico primário do sistema. A operação iniciará na faixa de redução de 50% (cerca de 6.0V efetivos), estabelecendo um ponto de partida padronizado. Com futuros ensaios práticos de bancada e validação da dissipação térmica, essa faixa poderá ser ajustada para limites ligeiramente superiores, desde que a corrente de *stall* permaneça comprovadamente dentro da margem segura do hardware 

* **Bateria de Potência:** Conectada diretamente às Pontes H para fornecer a corrente bruta dos motores, eliminando completamente o uso de conversores DC-DC pesados na linha de tração.  
* **Bateria Lógica:** Dedicada exclusivamente à alimentação do microcontrolador (ESP32-S3) e dos sensores, isolando o "cérebro" do robô das flutuações mecânicas de tração.

## 3\. Diagrama de Blocos

As figuras 2-6 a seguir representam o diagrama de blocos e os diferentes diagramas unifilares respectivos à estrutura eletrônica do robô. A seção a seguir, Justificativas e Dimensionamento, entra em detalhes sobre as escolhas tomadas.

![Mensagem sincrona](diagrama_de_blocos.jpeg){: .center}

/// caption | <
**Figura 2** — Diagrama de Blocos. 
///
/// caption
Fonte: elaborado por Ian Lima.
///

![Mensagem sincrona](alimentacao_logica.png){: .center}

/// caption | <
**Figura 3** — Alimentação lógica do circuito. 
///
/// caption
Fonte: elaborado por Ian Lima.
///

![Mensagem sincrona](alimentacao_potencia.png){: .center}

/// caption | <
**Figura 4** — Alimentação de potência do circuito. 
///
/// caption
Fonte: elaborado por Ian Lima.
///

![Mensagem sincrona](atuadores.png){: .center}

/// caption | <
**Figura 5** — Estrutura dos atuadores no circuito. 
///
/// caption
Fonte: elaborado por Ian Lima.
///

![Mensagem sincrona](sensoriamento.png){: .center}

/// caption | <
**Figura 6** — Estrutura dos sensores no circuito. 
///
/// caption
Fonte: elaborado por Ian Lima.
///

## 4\. Justificativas e Dimensionamento

### 4.1 Segurança Térmica e Proteção de Hardware

A corrente de *stall* (travamento de rotor) do motor RS-550 possui uma relação linear com a tensão aplicada. Ao reduzir a tensão nominal para metade, 6.0V, a corrente máxima de pico cai proporcionalmente de 56.5A para cerca de **28.2A** por motor. Como a Ponte H BTS7960 possui capacidade nominal de corrente de 43A, o sistema passa a operar com uma margem de segurança térmica superior a 30%. Isso garante que, mesmo em um cenário de empurrão frontal estático prolongado, o driver operará dentro de sua zona de conforto.

### 4.2 Isolamento Lógico e Tolerância à Flutuação de Tensão

A adoção de baterias gêmeas garante um isolamento galvânico perfeito. Na arena, a alta demanda de corrente dos motores gera quedas bruscas de tensão na bateria principal (*voltage sags*). Como o microcontrolador possui sua bateria independente, ele se mantém imune a esses *brownouts* e evita reinicializações acidentais durante a luta.

A variação de tensão inerente à descarga da bateria (ex: picos de 7.2V e quedas até 5.0V) não afeta a força de empurrão mecânica, já que o robô exige apenas uma pequena fração do torque máximo para vencer o atrito estático dos pneus.

### 4.3 Estabilidade e Proteção contra EMI

A comutação de motores escovados gera ruídos que podem invadir a lógica. Foram implementadas duas barreiras de filtro:

* **Filtro Passa-Baixa:** Soldagem de três capacitores cerâmicos de 100nF diretamente nos terminais de cada motor e na carcaça.  
* **Reserva de Arranque:** Adição de um capacitor eletrolítico de 2200µF na entrada de alimentação de cada ponte H para absorver os picos de demanda instantânea (*inrush current*) dos motores.

### 4.4 Proteção Lógica e de Inversão de Polaridade

Para prevenir incêndios e danos catastróficos, o isolamento físico de segurança opera em três frentes:

1. **Disjuntor Rearmável (50A):** Instalado na saída da bateria de potência. O valor de 50A garante proteção imediata para o tronco principal, que opera com picos somados de \~51A no estol, impedindo o derretimento do cabeamento elétrico.  
2. **Proteção de Polaridade da Potência:** Feita exclusivamente pelo formato assimétrico dos conectores XT60.  
3. **Proteção de Polaridade da Lógica:** O MOSFET IRF9540 foi isolado apenas no ramo de alimentação do microcontrolador, onde a corrente é mínima, operando a frio sem riscos de perdas térmicas.

### 4.5 Dimensionamento Energético e Autonomia

Com base nos cálculos de capacidade, o tempo de operação (autonomia) foi dimensionado dividindo a capacidade das baterias pela corrente média consumida nos cenários de arena:

* **Autonomia de Tração (Combate Intenso):** Considerando um consumo médio de 30 A (alto estresse mecânico) e uma bateria de potência de 2.2 Ah, o sistema oferece cerca de 0,073 h, garantindo **4,4 minutos contínuos** de empurrão (suficiente para as rodadas do torneio).  
* **Autonomia de Tração (Busca no Dojô):** Com os motores rodando mais livres (consumo médio de 5 A), a bateria suporta **26,4 minutos contínuos** de busca.  
* **Autonomia da Lógica:** Com uma bateria lógica de apenas 0.8 Ah (800 mAh) e um consumo constante de componentes de \~0.4 A, o ESP32 e os sensores operarão estáveis por **120 minutos contínuos** (2 horas), dispensando trocas frequentes.

## 5\. Lista de Materiais (BOM) Consolidada

| Item | Especificação Técnica |
| :---- | :---- |
| Baterias 7.4V (2x) | Packs idênticos e independentes (Ex: 2200mAh para potência e 800 mAh para lógica). |
| Conectores XT60 | Conexão de baixa resistência mecânica e proteção contra polaridade reversa na potência. |
| Disjuntor Rearmável | **50 A** (Proteção instantânea ajustada ao pico de 51A da tração dupla). |
| Motor RS-550 (x2) | Motores DC escovados (Operação reduzida e controlada via tensão). |
| Ponte H BTS7960 (x2) | Drivers de potência 43 A. |
| Capacitores de Filtro | Eletrolíticos de 2200µF (Ponte H) e Cerâmicos de 100nF (Motores). |
| Regulador de Lógica | CI Regulador Linear (LM2596) para rebaixar a tensão da lógica.  |
| MOSFET IRF9540 | Realocado exclusivamente para proteção de polaridade na linha do microcontrolador. |
/// caption | <
**Tabela 1** — Bill of Materials
///
/// caption
Fonte: Elaborado pelos autores(2026).
///

## Histórico de versão

| Versão | Data | Descrição | Autor | Revisor | 
| --- | --- | --- | --- | --- |
|1.0| 24/09/2026 | Elaboração do documento |  Ian Lima  |  |
|2.0| 24/09/2026 | Adição de vídeo embed e cálculos do 50%, formatação de cálculos | Rodrigo Orlandi | |
|2.1| 24/09/2026 | Adição de diagrama 1| Rodrigo Orlandi |  Laís Soares |