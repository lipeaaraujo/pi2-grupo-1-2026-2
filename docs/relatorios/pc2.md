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

## Sumário {#sumário}

- [1. Atualizações da contextualização](#introducao)

    - [1.1 Referência comercial](#solucoes-comerciais)

- [2. Atualizações da concepção da solução](#concepcao-e-detalhamento)

    - [2.1 Documentação da elicitação de requisitos](#requisitos)

    - [2.2 Atualizações da arquitetura geral](#arquitetura-geral)

    - [2.3 Representações atualizadas da transmissão](#arquitetura-transmissao)

    - [2.4 Dimensionamento do conjunto pneu-motor](#arquitetura-pneu-motor)

    - [2.5 Mecanismo da rampa articulada](#rampa-articulada)

    - [2.6 Posicionamento dos sensores](#posicionamento-sensores)

- [3. Atualizações da organização e do financeiro](#tap)

    - [3.1 Planeajmento de Montagem](#montagem)

    - [3.2 Repositórios](#repositorios)

    - [3.3 Documentos de acompanhamento](#acompanhamento)

    - [3.4 Gastos](#gastos)

    - [3.5 Plano de restituição](#restituicao)

- [4. Apêndice 01 – Desenhos técnicos](#append-01)

    - [4.1 Relatório técnico](#relatorio-cad)

    - [4.2 Vista ortografica](#vista-ortografica)

    - [4.3 Vista planificada](#vista-planificada)

- [5. Apêndice 02 – Diagramas unifilares](#append-02)

- [6. Complementos da documentação de software](#append-03)

- [7. Componentes e testes de bancada](#componentes-testes)

    - [7.1 Multiplexador TCA9548A](#multiplexador)

    - [7.2 Sensor de distância VL53L1X](#sensor-distancia)

    - [7.3 Sensor de borda TCRT5000](#sensor-borda)

    - [7.4 Ponte H BTS7960](#ponte-h)

    - [7.5 Testes do sensor de distância](#testes-distancia)

    - [7.6 Integração dos sensores](#integracao-sensores)

    - [7.7 Ensaios da ponte H e do motor](#testes-ponte-motor)

    - [7.8 Teste de Rotação do Motor](#testes-rotacao-motor)

- [8. Simulação estrutural](#simulacao-estrutural)

- [9. Autoavaliação dos integrantes no PC2](#autoavaliacao-pc2)

- [10. Referências bibliográficas](#referencias-bibliograficas)

## 1. Atualizações da contextualização {#introducao}
A competição de robôs de sumô consiste em uma partida seguindo as regras básicas de sumô entre humanos, 2 robôs se enfrentam en um ringue (*dohyo*) com o objetivo de forçar o oponente para fora do dohyo, barrado o uso de armas e instrumentos que possam causar danos ao robô adversário ou ao dohyo [[2](#referencias-bibliograficas)].

### 1.1 Referência comercial {#solucoes-comerciais}
*Referência:* Kits comerciais de robô JSumo, em especial *Black Magic Mini Sumo Robot*\[[1](#referencias-bibliograficas)\], como referência para a melhor elaboração da estrutura possível;

## 2. Atualizações da concepção da solução {#concepcao-e-detalhamento}
### 2.1 Documentação da elicitação de requisitos {#requisitos}
1) Elicitação a partir de [*brainstorming*](../Elicitacao/brainstorm/README.md),  

2) Análise de documentação: [1](../Elicitacao/analise-documentos.md) e [2](../Elicitacao/analise-documentos-e-tarefas.md),  

3) [*Benchmarking*](../Elicitacao/benchmarking.md),  

4) [Junção de requisitos](../Elicitacao/juncao-requisitos.md),  

5) [Priorização](../Elicitacao/priorizacao.md).

### 2.2 Atualizações da arquitetura geral {#arquitetura-geral}
1. *Percepção*: três sensores de distância ToF (VL53L1X), lidos via barramento I2C multiplexado (TCA9548A) para contornar o conflito de endereço de fábrica entre eles, fornecem ao sistema a posição relativa do adversário dentro do dohyo; enquanto 4 sensores de borda (TCRT5000) nas extremidades inferiores do robô, lidos diretamente na ESP, localizam o robô dentro do dohyo.

2. *Decisão*: a arquitetura prevista para o ESP32-S3 processa as leituras em uma máquina de estratégias de fuga, ataque, reposicionamento e busca. O estado de implementação e as pendências de integração estão descritos na [documentação de software](#append-03).

### 2.3 Representações atualizadas da transmissão {#arquitetura-transmissao}
Cada lado do robô utiliza um motor de 12 V com redução planetária, acionando uma roda diretamente e a outra por corrente ASA 25. As engrenagens têm 16 dentes nos dois eixos, estabelecendo relação 1:1 entre as rodas do mesmo lado. A tração é nas quatro rodas, com direção por diferença de velocidade entre os lados (*skid steer*); os motores ficam cruzados, acionando a roda traseira esquerda e a dianteira direita.

Cada corrente possui 46 elos e comprimento de 292,1 mm, com distância teórica entre centros de 95,25 mm. O modelo apresenta 95,25 mm no lado direito e 94,94 mm no esquerdo. A relação da caixa planetária ainda precisa ser confirmada pela ficha do fornecedor. A montagem, a vista explodida e os componentes estão detalhados em [Sistema de transmissão](../pc2/sistema-transmissao.md).

![Diagrama arquitetura](../assets/imagens_relatorio/image16-diag.drawio.png){: .center}

/// caption | <
**Figura 1** — Diagrama simplificado da transmissão do veículo.

///  

/// caption
Fonte: Elaborado pelos autores em 18/10/2026. 
///

![Diagrama arquitetura](../assets/imagens_relatorio/cad_transmissão.jpg){: .center}

/// caption | <
**Figura 2** — Transmissão do veículo em CAD.

///  

/// caption
Fonte: Elaborado pelos autores em 18/10/2026. 
///

### 2.4 Dimensionamento do conjunto pneu-motor {#arquitetura-pneu-motor}
> Página principal: [Estrutura > Dimensionamento > Escolha do motor](../estruturas/memorialmotor.md)

### 2.5 Mecanismo da rampa articulada {#rampa-articulada}
A rampa permanece erguida na largada e gira 180° para a frente, passando à posição de combate com a ponta a 1 mm do piso. O conjunto é formado pela rampa de alumínio, duas hastes em L e duas dobradiças com eixo comum a 133 mm do piso. Com a rampa erguida, o comprimento do robô é de 188 mm; aberta, a rampa se projeta 103 mm à frente. A verificação de interferência no SolidWorks não identificou colisões nas duas posições.

Como o centro de massa fica atrás do eixo na posição erguida, a abertura requer mola de torção ou servo, além de um batente para a posição inicial. O documento registra duas pendências: largura de 200,9 mm sem as rodas, excedendo em 0,9 mm o limite considerado, e proteção da ponta afiada enquanto a rampa estiver erguida. Dimensões, fixações e verificações estão em [Mecanismo da rampa articulada](../pc2/rampa-articulada.md).

![Rampa articulada na posição de combate.](../pc2/imagens_pc2/rampa_no_chao.png){: .center}

/// caption
**Figura 3** — Rampa articulada na posição de combate.
///

/// caption
Fonte: print tirado por Samuel. CAD elaborado por Daniel.
///

### 2.6 Posicionamento dos sensores {#posicionamento-sensores}
O estudo de posicionamento propõe cinco sensores VL53L1X: um frontal central, dois nos cantos frontais com feixes cruzados e dois laterais a 90°. Os frontais concentram a detecção na região de ataque, enquanto os laterais auxiliam a escolha do sentido de giro. O ângulo dos sensores frontais dos cantos ainda precisa ser definido, e o código deverá considerar que, após o cruzamento dos feixes, o sensor esquerdo passa a observar o lado direito e vice-versa.

A tampa necessita de aberturas diante dos sensores para não bloquear os feixes, e ainda falta confirmar se a visão lateral passa acima das rodas. A adoção dos dois sensores laterais permanece em discussão devido às alterações no chassi e ao orçamento; portanto, a proposta de cinco sensores não substitui a configuração de três ToF já usada na bancada e no firmware. Consulte [Posicionamento dos sensores](../pc2/posicionamento-sensores.md).

## 3. Atualizações da organização e do financeiro {#tap}

### 3.1 Planejamento de Montagem {#montagem}

A montagem estaria mais avançada se não fosse por alguns imprevistos que o grupo passou. Com uma data mais realista em mente, os seguintes dias estão servindo como referência para a montagem:

1. **Dia 19/10**: Envio do DXF para fabricação da estrutura completa definitiva do robô incluindo rampa, chassi, capa e etc. Previsão de entrega na quinta-feira 22/10.
2. **Dia 20/10**: Início da fabricação da roda motora e usinagem das 4 engrenagens. Previsão de entrega na quinta-feira 22/10.
3. **Dia 22/10**: Previsão de entrega do kit extrator de corrente e bateria.
4. **Dia 23/10**: Montagem direta do sistema de transmissão no chassi definitivo. Alinhamento com Eletroenergia.

A fabricação das rodas foi concluída, e o chassi está em produção. A compra do material dos pneus foi realizada, ainda sob discussão para fabricação.

### 3.2 Repositórios {#repositorios}
Os repositórios do projeto podem ser encontrados em: [https://gitlab.com/groups/unb-esw/fga-pi2/semestre-2026-02/grupo-01](https://gitlab.com/groups/unb-esw/fga-pi2/semestre-2026-02/grupo-01). Até o ponto de controle 2 (PC2), só foi utilizado um único repositório (*Software*).

### 3.3 Documentos de acompanhamento {#acompanhamento}
- [Cronograma de desenvolvimento](../organizacao/Cronograma-de-Desenvolvimento.md)

- [Gerenciamento de riscos](../gerenciamento-de-riscos.md)

- [Análise financeira e orçamento estimativo](../organizacao/financeiro.md)

### 3.4 Gastos {#gastos}
[todo]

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
**Tabela 1** — Custos obitidos até o PC2
///

/// caption 
Fonte: Autores
///

*Principais razões pela discrepância*

* Incompatibilidade da bateria da furadeira

    A bateria que veio junto à fusadeira não atendeu as especificações esperadas, tendo uma taxa de descarga muito baixa para fornecer o torque desejado.

* Queima de uma ponte H

    Durante os ensaios de acionamento, uma ponte H apresentou falha e precisou ser substituída. A causa não foi determinada; não houve medição confiável da corrente de travamento.

* Capa metálica

    Não foi considerado inicialmente o custo para a capa metálica da estrutura.

* Materia prima para as rodas finais

    O material escolhido para a fabricação da roda foi o poliacetal, sendo necessário um tarugo de ao menos 130 milímetros. Porém a única opção comercial cabível encontrada foi de 500 milímetros.

### 3.5 Plano de restituição {#restituicao}

Após a entrega final do projeto, e externamente ao escopo da disciplina, daremos início a fase de restituição de custo, onde o robô será desmontado, e os componentes do robô e materiais não utilizados serão vendidos, o valor obtido sendo distribuido aos integrantes.

<br>

##### *Componentes íntegros*
Componentes como a ESP-32, bateria, motores, rolamentos não usados, engrenagens, ponte-H, sensores e componentes eletrônicos são de alta demanda aos cursos de engenharia. Tornando possível a venda à integrantes da equipe, colegas, ou professores.

Há também a possibilidade de remontar as furadeiras e vendê-las à terceiros, com pequeno desconto.

<br>

##### *Componentes danificados*
A viabilidade de recuperação de custo de componentes danificados, *mas não destruidos*, deve ser feita caso a caso. 

Os incidentes e as condições de reaproveitamento dos componentes estão registrados no [diário de ensaios da ponte H](../eletroenergia/testes/docs-testes-ponte-h.md); a ponte inutilizada consta entre as perdas irrecuperáveis abaixo.

<br>

##### *Componentes modificados ou feitos sob medida*
As rodas finais, chassi, rampa e capa são específicos ao projeto do robô e, por isso, alunos de PI2 de próximos semestres são o público com maior chance de ter interesse em comprá-los.

<br>

##### *Matéria prima*
Essa categoria refere-se a material não processado. Até o PC2, somente o poliacetal utilizado para a fabricação das rodas foi identificado como matéria prima.

Cerca de 75% do tarugo de poliacetal comprado não será utilizado, sendo um claro alvo à revenda. Porém por ser um material que precisa ser usinado para uso, e com dimensões específicas, encontrar um comprador pode se provar difícil.

<br>

##### *Perdas irrecuperáveis*
Valores de frete e componentes destruídos devem ser considerados como irrecuperáveis. 

|Nome | Valor  |
|--------|--------|
| Fretes | R$44,76|
| Ponte-H| R$42,22|
| Total  | R$86,98|

/// caption | <
**Tabela 2** — Perdas irrecuperáveis
///

/// caption
Fonte: Autores
///

<br>

##### *Estimativas de restituição*
Utilizando valores aproximados e atribuindo um percentual de restituição para cada categoria, obtemos os cenários a seguir

*Cenário pessimista*

Assumindo que somente são recuperados 60% do valor dos componentes integros, temos:

$$C_{\text{íntegros}} \cdot 0.6 \Rightarrow \text{R\$}1300,00 \times 0.6 = \text{R\$}780,00$$

*Cenário médio*

Assumindo que são recuperados 70% do valor dos componentes integros, 50% da matéria prima e 40% dos componentes modificados temos:

$$C_{\text{íntegros}} \cdot 0.7 + C_{\text{matéria\_prima}} \cdot 0.5 + C_{\text{modificados}} \cdot 0.4$$

$$\Rightarrow \text{R\$} 1300,00 \times 0.7 + \text{R\$}80,00 \times 0.5 + \text{R\$}340 \times 0.4 = \text{R\$}1086,00$$

*Cenário Otimista*

Assumindo que são recuperados 80% do valor dos componentes integros, 50% da matéria prima e 100% dos componentes modificados temos:

$$C_{\text{íntegros}} \cdot 0.8 + C_{\text{matéria\_prima}} \cdot 0.5 + C_{\text{modificados}} \cdot 1.0$$

$$\Rightarrow \text{R\$} 1300,00 \times 0.8 + \text{R\$}80,00 \times 0.5 + \text{R\$}340 \times 1 = \text{R\$}1420,00$$

## 4. Apêndice 01 – Desenhos técnicos {#append-01}
### 4.1 Relatório técnico {#relatorio-cad}
> PDF: [Relatório CAD](../assets/relatorio-cad.pdf)

O CAD foi reestruturado com base nas dimensões dos componentes reais, incluindo motores, mancais, correntes, engrenagens, bateria e eletrônica. O modelo foi convertido para a ferramenta Chapa Metálica do SolidWorks para adequação à fabricação por corte e dobra, e a rampa passou a apresentar geometria em U com mecanismo articulado. A liga e as espessuras definitivas do alumínio dependem da definição do fornecedor; os testes do mecanismo e do posicionamento dos sensores orientarão novas atualizações do modelo. O desenvolvimento completo está no [Relatório técnico de Modelagem CAD](../estruturas/relatorio-cad-2.md).

### 4.2 Vista ortografica {#vista-ortografica}
> PDF: [Cad Orto](../assets/cad-orto.pdf)

![1](../assets/imagens_relatorio/cad_orto/1.jpg){: .center}

/// caption | <
**Figura 4** — Robô completo em vista ortográfica
///

/// caption
Fonte: Autores
///

![2](../assets/imagens_relatorio/cad_orto/2.jpg){: .center}

/// caption | <
**Figura 5** — Parte superior (eletrônica) em vista ortográfica
///

/// caption
Fonte: Autores
///

![3](../assets/imagens_relatorio/cad_orto/3.jpg){: .center}

/// caption | <
**Figura 6** — Capa em vista ortográfica
///

/// caption
Fonte: Autores
///

![4](../assets/imagens_relatorio/cad_orto/4.jpg){: .center}

/// caption | <
**Figura 7** — Chassi em vista ortográfica
///

/// caption
Fonte: Autores
///

![5](../assets/imagens_relatorio/cad_orto/6.jpg){: .center}

/// caption | <
**Figura 8** — Lateral esquerda em vista ortográfica
///

/// caption
Fonte: Autores
///

![6](../assets/imagens_relatorio/cad_orto/5.jpg){: .center}

/// caption | <
**Figura 9** — Lateral direita em vista ortográfica
///

/// caption
Fonte: Autores
///

![7](../assets/imagens_relatorio/cad_orto/7.jpg){: .center}

/// caption | <
**Figura 10** — Rampa em vista ortográfica
///

/// caption
Fonte: Autores
///

![8](../assets/imagens_relatorio/cad_orto/8.jpg){: .center}

/// caption | <
**Figura 11** — Compartimento para sensor em vista ortográfica
///

/// caption
Fonte: Autores
///

### 4.3 Vista planificada {#vista-planificada}
> PDF: [Cad Plan](../assets/cad-plan.pdf)

![1](../assets/imagens_relatorio/cad_plan/2.jpg){: .center}

/// caption | <
**Figura 12** — Parte superior (eletrônica) em vista planificada
///

/// caption
Fonte: Autores
///

![2](../assets/imagens_relatorio/cad_plan/3.jpg){: .center}

/// caption | <
**Figura 13** — Capa em vista planificada
///

/// caption
Fonte: Autores
///

![3](../assets/imagens_relatorio/cad_plan/4.jpg){: .center}

/// caption | <
**Figura 14** — Chassi em vista planificada
///

/// caption
Fonte: Autores
///

![4](../assets/imagens_relatorio/cad_plan/5.jpg){: .center}

/// caption | <
**Figura 15** — Lateral esquerda em vista planificada
///

/// caption
Fonte: Autores
///

![5](../assets/imagens_relatorio/cad_plan/6.jpg){: .center}

/// caption | <
**Figura 16** — Lateral direita em vista planificada
///

/// caption
Fonte: Autores
///

![6](../assets/imagens_relatorio/cad_plan/1.jpg){: .center}

/// caption | <
**Figura 17** — Rampa em vista planificada
///

/// caption
Fonte: Autores
///

![7](../assets/imagens_relatorio/cad_plan/7.jpg){: .center}

/// caption | <
**Figura 18** — Compartimento para sensor em vista ortográfica
///

/// caption
Fonte: Autores
///

## 5. Apêndice 02 – Diagramas unifilares {#append-02}
> Página principal: [Eletroenergia > Subsistema de Energia](../eletroenergia/1subsistema_energia.md)

![10](../assets/imagens_relatorio/alilog.png){: .center}

/// caption | <
**Figura 19** — Alimentação lógica do circuito
///

/// caption
Fonte: Autores
///

![11](../assets/imagens_relatorio/potcirc.png){: .center}

/// caption | <
**Figura 20** — Alimentação de potência do circuito

///  

/// caption
Fonte: Autores
///

![12](../assets/imagens_relatorio/act.png){: .center}

/// caption | <
**Figura 21** — Estrutura dos atuadores no circuito. 

///  

/// caption
Fonte: Autores
///

![12](../assets/imagens_relatorio/sens.png){: .center}

/// caption | <
**Figura 22** — Estrutura dos sensores no circuito. 

///  

/// caption
Fonte: Autores
///

## 6. Complementos da documentação de software {#append-03}
O firmware foi estruturado em C com ESP-IDF e FreeRTOS, utilizando interfaces de hardware, drivers BTS7960, TCRT5000 e VL53L1X, filas, grupos de eventos e tarefas de aquisição e controle. A máquina de estratégias define a prioridade fuga → ataque → reposicionamento → busca. Os comportamentos foram desenvolvidos em branches distintas e ainda precisam ser consolidados e testados em conjunto; os callbacks provisórios da `dev` não comprovam execução integrada das quatro estratégias.

Os registros apresentados no documento incluem oito testes de ataque sem falhas e 21 testes de reposicionamento e motor sem falhas em QEMU. Essas suítes são alternativas, não uma bateria integrada, e não substituem a validação física. Botão de largada, LEDs, acionamento da rampa e tratamento de determinadas falhas permanecem pendentes no fluxo principal. Arquitetura, implementações, resultados e limitações estão em [Relatório técnico de desenvolvimento do software](../pc2/relatorio-codigo-desenvolvido.md).

Os diagramas de pacotes e de atividades podem ser consultados em [Diagrama de Pacotes](../diagramas/diagrama-pacotes.md) e [Diagrama de Atividades](../diagramas/diagrama_atividades.md).

## 7. Componentes e testes de bancada {#componentes-testes}
### 7.1 Multiplexador TCA9548A {#multiplexador}
Para o TCA9548A, foi selecionado o driver `esp-idf-lib/tca9548`, versão 1.0.7, com inicialização por `i2cdev_init()` e seleção de canais por máscara de bits. A conexão planejada no ESP32-S3 utiliza SDA no IO18, SCL no IO8 e endereço 0x70, com A0, A1 e A2 ligados ao GND; os barramentos secundários precisam de resistores de *pull-up*. Pinagem, requisitos e funções estão em [Multiplexador TCA9548A](../eletroenergia/componentes/multiplexador.md).

### 7.2 Sensor de distância VL53L1X {#sensor-distancia}
O driver selecionado foi `grrtzm/vl53l1x_library`, versão 0.3.1, com suporte a ESP-IDF a partir de 5.5. A equipe desenvolveu uma abstração para inicializar os três sensores, configurar modos de distância, iniciar e encerrar medições e filtrar amostras em torno de 100 ms, evitando exigir dos desenvolvedores de comportamento o conhecimento de configuração de baixo nível. A API e as características estão em [Sensor de distância a laser VL53L1X](../eletroenergia/componentes/sensor_distancia_laser.md).

### 7.3 Sensor de borda TCRT5000 {#sensor-borda}
A documentação do TCRT5000 contempla leitura analógica (AO) ou digital (DO), com calibração individual do contraste entre piso preto e faixa branca. No modo analógico, o limiar deve ser definido pelas leituras reais; no digital, é necessário ajustar o potenciômetro e confirmar qual nível indica branco. O exemplo exige duas leituras consecutivas iguais para confirmar cada estado, com máscara de bits indicando as detecções. As bibliotecas, variáveis e orientações estão em [Sensor de borda](../eletroenergia/componentes/sensor-de-borda.md).

### 7.4 Ponte H BTS7960 {#ponte-h}
O módulo BTS7960 utiliza dois circuitos de meia ponte para controlar um motor DC nos dois sentidos. O valor de 43 A associado ao componente representa uma limitação típica do semicondutor, não uma corrente contínua garantida para o módulo comercial. Na bancada mais recente, o ESP32 DevKit V1 utiliza PWM LEDC a 20 kHz e resolução de 10 bits; lógica, microcontrolador e potência compartilham referência de GND, com a corrente do motor conduzida pelos cabos de potência.

O sinal R_IS não representa diretamente corrente em amperes e chegou a aproximadamente 4,45 V sem carga adicional. Para leitura pelo ADC, foi usado divisor de 22 kΩ e 8,2 kΩ; como esse circuito também carrega a saída, a calibração deve considerar a montagem completa. Pinagem, alimentação e limitações estão em [Ponte H BTS7960](../eletroenergia/componentes/ponte-h-bts7960.md).

### 7.5 Testes do sensor de distância {#testes-distancia}

<iframe 
  width="560" 
  height="315" 
  src="https://www.youtube.com/embed/Fw9Tx78Fzpg?" 
  title="YouTube video player" 
  frameborder="0" 
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" 
  allowfullscreen>
</iframe>

Os testes da abstração avaliaram objetos próximos, dentro e além do alcance nos modos curto, médio e longo. O modo curto alcançou aproximadamente 1,25 m, com dificuldade perto de 1,3 m; o médio foi testado até 1,8 m e o longo ultrapassou 2,2 m, sem avaliação além desse ponto por falta de espaço. Todos apresentaram dificuldade abaixo de 4 cm. Os parâmetros de temporização e o tratamento de status foram ajustados na abstração a partir dos resultados. Procedimento e vídeo estão em [Testes do sensor de distância](../eletroenergia/testes/testes-sensor-distancia.md).

### 7.6 Integração dos sensores {#integracao-sensores}
A integração em um ESP32 DevKit reuniu três VL53L1X, um TCA9548A e quatro módulos TCRT5000. Com todos alimentados pelo pino 3V3, a placa reiniciava e a tensão caía até aproximadamente 2,85 V, enquanto a linha de 5 V permanecia em 5,08 V. Ao transferir os quatro módulos de borda para 5 V e manter MUX e ToF no ramo de 3,3 V, a tensão voltou a 3,29 V e os resets cessaram.

O divisor de 1 kΩ e 2 kΩ testado nas saídas digitais das bordas reduziu o nível alto a 1,7 V, inviabilizando a leitura. Para a placa final, o documento propõe conversores de nível ou modificação dos módulos, alimentação dedicada e revisão dos GPIOs. O firmware unificado usa tarefas separadas: borda a cada 10 ms e ToF em torno de 110 ms. Medições e conclusões estão em [Integração dos sensores](../pc2/integracao_sensores.md).

Pinagem: 
1. gpio 4: sensor de borda 1
2. gpio 5: sensor de borda 2
3. gpio 6: sensor de borda 3
4. gpio 7: sensor de borda 4
5. gpio 8: SDA MUX
6. gpio 9: SCL MUX
7. 3V3: VCC do MUX e ToFs
8. 5V: VCC dos sensores de borda
9. GND: gnd de todos

![Bancada de integração dos sensores na ESP32.](../pc2/imagens_pc2/sensores_integrados1.jpeg){: .center}

/// caption
**Figura 23** — Bancada de integração dos sensores na ESP32.
///

/// caption
Fonte: Ian Lima.
///

### 7.7 Ensaios da ponte H e do motor {#testes-ponte-motor}

<iframe 
  width="560" 
  height="315" 
  src="https://youtube.com/embed/orDieEtjdjA" 
  title="YouTube video player" 
  frameborder="0" 
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" 
  allowfullscreen>
</iframe>

Os ensaios validaram acionamento PWM, captura de transitórios e monitoramento de R_IS, com filtro RC e máquina de estados OFF/RUNNING/FAULT. A 30% de PWM, a referência sem carga apresentou 0,51 A na bateria e média de 133,3 RAW em regime; com carga de 255 g, três repetições indicaram 0,61 A e média de 164,8 RAW. Entretanto, ocorreram sequências de leituras nulas e forte dependência do sinal com o PWM, impedindo uma conversão única e confiável de RAW para corrente.

O desligamento e o bloqueio de religamento foram verificados com falhas simuladas por temporizador; o disparo por sobrecorrente no ADC não foi validado, e a corrente de travamento continua desconhecida. Foi decidida a compra de um ACS712 de 30 A, ainda sem instalação ou validação. O histórico de falhas, as medições e as próximas etapas estão no [Diário de bordo dos ensaios da ponte H BTS7960](../eletroenergia/testes/docs-testes-ponte-h.md).

### 7.8 Teste de Rotação do Motor {#testes-rotacao-motor}

<iframe 
  width="560" 
  height="315" 
  src="https://youtube.com/embed/TnHbJM4eclk" 
  title="YouTube video player" 
  frameborder="0" 
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" 
  allowfullscreen>
</iframe>

O motor só começa a girar acima de cerca de 0,4 V. Já a corrente cresceu quase que linearmente, de 0,98 A a 2,10 A, porque o atrito interno do motor e da caixa aumenta com a rotação. Medidas e tabelas resultado estão presentes em [Testes de Rotação do Motor](../pc2/rotacao-motor.md)

## 8. Simulação estrutural {#simulacao-estrutural}
A análise estática linear em Ansys Mechanical utilizou nove corpos de casca e propriedades do alumínio 6061-T6, com apoios nos recortes dos eixos e força horizontal de 150 N no fio da rampa. Nessa condição, as hastes em L atingiram 93,8 MPa, as dobradiças 38,6 MPa e as chapas 17,6 MPa, com coeficientes de segurança aproximados de 2,9, 7,1 e 15. Apenas com os pesos, os deslocamentos dos furos dos eixos ficaram abaixo de 0,002 mm.

O pico de 257 MPa e a descida de aproximadamente 9 mm na rampa ocorreram em um modelo sem apoio do piso. Os deslocamentos variaram cerca de 2% entre malhas de 3 e 2 mm, mas os picos de tensão não convergiram nas bordas dos contatos colados, não devendo ser usados diretamente como tensões de projeto. A próxima análise deverá representar o apoio da ponta e revisar essas ligações. Modelo, resultados e convergência estão em [Simulação estrutural](../pc2/simulacao-estrutural.md).

![Deformação total simulada sob 150 N no modelo sem piso.](../pc2/imagens_pc2/imagens/20_deformacao_150N.png){: .center}

/// caption
**Figura 24** — Deformação total simulada sob 150 N no modelo sem piso.
///

/// caption
Fonte: Samuel Campos; simulação estrutural do projeto.
///

## 9. Autoavaliação dos integrantes no PC2 {#autoavaliacao-pc2}
Foram coletadas as autoavaliações e contribuições individuais - como declaradas pelos próprios integrantes - por meio de formulário Google Forms. As submissões podem ser acessadas diretamente por [planilha Google Sheets](https://docs.google.com/spreadsheets/d/1DYCvJ67zLzvFla4HZBZ0Hp2c1kDefZV8IMOolO_wrCo/edit?resourcekey=&gid=1986634348#gid=1986634348), ou por meio da tabela 3, a seguir.

| Nome  | Score | Formas como contribuiu |
| :------------------------------ | :---- | :------------------------------------------------------------------------|
| André João Cordeiro Gomes       | 10    | Ajudei na parte da pesquisa e na parte de desenvolvimento do código, mais especificamente, na parte reposicionamento do carrinho quando ele visualizar um inimigo. |
| Angelo Gabriel                  | 8     | Participei dos testes dos componentes do nosso robô e principalmente na parte da escolha da bateria ideal e seu carregador, realizando os cálculos necessários para sabermos se ela dará conta do que precisamos |
| Brunna Louise Martins Rocha     | 8     | No PC2, participei das discussões e das reuniões a respeito do projeto; pesquisei as especificações técnicas e bibliotecas / drivers para o multiplexador escolhido; e desenvolvi o código do driver da ponte h. |
| Daniel Ribeiro Gonçalves        | 8     | Eu sou o responsável pela montagem estrutural do robô, fui atrás de ferramentas, peças e serviços que seriam necessários para a montagem. Fiz o desenho CAD 3D das peças de transmissão, rodas e moldes para confecção dos pneus. Fiz um chassi para montagem de um protótipo e fazer os testes do robô. O tempo utilizado no projeto foi de pelo menos umas 2h diárias, fora os horários de aula. |
| Davi Gonçalves Akegawa Pierre   | 10    | Eu como líder de software eu participei em todas as decisões da equipe e coordenei a equipe de software para um bom desempenho, também tive em minha responsabilidade a preparação dos slides da apresentação do trabalho, elaboração do relatório de software e integração do estado de reposicionamento do robô dentro da interface de comunicação. |
| Diego Carlito Rodrigues de Souza| 9     | 1. Capacitação de Markdown e Git para os membros da equipe de Estrutura e Hardware; 2. Auxílio no desenvolvimento do código do driver da ponte H. Contribuí na revisão do código e na criação de testes unitários. |
| Felipe Amorim                   | 9     | 1. Setup do projeto embarcado ESP/IDF no repositório; 2. Definição da arquitetura base e padrões de código do projeto embarcado; 3. Criação e distribuição de issues e tarefas de acordo com as features e módulos que deveriam ser implementados; 4. Revisão e validação dos pull requests de implementação dos demais colegas; 5. Implementação da camada de aplicação, controle de estado e das tasks de controle, sensor de distância e sensor de borda; 6. Implementação do comportamento de FUGA do robô; 7. Breves correções no tema da documentação no pages.|
| Gabryel Nicolas Soares de Sousa | 9     | Contribui com o desenvolvimento do módulo de fuga, testes, decisões de projeto e estratégias, capacitação de git e markdown para os alunos de Estruturas! |
| Guilherme Silva Dutra           | 7     | Criação do arquivo board, criação do driver de borda e estado de fuga do robô| 
| Ian Lima da Costa               | 9     | 1.Teste e integração dos sensores de distância e de borda no protótipo; 2. Teste dos motores para métrica do RPM|
| Igor Justino                    | 8     | Colaborei na criação de um curso de Markdown para a equipe de estrutura e ajudei a esclarecer dúvidas durante a produção da documentação. Na parte de software, trabalhei na lógica de reposicionamento do robô, implementei e documentei seus testes automatizados e validei a execução no QEMU. |
| Julio Roberto da Silva Neto     | 9     | Desenvolvi a infra FreeRTOS; Implementação do comportamento de busca do robô |
| Katharyna Lisboa                | 10    | Todas possíveis |
| Laís Soares                     | 8     | Divisão de tarefas, acompanhamento entre os grupos, gestão de tesouraria, elaboração do relatório, organização do gitPages, assistência ao líder |
| Larissa Stéfane Barboza Santos  | 9     | Análise e relatório para eletrônica sobre potência e capacitores. Também fiz a branch e os códigos de software em relação à busca de oponente. Documentação do TAP. Também implementei a parte de software de logging e tratamento de erros.|
| Marcos Castilhos                | 10    | Contribuí com os testes de ponte H e software da mesma. |
| Maria Eduarda Barbosa Santos    | 10    | Desenvolvi em dupla a pesquisa, os códigos da abstração do drive escolhido e os testes dele, além de correções no git pages. |
| Matheus Barros do Nascimento    | 8     | Participei no processo de teste e documenta o do comportamento de ataque |
| Matheus Antônio Ferreira Sales  | 6     | Atribui com presença nas aulas e trazendo informações de estrutura com destaque ao posicionamento dos sensores do robô sumo|
| Nathan Abreu                    | 9     | Ajudei a deixar o código escalável e na integração do mesmo com o hardware físico e na interface de apoio.|
| Pedro Cabeceira de Freitas      | 8     | Ajudei no desenvolvimento da interface dos sensores e na construção do estado de ataque do robô. |
| Raphael Mendes da Silva         | 10    | Participei da organização da pesquisa dos componentes e seus drivers. Realizei a pesquisa do driver do sensor de distância, compreendendo o datasheet e o código do driver e aplicando-os numa abstração mais simples para devs sem conhecimento de embarcados. Realizei testes práticos do sensor conectado a uma ESP, testando a abstração na prática e realizando o ajuste fino dos parâmetros. Também participei da integração da abstração ao código central. Por fim, realizei a revisão e correção de algumas seções do Pages, principalmente referente aos componentes eletrônicos e drivers e seus respectivos testes, e busquei a regularização do registro das informações de estrutura. Todas essas ações foram realizadas junto da Maria Eduarda Barbosa Santos. Sem ela, não conseguiria fazer tudo isso. |
| Rodrigo Orlandi                 | 7     | Supervisão; Integração de subgrupos por meio de reuniões e mensagens; Revisão de documentos; Parte da organização e garantia de qualidade do repositório/GitPages; Cobrança de membros individual e coletiva; Parte do relatório; Resolução de dúvidas quanto ao projeto |
| Samuel Campos Rocha             | 7     | Documentei as decisões do chassi, rampa e conjunto de transmissão. |
| Valentina Brigido Gibson        | 7     | Contribui na tentativa de simulação das forças de reação do robô, contudo, devido ao alto nível de detalhamento da estrutura, apresentou um desafio em gerar uma malha suficientemente pequena afim de fazer as avaliações necessárias. Seguimos buscando um método eficiente. |

/// caption | <
**Tabela 3** — Score de autoavaliação e formas de contribuição de cada integrante ao PC2
///

/// caption
Fonte: Autores
///

## 10. Referências bibliográficas {#referencias-bibliograficas}
1. JSUMO \- M5 INDUSTRY MECHATRONICS. *Black Magic Mini Sumo Robot \- Motor & Wheel Assembly*. YouTube, , 21 jan. 2024\. Disponível em: [https://www.youtube.com/watch?v=3vYfPHC02I8](https://www.youtube.com/watch?v=3vYfPHC02I8).  Acesso em: 13/09/2026;

2. RoboGames. *Unified Sumo Robot Rules*. Disponível em: [http://robogames.net/rules/all-sumo.php](http://robogames.net/rules/all-sumo.php). Acesso em 17/10/2026

## Histórico de Versões
| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
|0.1| 17/10/2026| Versão Inicial | [Laís Soares](https://gitlab.com/Laisczt) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  | 
|0.2| 18/10/2026| Alterações de formato | [Laís Soares](https://gitlab.com/Laisczt) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) | 
|0.3| 19/10/2026| Add relatório CAD | [Laís Soares](https://gitlab.com/Laisczt) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) |
|0.4| 19/10/2026| Reestruturação | Rodrigo Orlandi | |
|0.5| 19/10/2026| Autoavaliação dos integrantes e TOC | Laís Soares | |
|1.0| 19/10/2026| Deletando base, adicionando referências a documentos elaborados | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) | [Laís Soares](https://gitlab.com/Laisczt) |
|1.1| 19/10/2026| Add rotação do motor e vídeos com embed | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) | [Laís Soares](https://gitlab.com/Laisczt) |
