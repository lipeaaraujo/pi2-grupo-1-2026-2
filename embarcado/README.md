# Firmware do robô de sumô

Firmware em ESP-IDF (v6.0) para o robô de sumô do grupo 01 — PI2 / FGA-UnB.

Drivers reais: ponte H BTS7960 (`drivers/bts7960`) e sensores de borda TCRT5000 (`drivers/tcrt5000`). Os sensores de distância ainda usam o fake. A pinagem fica em `components/board/include/board.h`; o que ainda não foi validado com o time de eletroenergia está marcado com `TODO`.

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

## Testes

A estratégia (`components/application/strategy.c`) e o contrato `motor_t` (fake do motor e validações do driver BTS7960) são testados com Unity no projeto separado `test_app/`, que roda no emulador, sem placa:

```bash
cd test_app
idf.py set-target esp32   # só na primeira vez
idf.py build qemu         # compila e roda os testes (sair: Ctrl+A e depois X)
```

Na primeira vez, instale o QEMU do ESP-IDF com `python $IDF_PATH/tools/idf_tools.py install qemu-xtensa` (no Linux ele depende da biblioteca `libslirp`, ex.: `sudo dnf install libslirp` / `sudo apt install libslirp0`). Se o `idf.py qemu` disser que o QEMU não está instalado mesmo assim (o `activate_idf_*.sh` do EIM não o coloca no PATH): `export PATH=$(echo ~/.espressif/tools/tools/qemu-xtensa/*/qemu/bin):$PATH`.

O resultado aparece no fim do log (`N Tests 0 Failures 0 Ignored` / `OK`).

Os cenários e o resultado da validação do reposicionamento estão em [Testes do reposicionamento](../docs/testes/reposicionamento.md).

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


## Logging

O projeto usa as macros do ESP-IDF (`ESP_LOGE/W/I/D`) com um TAG por módulo. Para manter isso padronizado, todo arquivo .c inclui o `logging.h` do componente `infrastructure/logging` (em vez do `esp_log.h` direto, para que mudanças futuras de logging fiquem centralizadas) e define o TAG com o nome do próprio módulo:

    static const char *TAG = "motor";

Os níveis seguem a gravidade da situação. Na dúvida, pensar: "se isso aparecer no monitor durante uma luta, o que precisa ser sabido nesse momento?"

| Nível | Quando usar | Exemplo |
| --- | --- | --- |
| `ESP_LOGE` | Falha que impede a operação | Ponte H não respondeu |
| `ESP_LOGW` | Inesperado, mas o robô segue | Leitura de sensor inválida, descartada |
| `ESP_LOGI` | Marcos: inicialização, mudança de estado | "Luta iniciada" |
| `ESP_LOGD` | Detalhes para investigar problemas | Valor de cada leitura |

Não logar a cada ciclo dos loops rápidos (controle, leitura de sensores): escrever no serial é lento perto do processador e atrasa a resposta do robô. Logar somente quando algo muda, guardando o estado anterior:

    static bool estava_na_borda = false;
    if (na_borda && !estava_na_borda) {
        ESP_LOGI(TAG, "Borda detectada");   // loga uma vez, não a cada ciclo
    }
    estava_na_borda = na_borda;

## Tratamento de erros

Quase toda função do ESP-IDF devolve `esp_err_t`, e esses retornos são tratados de forma diferente dependendo do momento da luta.

**Na inicialização (antes da luta):** se algo falhar aqui, o melhor lugar para investigar é a bancada. Deixar o erro subir até o `app_main` com `ESP_RETURN_ON_ERROR`, que loga o problema e reinicia o chip — comportamento esperado nessa fase:

    esp_err_t application_init(void)
    {
        ESP_RETURN_ON_ERROR(board_init(), TAG, "falha ao inicializar a placa");
        // ...
    }

**Durante a luta:** reiniciar aqui é péssimo (o robô fica parado alguns segundos e pode ser empurrado para fora), então `ESP_ERROR_CHECK` é proibido nesse contexto. Tratar o erro, tomar uma ação segura e seguir ativo:

    // Motor falhou: tenta parar tudo.
    if (motor->set_speed(esq, dir) != ESP_OK) {
        ESP_LOGE(TAG, "Falha ao definir velocidade, parando motores");
        motor->stop();
    }

    // Sensor de distância falhou: trata como "nada detectado" e segue com os outros.
    uint16_t mm;
    if (distancia->read_mm(&mm) != ESP_OK) {
        ESP_LOGW(TAG, "Leitura de distância falhou, ignorando");
        mm = UINT16_MAX;
    }

Os dois exemplos rodam dentro de loops rápidos, então vale a mesma regra da seção de logging: logar quando o erro começar, não a cada ciclo.

Ação segura quando cada peça falha (combinado com o time, atualizar aqui quando mudar):

| Peça | Se falhar durante a luta |
| --- | --- |
| Motor | `stop()` |
| Sensor de distância | Ignorar a leitura (tratar como "nada detectado") |
| Sensor de borda | A decidir com o time (ex.: assumir borda e recuar, por segurança) |
