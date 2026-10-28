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
