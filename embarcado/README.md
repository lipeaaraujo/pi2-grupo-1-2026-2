# Firmware do robô de sumô

Firmware em ESP-IDF (v6.0.3) para o robô de sumô do grupo 01 — PI2 / FGA-UnB.

Drivers reais: ponte H BTS7960 (`drivers/bts7960`) e sensores de borda TCRT5000 (`drivers/tcrt5000`). Os sensores de distância ainda usam o fake. A pinagem fica em `components/board/include/board.h`; o que ainda não foi validado com o time de eletroenergia está marcado com `TODO`.

## Como compilar e executar

O alvo usado pelos arquivos de dependências e pela pinagem atual é `esp32`
(ESP32 clássico). As referências a ESP32-S3 no relatório precisam ser conciliadas
com a placa física antes de mudar o alvo e a pinagem.

No ambiente WSL desta máquina, o ESP-IDF 6.0.3 foi instalado em
`~/esp/esp-idf-v6.0.3`, com compilador e QEMU em `~/.espressif`.
Para ativar as ferramentas em um novo terminal:

```bash
source ~/esp/activate-bumblebee.sh
idf.py --version
```

Esse atalho local também disponibiliza CMake, Ninja e a biblioteca `libslirp`
instalados na pasta do usuário, sem depender de `sudo`. Ele fica fora do
repositório. Em outras máquinas, siga a
[instalação oficial do ESP-IDF 6.0.3](https://docs.espressif.com/projects/esp-idf/en/v6.0.3/esp32/get-started/)
e ative o respectivo `export.sh`.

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

### Gravar por Wi-Fi (OTA)

Com o PC conectado na rede do robô (a mesma do painel, `http://192.168.4.1`):

```bash
./ota.sh   # compila e envia; a ESP desliga os motores, grava e reinicia no firmware novo
```

A flash (16 MB) tem dois apps (`partitions.csv`): a OTA grava no que não está rodando. Se o firmware novo travar antes de subir o Wi-Fi, a ESP volta sozinha para o anterior. A primeira gravação com OTA, ou depois de mudar `partitions.csv`, precisa ser por USB (`idf.py flash`).

## Testes

A estratégia (`components/application/strategy.c`) e o contrato `motor_t` (fake do motor e validações do driver BTS7960) são testados com Unity no projeto separado `test_app/`, que roda no emulador, sem placa:

```bash
cd test_app
idf.py set-target esp32   # só na primeira vez
idf.py build qemu         # compila e roda os testes (sair: Ctrl+A e depois X)
```

Na primeira vez, instale o QEMU do ESP-IDF com `python $IDF_PATH/tools/idf_tools.py install qemu-xtensa` (no Linux ele depende da biblioteca `libslirp`, ex.: `sudo dnf install libslirp` / `sudo apt install libslirp0`) e reative o `export.sh`. Consulte as [instruções oficiais do QEMU](https://docs.espressif.com/projects/esp-idf/en/v6.0.3/esp32/api-guides/tools/qemu.html) para as demais dependências. O atalho local acima já disponibiliza o QEMU e a `libslirp` nesta máquina.

O resultado aparece no fim do log (`N Tests 0 Failures 0 Ignored` / `OK`).

Validação em 18/10/2026, com ESP-IDF 6.0.3 e alvo `esp32`:

- Firmware completo: `idf.py -DIDF_TARGET=esp32 build` concluído.
- Projeto `test_app`: compilado e executado com `idf.py qemu`.
- Resultado no emulador: **26 testes, 0 falhas, 0 ignorados** — 18 de
  estratégia/busca e 8 de contrato do motor/validações do BTS7960.
- Log local: `test_app/build/qemu-test.log` (arquivo gerado, não versionado).

Os testes do motor verificam o contrato e os argumentos antes de acessar os
periféricos; não medem PWM, força ou movimento físico. O firmware completo foi
compilado; o programa executado no emulador foi o `test_app`.

### Testar a estratégia no computador, sem ESP-IDF

Com Git e um compilador C (`cc`/GCC ou Clang), a partir de `embarcado/`:

```bash
git clone --depth 1 --branch v2.6.1 https://github.com/ThrowTheSwitch/Unity.git /tmp/bumblebee-unity
sh test_app/host/run_strategy_tests.sh /tmp/bumblebee-unity
```

O runner compila o `strategy.c` real e os mesmos testes Unity de estratégia e busca
usados no projeto ESP-IDF. O único substituto é o tipo `esp_err_t`, necessário aos
cabeçalhos dos contratos. Não compila nem simula os drivers, as tasks ou o motor.
O binário fica em `test_app/build/host/strategy_tests`; falhas retornam código
diferente de zero. Não é necessário baixar o Unity novamente para repetir o teste.

### Busca — ticket 08

A busca combina orientação pelos sensores laterais com o deslocamento em
polígono. A cada passo, fuga, ataque e reposicionamento têm a chance de assumir
antes dela. Nesta branch, esses três comportamentos ainda são TODOs; sua integração
precisa ser feita com as branches responsáveis antes do ensaio completo do robô.

Sem alvo lateral, gira sobre o eixo por 2.000 ms, depois alterna avanço de 400 ms
e giro de 250 ms. Uma leitura lateral válida, com até 200 ms de idade e distância
menor que 600 mm, interrompe qualquer fase e orienta o giro para esse lado.
Se ambos detectam, escolhe o mais próximo; no empate, gira à direita.
Após perder o alvo, espera uma nova varredura de 2.000 ms antes do polígono.
Ao retomar o controle após outro comportamento, também começa uma nova varredura.
Todos os tempos são verificados sem bloquear o loop de controle.

Os valores iniciais estão nas constantes `SEARCH_*` e `POLY_*` de
`components/application/strategy.c`: giro de busca a 40% e avanço/giro do polígono
a 50%. Essa rotina usa as constantes diretamente; a opção de velocidade de busca
existente no `menuconfig` ainda não está ligada a elas.
Os tempos não garantem um ângulo ou distância físicos: precisam ser calibrados
com os motores, rodas e piso reais.

Os 18 testes locais cobrem inicialização, orientação lateral, escolha do alvo,
leituras inválidas/ausentes/vencidas, limite de alcance, transições do polígono,
ciclos atrasados, detecção durante o polígono, retomada de controle e a virada do
contador `uint32_t`. A retomada é simulada alterando o estado anterior, pois os
demais comportamentos ainda não foram implementados nesta branch.

Validação restante na bancada/arena: confirmar o sentido real dos motores e a
ordem dos sensores, integrar a prioridade de fuga ao detectar borda e calibrar
velocidades/tempos. A compilação com ESP-IDF e os testes no emulador foram
concluídos; eles não validam a resposta física do robô.

## Arquitetura

```text
main ──► application ──► board
                     ├─► interfaces   (contratos: motor, sensores)
                     ├─► mocks        (implementações falsas dos contratos)
                     ├─► drivers/*    (implementações reais dos contratos)
                     └─► infrastructure/{logging, events, telemetry}
```

| Componente | Responsabilidade | Não deve conter |
| --- | --- | --- |
| `main` | Composition root: só chama `application_init()` e `application_start()`. | Lógica do robô, acesso a hardware. |
| `application` | Inicialização, lógica de alto nível, criação das tasks, coordenação de sensores e atuadores. | Acesso direto a GPIO/I2C/SPI/PWM. |
| `board` | Pinagem, barramentos e hardware compartilhado da placa. | Lógica de controle ou estratégia. |
| `interfaces` | Contratos (`motor_t`, `distance_sensor_t`, `boundary_sensor_t`, `current_sensor_t`, `temperature_sensor_t`) independentes do hardware. | Implementações concretas. |
| `mocks` | Motor e sensores falsos que implementam `interfaces`, para simular o robô sem hardware. | Lógica de controle, acesso a hardware. |
| `drivers/*` | Um componente por driver de hardware (ex.: `drivers/vl53l1x`). | Lógica de controle ou estratégia. |
| `infrastructure/logging` | Convenção de logging sobre `ESP_LOGx` e histórico das últimas linhas para o painel. | Framework de logging próprio. |
| `infrastructure/events` | Canais de comunicação entre tasks (queues, notifications, event groups). | Event bus genérico, lógica de controle. |
| `infrastructure/telemetry` | Wi-Fi em modo AP e servidor HTTP do painel de log. | Lógica do robô (o conteúdo do status vem da `application`). |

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
| Sensores de corrente e temperatura | Nada: só monitoram. Falha no init também não reinicia o chip (aparece no painel). |

## Painel de log (Wi-Fi)

Com `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` ligado (padrão), o robô cria a rede
`bumblebee-painel` (senha `bumblebee01`; mudar em `idf.py menuconfig` →
Bumblebee → Painel de log). Conectar o celular/notebook nela e abrir
<http://192.168.4.1>. A página atualiza sozinha e mostra:

| Bloco | Conteúdo | Fonte |
| --- | --- | --- |
| Status | Estado da estratégia (BUSCA, ATAQUE...), fase (ESPERA/LUTA), movendo/parado, linha detectada, oponente à vista | `control_task` (`events_publish_control_status`) |
| Motores | Comando enviado, corrente de cada motor, pico no último 1 s, falhas da ponte H | ACS712 (`drivers/acs712`) |
| Temperatura | Seção inferior (motores e bateria) | AHT10 (`drivers/aht10`) |
| Sensores | 4 bordas e 3 distâncias | tasks de borda e distância |
| Inicialização | Motivo do último reset, erros desde o boot, sensores que falharam no init, último erro antes do reset | `logging` e `app_init_failure()` |
| Log | Últimas linhas do `ESP_LOGx` (as mesmas do monitor serial), com filtro e download | `logging` |

Para desligar o painel, desmarcar `CONFIG_BUMBLEBEE_TELEMETRY_WIFI`. Com a
opção desligada, os sensores de corrente e temperatura continuam sendo lidos e
os avisos vão para o serial.

Detalhes:

- O Wi-Fi, a pilha TCP/IP, o servidor e a task de telemetria rodam no core 0;
  as tasks de controle continuam sozinhas no core 1.
- Com o Wi-Fi ligado o ADC2 do ESP32-S3 fica indisponível; por isso os ACS712
  usam o ADC1 (GPIO1 e GPIO2).
- A saída do ACS712 (5 V) precisa de divisor antes do pino; a razão fica em
  `BOARD_ACS712_DIVIDER_*`. O offset (corrente zero) é medido no boot, com os
  motores parados.
- O AHT10 fica direto no barramento I2C, fora do TCA9548A. Um segundo sensor
  precisa do pino ADDR em nível alto (0x39) e de `EVENTS_TEMPERATURE_SENSOR_COUNT = 2`.
- Os limites de aviso (`CURRENT_ALERT_MA`, `TEMPERATURE_ALERT_C` em
  `telemetry_task.c`) são valores iniciais e só geram log: nenhuma proteção
  atua nos motores.
