---
title: Dimensionamento do motor
---
<div style="text-align: center" class="large">
<p>Comparação de alternativas de motor e definição da relação de transmissão
<em>
<p>Subsistema de Estrutura

<p>Robô Zangão

<p>PI2 2026/2 Grupo 1</em>
</div>

## 1. Objetivo {#objetivo}

Este memorial documenta o processo de seleção do motor de tração do robô Zangão e o dimensionamento do conjunto escolhido. Primeiro são definidos os requisitos e critérios de seleção a partir das regras, da arena e do contato pneu-piso ([Seção 2](#requisitos)). Em seguida, seis alternativas de motor disponíveis para a categoria são levantadas ([Seção 3](#alternativas)), submetidas a uma triagem técnica baseada em potência, torque e velocidade ([Seção 4](#triagem)) e comparadas por uma matriz de decisão ponderada ([Seção 5](#matriz-de-decisao)). Por fim, o conjunto selecionado é dimensionado em detalhe: ponto de operação, relação de transmissão, correntes, autonomia e implicações nos requisitos do projeto (Seções [6](#dimensionamento) a [12](#conclusao)).

## 2. Requisitos, premissas e critérios de seleção {#requisitos}

### 2.1 Arena {#arena}

A arena é uma plataforma de madeira/compensado com área de combate preta de 1,80 m × 1,80 m, circundada por uma faixa branca de 0,20 m, totalizando 2,20 m × 2,20 m (Figura 1). A largura dessa faixa é a distância disponível para o robô parar após a detecção da borda, o que limita a velocidade máxima admissível ([Seção 7](#velocidade)).

![Dimensões do tablado](../assets/memorialmotor/img25.jpg){: .center}
/// caption | <
**Figura 1** — Dimensões da arena de combate.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

### 2.2 Coeficiente de atrito pneu-piso {#coeficiente-de-atrito}

O coeficiente de atrito (μ) define a força máxima que o robô consegue transmitir ao piso e, portanto, todo o dimensionamento. O valor μ = 0,8 adotado no PC1 foi revisado com base em dados de referência. Medições de fabricante de pneus de competição sobre MDF liso sem pintura (Tabela 1) indicam μ ≈ 1,30 para silicone [[1]](#referencias), de modo que 0,8 é conservador para silicone limpo sobre madeira lisa.

| Par de materiais / condição | μ | Fonte |
| --- | :---: | :---: |
| Poliuretano Shore A20 sobre MDF liso sem pintura | 1,75 | Fabricante (FingerTech) [[1]](#referencias) |
| Silicone sobre MDF liso sem pintura | 1,30 | Fabricante (FingerTech) [[1]](#referencias) |
| Borracha sobre MDF liso sem pintura | 1,05 | Fabricante (FingerTech) [[1]](#referencias) |
| Adotado para dimensionar motor e correntes (μ~máx~) | 1,3 | Caso crítico do motor |
| Adotado para frenagem na borda (μ~mín~) | 0,8 | Caso crítico de segurança |
/// caption | <
**Tabela 1** — Coeficientes de atrito de referência e valores adotados.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///



Entretanto, a arena real é de compensado pintado (preto na área de combate e branco na faixa), e o atrito efetivo depende do acabamento da tinta, da presença de poeira, da dureza e do acabamento do pneu moldado pela equipe (silicone platina 30 Shore A) e da condição dinâmica: com a roda patinando, o atrito cinético é menor que o estático. Por isso, adota-se uma faixa em vez de um valor único. O limite superior, μ~máx~ = 1,3, é usado no dimensionamento do motor, pois maior atrito exige mais torque e corrente. O limite inferior, μ~mín~ = 0,8, é usado na frenagem, pois menor atrito aumenta a distância de parada. Ambos devem ser substituídos pelos valores medidos na arena (Seção 11), em especial sobre a faixa branca, onde a frenagem ocorre.

### 2.3 Premissas de projeto {#premissas}



| Grandeza | Valor adotado | Justificativa |
| --- | :---: | :---: |
| Massa do robô (m) | 3,0 kg | Limite regulamentar [[2]](#referencias); caso crítico |
| Aceleração da gravidade (g) | 9,81 m/s² | — |
| Coeficiente de atrito (μ) | 0,8 a 1,3 | [Seção 2.2](#coeficiente-de-atrito) |
| Diâmetro da roda (D) | 50 mm (r = 0,025 m) | [Conjunto roda-pneu](./relatorio-roda-pneu.md); base comum de comparação |
| Velocidade de referência (vref) | 1,0 m/s | Dentro da janela de velocidade ([Seção 2.4](#criterios-de-selecao)) |
| Rendimento da corrente (ηc) | 0,95 | Valor conservador para correntes de rolos |
| Rendimento da caixa planetária (ηp) | 0,75 | Estimativa; usada apenas no eixo do motor |
| Tensão de alimentação (V) | 12 V | Bateria Li-ion 12 V, 1,3 Ah da parafusadeira |
| Tempo de reação à borda (tr) | 50 a 150 ms | Faixa entre meta de projeto e limite do RNF22 |
/// caption | <
**Tabela 2** — Premissas adotadas.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

Hipóteses simplificadoras: todo o peso do robô está sobre rodas motrizes (tração nas quatro rodas), os motores seguem o modelo linear de corrente contínua ([Seção 6.2](#modelo-do-motor)) e desprezam-se a resistência ao rolamento e a inércia rotacional.

### 2.4 Critérios de seleção {#criterios-de-selecao}

Com tração nas quatro rodas, a força horizontal máxima que o robô transmite ao piso antes de patinar é:


$$𝐹_{máx}~ = \mu_{𝑚á𝑥} \cdot 𝑚 \cdot 𝑔 = 1,3  \times  3,0 \times 9,81 \approx 38,3 N$$

Para comparar motores com relações de redução e rodas diferentes de forma justa, usa-se um critério de potência, que independe da redução e do diâmetro da roda. Pelo modelo linear do motor CC, um conjunto de tração com força de travamento F~s~ (medida no piso) e velocidade sem carga v~0~ tem potência mecânica máxima P~máx~ =

F~s~ · v~0~/4. Daí decorrem dois critérios, avaliados com v~0~ = v~ref~ = 1,0 m/s:

- **Critério de aderência (eliminatório)**: o conjunto deve ser capaz de levar as rodas ao limite de aderência, ou seja, F~s~ ≥ F~máx~. Isso equivale a:

$$𝑃_{𝑚á𝑥,𝑡𝑜𝑡𝑎𝑙} \geq \frac{𝐹_{𝑚á𝑥} \cdot 𝑣_{𝑟𝑒𝑓}}{4} = \frac{38,3 \times 1,0}{4} \approx 9,6 W$$



- **Critério de regime contínuo (classificatório)**: para empurrar continuamente sem sobreaquecer, a Pololu recomenda que motores CC com escovas operem com no máximo 25% da corrente de travamento [[3]](#referencias). Exigir F~máx~ ≤ 0,25·F~s~ equivale a:

$$𝑃_{𝑚á𝑥,𝑡𝑜𝑡𝑎𝑙} \geq 𝐹_{𝑚á𝑥} \cdot 𝑣_{𝑟𝑒𝑓} \approx 38 𝑊$$

- **Janela de velocidade (classificatório)**: a velocidade máxima deve ficar entre 0,8 m/s (limite inferior adotado pela equipe, considerando que a baixa velocidade figurou entre as causas frequentes de derrota na análise de competições do PC1) e 1,15 m/s (limite superior para parar na faixa branca com tempo de reação de 100 ms, [Seção 7](#velocidade)).

Complementam a seleção os critérios de disponibilidade e reposição no Brasil, custo do conjunto, massa e dimensões, e facilidade de integração mecânica, avaliados na matriz de decisão ([Seção 5](#matriz-de-decisao)).

## 3. Alternativas avaliadas {#alternativas}

Foram levantadas seis alternativas de motorização, cobrindo as soluções usuais na categoria de 3 kg: motorredutores compactos acoplados diretamente a cada roda (quatro motores) e motores de maior porte acionando os dois lados do robô (dois motores). A Tabela 3 reúne os dados informados pelos fabricantes e fornecedores.


| Alternativa | Qtd. | Rotação sem carga (rpm) | Torque de travamento | Corrente de travamento | Massa unit. | Preço unit. | Origem |
| --- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| A – Parafusadeira TB12A (RS550 + caixa planetária) [[4]](#referencias)[[5]](#referencias) | 2 | 350 | 19 N·m | ≈ 77 A (estimada) | a medir | ≈ R$$ 65 (com bateria) | Nacional, varejo |
| B – RoboCore 25GA370 12 V 500 rpm [[6]](#referencias) | 4 | 500 | 0,73 N·m | 7,5 A | 90 g | R$$ 56,90 | Nacional |
| C – JGB37-520 12 V 319 rpm [[7]](#referencias)[[8]](#referencias) | 4 | 319 | 0,11 a 0,19 N·m | 1,2 A | 144 g | n/d | Importado |
| D – Pololu 37D 30:1 12 V [[3]](#referencias) | 4 | 330 | 1,37 N·m | 5,5 A | 185 g | US$$ 44,95 | Importado |
| E – JSumo Titan 12 V 500 rpm SP [[9]](#referencias) | 4 | 500 | 0,51 N·m | 1,6 A | n/d | US$$ 27,00 | Importado |
| F – Motor de vidro elétrico tipo Mabuchi 12 V [[10]](#referencias) | 2 | 80 | 8 N·m | 25 A | n/d | R$$ 69,90 | Nacional, autopeças |
/// caption | <
**Tabela 3** — Alternativas de motor levantadas e dados de fabricante.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

Observações sobre os dados: a alternativa C é comercializada em marketplaces por diversos vendedores, e seu torque de travamento varia entre fornecedores para o mesmo modelo (1,1 kgf·cm [[8]](#referencias) a 1,9 kgf·cm [[7]](#referencias)); a alternativa B é indicada pelo próprio fabricante para robôs de 1,36 kg, com a advertência de não operar próximo do travamento [[6]](#referencias); a alternativa D constava sem estoque no fabricante na data da consulta [[3]](#referencias); e a corrente de travamento da alternativa A é estimada a partir dos dados da parafusadeira ([Seção 8](#estimativa-de-correntes)).

## 4. Triagem técnica {#triagem}

A Tabela 4 aplica os critérios da [Seção 2.4](#criterios-de-selecao) a cada alternativa. A razão T~req~ / T~s~ indica que fração do torque de travamento de cada motor é necessária para atingir o limite de aderência com μ = 1,3 e roda de 50 mm; valores acima de 25% excedem a recomendação de regime contínuo e valores acima de 100% indicam que o motor não consegue fazer a roda patinar.

| Alternativa | vmáx (m/s) | T~req~/T~s~ | Pmáx,total | Aderência (≥ 9,6 W) | Regime contínuo (≥ 38 W) | Janela de velocidade |
| --- | :---: | :---: | :---: | :---: | :---: | :---: |
| A – Parafusadeira | 0,92 | 3% | 348 W | Sim | Sim | Sim |
| B – RoboCore 25GA370 | 1,31 | 33% | 38 W | Sim | No limite | Não (exige roda de ~40 mm) |
| C – JGB37-520 | 0,84 | 128% | 6 W | Não | Não | Sim |
| D – Pololu 37D 30:1 | 0,86 | 17% | 47 W | Sim | Sim | Sim |
| E – JSumo Titan 500 SP | 1,31 | 47% | 27 W | Sim | Não | Não |
| F – Vidro elétrico | 0,21 | 6% | 34 W | Sim | Não | Não (exige overdrive ~4,8:1) |
/// caption | <
**Tabela 4** — Triagem técnica das alternativas (μ = 1,3; roda de 50 mm; vref = 1,0 m/s).
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

![Diagrama potência mecânica máxima](../assets/memorialmotor/img39.jpg){: .center}
/// caption | <
**Figura 2** — Potência mecânica máxima total de cada alternativa comparada aos critérios de aderência e de regime contínuo.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

A análise por alternativa é a seguinte:

- **A – RS550 + Caixa planetária:** atende a todos os critérios com ampla folga: 348 W, cerca de nove vezes o limite de regime contínuo, e velocidade de 1,10 m/s dentro da janela. Seus pontos fracos (massa, dimensões e integração da saída da caixa) não aparecem na triagem e são tratados na matriz de decisão e na Seção 11.

- **B – RoboCore 25GA370:** fica exatamente no limite de regime contínuo (38 W). Com a roda de 50 mm a velocidade seria de 1,31 m/s, acima do limite de parada; seria necessário usar rodas de cerca de 40 mm (1,05 m/s, T~req~ / T~s~ ≈ 26%). Tem a vantagem de ser nacional, leve e ter eixo de 4 mm compatível com o cubo de roda já listado no Anexo 01.

- **C – JGB37-520:** eliminada. Com 6 W no total, os quatro motores juntos não conseguem sequer levar as rodas ao limite de aderência; o robô perderia qualquer disputa de empurrão contra um adversário capaz de atingir esse limite.

- **D – Pololu 37D 30:1:** é a alternativa tecnicamente mais equilibrada entre os motorredutores compactos (47 W, 21% do travamento, 1,04 m/s), mas é importada, custa US\$$ 44,95 por unidade antes de frete e impostos e estava sem estoque no fabricante.


- **E – JSumo Titan 500 SP:** projetada especificamente para sumô, atinge a aderência, mas exigiria 47% do torque de travamento para empurrar continuamente e, com a roda de 50 mm, ultrapassaria a velocidade admissível. Também é importada.

- **F – Mabuchi 12V:** tem torque elevado e excelente disponibilidade no mercado nacional, mas é lento demais (0,21 m/s com a roda de 50 mm). Chegar a 1,0 m/s exigiria overdrive de cerca de 4,8:1, com coroa de aproximadamente 77 dentes (diâmetro primitivo de ~156 mm), inviável no envelope de 20 × 20 cm. Além disso, sua saída é um pinhão de 8 dentes que exige adaptador próprio.

## 5. Matriz de decisão {#matriz-de-decisao}

As cinco alternativas aprovadas no critério eliminatório foram comparadas por

uma matriz de decisão ponderada. Os pesos e as notas (1 = pior, 5 = melhor) foram atribuídos pela equipe com base nos dados das Seções [3](#alternativas) e [4](#triagem).

| Critério | Peso | A – RS550 + Caixa planetária | B – RoboCore | D – Pololu | E – JSumo | F – Mabuchi 12V |
| --- | :---: | :---: | :---: | :---: | :---: | :---: |
| Disponibilidade e reposição no Brasil | 25% | 5 | 4 | 1 | 1 | 5 |
| Custo do conjunto | 20% | 5 | 3 | 1 | 2 | 4 |
| Potência / margem de tração | 20% | 5 | 3 | 4 | 2 | 2 |
| Velocidade adequada à arena | 15% | 5 | 2 | 5 | 2 | 1 |
| Massa e dimensões | 10% | 2 | 5 | 3 | 3 | 1 |
| Facilidade de integração mecânica | 10% | 2 | 5 | 4 | 5 | 1 |
| Nota ponderada | 100% | **4,40** | 3,50 | 2,70 | 2,15 | 2,80 |
/// caption | <
**Tabela 5** — Matriz de decisão ponderada.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

Justificativa das notas: em disponibilidade, A e F são encontradas no varejo e em autopeças de todo o país, B em loja nacional especializada, e D e E dependem de importação. Em custo, A custa cerca de R\$ 130 pelos dois conjuntos, já com duas baterias, contra R\$ 227,60 pelos quatro motores de B e valores em dólar, acrescidos de frete e impostos, para D e E. Em potência, as notas seguem a Figura 2. Em velocidade, A e D ficam dentro da janela com a roda de 50 mm, enquanto B e E exigem trocar a roda e F exige overdrive inviável. Em massa e integração, B é a mais favorável (90 g, eixo compatível com o cubo já adquirido), enquanto A exige suporte e adaptador de eixo e F exige adaptação completa.


O conjunto da parafusadeira (A) obteve a maior nota (4,40), seguido pelo motorredutor RoboCore (3,50). A diferença decorre principalmente da logística, do custo e da margem de potência. A alternativa B permanece como opção de contingência nacional caso a integração mecânica de A se mostre inviável, desde que acompanhada da troca para rodas de cerca de 40 mm.

## 6. Dimensionamento do conjunto selecionado {#dimensionamento}

### 6.1 Dados do motor {#dados-do-motor}

O motor da parafusadeira é da classe RS550, também vendido como peça de

reposição. As especificações do fornecedor estão na Tabela 6 [[4]](#referencias). Como o fornecedor não informa torque nem corrente, adotam-se os dados do conjunto completo da parafusadeira The Black Tools TB12A (motor + caixa planetária), cuja saída é o ponto de acoplamento da corrente: n~0~ = 350 rpm e T~s~ = 19 N·m [[5]](#referencias).


| Parâmetro | Valor |
| --- | :---: |
| Tensões disponíveis | 10,8 / 12 / 14,4 / 16,8 / 18 / 21 / 25 V |
| Rotação sem carga | 21.500 a 29.000 rpm (conforme versão) |
| Potência nominal | 80 W |
| Comprimento × diâmetro do corpo | 75,1 mm × 37,2 mm |
| Eixo (diâmetro × comprimento) | 3,2 mm × 12 mm |
| Pinhão | 9, 11, 12, 13 ou 14 dentes |
| Distância entre furos de fixação | 25 mm |
| Preço unitário (reposição) | R$$ 46,56 |
/// caption | <
**Tabela 6** — Especificações do motor RS550 informadas pelo fornecedor.
///
/// caption
Fonte: Elaborado pelos autores
///

### 6.2 Modelo do motor de corrente contínua {#modelo-do-motor}

Motores CC de ímã permanente apresentam relação aproximadamente linear entre torque e rotação: o torque máximo (T~s~, torque de travamento) ocorre com o eixo parado e cai linearmente até zero na rotação sem carga (ω~0~) [[11]](#referencias). Como a caixa planetária apenas multiplica o torque e divide a rotação, o mesmo comportamento vale na sua saída:

$$𝑇_{(𝜔)} = 𝑇_{𝑠}(1 − \frac{\omega}{\omega_{0}})$$ 

A potência mecânica atinge o máximo na metade da rotação sem carga, onde o torque também vale metade do máximo:

$$𝑃_{𝑚á𝑥} = \frac{𝑇_{𝑠}}{2} \cdot \frac{\omega_{0}}{2} = \frac{𝑇_{𝑠} \cdot \omega0}{4}$$

$$\omega_{0} = \frac{2\pi \cdot 350}{60} = 36,65  rad/s \Rightarrow P_{máx} = \frac{19 \times 36,65}{4} \approx 174 W$$

Ressalta-se que T~s~ e ω~0~ nunca ocorrem simultaneamente: o produto T~s~ · ω~0~ nãocorresponde a uma potência real, sendo quatro vezes a potência máxima.

### 6.3 Torque necessário e margem {#torque}

Cada motor aciona as duas rodas de um lado pela corrente (relação k = 1). O torque por lado no eixo das rodas e o torque correspondente na saída da caixa planetária são:

$$T_{lado} = \frac{F_{máx} \cdot r}{2},\ T_{caixa} = \frac{T_{lado} \cdot k}{\eta_{c}}$$

A margem de torque e o ponto de operação durante um empurrão (rotação emque o motor entrega exatamente o torque do limite de aderência) são:

$$FS = \frac{T_{s}}{T_{caixa}},\ \eta_{op} = \eta_{0}(1 - \frac{T_{caixa}}{T_{s}})$$ 

| Grandeza | μ = 0,8 | μ = 1,3 |
| --- | :---: | :---: |
| Força máxima no piso (~Fmáx~) | 23,5 N | 38,3 N |
| Torque por lado (T~lado~) | 0,294 N·m | 0,478 N·m |
| Torque na saída da caixa (T~caixa~) | 0,310 N·m | 0,503 N·m |
| Fração do torque de travamento | 1,6% | 2,6% |
| Margem de torque (FS) | 61 | 38 |
| Rotação no ponto de operação (n~op~) | 344 rpm | 341 rpm |
/// caption | <
**Tabela 7** — Torque necessário e ponto de operação nos dois limites de atrito.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///


![Curvas de torque](../assets/memorialmotor/img48.jpg){: .center}
/// caption | <
**Figura 3** — Curvas de torque e potência na saída da caixa planetária e pontos de operação nos limites de aderência.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

Mesmo no pior caso (μ = 1,3), o conjunto empurra a cerca de 97% da rotação sem carga, utilizando pouco mais de 3% do torque disponível (Figura 3). O desempenho de empurrão é, portanto, limitado pela aderência e não pelo motor. Decorrem três consequências de projeto:

- **Não há travamento do motor em combate**. Como o pneu patina muito antes do torque máximo, o motor só opera travado em caso de falha mecânica (roda ou corrente presa).

- **A margem cobre toda a faixa de atrito**. A margem permanece acima de 30 mesmo com o maior μ de referência, de modo que o resultado da medição de atrito não compromete a escolha do motor.

- **A melhoria de desempenho está na aderência**. Os esforços devem se concentrar no pneu, na distribuição de massa e na limitação do patinamento por PWM, já que o atrito cinético (roda patinando) é menor que o estático.

## 7. Velocidade, aceleração e critério de parada na borda {#velocidade}

Com relação 1:1 na corrente, a velocidade máxima do robô (sem carga) é:

$$v_{máx} = k \cdot \omega_{0} \cdot r = 1 \times 36,65 \times 0,030 = 1,10 m/s$$

Como a força de tração é limitada pela aderência, a aceleração máxima é a~máx~ = μ·g, entre 7,85 m/s² (μ = 0,8) e 12,75 m/s² (μ = 1,3). O robô atinge a velocidade máxima em 0,09 a 0,14 s, percorrendo menos da metade do seu próprio comprimento.


### 7.1 Critério de parada na faixa branca {#criterio-de-parada}

Quando o sensor de borda detecta a faixa branca, o robô precisa parar ou inverter o sentido antes de percorrer os 0,20 m da faixa. A distância de parada é a soma do trecho percorrido durante o tempo de reação com a distância de frenagem, avaliada com o menor atrito (μ~mín~ = 0,8), que é o caso crítico:

$$d_{p} = v \cdot t_{r} + \frac{v^{2}}{2\mu_{mín}g} \leq 0,20m$$

Admite-se o sensor de borda na extremidade frontal do robô; cada centímetro de recuo do sensor em relação à ponta da rampa reduz esse limite na mesma medida. Isolando o tempo de reação, obtém-se o máximo admissível:

$$t_{r, máx} = \frac{0,20 - v^{2}/(2\mu_{mín}g)}{v} = \frac{0,20 - 0,077}{1,10} \approx 112ms$$

A Tabela 8 e a Figura 4 comparam relações de transmissão possíveis com o

kit de coroas ASA 25; valores de k maiores que 1 (overdrive) exigem coroa maior no eixo do motor.

| Relação k | Coroas (motor/eixo) | vmáx (m/s) | d~p~ com tr = 50 ms | d~p~ com tr = 150 ms | tr,máx | Situação |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 1:1 | 16 / 16 | 1,10 | 0,13 m | 0,24 m | 112 ms | **Atende** |
| 1,25:1 | 20 / 16 | 1,37 | 0,19 m | 0,33 m | 58 ms | Marginal |
| 1,5:1 | 24 / 16 | 1,65 | 0,26 m | 0,42 m | 16 ms | Não atende |
| 2:1 | 32 / 16 | 2,20 | 0,42 m | 0,64 m | — | Não atende |
/// caption | <
**Tabela 8** — Velocidade e distância de parada para diferentes relações de transmissão (μ = 0,8).
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

![Distância de parada em função da velocidade](../assets/memorialmotor/img53.jpg){: .center}
/// caption | <
**Figura 4** — Distância de parada em função da velocidade máxima para diferentes tempos de reação, comparada à largura da faixa branca.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

Adota-se a relação 1:1, que atende ao critério de parada com tempo de reação

de até 112 ms, permite usar coroas idênticas nos dois eixos, simplificando fabricação e reposição, e mantém velocidade suficiente para atravessar a área de combate de 1,80 m em cerca de 1,6 s. A relação 1,25:1 só deve ser considerada se os ensaios comprovarem μ ≥ 0,8 sobre a faixa branca e tempo de reação real inferior a 50 ms. Com μ = 0,6, a distância de parada a 1,10 m/s sobe para 0,16 m (t~r~ = 50 ms) e 0,21 m (t~r~ = 100 ms), o que reforça a necessidade de medir o atrito sobre a tinta branca. Observa-se ainda que o limite de 150 ms do RNF22 resulta em distância de parada de 0,24 m, superior à faixa; recomenda-se revisá-lo ([Seção 10](#implicacoes)).

## 8. Estimativa de correntes e compatibilidade elétrica {#estimativa-de-correntes}

### 8.1 Parâmetros estimados do motor {#parametros-do-motor}

A partir dos dados da parafusadeira, estimam-se a relação de redução da caixa e os parâmetros elétricos do motor pelo modelo CC ideal [[11]](#referencias), adotando a versão de 12 V com o limite inferior da faixa de rotação informada (21.500 rpm):

$$i = \frac{n_{m0}}{n_{0}} = \frac{21500}{350} \approx 61,4,\ T_{s,m} = \frac{T_{s}}{i \cdot \eta_{p}} = \frac{19}{61,4 \times 0,75} \approx 0,41 N \cdot m$$

$$K_{t} \approx \frac{V}{2251} \approx 0,0053 N \cdot m/A,\ I_{s} = \frac{T_{s,m}}{K_{t}} \approx 77A,\ R \approx 0,155\Omega$$

A corrente em qualquer ponto de operação é I = I~0~ + T~m~/K~t~, em que I~0~ é a corrente sem carga (estimada em 1,5 A) e Tm o torque no eixo do motor. Esses valores devem ser confirmados experimentalmente ([Seção 11](#atencao)).

### 8.2 Correntes por situação de combate {#correntes-por-situacao}


| Situação | Corrente por motor | Observação |
| --- | :---: | :---: |
| Empurrando (roda no limite de aderência) | ≈ 3 a 4 A | Regime dominante do combate; I ≈ I~0~ + 1,5 a 2,5 A (μ = 0,8 a 1,3) |
| Potência máxima (≈ 175 rpm na saída) | ≈ 39 A | Somente transitório |
| Partida do repouso com PWM 100% | até ≈ 77 A (pico) | Limitado na prática pela resistência interna da bateria e da fiação |
| Inversão de sentido em velocidade máxima | até ≈ 150 A (pico teórico) | A força contraeletromotriz soma-se à tensão da bateria; deve ser evitada |
| Motor travado (falha mecânica) | ≈ 77 A contínuos | Somente em falha; a proteção deve atuar |
/// caption | <
*Tabela 9: Correntes estimadas por motor em cada situação.*
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

O módulo BTS7960 (43 A contínuos) atende ao regime de combate com ampla folga. Os picos de partida e de inversão devem ser limitados por software: rampa de PWM (RF63) e frenagem breve antes de inverter o sentido (RF02/RF04). Como a aceleração já é limitada pela aderência a cerca de 0,1 s, uma rampa de PWM de aproximadamente 100 ms praticamente não altera o desempenho e reduz substancialmente os picos. O fusível de 30 a 40 A é adequado para proteger contra travamento prolongado; recomenda-se verificar a curva tempo × corrente do modelo escolhido para confirmar que picos de poucos milissegundos não provocam sua abertura.

### 8.3 Revisão do cálculo apresentado no PC1 {#revisao-do-calculo}

O memorial do PC1 calculou P = T~s~·ω~0~ = 19 × 36,65 ≈ 696 W e, a partir desse valor, I = 58 A. Conforme a Seção 6.2, T~s~ e ω~0~ não ocorrem simultaneamente; a potência mecânica máxima na saída da caixa é T~s~·ω~0~/4 ≈ 174 W. As correntes foram recalculadas nesta seção com base no modelo linear do motor.

## 9. Autonomia energética {#autonomia}

No regime dominante (empurrando ou em deslocamento), cada motor consome poucos ampères, e os picos são de curta duração. Adotando conservadoramente corrente média de 5 A por motor e 0,5 A para a eletrônica (I~méd~ ≈ 10,5 A) e aproveitamento de 80% da capacidade nominal da bateria (C = 1,3 Ah):

$$t = \frac{0,8 \cdot C}{I_{méd}} = \frac{0,8 \times 1,3}{10,5} \approx 0,099h \approx 5,9min$$

O resultado atende ao RNF15 (autonomia mínima de 5 min sob carga elevada), com taxa média de descarga de aproximadamente 8C. Como o projeto adquire duas parafusadeiras, a segunda bateria fica disponível como reserva para troca entre partidas, um benefício direto da escolha logística.

## 10. Implicações nos requisitos {#implicacoes}

| Requisito | Situação verificada | Proposta |
| --- | :---: | :---: |
| RF35 | Torque para empurrar continuamente: atendido, com margem ≥ 31 sobre o limite de aderência | Manter |
| RF63 | Rampa de aceleração reduz picos de corrente sem perda de desempenho | Manter e especificar rampa de ~100 ms |
| RNF22 | Com v = 1,10 m/s, reação de 150 ms leva à parada em 0,24 m, acima da faixa de 0,20 m | Reduzir o limite para 100 ms (meta de 50 ms) |
| RNF17 | Travamento só ocorre em falha mecânica; corrente estimada (≈ 77 A) excede os 43 A do BTS7960 | Garantir que a proteção atue antes de dano térmico |
| RNF54 | Operar 5 min com motores travados exigiria ≈ 155 A; a bateria de 1,3 Ah duraria cerca de 30 s | Reescrever: 5 min sob perfil típico de combate ([Seção 9](#autonomia)) |
/// caption | <
**Tabela 10** — Requisitos afetados pelo dimensionamento.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## 11. Pontos de atenção e validação experimental {#atencao}

- **Massa e dimensões**: pesar e medir o conjunto motor + caixa e incluí-lo no orçamento de massa de 3,0 kg e no layout de 20 × 20 cm.

- **Interface de saída**: o eixo de saída da parafusadeira é projetado para receber o mandril por rosca (tipicamente 3/8"-24 UNF em mandris de 3/8", a confirmar). É necessário um adaptador para a coroa ASA 25 de 16 dentes, com travamento contra desrosqueamento nas inversões de sentido, a exemplo do parafuso de rosca esquerda do mandril original.

- **Fixação da caixa**: a carcaça da caixa planetária é integrada ao corpo da parafusadeira; é necessário um suporte próprio no chassi. Caso a caixa possua embreagem de torque regulável, ela deve ser travada na posição de furadeira (sem limitação).

- **Patinamento contínuo**: como o motor tem torque muito superior ao limite de aderência, a roda tende a patinar em empurrões; avaliar limitação de PWM durante o estado de ataque.

Os parâmetros estimados devem ser confirmados pelos ensaios da Tabela 11, cujos resultados substituirão os valores adotados neste memorial.

| Ensaio | Método | Critério / uso |
| --- | :--- | --- |
| Coeficiente de atrito (μ) | Tração horizontal com dinamômetro: bloco com o mesmo silicone do pneu, carregado, puxado sobre amostra de compensado com a mesma pintura da arena (preta e branca); μ = F/N; 5 repetições. O plano inclinado (μ = tan θ) só é prático para μ < 1 | Substituir μ~mín~ e μ~máx~; recalcular Seções 6 a 8 |
| Rotação sem carga | Filmagem em câmera lenta ou tacômetro óptico na roda, a 12 V | Confirmar n~0~ ≈ 350 rpm |
| Correntes sem carga e de travamento | Alicate amperímetro; travamento por no máximo 1 a 2 s | Validar I~0~ e I~s~ (≈ 77 A) |
| Distância de parada | Robô em velocidade máxima cruzando a faixa branca; medir o deslocamento após a detecção | d~p~ < 0,20 m com margem |
| Massa e dimensões | Balança e paquímetro | Orçamento de massa e layout |
/// caption | <
**Tabela 11** — Ensaios de validação propostos.
///
/// caption
Fonte: Elaborado pelos autores
///

## 12. Conclusão {#conclusao}

Entre seis alternativas avaliadas, apenas duas atenderam simultaneamente aos critérios de aderência, regime contínuo e velocidade com a roda de 50 mm do conjunto [roda-pneu](./relatorio-roda-pneu.md) : o conjunto motor RS550 + caixa planetária de parafusadeira e o motorredutor importado Pololu 37D. Na matriz de decisão, que incorpora logística, custo, massa e integração, o conjunto da parafusadeira obteve a maior nota (4,40), à frente do motorredutor nacional RoboCore 25GA370 (3,50), mantido como contingência. O dimensionamento detalhado mostra margem de torque de 38 a 61 vezes o necessário para atingir o limite de aderência, operação em regime de baixa corrente durante o combate e, com transmissão por corrente na relação 1:1, velocidade de 0,92 m/s compatível com a faixa de 0,20 m da arena, desde que o tempo de reação à borda seja inferior a 160 ms (recomenda-se limite de 100 ms e meta de 50 ms). A vantagem logística, disponibilidade nacional, baixo custo e bateria reserva, soma-se a uma escolha que também se sustenta tecnicamente, condicionada à confirmação experimental dos parâmetros estimados ($\mu$, n~0~, I~0~ e I~S~).

Do ponto de vista elétrico, cabe uma ressalva quanto ao acionamento. O módulo BTS7960 padrão suporta nominalmente até 43 A de pico em seus semicondutores. Logo, uma corrente de estol sustentada da ordem de 77 A (Seção 1.8) não só danifica o enrolamento e as escovas do motor RS550, como também destrói a ponte H quase instantaneamente. Para contornar esse problema e proteger o conjunto de tração, identificam-se as seguintes frentes de atuação:

- **Limitação de corrente por software**: a própria placa BTS7960 possui pinos de diagnóstico e medição de corrente (R_IS e L_IS), que fornecem um sinal anal�gico proporcional à corrente consumida pelos MOSFETs. Conectando esses pinos a entradas analógicas (ADC) do microcontrolador, é possível implementar uma rotina de controle: se a corrente ultrapassar um limiar seguro (por exemplo, 30 A a 35 A) por mais de uma fração de segundo, o firmware reduz automaticamente o ciclo de trabalho (duty cycle) do PWM, evitando que o motor atinja a corrente de travamento.
- **Associação de pontes H ou troca de driver**: em projetos competitivos com BTS7960, é comum associar dois circuitos integrados em paralelo ou usar duas placas BTS7960 completas em paralelo por motor, aumentando a capacidade total de corrente. Alternativamente, equipes de sumô costumam migrar para drivers mais robustos, típicos de robótica de combate, como controladoras baseadas em pontes VNH5019 em paralelo, controladoras Roboteq ou ESCs para motores escovados de aeromodelismo/automodelismo de 60 A a 80 A.
- **Proteção física e eletromecânica**: inserir no circuito de alimentação de cada motor um fusível automotivo de açãoo lenta ou um fusível resetável (Polyswitch/PTC), dimensionado para a faixa de 30 A a 40 A. O dispositivo tolera o pico de partida de poucos milissegundos, mas queima (ou desarma) se o robô travar empurrando a parede ou o adversário.
- **Ajuste mecânico de tração**: no sumô, é preferível que as rodas girem em falso e derrapem na arena (*dohyo*) antes que o motor atinja o estol. Se o coeficiente de atrito do pneu permitir que o motor continue girando em uma faixa de torque viável, abaixo do ponto de máxima potência ($\approx$ 39 A, Tabela 9), o motor não alcança a corrente de travamento.

Essas soluções são possíveis alternativas a serem implementadas no acionamento do motor do ponto de vista de eletroenergia, mas ainda requerem validação experimental, em conjunto com os ensaios de corrente previstos na Tabela 11.

## Referências {#referencias}

- [1] ROBOTSHOP. FingerTech Mini-Sumo Wheel Pair (Red): especificações do pneu e coeficientes de atrito sobre MDF. Disponível em: https://uk.robotshop.com/products/fingertech-mini-sumo-wheels-pair-in-red. Acesso em: 22 set. 2026.

- [2] VIANA, Rhander. Regras – Desafio Sumô de Robôs. FCTE/UnB, 2026.

- [3] POLOLU. 12V 37D Metal Gearmotors. Disponível em: https://www.pololu.com/category/271/12v-37d-metal-gearmotors. Acesso em: 22 set. 2026.

- [4] Anúncio do fornecedor: motor RS550 para parafusadeira. Captura de tela das especificações técnicas, 21 set. 2026.

- [5] GRUPO 1 – PI2 2026/2. Relatório de entrega PC1. FCTE/UnB, 2026.

- [6] ROBOCORE. Motor com Caixa de Redução 12V 500RPM (25GA370). Disponível em: https://www.robocore.net/motor-caixas-de-reducao/motor-com-caixa-de-reducao-12v- 500rpm. Acesso em: 22 set. 2026.

- [7] VOLTAAT. 12V JGB37-520 DC Geared Motor – 319 RPM. Disponível em: https://www.voltaat.com/products/12v-high-torque-metal-dc-geared-motor-319-rpm-1-9-kg- cm. Acesso em: 22 set. 2026.

- [8] UELECTRONICS. JGB37-520 Motorreductor 12V 319 RPM / 600 RPM. Disponível em: https://uelectronics.com/producto/jgb37-520-motorreductor-12v-319-rpm-_-600-rpm/. Acesso em: 22 set. 2026.

- [9] JSUMO. Titan Gearhead Motor 12V 500 RPM SP. Disponível em: https://www.jsumo.com/titan-dc-gearhead-motor-12v-500-rpm-sp. Acesso em: 22 set. 2026.

- [10] VPS AUTO PARTS. Motor Vidro Elétrico Universal Mabuchi 12V. Disponível em: https://www.vpsecommerce.com.br/MLB-1880002900-motor-vidro-eletrico-universal- mabuchi-12v-lado-direito-_JM. Acesso em: 22 set. 2026.

- [11] HUGHES, Austin; DRURY, Bill. Electric Motors and Drives: Fundamentals, Types and Applications. 4. ed. Oxford: Newnes, 2013.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 24/09/2026 | Porte do pdf para md | [Laís Cecília](https://gitlab.com/laisczt) | |
| 1.1 | 24/09/2026 | Cálculos LaTeX arrumados | [Laís Cecília](https://gitlab.com/laisczt) | |
| 1.2 | 25/09/2026 | Mudança do diâmetro da roda e addendums a conclusão | [Laís Cecília](https://gitlab.com/laisczt) | |
| 1.3 | 19/10/2026 | Correções de hyperlinks | [Laís Cecília](https://gitlab.com/laisczt) | |