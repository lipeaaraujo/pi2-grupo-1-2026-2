# Diagrama de Decisão (PC3)

## Introdução

O Diagrama de Decisão (fluxograma) mostra **qual caminho o robô segue** em cada situação, por meio de pontos de decisão e ações. Esta versão atualiza o diagrama do PC2 para a lógica implementada em `strategy_step` (`strategy.c`), executada a cada ciclo de controle.

## Metodologia

**Motivo da escolha:** a estratégia é uma lista de comportamentos por prioridade, o que se representa bem como árvore de decisão com as constantes calibradas (`strategy.h`).

**Objetivo:** documentar as condições e os valores que determinam o comando dos motores em cada ciclo.

**Passos realizados:**

1. Atualização da memória do alvo (`atualiza_alvo`), antes dos comportamentos.
2. FUGA (prioridade 1): borda e inimigo próximo (desesperada) ou não (leve), e exceção de empurrar na borda.
3. ATAQUE (2): frontal abaixo de 800 mm, empurrão abaixo de 150 mm e curva por lateral.
4. REPOSICIONA (3): lateral a 50 mm ou menos.
5. BUSCA (4): memória do alvo por 600 ms, senão SCAN e FORWARD alternados.

Constantes: `DISTANCE_DETECT_MM` = 800, `PUSH_RANGE_MM` = 150, `FUGA_INIMIGO_PERTO_MM` = 150, `REPOSICIONA_EMPURRADO_MM` = 50, `ALVO_MEMORIA_MS` = 600, `DISTANCE_MAX_AGE_MS` = 200 (leitura mais velha vale como sem alvo).

## Diagrama

![Diagrama de decisão do strategy_step](../../../assets/pc3/diagramas/decisao-strategy.png){: .center}
/// caption | <
**Figura 1** — Árvore de decisão de um ciclo de `strategy_step`.
///
/// caption
Fonte: elaborado pelos autores.
///

Notas: a FUGA só devolve o controle quando a manobra termina. `FUGA_EMPURRA_BORDA_MS` está em 0, então a exceção de empurrar na borda está desligada. Na curva do ataque, 12% é 30% (`ATTACK_CURVA`) de 40% (`ATTACK_SPEED`). Na fuga desesperada, `x` é o balanço entre sensores de borda traseiros e dianteiros (`x < 0`: dianteiros dominam).

## Requisitos Elicitados

- DDx: requisito funcional nº x elicitado pelo Diagrama de Decisão
- DDNx: requisito não funcional nº x

| ID | Descrição | Situação frente ao PC2 |
| :--- | :--- | :--- |
| DD1 | O robô deve aguardar o acionamento para iniciar a operação. | **Alterado:** acionamento pelo painel (motores ligados), não por botão manual |
| DD2 | O robô deve permanecer parado por 5 s, com LED vermelho aceso, antes de se mover. | Mantido |
| DD3 | O robô deve registrar falhas de inicialização em log. | Mantido (LED amarelo e reinício) |
| DD4 | Ao fim da espera, o robô apaga o LED vermelho, acende o verde e desce a rampa. | Mantido (ré de 150 ms) |
| DD5 | O robô deve fugir ao detectar a borda do dojô: manobra leve, ou desesperada com inimigo a menos de 150 mm. | **Alterado:** antes, apenas dar ré |
| DD6 | O robô deve se reposicionar quando um sensor lateral vê o inimigo a 50 mm ou menos. | **Alterado:** antes, ataque lateral ou traseiro |
| DD7 | Sem alvo, o robô alterna giro no lugar (3000 ms) e avanço (1500 ms), e rastreia o último lado visto por 600 ms. | **Alterado:** busca em polígono por fases, sem tempo limite de detecção |
| DD8 | O robô deve avançar a 40% em direção ao inimigo a menos de 800 mm, curvando para centralizá-lo. | Mantido |
| DD9 | O robô deve empurrar a 100% com o inimigo a menos de 150 mm. | Mantido |
/// caption | <
**Tabela 1** — requisitos funcionais
///
/// caption
Fonte: elaborado pelos autores a partir do diagrama de decisão.
///

| ID | Descrição |
| :-- | :-- |
| DDN1 | O ciclo de leitura, decisão e ação deve ocorrer em tempo hábil (leitura de borda a cada 10 ms, espera máxima de 50 ms). |
| DDN2 | Sem leitura de borda em 50 ms, os motores devem parar. |
/// caption | <
**Tabela 2** — requisitos não funcionais
///
/// caption
Fonte: elaborado pelos autores a partir do diagrama de decisão.
///

## Bibliografia

> LUCIDCHART. **O que é um fluxograma? Símbolos, tipos e modelos prontos**. Disponível em: [https://www.lucidchart.com/pages/pt/o-que-e-um-fluxograma](https://www.lucidchart.com/pages/pt/o-que-e-um-fluxograma).

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| :---: | :---: | :--- | :--- | :--- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
