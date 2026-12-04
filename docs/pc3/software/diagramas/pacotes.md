# Diagrama de Pacotes — implementação atual

## Introdução

O diagrama de pacotes é um diagrama estrutural da UML que representa a organização do sistema em agrupamentos lógicos e as dependências entre eles. Este documento atualiza o [diagrama de pacotes inicial](../../../diagramas/diagrama-pacotes.md) com a estrutura real do firmware, em que cada pacote corresponde a um componente ESP-IDF em `embarcado/components/` (ou aos diretórios `main`, `test_app` e `sim`). As setas representam dependências declaradas nos `CMakeLists.txt` (`REQUIRES` e `PRIV_REQUIRES`): o pacote de origem usa o pacote apontado.

## Metodologia

**Motivo da escolha:** manter a notação do documento original, agora derivada do código em vez de proposta.

**Passos realizados:**

1. Listagem dos componentes existentes e do seu conteúdo.
2. Extração das dependências dos `CMakeLists.txt` de cada componente (dependências do próprio ESP-IDF, como `freertos` e `esp_driver_*`, foram omitidas por clareza).
3. Agrupamento em contratos (`interfaces`), drivers, infraestrutura e verificação.
4. Comparação com a proposta inicial (seção "Diferenças em relação à proposta inicial").

## Diagrama

![Diagrama de pacotes do firmware](../../../assets/pc3/diagramas/pacotes-componentes.png){: .center}
/// caption | <
**Figura 1** — Diagrama de pacotes (componentes) do firmware.
///
/// caption
Fonte: elaborado pelos autores.
///

## Descrição dos pacotes

| Pacote | Conteúdo | Responsabilidade |
| --- | --- | --- |
| `main` | `main.c` (`app_main`) | Raiz de composição: chama `application_init()` e `application_start()`. Sem lógica do robô. |
| `application` | `application.c`, `boundary_task`, `distance_task`, `control_task`, `telemetry_task`, `strategy` | Instancia drivers, cria as tasks, executa a estratégia de luta e monta o status do painel. |
| `board` | `board.c`, `board.h` | Pinagem, barramento I2C com mux, ADC, LEDC e LEDs da placa. |
| `interfaces` | `motor.h`, `boundary_sensor.h`, `distance_sensor.h`, `current_sensor.h` | Contratos independentes de hardware (apenas headers). |
| `drivers/bts7960` | Driver | Ponte H dos motores via PWM; implementa `motor`. |
| `drivers/tcrt5000` | Driver | Sensor de borda (reflexão); implementa `boundary_sensor`. |
| `drivers/vl53l1x` | Driver | Sensor de distância ToF via mux I2C; implementa `distance_sensor`. |
| `drivers/acs712` | Driver | Sensor de corrente dos motores via ADC; implementa `current_sensor`. |
| `infrastructure/events` | Mailboxes FreeRTOS | Comunicação entre tasks: borda (consumida pelo controle via `xQueueReceive`), distância, status do controle e corrente (apenas lidas via `xQueuePeek`, sem consumir). |
| `infrastructure/logging` | Log | Encapsula o log do ESP-IDF e mantém o buffer lido pelo painel. |
| `infrastructure/telemetry` | `telemetry.c`, `painel.html` | Ponto de acesso Wi-Fi, servidor HTTP, painel e atualização OTA. Recebe callbacks da aplicação, sem depender de `application` nem de `events`. |
| `mocks` | `mock_motor`, `mock_distance_sensor`, `mock_boundary_sensor` | Implementações falsas das interfaces para testes sem hardware. |
| `test_app` | Testes Unity (estratégia, busca e motor) | Projeto ESP-IDF separado que reaproveita os componentes e testa `application` com `mocks` e `bts7960`. |
| `sim` | `sim.py`, `torneio.py`, `sim_api.c` | Simulador no PC (fora do ESP-IDF) que compila o `strategy.c` real e o testa em cenários e torneios. |
/// caption | <
**Tabela 1** — Descrição dos pacotes
///
/// caption
Fonte: elaborado pelos autores.
///

## Dependências relevantes

- `main` depende somente de `application`, que é o único pacote que conhece os drivers concretos.
- A estratégia (`application/strategy`) usa apenas os dados de `events` e a interface `motor`; não conhece GPIO, I2C ou PWM.
- Os drivers dependem de `interfaces` (que implementam) e de `logging`; só o `vl53l1x` depende de `board` (barramento I2C e mux).
- `telemetry` é desacoplada: `application` injeta as funções de status, de habilitar motores e de matriz.
- `mocks` e `test_app` ficam fora do firmware de produção.

## Diferenças em relação à proposta inicial (PC1/PC2)

| Proposta inicial | Implementação atual |
| --- | --- |
| `core` (`state_machine`, `timing`) | Absorvido por `application`: máquina de estados em `strategy` e temporização nas tasks (`vTaskDelayUntil`). |
| `sensors` (`edge_sensor`, `opponent_sensor`) | `interfaces` (contratos) e `drivers/tcrt5000`, `drivers/vl53l1x`. |
| `strategy` (`search`, `attack`, `avoid_edge`) | `application/strategy` (comportamentos fuga, ataque, reposiciona e busca). |
| `actuators` (`motors`, `leds`) | `drivers/bts7960`; LEDs ficam em `board`. |
| `safety` (`watchdog`, `arming`) | Sem pacote próprio: timeout de 50 ms na espera de borda (parada dos motores) e habilitação de motores no `application`. |
| `drivers` (`gpio`, `pwm`, `adc`, `timer`) e `hal` | Drivers por dispositivo, sobre o ESP-IDF; `board` concentra a pinagem. |
| `config` | `Kconfig.projbuild` e `board.h`. |
| `tests` | `test_app`, `mocks` e `sim`. |
| (não previsto) | `infrastructure/events`, `logging` e `telemetry` (painel, OTA), `drivers/acs712`. |

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
