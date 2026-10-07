# Firmware do robô de sumô

Firmware em ESP-IDF (v6.0) para o robô de sumô do grupo 01 — PI2 / FGA-UnB.

O hardware (sensores, ponte H, pinagem) ainda não está definido: este repositório contém apenas a fundação arquitetural.

## Como compilar e executar

Com o ambiente do ESP-IDF ativado (`export.sh` ou o `activate_idf_*.sh` do EIM):

```bash
idf.py build          # compila
idf.py flash          # grava na placa (porta detectada automaticamente, ou -p /dev/ttyUSB0)
idf.py monitor        # abre o monitor serial (sair: Ctrl+])
idf.py flash monitor  # grava e já abre o monitor
idf.py fullclean      # apaga build/ por completo
idf.py qemu           # roda o firmware no emulador, sem placa (sair: Ctrl+A e depois X)
```

Configurações padrão ficam em `sdkconfig.defaults` (versionado). O `sdkconfig` gerado e a pasta `build/` não são versionados.

## Arquitetura

```text
main ──► application ──► board
                     ├─► interfaces   (contratos: motor, sensores)
                     ├─► mocks        (implementações falsas dos contratos)
                     ├─► drivers/*    (implementações reais dos contratos)
                     └─► infrastructure/{logging, events}
```

| Componente | Responsabilidade | Não deve conter |
| --- | --- | --- |
| `main` | Composition root: só chama `application_init()` e `application_start()`. | Lógica do robô, acesso a hardware. |
| `application` | Inicialização, lógica de alto nível, criação das tasks, coordenação de sensores e atuadores. | Acesso direto a GPIO/I2C/SPI/PWM. |
| `board` | Pinagem, barramentos e hardware compartilhado da placa. | Lógica de controle ou estratégia. |
| `interfaces` | Contratos (`motor_t`, `distance_sensor_t`, `boundary_sensor_t`) independentes do hardware. | Implementações concretas. |
| `mocks` | Motor e sensores falsos que implementam `interfaces`, para simular o robô sem hardware. | Lógica de controle, acesso a hardware. |
| `drivers/*` | Um componente por driver de hardware (ex.: `drivers/vl53l1x`). | Lógica de controle ou estratégia. |
| `infrastructure/logging` | Convenção de logging sobre `ESP_LOGx`. | Framework de logging próprio. |
| `infrastructure/events` | Canais de comunicação entre tasks (queues, notifications, event groups). | Event bus genérico, lógica de controle. |

Drivers concretos (ex.: ponte H escolhida) devem implementar as structs de `interfaces` e ser injetados na `application`.

Os [contratos e a preparação dos fakes](components/interfaces/README.md) detalham
retornos, ciclo de vida, regras de acesso, cenários para os futuros testes e
integrações ainda pendentes com a aplicação e os drivers.

Cada componente declara suas dependências no próprio `CMakeLists.txt` (`REQUIRES`/`PRIV_REQUIRES`). O projeto usa `MINIMAL_BUILD`, então toda dependência precisa ser explícita.
