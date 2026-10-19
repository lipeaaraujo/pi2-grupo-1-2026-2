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

## Sumário {#sumario}

[TOC]

## 1. Atualizações da contextualização {#introducao}

A competição de robôs de sumô consiste em uma partida seguindo as regras básicas de sumô entre humanos, 2 robôs se enfrentam en um ringue (*dohyo*) com o objetivo de forçar o oponente para fora do dohyo, barrado o uso de armas e instrumentos que possam causar danos ao robô adversário ou ao dohyo [[2](#referencias-bibliograficas)].

### 1.1 Referência comercial {#solucoes-comerciais}

**Referência:** Kits comerciais de robô JSumo, em especial *Black Magic Mini Sumo Robot*\[[1](#referencias-bibliograficas)\], como referência para a melhor elaboração da estrutura possível;

## 2. Atualizações da concepção da solução {#concepcao-e-detalhamento}

### 2.1 Documentação da elicitação de requisitos {#requisitos}

1) Elicitação a partir de [*brainstorming*](../Elicitacao/brainstorm/README.md),  
2) Análise de documentação: [1](../Elicitacao/analise-documentos.md) e [2](../Elicitacao/analise-documentos-e-tarefas.md),  
3) [*Benchmarking*](../Elicitacao/benchmarking.md),  
4) [Junção de requisitos](../Elicitacao/juncao-requisitos.md),  
5) [Priorização](../Elicitacao/priorizacao.md).

### 2.2 Atualizações da arquitetura geral {#arquitetura-geral}

1. **Percepção**: três sensores de distância ToF (VL53L1X), lidos via barramento I2C multiplexado (TCA9548A) para contornar o conflito de endereço de fábrica entre eles, fornecem ao sistema a posição relativa do adversário dentro do dohyo; enquanto 4 sensores de borda (TCRT5000) nas extremidades inferiores do robô, lidos diretamente na ESP, localizam o robô dentro do dohyo.
2. **Decisão**: o microcontrolador ESP32-S3 processa as leituras dos sensores segundo uma máquina de estados (busca, ataque, contenção de borda, fuga) e determina o comando de movimento a ser enviado aos motores.

### 2.3 Representações atualizadas da transmissão {#arquitetura-transmissao}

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

## 3. Atualizações da organização e do financeiro {#tap}

### 3.1 Repositórios {#repositorios}

Os repositórios do projeto podem ser encontrados em: [https://gitlab.com/groups/unb-esw/fga-pi2/semestre-2026-02/grupo-01](https://gitlab.com/groups/unb-esw/fga-pi2/semestre-2026-02/grupo-01). Até o ponto de controle 2 (PC2), só foi utilizado um único repositório (*Software*).

### 3.2 Documentos de acompanhamento {#acompanhamento}

- [Cronograma de desenvolvimento](../organizacao/Cronograma-de-Desenvolvimento.md)
- [Gerenciamento de riscos](../gerenciamento-de-riscos.md)
- [Análise financeira e orçamento estimativo](../organizacao/financeiro.md)

### 3.3 Gastos {#gastos}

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

**Principais razões pela discrepância**

* Incompatibilidade da bateria da furadeira

	A bateria que veio junto à fusadeira não atendeu as especificações esperadas, tendo uma taxa de descarga muito baixa para fornecer o torque desejado.

* Queima de uma ponte H

	Entre testes de stall do motor, houve uma falha não identificada que levou a queima de uma ponte H.

* Capa metálica

	Não foi considerado inicialmente o custo para a capa metálica da estrutura.

* Materia prima para as rodas finais

	O material escolhido para a fabricação da roda foi o poliacetal, sendo necessário um tarugo de ao menos 130 milímetros. Porém a única opção comercial cabível encontrada foi de 500 milímetros.

### 3.4 Plano de restituição {#restituicao}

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
**Tabela 2** — Perdas irrecuperáveis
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

## 4. Apêndice 01 – Desenhos técnicos {#append-01}

### 4.1 Relatório técnico {#relatorio-cad}

> PDF: [Relatório CAD](../assets/relatorio-cad.pdf)

> GitPages: [Relatório técnico de Modelagem CAD](../estruturas/relatorio-cad-2.md)


### 4.2 Vista ortografica {#vista-ortografica}

> PDF: [Cad Orto](../assets/cad-orto.pdf)

![1](../assets/imagens_relatorio/cad_orto/1.jpg){: .center}
/// caption | <
**Figura 3** — Robô completo em vista ortográfica
///
/// caption
Fonte: Autores
///

![2](../assets/imagens_relatorio/cad_orto/2.jpg){: .center}
/// caption | <
**Figura 4** — Parte superior (eletrônica) em vista ortográfica
///
/// caption
Fonte: Autores
///

![3](../assets/imagens_relatorio/cad_orto/3.jpg){: .center}
/// caption | <
**Figura 5** — Capa em vista ortográfica
///
/// caption
Fonte: Autores
///

![4](../assets/imagens_relatorio/cad_orto/4.jpg){: .center}
/// caption | <
**Figura 6** — Chassi em vista ortográfica
///
/// caption
Fonte: Autores
///

![5](../assets/imagens_relatorio/cad_orto/6.jpg){: .center}
/// caption | <
**Figura 7** — Lateral esquerda em vista ortográfica
///
/// caption
Fonte: Autores
///

![6](../assets/imagens_relatorio/cad_orto/5.jpg){: .center}
/// caption | <
**Figura 8** — Lateral direita em vista ortográfica
///
/// caption
Fonte: Autores
///

![7](../assets/imagens_relatorio/cad_orto/7.jpg){: .center}
/// caption | <
**Figura 9** — Rampa em vista ortográfica
///
/// caption
Fonte: Autores
///

![8](../assets/imagens_relatorio/cad_orto/8.jpg){: .center}
/// caption | <
**Figura 10** — Compartimento para sensor em vista ortográfica
///
/// caption
Fonte: Autores
///

### 4.3 Vista planificada {#vista-planificada}

> PDF: [Cad Plan](../assets/cad-plan.pdf)

![1](../assets/imagens_relatorio/cad_plan/2.jpg){: .center}
/// caption | <
**Figura 11** — Parte superior (eletrônica) em vista planificada
///
/// caption
Fonte: Autores
///

![2](../assets/imagens_relatorio/cad_plan/3.jpg){: .center}
/// caption | <
**Figura 12** — Capa em vista planificada
///
/// caption
Fonte: Autores
///

![3](../assets/imagens_relatorio/cad_plan/4.jpg){: .center}
/// caption | <
**Figura 13** — Chassi em vista planificada
///
/// caption
Fonte: Autores
///

![4](../assets/imagens_relatorio/cad_plan/5.jpg){: .center}
/// caption | <
**Figura 14** — Lateral esquerda em vista planificada
///
/// caption
Fonte: Autores
///

![5](../assets/imagens_relatorio/cad_plan/6.jpg){: .center}
/// caption | <
**Figura 15** — Lateral direita em vista planificada
///
/// caption
Fonte: Autores
///

![6](../assets/imagens_relatorio/cad_plan/1.jpg){: .center}
/// caption | <
**Figura 16** — Rampa em vista planificada
///
/// caption
Fonte: Autores
///

![7](../assets/imagens_relatorio/cad_plan/7.jpg){: .center}
/// caption | <
**Figura 17** — Compartimento para sensor em vista ortográfica
///
/// caption
Fonte: Autores
///

## 5. Apêndice 02 – Diagramas unifilares {#append-02}

> Página principal: [Eletroenergia > Subsistema de Energia](../eletroenergia/1subsistema_energia.md)

![10](../assets/imagens_relatorio/alilog.png){: .center}
/// caption | <
**Figura 18** — Alimentação lógica do circuito
///
/// caption
Fonte: Autores
///
  

![11](../assets/imagens_relatorio/potcirc.png){: .center}
/// caption | <
**Figura 19** — Alimentação de potência do circuito
///  
/// caption
Fonte: Autores
///

![12](../assets/imagens_relatorio/act.png){: .center}
/// caption | <
**Figura 20** — Estrutura dos atuadores no circuito. 
///  
/// caption
Fonte: Autores
///

![12](../assets/imagens_relatorio/sens.png){: .center}
/// caption | <
**Figura 21** — Estrutura dos sensores no circuito. 
///  
/// caption
Fonte: Autores
///

## 6. Complementos da documentação de software {#append-03}

Os diagramas de pacotes e de atividades podem ser consultados em [Diagrama de Pacotes](../diagramas/diagrama-pacotes.md) e [Diagrama de Atividades](../diagramas/diagrama_atividades.md).

## 7. Autoavaliação dos integrantes no PC2 {#autoavaliacao-pc2}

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
| Matheus Antônio Ferreira Sales  | 6     | Atribui com presença nas aulas e trazendo informações de estrutura com destaque ao posicionamento dos sensores do robô sumo|
| Matheus Barros do Nascimento    | 8     | Participei no processo de teste e documenta o do comportamento de ataque |
| Nathan Abreu                    | 9     | Ajudei a deixar o código escalável e na integração do mesmo com o hardware físico e na interface de apoio.|
| Pedro Cabeceira de Freitas      | 8     | Ajudei no desenvolvimento da interface dos sensores e na construção do estado de ataque do robô. |
| Raphael Mendes da Silva         | 10    | Participei da organização da pesquisa dos componentes e seus drivers. Realizei a pesquisa do driver do sensor de distância, compreendendo o datasheet e o código do driver e aplicando-os numa abstração mais simples para devs sem conhecimento de embarcados. Realizei testes práticos do sensor conectado a uma ESP, testando a abstração na prática e realizando o ajuste fino dos parâmetros. Também participei da integração da abstração ao código central. Por fim, realizei a revisão e correção de algumas seções do Pages, principalmente referente aos componentes eletrônicos e drivers e seus respectivos testes, e busquei a regularização do registro das informações de estrutura. Todas essas ações foram realizadas junto da Maria Eduarda Barbosa Santos. Sem ela, não conseguiria fazer tudo isso. 
| Rodrigo Orlandi                 | 7     | Supervisão; Integração de subgrupos por meio de reuniões e mensagens; Revisão de documentos; Parte da organização e garantia de qualidade do repositório/GitPages; Cobrança de membros individual e coletiva; Parte do relatório; Resolução de dúvidas quanto ao projeto |
| Samuel Campos Rocha             | 7     | Documentei as decisões do chassi, rampa e conjunto de transmissão. |
| Valentina Brigido Gibson        | 7     | Contribui na tentativa de simulação das forças de reação do robô, contudo, devido ao alto nível de detalhamento da estrutura, apresentou um desafio em gerar uma malha suficientemente pequena afim de fazer as avaliações necessárias. Seguimos buscando um método eficiente. |
/// caption | <
**Tabela 3** — Score de autoavaliação e formas de contribuição de cada integrante ao PC2
///
/// caption
Fonte: Autores
///

## 8. Referências bibliográficas {#referencias-bibliograficas}

1. JSUMO \- M5 INDUSTRY MECHATRONICS. **Black Magic Mini Sumo Robot \- Motor & Wheel Assembly**. YouTube, , 21 jan. 2024\. Disponível em: [https://www.youtube.com/watch?v=3vYfPHC02I8](https://www.youtube.com/watch?v=3vYfPHC02I8).  Acesso em: 13/09/2026;

2. RoboGames. **Unified Sumo Robot Rules**. Disponível em: [http://robogames.net/rules/all-sumo.php](http://robogames.net/rules/all-sumo.php). Acesso em 17/10/2026

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
|0.1| 17/10/2026| Versão Inicial | Laís Soares | | 
|0.2| 18/10/2026| Alterações de formato | Laís Soares | | 
|0.3| 19/10/2026| Add relatório CAD | Laís Soares | |
|0.4| 19/10/2026| Reestruturação | Rodrigo Orlandi | |
|0.5| 19/10/2026| Autoavaliação dos integrantes e TOC | Laís Soares | |
