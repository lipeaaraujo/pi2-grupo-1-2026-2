# Diagrama de Máquina de Estados (PC3)

## Introdução

O Diagrama de Máquina de Estados representa os estados em que o firmware do robô pode estar e as transições entre eles em resposta a eventos internos e externos, com foco no **comportamento dinâmico e temporal**. Esta versão atualiza o diagrama do PC2 para refletir o firmware implementado (ESP-IDF, ESP32-S3), em especial `control_task.c` e `strategy.c`.

## Metodologia

**Motivo da escolha:** o diagrama de estados descreve de forma direta a lógica reativa do robô e corresponde ao código, em que cada comportamento da estratégia é um estado.

**Objetivo:** documentar a fase de inicialização, a largada, a luta e as paradas de segurança, com as condições reais de transição.

**Passos realizados:**

* Levantamento das fases do `control_task`: espera pelos motores, espera de 5 s, tranco de ré e laço de luta.
* Mapeamento dos subestados da luta a partir de `strategy_step`, que avalia a cada ciclo os comportamentos em ordem de prioridade (FUGA, ATAQUE, REPOSICIONA, BUSCA). O primeiro que se aplica vence.
* Inclusão das paradas de segurança: watchdog de borda, desligamento pelo painel e fim do tempo de luta.

## Diagrama

![Diagrama de máquina de estados do firmware](../../../assets/pc3/diagramas/estados-fsm.png){: .center}
/// caption | <
**Figura 1** — Máquina de estados do firmware do robô.
///
/// caption
Fonte: elaborado pelos autores.
///

Observações:

* A escolha do subestado da luta não é encadeada: a cada ciclo (a cada leitura de borda, no máximo 50 ms de espera) a prioridade é reavaliada e qualquer subestado pode ir para qualquer outro. O estado PARADO só existe antes do primeiro ciclo (e após a reinicialização da estratégia).
* Falha de inicialização de logging, eventos, placa, motores, sensores de distância ou de borda acende o LED amarelo e `ESP_ERROR_CHECK` aborta, reiniciando o chip. Falha nos sensores de corrente é só registrada.
* O fim do tempo de luta depende da opção `CONFIG_BUMBLEBEE_FIGHT_TIME_LIMIT`; ele apenas desliga os motores, e o painel pode religá-los.

## Requisitos Elicitados Atendidos

| Estado / Transição | Descrição do Comportamento | Rastreabilidade | Situação frente ao PC2 |
| :--- | :--- | :--- | :--- |
| **Inicialização / Erro de init** | Inicializa logging, eventos, placa, motores e sensores de distância e de borda. Falha nesses acende LED amarelo e reinicia o chip. | DD3 | Novo |
| **Aguarda motores ligados** | Robô parado com LED vermelho até o painel ligar os motores (sem painel, já começam ligados). | RF20 | **Alterado:** antes, botão de largada manual |
| **Espera 5 s / LED vermelho** | Motores parados por 5000 ms com LED vermelho aceso. | RF19, RF30 | Mantido |
| **Tranco de ré / LED verde** | Apaga o LED vermelho, acende o verde e dá ré a 100% por 150 ms para descer a rampa. | RF21, RF26, RF32 | Mantido (ré curta) |
| **Busca** | Rastreia o último lado visto por 600 ms. Sem alvo, alterna giro no lugar (3000 ms) e avanço (1500 ms), a busca em polígono. | RF10, RF12, RF14, RF33, RF58, RF59 | Mantido |
| **Ataque** | Frontal abaixo de 800 mm: avança, centraliza o alvo e empurra a 100% abaixo de 150 mm. | RF15, RF24, RF33 | Mantido |
| **Fuga** | Borda vista: manobra leve ou, com inimigo a menos de 150 mm, desesperada. | RF01, RF02, RF04, RF07, RF17, RF23, RF33, RNF22 | Mantido (duas intensidades) |
| **Reposiciona** | Inimigo a 50 mm ou menos numa lateral: gira no lugar para o lado dele. | RF18, RF28, RF33 | **Alterado:** substitui o estado Recuo |
| **Parada por watchdog** | Sem leitura de borda em 50 ms, motores param (falha segura). | RF41, RF47 | Novo |
| **Motores desligados pelo painel** | Parada imediata e reinício da estratégia. Ao religar, volta a PARADO. | RF41, RF47 | Novo |
| **Fim do tempo de luta** | Desliga os motores ao esgotar o tempo configurado (opcional). | — | Novo |
/// caption | <
**Tabela 1** — rastreabilidade dos estados e transições
///
/// caption
Fonte: elaborado pelos autores a partir do diagrama e do código-fonte.
///

## Bibliografia

> UML-DIAGRAMS. **State Machine Diagrams**. Disponível em: [https://www.uml-diagrams.org/state-machine-diagrams.html](https://www.uml-diagrams.org/state-machine-diagrams.html).

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| :---: | :---: | :--- | :--- | :--- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
