# Testes do Driver da Ponte H (BTS7960) e Contrato de Motor

Os testes automatizados do driver da ponte H e do contrato de controle dos motores estão localizados em `embarcado/test_app/main/test_motor.c`. Eles utilizam o framework **Unity** e são executados de forma emulada no **QEMU** para ESP32, sem necessidade de hardware físico.

A implementação exercitada compreende:
- O contrato e interface pública em `embarcado/components/interfaces/include/motor.h`;
- A implementação concreta do driver em `embarcado/components/drivers/bts7960/bts7960.c`;
- O componente de simulação em `embarcado/components/mocks/mock_motor.c`.

---

## Comportamento verificado

Os testes validam tanto o cumprimento rigoroso da especificação do contrato `motor_t` (cenários M01 a M06 descritos em `components/interfaces/README.md`) quanto as proteções de memória e limites operacionais do driver concreto `bts7960`:

| Teste em `test_motor.c` | Escopo | Cenário e resultado esperado |
| --- | --- | --- |
| `test_mock_motor_init_state` | Contrato (M01) | Inicialização com velocidades zeradas, `stopped = true` e contadores de chamada zerados. |
| `test_mock_motor_valid_commands` | Contrato (M02) | Comandos simétricos e assimétricos válidos (`(-100, 100)` e `(100, -100)`); aceitos com `ESP_OK`, valores registrados e `stopped = false`. |
| `test_mock_motor_single_side_stop` | Contrato (M03, M04) | Parada individual de um lado (`(0, 60)` e `(-60, 0)`) não aciona `stopped`; parada total `(0, 0)` define `stopped = true`. |
| `test_mock_motor_invalid_arguments_rejected` | Contrato (M05) | Comandos fora da faixa permitida (`[-100, 100]`), como `101` ou `-101`, retornam `ESP_ERR_INVALID_ARG` imediatamente e preservam o comando anterior sem alterações. |
| `test_mock_motor_invalid_arg_precedence_over_operational_error` | Contrato (M06) | Argumento inválido tem estrita precedência sobre falhas operacionais do driver; retorna `ESP_ERR_INVALID_ARG` mesmo com erro persistente injetado. |
| `test_bts7960_init_null_checks` | Driver BTS7960 | Proteção de ponteiro nulo: chamada a `bts7960_init(NULL, &cfg)` ou `bts7960_init(&dev, NULL)` retorna `ESP_ERR_INVALID_ARG` defensivamente, impedindo *null-pointer dereference* no boot. |
| `test_bts7960_motor_create_vtable` | Driver BTS7960 | Valida a correta montagem da struct `motor_t`: ponteiros `set_speed` e `stop` não-nulos e contexto associado à instância do dispositivo. |
| `test_bts7960_speed_limits_validation` | Driver BTS7960 | Rejeição antes da atuação: chamadas a `motor_set_speed` com valores como `101`, `-101`, `200` retornam `ESP_ERR_INVALID_ARG` antes de qualquer manipulação de registradores de PWM (LEDC). |

---

## Como executar

Com o ambiente do ESP-IDF ativado:

```bash
cd embarcado/test_app
idf.py build qemu
```

---

## Resultado registrado

A execução da suíte de testes unitários no ambiente QEMU com ESP-IDF apresentou **100% de aprovação**:

```text
test_mock_motor_init_state:PASS
test_mock_motor_valid_commands:PASS
test_mock_motor_single_side_stop:PASS
test_mock_motor_invalid_arguments_rejected:PASS
test_mock_motor_invalid_arg_precedence_over_operational_error:PASS
test_bts7960_init_null_checks:PASS
test_bts7960_motor_create_vtable:PASS
test_bts7960_speed_limits_validation:PASS

-----------------------
8 Tests 0 Failures 0 Ignored
OK
```

---

## Limitações do teste emulado

Os testes em QEMU cobrem a lógica do software, validações de parâmetros, tratamento de erros e integração da arquitetura. Comportamentos físicos — tais como sentido real de giro das rodas, frenagem mecânica/elétrica por curto-circuito dos MOSFETs inferiores, tempos de subida do PWM sob carga e comportamento térmico — dependem da validação física em bancada com os motores e alimentação real.

---

## Histórico de versão

| Data | Versão | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- | --- |
| 18/10/2026 | 1.0 | Documentação dos testes unitários do driver BTS7960 e contrato `motor_t` | [DiegoCarlito](https://gitlab.com/DiegoCarlito), [Brunna Louise](https://gitlab.com/brunna-martins) | |
