# Diagrama de Fluxo de Dados (DFD) — implementação atual

## Introdução

O Diagrama de Fluxo de Dados (DFD) representa como os dados se movem entre entidades externas, processos e depósitos de dados, sem descrever controle ou sequência temporal. Este documento atualiza o [DFD da fase de elicitação](../../../diagramas/diagrama-fluxo-dados.md) para o firmware efetivamente implementado em `embarcado/` (ESP-IDF, ESP32-S3), em que os processos do nível 1 correspondem a tasks FreeRTOS e os depósitos de dados a mailboxes do componente `infrastructure/events`.

## Metodologia

**Motivo da escolha:** manter a técnica original, que separa percepção, decisão e atuação, agora com a granularidade real do código.

**Passos realizados:**

1. Levantamento das entidades externas a partir do hardware e do painel Wi-Fi.
2. Nível 0: robô como processo único.
3. Nível 1: decomposição em `boundary_task`, `distance_task`, `control_task`, `telemetry_task` e painel HTTP/OTA, com os mailboxes de `events.h` como depósitos.
4. Numeração dos fluxos (F1 a F27) e rastreabilidade aos requisitos DFx/RFxx do DFD original.

Principais mudanças em relação ao DFD original: a largada manual por botão (DF1) foi substituída pela chave de energia seguida de espera fixa de 5 s, com habilitação opcional dos motores pelo painel; o sensor ultrassônico deu lugar a sensores ToF VL53L1X; o "Tratamento de sensores" deixou de ser um processo separado (cada task já publica dados tratados); e surgiram o painel Wi-Fi, a telemetria de corrente (ACS712) e a atualização OTA.

## Diagramas

### Nível 0 — Diagrama de contexto

![Diagrama de contexto (nível 0) do firmware](../../../assets/pc3/diagramas/fluxo-dados-nivel0.png){: .center}
/// caption | <
**Figura 1** — Diagrama de contexto (nível 0).
///
/// caption
Fonte: elaborado pelos autores.
///

### Nível 1 — Diagrama detalhado

![Diagrama detalhado (nível 1) do firmware](../../../assets/pc3/diagramas/fluxo-dados-nivel1.png){: .center}
/// caption | <
**Figura 2** — Diagrama detalhado (nível 1): tasks, mailboxes, drivers e painel.
///
/// caption
Fonte: elaborado pelos autores.
///

## Descrição dos fluxos

| ID | Origem → Destino | Dado | Observação |
| --- | --- | --- | --- |
| F1 | Operador → Robô | Energia (boot) | Substitui o botão de largada; a luta começa após 5 s |
| F2 | Painel → Robô | `POST /api/motores?ligar=0` ou `1` | Liga/desliga motores |
| F3 | Painel → Robô | Binário do firmware (`POST /api/ota`) | Atualização OTA |
| F4 | Painel → Robô | `GET` de painel, status, log e matriz | Consultas |
| F5 | Robô → Painel | JSON de status, log, matriz, corrente | Via Wi-Fi (AP) |
| F6 | Arena → Robô | Reflexão do piso | Sensores TCRT5000 |
| F7 | Oponente → Robô | Distância (frente, esquerda, direita) | Sensores VL53L1X |
| F8 | Robô → Arena | Movimento (PWM nas pontes H) | BTS7960 |
| F9 | Robô → Oponente | Empurrão | Efeito físico do movimento |
| F10 | Robô → Operador | LEDs vermelho (espera) e verde (luta) | |
| F11 | tcrt5000 → boundary_task | `on_boundary[4]` | |
| F12 | vl53l1x → distance_task | `distance_mm[3]` | |
| F13 | boundary_task → M1 | `events_publish_boundary` | Mailbox sobrescrito, a cada 10 ms |
| F14 | distance_task → M2 | `events_publish_distance` | Mailbox sobrescrito |
| F15 | M1 → control_task | `events_wait_boundary` (consome, timeout 50 ms) | Timeout leva à parada dos motores |
| F16 | M2 → control_task | `events_peek_distance` | Sem consumir nem esperar |
| F17 | D6 → control_task | Motores habilitados? | Flag atômica |
| F18 | control_task → bts7960 | `motor_set_speed(esq, dir)` | -100 a 100 |
| F19 | control_task → M3 | `events_publish_control_status` | A cada ciclo |
| F20 | acs712 → telemetry_task | Corrente dos motores (mA) | |
| F21 | telemetry_task → M4 | `events_publish_health` | Pico de 1 s incluído |
| F22 | M3 → painel | `events_peek_control_status` | Via callback da aplicação |
| F23 | M4 → painel | `events_peek_health` | |
| F24 | D5 → painel | Buffer de log | Componente `logging` |
| F25 | painel → Partição OTA | Escrita do firmware | Reinicia na nova partição |
| F26 | painel → D6 | `app_set_motors_enabled` | |
| F27 | painel → distance_task | `distance_task_run` (leitura da matriz) | Só com motores desligados |
/// caption | <
**Tabela 1** — Fluxos de dados
///
/// caption
Fonte: elaborado pelos autores.
///

## Requisitos Elicitados e rastreabilidade

Legenda: DFx = requisito funcional elicitado pelo DFD. A coluna "Situação" indica a relação com o [DFD original](../../../diagramas/diagrama-fluxo-dados.md).

| ID | Elemento do diagrama | Descrição | Rastreabilidade | Situação |
| --- | --- | --- | --- | --- |
| DF1 | Operador → Robô (F1, F2) | O robô deve iniciar a operação autônoma após a energização e a espera obrigatória de 5 s, com habilitação dos motores pelo painel quando ativo. | RF14, RF20 | **Alterado** (antes: botão de largada) |
| DF2 | Arena → boundary_task (F6, F11) | O robô deve captar os limites do dojô por sensores ópticos voltados ao piso. | RF01, RF13 | Mantido |
| DF3 | Oponente → distance_task (F7, F12) | O robô deve captar a distância do oponente por sensores de distância (ToF). | RF08, RF13, RF16 | Mantido (sensor ToF) |
| DF4 | Tasks de sensores → mailboxes (F13, F14) | O robô deve converter leituras brutas em grandezas interpretáveis (mm, borda sim/não, validade). | RF05 | Mantido (feito nos drivers e tasks) |
| DF5 | Validade das leituras | O robô deve sinalizar leituras inválidas e tratar a falta de dados de borda como falha segura. | RF49, RF51 | Mantido (flag `valid`, timeout de 50 ms) |
| DF6 | Mailboxes → control_task (F15, F16) | O robô deve decidir a estratégia a partir dos dados dos sensores. | RF12, RF17, RF33 | Mantido |
| DF7 | control_task → bts7960 (F18) | O robô deve converter a estratégia em comandos de sentido e velocidade dos motores. | RF38, RF44, RF46 | Mantido |
| DF8 | bts7960 → Arena (F8) | O robô deve entregar aos atuadores o movimento, incluindo frenagem e inversão ao detectar a borda. | RF02, RF04, RF24 | Mantido |
| DF9 | Robô e Painel (F2 a F5, F22 a F24) | O robô deve expor status, log e corrente por painel Wi-Fi e permitir ligar/desligar os motores. | — | **Novo** |
| DF10 | Painel → Partição OTA (F3, F25) | O robô deve permitir atualização de firmware via Wi-Fi. | — | **Novo** |
/// caption | <
**Tabela 2** — Requisitos funcionais e rastreabilidade
///
/// caption
Fonte: elaborado pelos autores.
///

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
