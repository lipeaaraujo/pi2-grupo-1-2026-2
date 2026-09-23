# Brainstorming 26/08

## Metodologia

Esse *brainstorm* foi realizado no dia 26 de agosto de 2026. Esta sessão contou com 11 integrantes do grupo, de diferentes áreas, e durou aproximadamente 1h20min. Não foi direcionada com perguntas estruturadas, mas contou com um facilitador conduzindo a reunião de forma informal para debater as definições do projeto e a estrutura do robô em diferentes cenários de arena.

Com base na reunião e na ata foram elicitados os requisitos funcionais e não funcionais presentes nas tabelas 2 e 3, respectivamente. Os participantes e o facilitador presentes no dia podem ser observados na tabela 1.

| **Membros** | **Função** |
| :--- | :--- |
| Rodrigo de Andrade Lima Orlandi | Facilitador |
| Brunna Louise Martins Rocha | Participante |
| Daniel Ribeiro Gonçalves | Participante |
| Davi Gonçalves Akegawa Pierre | Participante |
| Felipe Amorim de Araújo | Participante |
| Guilherme Silva Dutra | Participante |
| Ian Lima | Participante |
| Lais Cecília Soares Paes | Participante |
| Pedro Cabeceira de Freitas | Participante |
| Samuel Campos Rocha | Participante |
| Valentina Brigido Gibson | Participante |
/// caption | <
**Tabela 1** — Participantes
///
/// caption
Fonte: Autores. 2026.
///

## Requisitos Elicitados

**Legenda das Tabelas 2 e 3:**

- BSx: Requisito funcionais nº x elicitado pelo Brainstorming
- BSNx: Requisito não funcionais nº x elicitado pelo Brainstorming

| ID | Descrição | 
| ------ | ------ |
| BSRF2-1 | O software embarcado deverá executar autonomamente a sequência de inicialização, detecção de oponente, movimentação, detecção de limites e estratégia de combate. |
| BSRF2-2 | O robô deve aguardar um tempo de 5 ± 0,2 segundos antes de iniciar qualquer movimento. Qualquer deslocamento antes de transcorridos esses 5 ± 0,2 segundos resultará em penalidade. |
| BSRF2-3 | O robô deve acionar automaticamente a descida da rampa frontal expansível apenas após o término da temporização obrigatória de 5 segundos. O retorno da rampa à posição inicial (recolhida) ao final da partida será feito manualmente. |
| BSRF2-4 | O robô deve realizar a leitura contínua dos sensores para identificar o inimigo rapidamente e avançar em sua direção de forma agressiva, pois a estratégia adotada é focada em velocidade. |
/// caption | <
**Tabela 2** - Requisitos funcionais
///
/// caption
Fonte: Autores. 2026.
///

| ID | Descrição | 
| --- | -------- |
| BSRN2-1 | O volume estipulado do robô (incluindo a rampa recolhida) deve ser de no máximo 20 × 20 cm no setup inicial. Por isso, no início da partida, a rampa deve estar posicionada verticalmente de forma a não extrapolar o limite pré-definido de volume. |
| BSRN2-2 | A massa total inicial do robô deve ser menor ou igual a 3 kg. A meta construtiva é que o robô seja o mais pesado possível dentro desse limite para ter vantagem de tração. |
| BSRN2-3 | A definição do sistema de direção deve ser dimensionado para suportar os esforços mecânicos de impacto, manobras bruscas e aceleração no piso da arena. |
| BSRN2-4 | A estrutura do chassi deve garantir o correto alinhamento estrutural dos eixos de tração para assegurar trajetórias retilíneas precisas e evitar desvios involuntários em direção aos limites da arena. |
| BSRN2-5 | A estrutura principal e a rampa devem ser projetadas para absorver impactos sem deformação permanente que comprometa a altura livre do solo, a atuação dos eixos ou o volume estipulado de 20 × 20 cm no setup inicial. |
| BSRN2-6 | A geometria da rampa expansível deve possuir um formato vazado para garantir que não tampe ou prejudique o campo de visão dos sensores frontais quando recolhida ou expandida. |
| BSRN2-7 | A rampa expansível deve possibilitar a elevação do eixo de tração frontal do oponente, induzindo a perda de atrito e bloqueando evasões em marcha à ré. |
| BSRN2-8 | O chassi deve ser fabricado exclusivamente por meio de ligas metálicas (alumínio ou aço). |
| BSRN2-9 | A organização interna das placas e subsistemas eletrônicos deve contar com compartimentos sob medida confeccionados por impressão 3D. |
| BSRN2-10 | O robô deve ter apenas duas rodas motrizes para privilegiar tempos mínimos de rotação em torno do eixo central geométrico do robô. |
| BSRN2-11 | O sistema de alimentação elétrica e gerenciamento de energia deve garantir uma autonomia mínima contínua de 5 minutos de operação plena, com massa e atuadores em máxima carga de trabalho. |
| BSRN2-12 | O sistema de processamento lógico operará na faixa de 5V, exigindo uso de conectores firmes, soldas e integração com Placas de Circuito Impresso, sem o uso de estruturas não definitivas (*Protoboards*). |
| BSRN2-13 | O circuito de potência deverá comportar a corrente de travamento e operação do motor escolhido para a locomoção de alta velocidade (decisão pendente entre Pololu D35 ou N20). |
| BSRN2-14 | A arquitetura sensorial frontal será composta por uma matriz de aproximadamente 7 sensores dispostos de modo a gerar um cone projetado de varredura direcional. |
| BSRN2-15 | O sistema deverá possuir uma máquina de estados claramente definida. |
| BSRN2-16 | O software deve conter tratamento de falhas e demonstrar comportamento seguro diante de leituras inválidas dos sensores de mapeamento. |
| BSRN2-17 | O robô deverá executar toda a sua operação sem comunicação externa durante a partida. |
/// caption | <
**Tabela 3** — Requisitos não funcionais
///
/// caption
Fonte: Autores. 2026.
///

</center>

## Bibliografia

> ATLASSIAN. O que é brainstorming? Disponível em: <https://www.atlassian.com/br/work-management/project-collaboration/brainstorming>. Acesso em: 01 set. 2026.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 01/09/2026 | Documentação da técnica e requisitos elicitados | [Brunna Louise Martins Rocha](https://gitlab.com/brunna-martins) | [Felipe Amorim](https://gitlab.com/lipeaaraujo) |
| 0.2 | 01/09/2026 | Trocando ids das tabelas  | [Felipe Amorim](https://gitlab.com/lipeaaraujo) |  [Davi Pierre](https://github.com/DaviPierre) |
| 0.3| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares | [Davi Pierre](https://github.com/DaviPierre) |