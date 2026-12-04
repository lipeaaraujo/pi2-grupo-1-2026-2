# Diagramas de Sequência — implementação atual

## Introdução

O diagrama de sequência (UML) representa a interação entre participantes ao longo do tempo: quem chama quem, em que ordem e com que tipo de mensagem. A notação (linhas de vida, mensagens síncronas, assíncronas e de retorno, fragmentos `alt`, `opt` e `loop`) é a descrita no [documento original](../../../diagramas/diagrama-sequencia.md). Aqui, os participantes são os módulos reais do firmware (`embarcado/`).

## Metodologia

**Motivo da escolha:** validar a ordem de inicialização e o ciclo de controle contra o código, que usa tasks FreeRTOS e mailboxes.

**Passos realizados:**

1. Leitura de `main.c`, `application.c`, `control_task.c` e das demais tasks.
2. Seleção de dois cenários: (a) boot e início da luta; (b) um ciclo de controle.
3. Modelagem em Mermaid (`sequenceDiagram`), gerada em PNG, com os nomes reais das funções.

Diferença em relação ao diagrama original: a largada deixou de ser por botão; o robô espera 5 s após ligar (e, com o painel ativo, após o comando de ligar os motores) e executa um tranco de ré para descer a rampa.

## Diagramas

### Cenário A — Boot e início da luta

![Sequência de boot e início da luta](../../../assets/pc3/diagramas/sequencia-boot.png){: .center}
/// caption | <
**Figura 1** — Sequência de boot e início da luta.
///
/// caption
Fonte: elaborado pelos autores.
///

| Passos | Descrição |
| --- | --- |
| 2 a 8 | `application_init()` inicializa logging, eventos, placa, pontes H, sensores de distância (3), de borda (4) e de corrente. Falha em logging, eventos, placa, pontes H ou nos sensores de distância e de borda aborta a inicialização; falha nos de corrente é apenas registrada. |
| 9 a 13 | `application_start()` cria as tasks no core 1 (`boundary` prio 6, `control` prio 5, `distance` prio 3) e a `telemetry` no core 0 (prio 2), e inicia o painel Wi-Fi. |
| `alt` | Com o painel ativo, os motores começam desligados e `control_task` espera o comando `POST /api/motores?ligar=1`. Sem painel (ou se ele falhar ao iniciar), começam ligados. |
| Demais | Espera de 5 s com LED vermelho; LED verde acende, tranco de ré de 150 ms (descida da rampa) e início do laço de luta. |
/// caption | <
**Tabela 1** — Passos do cenário A
///
/// caption
Fonte: elaborado pelos autores.
///

### Cenário B — Ciclo de controle

![Sequência de um ciclo de controle](../../../assets/pc3/diagramas/sequencia-ciclo.png){: .center}
/// caption | <
**Figura 2** — Sequência de um ciclo de controle e leitura do status pelo painel.
///
/// caption
Fonte: elaborado pelos autores.
///

| Passos | Descrição |
| --- | --- |
| 1 e 2 | `boundary_task` lê os 4 sensores a cada 10 ms e publica no mailbox (sobrescreve a leitura anterior). |
| 3 a 5 | `control_task` espera uma leitura nova por até 50 ms. Sem leitura, para os motores (falha segura). |
| 7 e 8 | Com motores desligados pelo painel, para os motores e reinicia a estratégia. |
| 9 a 13 | Com motores ligados: lê a última distância sem consumir, executa `strategy_step` e envia `motor_set_speed`. |
| 14 | Publica o status do controle a cada ciclo. |
| 15 a 18 | O navegador consulta `GET /api/status`; o painel monta o JSON a partir do último status publicado, sem consumi-lo. |
/// caption | <
**Tabela 2** — Passos do cenário B
///
/// caption
Fonte: elaborado pelos autores.
///

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
