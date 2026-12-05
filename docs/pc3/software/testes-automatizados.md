# Testes automatizados

Este documento descreve os testes automatizados do firmware na entrega PC3: como estão organizados, o que cobrem, como executar e quais são os limites. A fonte da verdade é o código em `embarcado/test_app/`.

## Organização

Os testes usam o [Unity](https://github.com/ThrowTheSwitch/Unity) e ficam no projeto ESP-IDF separado `embarcado/test_app/`, para não entrarem no firmware do robô. Há dois modos de execução, que compartilham os mesmos arquivos de teste.

**Código-fonte:** `embarcado/test_app/main/test_main.c`

```c
void app_main(void)
{
    UNITY_BEGIN();
    run_strategy_tests();
    run_search_tests();
    run_motor_tests();
    UNITY_END();
}
```

| Modo | Entrada | O que compila | Suítes executadas |
| --- | --- | --- | --- |
| QEMU (ESP-IDF) | `test_app/main/test_main.c` | Projeto `test_app` com ESP-IDF, `strategy.c`, mocks e driver BTS7960 | strategy, search, motor |
| Host (sem ESP-IDF) | `test_app/host/test_main.c` | `cc` com Unity, `strategy.c` e os dois arquivos de teste de estratégia | strategy, search |

/// caption | <
**Tabela 1** — Modos de execução dos testes.
///

/// caption
Fonte: elaborado pelos autores.
///

O modo host é o script `test_app/host/run_strategy_tests.sh`. Ele compila com `-Wall -Wextra -Werror` o `strategy.c` real, e usa um cabeçalho próprio (`test_app/host/include`) que substitui apenas o tipo `esp_err_t`. Não compila drivers, tasks nem o motor, por isso a suíte `motor` só roda no QEMU. Falhas retornam código de saída diferente de zero.

## Mocks

O componente `embarcado/components/mocks/` contém implementações falsas dos contratos de `interfaces`:

- `mock_motor`: implementa `motor_t`, guarda as últimas velocidades (`left`, `right`), o estado `stopped` e contadores de chamadas (`set_speed_calls`, `stop_calls`).
- `mock_distance_sensor` e `mock_boundary_sensor`: sensores de distância e de borda com valor e erro injetáveis (`distance_mm`, `error`).

Permitem exercitar o contrato dos drivers e a estratégia sem hardware. A `strategy_step()` é uma função pura sobre entradas (leituras de borda e de distância, tempo), então os testes de estratégia injetam as leituras diretamente, sem precisar dos mocks de sensores.

## Suítes

Total: **77 testes** no QEMU (52 + 17 + 8) e **69** no host (sem a suíte `motor`). Contagem por `RUN_TEST` nos arquivos de teste.

| Suíte | Arquivo | Testes | Foco |
| --- | --- | --- | --- |
| strategy | `test_strategy.c` | 52 | Prioridade e comportamentos FUGA, ATAQUE e REPOSICIONA |
| search | `test_search.c` | 17 | Comportamento BUSCA (memória do alvo lateral e polígono) |
| motor | `test_motor.c` | 8 | Contrato `motor_t` (mock) e validações do BTS7960 |

/// caption | <
**Tabela 2** — Suítes de teste e quantidade de testes.
///

/// caption
Fonte: elaborado pelos autores.
///

### Suíte strategy (52 testes)

| Grupo | Testes | O que verifica |
| --- | --- | --- |
| Inicialização | 1 | `strategy_init()` começa parado. |
| FUGA leve | 12 | Giro ou avanço conforme o sensor de borda (frente, trás, lados e combinações); borda durante o giro não reinicia a manobra; borda ainda ativa inicia nova manobra; avanço interrompido por borda na frente. |
| FUGA desesperada | 9 | Ré ou avanço total e pivô quando há inimigo próximo; combinações de dois e três sensores, curvando para o canto livre; interrupção do giro da fuga leve. |
| FUGA, escolha leve/desesperada | 5 | Limiar de distância (no limiar é leve); distância inválida ou velha tratada como leve; borda inválida ignorada; sem borda, a FUGA não assume. |
| FUGA, empurrando na borda | 3 | Inimigo colado na frente e borda: segue empurrando até `FUGA_EMPURRA_BORDA_MS` e recua; traseira na borda foge; inimigo longe não empurra. |
| ATAQUE | 9 | Empurra com inimigo próximo, avança dentro do alcance, curva para o lado que também enxerga, empurra reto em contato; ignora alvo no alcance exato, sem alvo, leitura inválida, velha ou ausente. |
| REPOSICIONA | 13 | Gira para o lado do inimigo empurrado (esquerda, direita, dois lados, empate para a direita); limiar de assumir; solta quando o inimigo se afasta; ignora leitura inválida, velha ou ausente; ATAQUE e FUGA têm prioridade. |

/// caption | <
**Tabela 3** — Testes de `test_strategy.c` agrupados por comportamento.
///

/// caption
Fonte: elaborado pelos autores.
///

### Suíte search (17 testes)

| Grupo | Testes | O que verifica |
| --- | --- | --- |
| Escolha do lado | 5 | Gira para o lado com alvo próximo; escolhe o lado mais próximo; empate gira à direita; ignora lado inválido ou sem distância. |
| Memória do alvo | 5 | Leituras expiram após 200 ms; limite do alcance lateral; lembra o último lado; só o sensor frontal mantém o último lado; memória sobrevive à virada do relógio. |
| Polígono (avanço e giro) | 7 | Começa avançando e depois gira à direita; limites das fases; timestamp repetido mantém a fase; passo atrasado inicia fase completa; alvo lateral interrompe o avanço; reinicia o avanço após outro comportamento; sobrevive à virada do relógio. |

/// caption | <
**Tabela 4** — Testes de `test_search.c` (BUSCA).
///

/// caption
Fonte: elaborado pelos autores.
///

### Suíte motor (8 testes)

| Grupo | Testes | O que verifica |
| --- | --- | --- |
| Mock do motor | 5 | Estado inicial; comandos válidos; parada de um lado; argumentos inválidos rejeitados; erro de argumento tem precedência sobre erro operacional. |
| BTS7960 | 3 | Verificações de ponteiro nulo no `init`; tabela de funções do `motor_t`; limites de velocidade. |

/// caption | <
**Tabela 5** — Testes de `test_motor.c`.
///

/// caption
Fonte: elaborado pelos autores.
///

## Execução

### No host

A partir de `embarcado/`:

```bash
git clone --depth 1 --branch v2.6.1 https://github.com/ThrowTheSwitch/Unity.git /tmp/unity
sh test_app/host/run_strategy_tests.sh /tmp/unity
```

Execução em 04/12/2026: `69 Tests 0 Failures 1 Ignored`, `OK`. O teste ignorado é `test_fuga_empurrando_segue_ate_o_limite_e_recua`, que chama `TEST_IGNORE_MESSAGE` enquanto `FUGA_EMPURRA_BORDA_MS` vale `0` em `strategy.h` (empurrão na borda desligado, valor temporário; antes 250). Os demais 68 passaram.

### No QEMU

```bash
cd test_app
idf.py set-target esp32   # só na primeira vez
idf.py build qemu           # sair: Ctrl+A e depois X
```

Não executado nesta versão do documento. Em 04/12/2026, a tentativa em `test_app` falhou já na configuração do CMake (ESP-IDF 6.0.3): faltavam `.component_hash`/`CHECKSUMS.json` do componente gerenciado `grrtzm/vl53l1x_library` em `managed_components`. O QEMU (`qemu-system-xtensa`) também não está instalado nesta máquina (instalação: `python $IDF_PATH/tools/idf_tools.py install qemu-xtensa`). Portanto os 8 testes da suíte `motor` não foram executados nesta data.

## Evolução em relação à PC2

Na PC2 as suítes viviam em branches separados, e o mock do motor, o BTS7960 e os comportamentos eram validados por documentos independentes. Na PC3 estão todas no mesmo `test_app`, com um único `test_main.c` e um único script de host, e a suíte cresceu de 26 para 77 testes (QEMU). Histórico das sessões anteriores (congeladas, datas nos próprios documentos):

- [Testes do comportamento de ataque](../../software/testes/testes-comportamento-ataque.md): suíte de ataque; registra, em 13/11/2026, a execução de 59 testes no host sem falhas após o alcance do ataque passar a usar `DISTANCE_DETECT_MM`.
- [Testes do comportamento de reposicionamento](../../software/testes/testes-comportamento-reposicionamento.md) e [testes de reposicionamento](../../testes/reposicionamento.md): suíte do reposicionamento.
- [Testes do motor BTS7960](../../testes/motor-bts7960.md): contrato do motor e validações do driver.
- [Relatório de código desenvolvido (PC2)](../../pc2/relatorio-codigo-desenvolvido.md), seção 13.

## Limitações

- Os testes verificam lógica (comandos calculados, prioridades, tempos) e contratos. Não validam comportamento físico: força, tração, ângulo de giro ou alcance real dos sensores. Os tempos da estratégia dependem de motores, rodas e piso reais.
- Os testes do motor checam argumentos e o contrato antes de acessar periféricos; não medem PWM nem movimento.
- Não são cobertos: drivers reais (VL53L1X, sensores de borda, BTS7960 em hardware), tasks do FreeRTOS e sua temporização, telemetria, painel e OTA. Esses itens são verificados na [integração](roteiro-integracao.md) e em bancada.
- O modo host não roda a suíte do motor.
- Um teste está ignorado enquanto o empurrão na borda estiver desligado (`FUGA_EMPURRA_BORDA_MS = 0`).

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- | --- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
