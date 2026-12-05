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

## 2.2 Bateria e Distribuição de Alimentação

Na arquitetura elétrica definitiva do robô, o sistema é alimentado por uma **única bateria LiPo 3S (11,1 V nominais, 2200 mAh, 30C)**, responsável por suprir tanto o circuito de potência quanto o circuito lógico após o estágio de proteção (disjuntor térmico e chave geral):

* **Circuito de Potência (Alta Corrente — AWG 14):** conectado diretamente da saída do conjunto de proteção (11,1 V) aos drivers Ponte H (BTS7960) que acionam os motores de tração RS-550 (Motor D e Motor E), evitando perdas térmicas e conversores pesados na linha de tração. A limitação de potência dos motores é feita via controle PWM em software (teto de 50%).
* **Circuito Lógico (Baixa Corrente — AWG 22):** derivado da saída do estágio de proteção (11,1 V) para um **regulador de tensão step-down LM2596**, que fornece **5 V** estabilizados para o microcontrolador **ESP32-S3**, para a alimentação lógica das Pontes H BTS7960 e para os sensores de corrente **ACS712 30A**. A partir da ESP32-S3, o barramento de **3,3 V** alimenta o multiplexador I2C **TCA9548A**, os sensores de distância **VL53L1X**, os sensores de borda **TCRT5000** e a lógica das pontes H.

## 3\. Diagrama de Blocos e Diagrama Esquemático

As figuras 2 e 3 a seguir apresentam, respectivamente, o **Diagrama de Blocos** definitivo — com a separação entre o circuito de potência (AWG 14) e o circuito lógico (AWG 22) — e o **Diagrama Esquemático Elétrico (REV 3.0)** completo do robô. A seção 4 detalha as justificativas técnicas e o dimensionamento adotados.

![Diagrama de Blocos](diagrama_de_blocos.jpeg){: .center}

/// caption | <
**Figura 2** — Diagrama de Blocos do subsistema de eletroenergia.
///
/// caption
Fonte: elaborado por Ian Lima.
///

O diagrama de blocos organiza a eletrônica em cinco estágios principais: **Alimentação** (bateria LiPo 3S 11,1 V e regulador LM2596), **Proteção** (disjuntor térmico e chave geral), **Controle** (microcontrolador ESP32-S3 e multiplexador I2C TCA9548A), **Sensoriamento** (sensores de distância ToF VL53L1X e sensores de borda TCRT5000) e **Atuação** (drivers BTS7960 e motores RS-550 direito e esquerdo).

![Diagrama Esquemático](diagrama_esquematico.jpg){: .center}

/// caption | <
**Figura 3** — Diagrama Esquemático Elétrico completo (REV 3.0 — EasyEDA).
///
/// caption
Fonte: elaborado por Ian Lima.
///

O diagrama esquemático (REV 3.0) consolida a pinagem definitiva e os parâmetros elétricos medidos em bancada:

* **Microcontrolador (`U1` — ESP32-S3-DEVKITC-MINI):** alimentado em 5 V (`5V0`/`GND`), fornecendo 3,3 V aos periféricos com consumo medido de $I = 63{,}8\ \text{mA}$.
* **Sensores de Borda (`B1`–`B4` — TCRT5000):** 4 sensores (`BORDA_FRENTE`, `BORDA_TRAS`, `BORDA_ESQ`, `BORDA_DIR`) ligados a `GPIO4`, `GPIO5`, `GPIO6` e `GPIO7`, alimentados em 3,3 V ($I = 15{,}2\ \text{mA}$ por sensor; $V_{\text{borda}} = 0{,}12\ \text{V}$ e $V_{\text{sem\_borda}} = 3{,}23\ \text{V}$).
* **Multiplexador I2C (`MULTIPLEXADOR1` — TCA9548A):** conectado via `SDA` (`GPIO8`) e `SCL` (`GPIO9`), alimentado em 3,3 V ($I = 0{,}015\ \text{mA}$), gerenciando os canais `SC7/SD7`, `SC5/SD5` e `SC3/SD3`.
* **Sensores de Distância (`D1`–`D3` — ToF VL53L1X):** 3 sensores (`TOF_DIR`, `TOF_MEIO`, `TOF_ESQ`) conectados respectivamente aos canais 7, 5 e 3 do multiplexador, alimentados em 3,3 V ($I = 1{,}37\ \text{mA}$).
* **Drivers de Motor (`PH1`, `PH2` — Pontes H BTS7960):** `PONTE_H_DIR` controlada pelos pinos `L_PWM_DIR` (`GPIO13`), `R_PWM_DIR` (`GPIO14`) e `ENABLE_DIR` (`GPIO15`); `PONTE_H_ESQ` controlada por `L_PWM_ESQ` (`GPIO10`), `R_PWM_ESQ` (`GPIO11`) e `ENABLE_ESQ` (`GPIO12`).
* **Sensores de Corrente (`SC1`, `SC2` — ACS712 30A):** instalados em série na alimentação de potência dos motores (`VIN_BATERIA` para `VCC_DIR` e `VCC_ESQ`), alimentados em 5 V, com divisor resistivo ($R_1 = R_3 = 10\ \text{k}\Omega$; $R_2 = R_4 = 20\ \text{k}\Omega$) e filtro passa-baixa ($C_1 = C_2 = 100\ \text{nF}$) para adequar o sinal analógico aos pinos `GPIO1` (`IO1`) e `GPIO2` (`IO2`) da ESP32-S3.
* **LEDs de Status (`L1`–`L3`):** indicadores verde (`GPIO40`), amarelo (`GPIO39`) e vermelho (`GPIO38`) com resistores limitadores de $220\ \Omega$ (`R5`–`R7`).

## 4\. Justificativas e Dimensionamento

### 4.1 Segurança Térmica e Proteção de Hardware

A corrente de *stall* (travamento de rotor) do motor RS-550 varia linearmente com a tensão efetiva aplicada. Operando com a bateria LiPo 3S (11,1 V nominais) e limitação máxima de 50% de PWM nas pontes H, o pico de estol total estimado é de **50,90 A** (~25,45 A por motor). Como cada Ponte H BTS7960 possui capacidade nominal de 43 A, o sistema opera com margem de segurança térmica superior a 40% por canal, garantindo confiabilidade mesmo em empurrões frontais prolongados.

### 4.2 Regulação Lógica e Condicionamento de Sinais

A alimentação do circuito lógico é feita a partir da mesma bateria LiPo 3S por meio do regulador step-down **LM2596**, que mantém o barramento de 5 V estável frente às variações de tensão da bateria durante a descarga. Para a leitura de corrente dos motores, os módulos **ACS712 30A** (cuja saída varia em torno de 2,5 V até ~4,5 V em 5 V) passam por um divisor resistivo de $10\ \text{k}\Omega / 20\ \text{k}\Omega$ (fator $\frac{2}{3}$) acoplado a capacitores de $100\ \text{nF}$, garantindo que a tensão entregue aos pinos ADC da ESP32-S3 (`GPIO1` e `GPIO2`) permaneça dentro do limite seguro de 3,3 V e livre de ruído de alta frequência.

### 4.3 Estabilidade e Proteção contra EMI

A comutação de motores escovados gera ruídos eletromagnéticos que podem interferir na lógica. Para mitigar esse efeito, adotaram-se:

* **Separação de Bitolas e Barramentos:** cabos **AWG 14** dedicados exclusivamente ao circuito de potência (alta corrente) e **AWG 22** para o circuito lógico e de sinal (baixa corrente).
* **Filtro Passa-Baixa nos Motores:** soldagem de capacitores cerâmicos de 100 nF diretamente nos terminais de cada motor e na carcaça.
* **Reserva de Arranque:** adição de capacitores eletrolíticos de 2200 µF na entrada de alimentação das pontes H para absorver picos instantâneos de corrente (*inrush current*).

### 4.4 Proteção Elétrica e Seccionamento

Para prevenir danos ao hardware e garantir segurança operacional na arena:

1. **Disjuntor Térmico e Chave Geral:** instalados na saída da bateria LiPo 3S, permitindo o seccionamento físico completo do robô (potência e lógica) e proteção contra sobrecorrentes sustentadas no tronco principal.
2. **Proteção de Polaridade:** assegurada fisicamente pelo formato assimétrico dos conectores **XT60** na conexão da bateria.

### 4.5 Dimensionamento Energético e Autonomia

Com base na bateria definitiva **LiPo 3S 2200 mAh 30C** (11,1 V nominais, capacidade útil recomendada de 80% = 1760 mAh) e limitação de 50% de PWM, a autonomia contínua sem recarga intermediária é de aproximadamente (conforme detalhado em [Análise Operacional e Energética da Bateria em Combate](analise-bateria-combate.md)):

* **Regime Misto de Combate (corrente média de 13,5 A):** cerca de **7,8 minutos** contínuos — suficiente para sustentar uma batalha completa de 3 rounds de até 2 minutos.
* **Empurrão Severo Contínuo (corrente média de 27,0 A):** cerca de **3,9 minutos** contínuos.
* **Consumo da Lógica:** o conjunto ESP32-S3 ($63{,}8\ \text{mA}$), 4x TCRT5000 ($60{,}8\ \text{mA}$), TCA9548A ($0{,}015\ \text{mA}$), 3x VL53L1X (~$4{,}1\ \text{mA}$), LEDs e ACS712 representa uma fração reduzida frente à tração, não sendo fator limitante para a autonomia do pack.

## 5\. Lista de Materiais (BOM) Consolidada

| Item | Especificação Técnica |
| :---- | :---- |
| Bateria Principal (1x) | LiPo 3S 11,1 V — 2200 mAh — 30C. |
| Conectores XT60 | Conexão de alta corrente e proteção física contra inversão de polaridade. |
| Disjuntor Térmico e Chave Geral | Proteção contra sobrecorrente e seccionamento geral do circuito. |
| Regulador de Tensão (1x) | Módulo Step-Down LM2596 (11,1 V → 5 V para circuito lógico). |
| Microcontrolador (1x) | ESP32-S3-DEVKITC-MINI (alimentação 5 V, lógica 3,3 V). |
| Motor RS-550 (2x) | Motores DC escovados (tração direita e esquerda, limitados a 50% via PWM). |
| Ponte H BTS7960 (2x) | Drivers de potência 43 A (`PONTE_H_DIR` e `PONTE_H_ESQ`). |
| Multiplexador I2C (1x) | TCA9548A (canais 3, 5 e 7 para sensores ToF). |
| Sensor de Distância (3x) | ToF VL53L1X (`TOF_DIR`, `TOF_MEIO`, `TOF_ESQ`). |
| Sensor de Borda (4x) | TCRT5000 (`BORDA_FRENTE`, `BORDA_TRAS`, `BORDA_ESQ`, `BORDA_DIR`). |
| Sensor de Corrente (2x) | ACS712 30A com divisor resistivo (10 kΩ / 20 kΩ) e filtro RC (100 nF). |
| LEDs de Status (3x) | Verde, amarelo e vermelho com resistores de 220 Ω. |
| Capacitores de Filtro | Eletrolíticos de 2200 µF (Pontes H) e cerâmicos de 100 nF (Motores e filtros RC). |
| Cabeamento | Condutores AWG 14 (circuito de potência) e AWG 22 (circuito lógico). |

/// caption | <
**Tabela 1** — Bill of Materials
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## Histórico de versão

| Versão | Data | Descrição | Autor | Revisor | 
| --- | --- | --- | --- | --- |
| 1.0 | 24/09/2026 | Elaboração do documento | Ian Lima | |
| 2.0 | 24/09/2026 | Adição de vídeo embed e cálculos do 50%, formatação de cálculos | Rodrigo Orlandi | |
| 2.1 | 24/09/2026 | Adição de diagrama 1 | Rodrigo Orlandi | Laís Soares |
| 3.0 | 04/12/2026 | Atualização do diagrama de blocos, inclusão do diagrama esquemático (REV 3.0) e revisão técnica do texto e BOM para a arquitetura final (LiPo 3S, LM2596, ACS712) | [Diego Carlito](https://gitlab.com/DiegoCarlito), Ian Lima | [Brunna Louise](https://gitlab.com/brunna-martins) |