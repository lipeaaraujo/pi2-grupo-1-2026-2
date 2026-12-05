---
title: Subsistema de Energia e Análise Operacional da Bateria
---

Relatório PC3 — Projeto Bumblebee (Robô de Sumô)

Disciplina: Projeto Integrador 2 (PI2) — 2026/2

Local: Brasília, DF

Equipe: Grupo 01 — Eletroenergia

Ano: 2026

## 1. Arquitetura de Alimentação, Proteção e Cabeamento

O subsistema de energia do robô Bumblebee foi projetado para operar a partir de uma **única bateria LiPo 3S**, alimentando dois barramentos derivados em paralelo: o **domínio de potência** (dois motores DC RS-550 de 12 V acionados por pontes H BTS7960) e o **domínio lógico** (microcontrolador ESP32-S3, multiplexador I2C TCA9548A, três sensores de distância ToF VL53L1X e quatro sensores de borda TCRT5000). Os esquemáticos completos constam no Apêndice 02 do Relatório PC2 (Figuras 19 a 22).

- **Domínio de potência**: a derivação principal entra por conector XT60 em série com um disjuntor de proteção (U1), atuando na proteção contra sobrecorrente e no seccionamento do barramento VCC_MOTORES das duas pontes H. Um regulador step-down LM2596 (U5) fornece a linha 5V_POTENCIA para a etapa de acionamento. Nos terminais de cada motor, capacitores de 2200 µF (25 V) e 100 nF em paralelo absorvem picos indutivos e filtram ruídos de comutação.

- **Domínio lógico e proteção**: a derivação lógica entra por conector XT60 passando por um MOSFET canal P (IRF9540) configurado para proteção contra inversão de polaridade, seguindo para um regulador LM2596 (U6) que gera 5V_LOGICA para o ESP32-S3. Os sinais PWM e de habilitação (enable) passam por optoacopladores PC817SW. Como ambos os barramentos compartilham a mesma bateria, as referências GND_LOGICA e GND_MOTORES convergem no polo negativo do pack (topologia estrela), minimizando o acoplamento de ruído nas trilhas sem constituir isolamento galvânico completo.

- **Margem dos reguladores e ajuste de bancada**: o consumo somado da eletrônica lógica (inferior a 500 mA) opera com ampla folga frente à capacidade contínua do LM2596 (~2 A sem dissipador extra), mantendo margem acima do dropout em toda a faixa útil da bateria (9,6 V a 12,6 V). Conforme validado nos ensaios de integração (Seção 7.6 do PC2), os quatro sensores de borda TCRT5000 foram transferidos para 5 V, eliminando a queda de tensão no pino 3V3 (que caía para 2,85 V e reiniciava a placa) e estabilizando-o em 3,29 V.

## 1.1 Adequação do cabeamento de potência

Para viabilizar o roteamento interno e o posicionamento definitivo da bateria no chassi metálico, realizou-se uma **extensão de 10 cm em ambos os cabos de alimentação** (positivo e negativo), totalizando 20 cm adicionais no laço de corrente. A extensão foi **soldada diretamente nos condutores originais da bateria**, empregando fios com seção transversal equivalente à do cabeamento de fábrica.


Mantendo-se seção equivalente à original, estima-se um acréscimo de resistência série da ordem de ~2 mΩ, elevando a resistência efetiva do conjunto de 30,0 mΩ para cerca de 32,0 mΩ. Como prática preventiva de operação em alta corrente, realiza-se a inspeção periódica do aquecimento das emendas e da integridade das conexões. Na montagem física, as soldas contam com isolamento reforçado por espaguete termo-retrátil (contra curto-circuito no chassi de alumínio), alívio de tensão mecânica e roteamento paralelo ou levemente trançado para reduzir a indutância parasita.

## 2. Especificações da Bateria e Integração Mecânica

A bateria original da furadeira de onde os motores foram reaproveitados foi descartada por apresentar taxa de descarga insuficiente para fornecer o torque exigido em combate (Seção 3.4 do PC2). Em substituição, selecionou-se a bateria **LiPo Leão Modelismo 3S 11,1 V 2200 mAh 30C**.

| Parâmetro Técnico | Especificação |
| --- | --- |
| Modelo / Química | Leão Modelismo — LiPo (Polímero de Lítio), configuração 3S (3 células em série) |
| Tensão nominal / máxima (100% SoC) | 11,1 V (3,70 V/célula) / 12,60 V (4,20 V/célula) |   |
| Tensão mínima recomendada sob carga | 9,90 V (3,30 V/célula; corte crítico absoluto em 3,00 V/célula / 9,00 V) |
| Capacidade nominal / útil recomendada (80%)| 2200 mAh (2,20 Ah) / 1760 mAh (1,76 Ah) — reserva de segurança:  440 mAh (20%) |
| Energia nominal armazenada | 24,42 Wh |
| Resistência interna medida / efetiva com extensão | 30,0 mΩ (pack) / ~32,0 mΩ (pack + extensão soldada de 10 cm em  cada polo) |
| Taxa e corrente máxima contínua | 30C — **66,0 A** contínuos (potência máxima teórica: 732,6 W) |
| Massa e dimensões (C × L × A) | **161 g** (~5,4% do limite de 3 kg) · **80 × 34 × 25 mm** |
| Conectores | Descarga XT60 / Balanceamento JST-XH (4 pinos) |
/// caption | <
**Tabela 1** — Especificações elétricas e mecânicas da bateria adotada.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## 2.1 Memória de cálculo dos parâmetros fundamentais

> **Corrente máxima contínua**: $I_{\text{máx}} = C × \text{Taxa} = 2,20 Ah × 30 = \textbf{66,0 A}$

> **Potência máxima teórica**: $P_{\text{máx}} = V_{\text{nom}} × I_{\text{máx}} = 11,1 V × 66,0 A = \textbf{732,6 W}$

> **Energia nominal armazenada**: $E_{\text{nom}} = V_{\text{nom}} × C = 11,1 V × 2,20 Ah = \textbf{24,42 Wh}$

> **Capacidade útil (80% DoD)**: $C_{\text{útil}} = 0,80 × 2200 mAh = \textbf{1760 mAh \ | \ \text{Reserva} (20\%): 440 mAh}$

> **Queda de tensão no pico teórico (50,9 A)**: $ΔV_{\text{pico}} = I_{\text{pico}} × \text{Ref} = 50,9 A × 0,032 Ω ≈ \textbf{1,63 V}$


## 2.2 Fixação mecânica no chassi

Com massa de **161 g** e dimensões compactas **(80 × 34 × 25 mm)**, a bateria contribui para manter o robô dentro do teto de 3 kg e facilita o posicionamento do centro de massa. A fixação interna é realizada por meio de **fita de alta aderência (capacidade nominal de até 5 kg)** combinada com **abraçadeiras de nylon** para retenção mecânica contra choques frontais e laterais. Na montagem, evita-se aperto excessivo sobre o invólucro flexível das células LiPo, impede-se contato com arestas metálicas, os dois motores e parafusos salientes e assegura-se acesso direto aos conectores XT60 e JST-XH para recarga no box.

## 3. Demanda do Regulamento e Simulação de Combate

Pelo regulamento vigente da competição, cada batalha é composta por **3 rounds de até 2 minutos**, totalizando um teto de **6 minutos** por confronto. A equipe disputará **2 batalhas garantidas** na fase inicial (até 12 minutos acumulados), podendo somar mais **1 batalha na semifinal** e **1 batalha na final** em caso de classificação — alcançando no máximo **4 batalhas (24 minutos)** ao longo de todo o torneio.

No firmware de controle, o acionamento dos motores limita o ciclo de trabalho em **40% de PWM no modo Busca** e libera **100% de PWM exclusivamente no modo Combate/Ataque**, quando o oponente é detectado e empurrado. Enquanto os ensaios de bancada sem carga registraram entre 0,51 A (30% PWM) e 2,10 A (rotação livre crescente), o parâmetro teórico de travamento (stall) conjunto adotado para dimensionamento dos dois motores RS-550 é de **50,90 A** — valor plenamente compatível com a capacidade de 66,0 A contínuos da bateria.

> **Carga consumida na batalha**: $Q_{\text{cons}} (mAh) = I_{\text{média}} (A) × 1000 × (t_{\text{min}} / 60)$

> **Autonomia contínua (80% DoD)**: $t_{\text{aut}} (min) = (1760 mAh / (I_{\text{média}} × 1000)) × 60$

> **Referências de autonomia contínua**: Busca (4,0 A) ≈ **26,4 min** · Misto (13,5 A) ≈ **7,8 min** · Severo (27,0 A) ≈ **3,9 min**

## 3.1 Simulação dos três cenários por batalha (3 rounds)

Partindo do pack carregado a 100% (12,60 V em repouso), a Tabela 2 sintetiza o desempenho elétrico em três perfis de duração por round: **Positivo** (≤ 30 s/round), **Padrão** (30 s a 1 min/round, calculado no teto de 3,0 min) e **Pior Cenário** (2 min/round em empurrão travado).


|Parâmetros Pós-Batalha (3 Rounds)| Positivo (≤ 30 s/round )| Padrão (30 s a 1 min/round) | Pior Cenário (2 min/round) |
| --- | --- | --- | --- |
| **Tempo total da batalha** |Até 1,5 min  | 1,5 a 3,0 min (base: 3,0 min) | 6,0 min (estouro do tempo) |
| **Corrente média estimada** | 10,0 A  | 13,5 A | 19,5 A |
| **Carga consumida (Q~cons~)** | **250 mAh** (11,4%) | **338 a 675 mAh** (15,3% a 30,7% ) | **1950 mAh** (88,6%) |
| **Carga restante (SoC)** | 1950 mAh (88,6%) | 1525 mAh (69,3%) | 250 mAh (11,4%) |
| **Tensão em repouso estimada (O.C.)** | ~12,30 V (4,10 V/célula) | ~11,88 V (3,96V/célula)| ~10,58 V (3,53V/célula) |
| **Tempo de recarga — Padrão 1C (2,2 A)** | 7,4 min | 20,0 min | 57,8 min (+ resfriamento)|
| **Tempo de recarga — Contingência 3,7 min 2C (4,4 A)** | 3,7 min | 10,0 min | 28,9 min (+ resfriamento) |
| **Diagnóstico pós-batalha** | <span style="color:green">Folga total</span> | <span style="color:green">Seguro (faixa funcional)</span> | <span style="color:red">Crítico (viola piso de 20%)</span> |
/// caption | <
**Tabela 2** — Simulação do balanço energético após 1 batalha completa nos três cenários definidos.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## 3.2 Impacto acumulado no torneio (até 4 batalhas)

- **Cenário Positivo (≤ 30 s/round)**: a bateria sustenta **todas as 4 batalhas em sequência sem recarga**. O consumo acumulado é de 1000 mAh, encerrando a final ainda com 1200 mAh (54,5% de carga, ~11,65 V).

- **Cenário Padrão (30 s a 1 min/round)**: no teto de 675 mAh por luta, o pack suporta as **2 batalhas iniciais seguidas sem ir à tomada** (consumo de 1350 mAh; restante de 850 mAh ou 38,6%, acima do piso de 20%), mas exige recarga obrigatória antes da semifinal (~20 min a 1C por luta ou ~10 min a 2C em emergência).

- **Pior Cenário (2 min/round travados)**: sustenta **apenas 1 batalha**, encerrando abaixo do limite seguro de 20% (11,4% restantes), com risco de afundamento crítico de tensão (~9,05 V sob pico no 3º round) e aquecimento das células. Exige ~5 min de resfriamento e recarga imediata (~58 min a 1C ou ~29 min a 2C) antes da segunda batalha.

## 4. Carregador iMax B6AC (80 W) e Gestão de Recarga

Para o gerenciamento de carga, utiliza-se o carregador balanceador **iMax B6AC (80 W) LiPro Balance Charger**, com alimentação direta em rede AC (110/220 V), suporte a baterias LiPo de 1S a 6S e balanceamento individual por célula via conector JST-XH.

- **Regime padrão adotado (1C — 2,2 A)**: configuração principal da equipe para preservar a vida útil e a segurança das células. Exige potência máxima de 27,7 W (12,6 V × 2,2 A), operando c,m folga frente aos 80 W do equipamento. Uma recarga completa (20% a 100%) leva entre 1h e 1h15min.

- **Regime de contingência (2C — 4,4 A)**: recurso reservado **exclusivamente para último caso**, caso o intervalo entre batalhas impeça a recarga a 1C. Exige 55,4 W (12,6 V × 4,4 A), plenamente suportados pelo carregador de 80 W.


> **Carga efetiva injetada (eficiência η = 92% na fase CV)**: $Q_{\text{real}} (mAh) = I_{\text{carga}} (mA) × (tmin / 60) × 0,92$

teste

> **Tempo de reposição**: $t_{\text{recarga}} (min) = (Q_{\text{cons}} / (I_{\text{carga}} × 0,92)) × 60 \ | \ \text{Taxa efetiva}: \textbf{2024 mA (1C)} \cdot \textbf{4048 mA (2C)}$


| Tempo na Tomada | Padrão 1C (2,2 A) — Q~real~ | % Reposta (1C) | Contingência 2C (4,4 A) — Q~real~| % Reposta (2C) | Combate Misto Recuperado (1C / 2C) |
|---|---|---|---|---|---|
| **5 minutos** | 169 mAh |    7,7% |   337 mAh |   15,3%  | + 0,75 min / + 1,5 min |  
| **10 minutos** | 337 mAh |    15,3% | 675 mAh |   30,7%  | + 1,5 min / + 3,0 min |   
| **15 minutos** | 506 mAh |    23,0% | 1012 mAh |   46,0% |  + 2,25 min / + 4,5 min |  
| **20 minutos** | 675 mAh |    30,7% | 1349 mAh |   61,3% |  + 3,0 min / + 6,0 min |   
| **30 minutos** | 1012 mAh  |  46,0% | 2024 mAh (teto) | 92,0% | + 4,5 min / Carga plena |
/// caption | <
**Tabela 3** — Capacidade efetivamente reposta (η = 92%) por intervalo de recarga em 1C e 2C.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## 5. Limite Mínimo Seguro para Entrada em Arena

Caso o cronograma impeça a recarga até 100%, o patamar mínimo para que o robô permaneça bem funcional (preservando o torque no 100% de PWM e evitando descarga abaixo de 20%) resulta da soma entre uma batalha padrão no teto (675 mAh), a reserva de segurança (440 mAh) e uma margem operacional para eventuais rounds acima de 1 minuto — totalizando **55% a 60% de carga (11,55 V a 11,60 V em repouso).**

Entrar abaixo de 11,40 V não é recomendável devido ao afundamento de tensão sob carga (voltage sag): como o pico teórico de 50,9 A sobre a resistência efetiva de ~32 mΩ derruba momentaneamente a tensão em cerca de **1,63 V**, um pack em 11,40 V já cai para cerca de **9,77 V** (abaixo do mínimo recomendado de 9,90 V sob carga) logo nos primeiros impactos, causando perda acentuada de torque e risco de degradação irreversível (inchaço) das células.

| Nível de Carga Inicial | Tensão em Repouso (Pack)| Tensão por Célula| Protocolo de Decisão no Box |
| --- | --- | --- | --- |
| **85% – 100%** (Ideal) | 12,20 V – 12,60 V | 4,07 V – 4,20 V | <span style="color:green">Ideal</span>: torque máximo e autonomia garantida mesmo em lutas longas|
| **55% – 84%** (Funcional) | 11,55 V – 12,19 V | 3,85 V – 4,06 V | <span style="color:green">Mínimo Funcional e Seguro</span>: suporta 1 batalha padrão (30 s a 1 min/round) com bom torque e sem violar o piso de  20%. |
| **45% – 54%** (Alerta) | 11,40 V – 11,54 V | 3,80 V – 3,84 V|  <span style="color:yellow">Limite de Emergência</span>: usar apenas se não houver alternativa; suporta vitórias rápidas (≤ 30 s/round), mas  perde força se a luta travar. |
| Abaixo de 45% (Crítico) | < 11,40 V | < 3,80 V | <span style="color:red">Proibido Entrar</span>: alto risco de afundamento de tensão sob 100% PWM, inchaço e dano permanente às células. |
/// caption | <
**Tabela 4** — Semáforo operacional de tensão mínima em circuito aberto antes de cada batalha.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

> **Regra de Ouro no Box**: realizar a leitura de tensão no carregador ou multímetro antes de cada confronto. Com **11,60 V ou mais** em repouso, a entrada na arena é segura. Abaixo desse patamar, realizar ao menos **10 minutos de carga a 1C (2,2 A)** ou **5 minutos a 2C (4,4 A)** antes de competir.

## 6. Protocolos de Segurança

- 1. **Carregamento e armazenamento**: operar o iMax B6AC sempre no modo **LiPo BALANCE** com o conector JST-XH acoplado, sobre superfície não inflamável e sob supervisão constante. Para períodos de inatividade entre testes, utilizar o modo **LiPo STORAGE** (~3,80 V/célula).
- 2. **Gestão térmica pré-carga**: jamais iniciar recarga de contingência a 2C (4,4 A) se o pack sair da arena acima de 40 °C; aguardar ~5 minutos de resfriamento ou iniciar o carregamento em 1C (2,2 A).

## 7. Simulações de Cenários Operacionais

Esta seção complementa o balanço energético das Seções 3 a 5 com simulações paramétricas do comportamento da bateria ao longo do torneio. Os gráficos foram obtidos a partir dos parâmetros elétricos adotados neste relatório (Tabela 1) e das correntes médias definidas na Seção 3, fornecendo uma base quantitativa consistente para a gestão energética durante a competição.

## 7.1 Premissas e modelo de cálculo

A Tabela 5 reúne os parâmetros usados em todas as simulações. As tensões em repouso foram obtidas por interpolação linear entre os pontos já apresentados nas Tabelas 2 e 4.

| Grandeza | Valor adotado | Origem |
| --- | --- | --- |
| Capacidade e piso de segurança | 2200 mAh; piso de 20% (440 mAh) | Tabela 1 |
| Resistência efetiva (pack + extensão)| 32 mΩ, constante | Seção  1.1 |
| Corrente de *stall* conjunta | 50,9 A (parâmetro teórico) | Seção 3 |
| Correntes médias de combate | 10 A (Positivo), 13,5 A (Padrão), 19,5 A (Pior) e 27 A (Severo)| Seção 3 |
| Corrente de recarga efetiva (η = 92%) | 2024 mA (1C) e 4048 mA (2C) | Seção 4 |
| Tensão em repouso × carga (SoC) | 100% = 12,60 V; 88,6% = 12,30 V; 85% = 12,20 V; 69,3% = 11,88 V; 55% = 11,55 V; 45% = 11,40 V; 11,4% = 10,58 V | Tabelas 2 e 4 |
/// caption | <
**Tabela 5** — Parâmetros adotados nas simulações.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

> **Carga consumida em uma batalha de 3 rounds**: $Q_{\text{cons}} = 50 · I_{\text{média}} · t_{\text{round}} \text{(mAh, com tround em minutos)}$

> **Tensão sob carga**: $V_{\text{carga}} = V_{\text{OC}}(SoC) − I × R_{\text{efetiva}}$

> **Tempo de recarga**: $t_{\text{recarga}} = (ΔQ / (I_{\text{carga}} × 0,92)) × 60\text{, como na Seção 4}$

O modelo desconsidera a variação da resistência interna com a temperatura, a ciclagem e o estado de carga, assume recarga linear e considera que o robô drena a corrente média durante toda a batalha. Os intervalos entre as lutas são hipóteses de simulação, não valores do cronograma da competição.

## 7.2 Torneio completo com recargas entre as lutas

O regulamento prevê até 4 batalhas ao longo do torneio (Seção 3). A Figura 1 compara a carga restante ao fim de cada luta em quatro estratégias: sem recarga (cenário Positivo e cenário Padrão no teto de 675 mAh por luta) e com recarga a 1C de 10 e de 20 minutos entre as lutas, no cenário Padrão.

![Carga restante](../assets/subs-energia/7.2.png)
/// caption | <
**Figura 1** — Carga restante (SoC) ao fim de cada luta ao longo do torneio, com e sem recarga a 1C entre as lutas.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///


- **Sem recarga**: o cenário Positivo atravessa as 4 lutas e termina com 54,5%. No cenário Padrão, a carga cai a 38,6% após a luta 2 e a 8,0% após a luta 3, abaixo do piso de 20%; a luta 4 não pode ser completada.

- **10 min a 1C entre as lutas**: o robô termina a luta 4 com 23,3%, acima do piso, mas entra nela com 54,0% (≈ 11,53 V), na faixa de Alerta da Tabela 4 e abaixo dos 11,60 V da regra de ouro da Seção 5.

- **20 min a 1C entre as lutas**: o consumo de cada luta (30,7%) é integralmente reposto e o robô entra sempre com 100%.

- **Intervalo mínimo**: para entrar em todas as lutas com pelo menos 60% de carga no cenário Padrão (teto), o intervalo entre as lutas deve ser de ≈ 11,4 min a 1C ou ≈ 5,7 min a 2C.

## 7.3 Afundamento de tensão sob corrente de travamento

A Seção 5 justifica o limite mínimo de entrada na arena pelo afundamento de tensão (voltage sag) sob corrente elevada. A Figura 2 aplica Vcarga = VOC − I × 32 mΩ de 0 a 50,9 A, para quatro níveis de carga, e compara o resultado com o mínimo recomendado sob carga (9,90 V, Tabela 1) e com o limite inferior da faixa útil citada na Seção 1 (9,60 V).

![Tensão do pack](../assets/subs-energia/7.3.png)
/// caption | <
**Figura 2** — Tensão do pack sob carga em função da corrente drenada, para diferentes níveis de carga inicial (R = 32 mΩ).
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

- No stall teórico (50,9 A), a queda de tensão é de ≈ 1,63 V, independentemente do nível de carga.

- Com 55% de carga (11,55 V em repouso), a tensão no stall é de 9,92 V, praticamente sobre o mínimo recomendado. Com 45% (11,40 V), chega a 9,77 V, já abaixo dele. Isso confirma o patamar de 55% a 60% da Seção 5 como o mínimo para entrar na arena.

- Mesmo com 11,60 V em repouso, a tensão no stall é de ≈ 9,97 V, uma margem de apenas ≈ 0,07 V sobre o mínimo recomendado. Por isso, entrar com menos que isso não é aconselhável.

## 7.4 Tempo de recarga necessário no box

A Figura 3 mostra o tempo na tomada necessário para (a) levar o pack a 60% de carga, patamar de entrada segura na arena (Seção 5), e (b) recarregá-lo integralmente, a partir de diferentes cargas ao sair da luta anterior, com as correntes efetivas de 1C e 2C (Seção 4).

![Tempo de recarga](../assets/subs-energia/7.4.png)
/// caption | <
**Figura 3** — Tempo de recarga a 1C e a 2C em função da carga ao fim da luta anterior.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

- Saindo com 30% de carga, bastam ≈ 19,6 min a 1C (≈ 9,8 min a 2C) para voltar a 60%. Saindo com 10%, situação próxima ao Pior cenário, são ≈ 32,6 min a 1C (≈ 16,3 min a 2C).

- A recarga completa leva de ≈ 32,6 min (saindo com 50%) a ≈ 58,7 min (saindo com 10%) a 1C, e metade disso a 2C.

- O cálculo é linear, como na Seção 4; na prática, a fase final de tensão constante tende a alongar a recarga até 100%. A recarga a 2C só deve ser iniciada com o pack abaixo de 40 °C (Seção 6).

## 7.5 Sensibilidade: corrente média × duração dos rounds

As correntes médias da Tabela 2 são estimativas, e a duração real dos rounds depende da dinâmica de cada luta. A Figura 4 varia as duas grandezas e mostra a carga restante após uma batalha de 3 rounds. Os círculos marcam o ponto em que o pack cruza o piso de 20%, e o losango marca o esgotamento da bateria.

![Carga restante](../assets/subs-energia/7.5.png)
/// caption | < 
**Figura 4** — Carga restante após uma batalha (3 rounds) em função da duração dos rounds e da corrente média.
///
/// caption 
Fonte: Elaborado pelos autores (2026).
///


- **10 A e 13,5 A**: com rounds de 2 min, a bateria termina a batalha com 54,5% e 38,6%, respectivamente, acima do piso.

- **19,5 A (Pior)**: o pack cruza o piso com rounds de ≈ 1,8 min e termina com 11,4% em rounds de 2 min.

- **27 A (Severo)**: o pack cruza o piso com rounds de ≈ 1,3 min e se esgota com ≈ 1,6 min.

- Com rounds de 2 min, a corrente média máxima que preserva o piso de 20% em uma batalha é ≈ 17,6 A (≈ 35,2 A se os rounds durarem 1 min). O risco dominante é, portanto, o empurrão travado em corrente elevada por tempo prolongado, e não a duração total do torneio — o que reforça a diretriz operacional de restringir o uso de 100% de PWM apenas aos momentos efetivos de empurrão no modo Combate/Ataque.

## 7.6 Síntese dos resultados e conclusões

| Indicador | Resultado | Referência |
| --- | --- | --- |
| Intervalo mínimo entre lutas (cenário Padrão, teto) para entrar sempre com ≥ 60%| ≈ 11,4 min a 1C; ≈ 5,7 min a 2C Figura 1 |   |
| Carga mínima de entrada para manter ≥ 9,90 V no *stall* | ≥ 55% (11,55 V); com 11,60 V a margem é de ≈ 0,07 V | Figura 2 |
| Tempo para voltar a 60% saindo da luta com 30% | ≈ 19,6 min a 1C; ≈ 9,8 min a 2C Figura 3 |  
| Corrente média máxima para 1 batalha de 2 min/round sem violar o piso| ≈ 17,6 A | Figura 4 |
/// caption | <
**Tabela 6** — Síntese dos resultados das simulações.
///
/// caption 
Fonte: Elaborado pelos autores (2026).
///

## Conclusões operacionais do subsistema de energia:

- A bateria LiPo 3S 2200 mAh 30C atende integralmente às demandas do regulamento (até 4 batalhas de 3 rounds), desde que respeitada a rotina de monitoramento de tensão em circuito aberto no box e a recarga entre confrontos conforme o perfil de duração das lutas.

- A operação padrão de recarga em 1C (2,2 A) no carregador iMax B6AC (80 W) garante a preservação das células ao longo do torneio, enquanto o regime de 2C (4,4 A) atua como contingência segura para intervalos reduzidos, respeitando o limite térmico de 40 °C.

- A observância do patamar mínimo de entrada de 11,60 V (~60% de carga) protege o pack contra afundamento excessivo de tensão sob corrente elevada e mantém torque competitivo durante os ciclos de 100% de PWM no modo Combate/Ataque.

## Histórico de Versões
| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 04/12/2026 | Página criada, portada do pdf do ângelo | [Laís Cecília](https://gitlab.com/laisczt) | |