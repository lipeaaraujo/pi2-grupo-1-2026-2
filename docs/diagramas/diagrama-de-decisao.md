# Diagrama de Decisão

## Introdução

O Diagrama de Decisão (fluxograma) é uma técnica de modelagem que representa o comportamento de um sistema por meio de uma sequência de estados, ações e pontos de decisão, mostrando **o que o robô faz e qual caminho ele segue** em cada situação. Diferente do DFD, que descreve o fluxo de dados entre processos, o fluxograma descreve o fluxo de controle e a lógica de decisão que orienta o comportamento do robô ao longo do tempo.

Para o robô sumô, o diagrama de decisão é usado para detalhar a lógica de operação completa: desde a inicialização e o estado de espera obrigatório, passando pela fase de busca do oponente, até as ações de combate (reposicionamento, avanço e empurrão).

## Metodologia

**Motivo da escolha:** o diagrama de decisão foi escolhido por deixar explícita a lógica condicional que rege o comportamento do robô durante a partida, permitindo identificar os requisitos funcionais associados a cada decisão (detecção de borda, detecção de inimigo, alcance de empurrão, etc.) e às ações consequentes.

**Objetivo:** representar visualmente a máquina de estados e a lógica de decisão do robô, servindo de base para a implementação do firmware de controle e para a elicitação de requisitos funcionais e não funcionais associados ao comportamento em tempo real.

**Passos realizados:**

1. Definição da fase de inicialização: aguardo do botão manual, espera obrigatória de 5 segundos com o LED vermelho aceso, verificação de erro e registro em log (UART) em caso de falha.
2. Definição da transição para o estado operacional: apagar o LED vermelho, acender o LED verde e descer a rampa.
3. Modelagem do laço principal de combate: busca do inimigo, detecção de borda, detecção de ataque lateral/traseiro, detecção do inimigo e verificação de alcance de empurrão.
4. Modelagem do estado de busca em polígono, composto por movimentos de avanço e giro e acionado quando as varreduras de busca permanecem infrutíferas até o término do tempo limite.
5. Validação da lógica geral do fluxo: início → espera obrigatória e verificação de falhas → operação → busca → decisão → ação (reposicionar, dar ré, avançar, empurrar).

## Diagrama

Resumo do fluxo de decisão representado:

Passo 1: Início -> aguarda botão manual -> espera obrigatória (5s, LED vermelho) -> [erro detectado? sim: log de erro -> falha corrigida? não: repete a espera e a verificação / sim: segue] -> apaga LED vermelho, acende LED verde, desce a rampa

Passo 2: Busca inimigo -> detectou borda? sim: dá ré / não: segue

Passo 3: Detectou ataque lateral ou traseiro? sim: reposiciona / não: segue

Passo 4: Detectou inimigo? não: tempo de detecção excedido? não: volta a buscar inimigo / sim: entra no estado de busca em polígono, executa movimentos de avanço e giro e retorna à verificação de borda

Passo 5: Detectou inimigo? sim: inimigo ao alcance de empurrão? sim: empurra com a rampa / não: avança em direção ao inimigo -> volta a buscar inimigo

![Diagrama de decisão do robô sumô](../assets/diagrama-de-decisao.png){: .center}
/// caption | <
**Figura 1** — diagrama de decisão do robô sumô.
///
/// caption
Fonte: elaborado pelos autores.
Elaborado em: draw.io
///

## Requisitos Elicitados

**Legenda das Tabelas 1 e 2:**

- DDx: Requisito funcional nº x elicitado pelo Diagrama de Decisão
- DDNx: Requisito não funcional nº x elicitado pelo Diagrama de Decisão

| ID | Descrição |
| ------ | ------ |
| DD1 | O robô deve aguardar o acionamento de um botão manual para iniciar sua operação. |
| DD2 | O robô deve permanecer em estado de espera por 5 segundos, sinalizado pelo LED vermelho aceso, antes de iniciar qualquer movimento. |
| DD3 | O robô deve verificar a ocorrência de falhas durante o estado de espera e registrá-las em log via UART. |
| DD4 | O robô deve sinalizar o fim bem-sucedido do estado de espera e da verificação de falhas apagando o LED vermelho, acendendo o LED verde e descendo a rampa. |
| DD5 | O robô deve reverter o movimento (dar ré) ao detectar a borda do dojô durante suas rotinas de busca e combate. |
| DD6 | O robô deve se reposicionar ao detectar um ataque lateral ou traseiro do oponente. |
| DD7 | O robô deve alternar para uma rotina de busca em polígono, composta por movimentos de avanço e giro, quando as varreduras de busca pelo inimigo permanecerem infrutíferas até o término do tempo limite. Após essa rotina, o robô deve retornar à verificação de borda. |
| DD8 | O robô deve avançar em direção ao inimigo detectado quando este não estiver ao alcance de empurrão. |
| DD9 | O robô deve empurrar o oponente utilizando a rampa quando este estiver ao alcance de empurrão. |
/// caption | <
**Tabela 1** — requisitos funcionais
///
/// caption
Fonte: elaborado pelos autores a partir do diagrama de decisão.
///

| ID | Descrição |
| :-- | -------: |
| DDN1 | O ciclo de busca, decisão e ação deve ocorrer em tempo hábil para reagir durante a partida. |
| DDN2 | O tempo de detecção do inimigo deve ser limitado, de forma a evitar que o robô permaneça indefinidamente em busca sem alternar de estratégia. |
/// caption | <
**Tabela 2** — requisitos não funcionais
///
/// caption
Fonte: elaborado pelos autores a partir do diagrama de decisão.
///


## Bibliografia

> LUCIDCHART. **O que é um fluxograma? Símbolos, tipos e modelos prontos**. Disponível em: [https://www.lucidchart.com/pages/pt/o-que-e-um-fluxograma](https://www.lucidchart.com/pages/pt/o-que-e-um-fluxograma).

> ASANA. **Fluxograma: o que é, símbolos, tipos e como criar**. Disponível em: [https://asana.com/pt/resources/what-is-a-flowchart](https://asana.com/pt/resources/what-is-a-flowchart).

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 07/09/2026 | Criação da documentação do diagrama de decisão | [Diego Carlito](https://gitlab.com/DiegoCarlito) e [Marcos Castilhos](https://gitlab.com/marcosatc147) | [Davi Pierre](https://github.com/DaviPierre) |
| 1.1| 12/09/2026 | Atualização do diagrama de decisão | [Diego Carlito](https://gitlab.com/DiegoCarlito) e [Marcos Castilhos](https://gitlab.com/marcosatc147) | [Davi Pierre](https://github.com/DaviPierre) |
| 1.2 | 14/09/2026 | Adequação do texto ao fluxo atualizado e detalhamento da busca em polígono | [Diego Carlito](https://gitlab.com/DiegoCarlito) e [Marcos Castilhos](https://gitlab.com/marcosatc147) | [Davi Pierre](https://github.com/DaviPierre) |
| 1.3| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares | [Davi Pierre](https://github.com/DaviPierre) |
