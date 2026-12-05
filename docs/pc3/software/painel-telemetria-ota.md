# Painel de telemetria e gravação OTA

O robô cria uma rede Wi-Fi própria e serve uma página de diagnóstico (painel) com status, corrente dos motores, sensores e log ao vivo. Pela mesma rede, o firmware pode ser regravado sem cabo (OTA). A motivação é depurar e atualizar o robô montado, sem conectar o cabo serial/USB a cada ajuste de parâmetro da [estratégia](estrategia-luta.md).

O módulo fica em `embarcado/components/infrastructure/telemetry/` e só cuida de rede e HTTP; o conteúdo do status é montado pela aplicação (`application.c` e `telemetry_task.c`). O contexto geral das camadas está em [Arquitetura do firmware](arquitetura-firmware.md).

## Painel de log

### Rede e acesso

A rede é criada em modo AP (ponto de acesso) por `telemetry_start()`, chamada no fim da inicialização da aplicação. Os parâmetros vêm do `menuconfig` (Bumblebee > Painel de log (Wi-Fi), `main/Kconfig.projbuild`):

| Opção | Padrão | Observação |
| --- | --- | --- |
| `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` | `y` | Liga/desliga todo o painel |
| `CONFIG_BUMBLEBEE_TELEMETRY_SSID` | `bumblebee-painel` | Nome da rede |
| `CONFIG_BUMBLEBEE_TELEMETRY_PASSWORD` | `bumblebee01` | Vazia = rede aberta; senão, mínimo de 8 caracteres (WPA2-PSK) |
| `CONFIG_BUMBLEBEE_TELEMETRY_CHANNEL` | `1` | Canal de 1 a 13 |

/// caption | <
**Tabela 1** — Parâmetros de configuração do painel.
///

/// caption
Fonte: elaborado pelos autores.
///

O painel fica em `http://192.168.4.1`, o IP padrão do AP do ESP-IDF. Há no máximo 4 clientes conectados (`MAX_CLIENTS`). Se a senha for inválida (1 a 7 caracteres), `telemetry_start()` retorna erro: o erro é registrado como falha de inicialização e os motores são ligados direto (ver abaixo).

### Endpoints HTTP

**Código-fonte:** `embarcado/components/infrastructure/telemetry/telemetry.c` (`http_start`)

| Método | Rota | Função | Descrição |
| --- | --- | --- | --- |
| GET | `/` | `painel_get` | Página `painel.html`, embutida no binário (`EMBED_TXTFILES`) |
| GET | `/api/status` | `status_get` | JSON de status gerado por `app_status_json` |
| GET | `/api/log` | `log_get` | Até 40 linhas de log novas; `?desde=<seq>` devolve só as de `seq` maior |
| GET | `/api/matriz` | `matriz_get` | Leitura da matriz 4x4 de cada sensor de distância (`app_matriz_json`) |
| POST | `/api/motores` | `motores_post` | `?ligar=1` liga e `?ligar=0` desliga os motores; outro valor retorna 400 |
| POST | `/api/ota` | `ota_post` | Recebe o `.bin` no corpo, grava e reinicia |

/// caption | <
**Tabela 2** — Rotas do servidor HTTP.
///

/// caption
Fonte: elaborado pelos autores.
///

O servidor atende uma requisição por vez, por isso o módulo usa buffers estáticos. A página consulta `/api/status` a cada 500 ms e `/api/log` a cada 1 s. O JSON de status é limitado a 2048 bytes (`STATUS_BUF_SIZE`).

### Blocos do painel

| Bloco | Conteúdo | Origem |
| --- | --- | --- |
| Status | Estado da estratégia (PARADO, BUSCA, ATAQUE, FUGA, REPOSICIONA), fase (ESPERA/LUTA), tempo ligado, etiquetas "movendo/parado", "linha detectada" e "controle sem resposta" | `events_peek_control_status` (publicado pela `control_task`) |
| Motores | Botão ligar/desligar, comando (esq, dir) em %, corrente de cada motor com barra, pico do último 1 s, falhas da ponte H | `events_peek_health` (ACS712) e status do controle |
| Sensores | 4 sensores de borda (destaque quando detecta linha; vermelho se leitura inválida) e 3 distâncias em mm ("nada" sem alvo, "falha" se inválida) | `events_peek_control_status` e `events_peek_distance` |
| Inicialização | Motivo do último reset, erros desde o boot, sensores que falharam no init, último erro antes do reset | `logging` e `app_init_failure()` |
| Matriz dos sensores de distância | Grade 4x4 por sensor (esquerda, frente, direita), em mm, com cor mais forte quanto mais perto, relativa ao alcance de detecção da estratégia (`DISTANCE_DETECT_MM`, enviado em `/api/status` como `alcance_mm`) | `GET /api/matriz` |
| Log | Linhas do `ESP_LOGx`, filtro por nível (todos, erros e avisos, só erros), pausar, limpar e baixar `.txt` | `logging` |

/// caption | <
**Tabela 3** — Blocos da página e origem dos dados.
///

/// caption
Fonte: elaborado pelos autores.
///

O campo "controle sem resposta" aparece quando, durante a luta, o último status do controle tem mais de 200 ms (`CONTROL_STALE_MS`), indicando a task de controle parada. Na espera ele não é avaliado, porque o controle não publica nessa fase.

**Log.** O módulo `logging` guarda as últimas 64 linhas (`HISTORY_LINES`), de até 160 caracteres, junto de um número de sequência crescente. O navegador pede só as linhas novas e mantém até 1000 no cliente. Se o `ultimo` retornado for menor que o `desde` do cliente, a página entende que o robô reiniciou e insere a marca "--- robô reiniciou ---". O "último erro antes do reset" e o motivo do reset sobrevivem ao reinício e aparecem no bloco Inicialização.

**Matriz dos sensores de distância.** Em luta, cada VL53L1X mede com uma ROI fixa de 16x6 SPADs, que dá uma leitura única. A matriz mostra o que cada zona do cone enxerga: `vl53l1x_dist_matriz()` para a medição contínua, varre 16 zonas de 4x4 SPADs com medições avulsas (100 ms de timeout cada) e restaura a ROI de luta e a medição contínua no fim. A varredura roda dentro da task de distância (`distance_task_run`), sem concorrer pelo barramento I2C, e leva cerca de 3 s para os três sensores. Por isso só é permitida com os motores desligados: com eles ligados a rota retorna `{"erro":"desligue os motores para ler a matriz"}`. A opção "repetir" refaz a leitura continuamente. A linha de cima da grade corresponde ao lado para onde `ROI_SOBE` positivo desloca a ROI de luta; o teste sugerido na própria página é colocar a mão no chão na frente do sensor e conferir qual linha acende.

### Liga/desliga dos motores

Os motores são controlados por um `atomic_bool` (`s_motors_enabled`), escrito pelo servidor HTTP (core 0) e lido pela `control_task` (core 1). Seus efeitos:

- **Boot:** com o painel ligado, os motores começam desligados (`MOTORES_LIGADOS_NO_BOOT = false`). A `control_task` fica em ESPERA e só inicia a contagem de 5 s (`START_DELAY_MS`) depois de alguém ligar pelo painel. Assim o robô não sai andando antes de dar tempo de conectar. Sem o painel (opção desligada) ou se `telemetry_start()` falhar, os motores já começam ligados.
- **Desligar durante a luta:** a `control_task` para os motores imediatamente e reinicia a estratégia. Ao religar, a estratégia recomeça do zero.
- **Tempo de luta (opcional):** com `CONFIG_BUMBLEBEE_FIGHT_TIME_LIMIT` (padrão `n`), os motores são desligados após `CONFIG_BUMBLEBEE_FIGHT_TIME_LIMIT_S` segundos (padrão 120). É um desligamento como o do botão, e o painel pode religar.
- **OTA:** a gravação também desliga os motores (próxima seção).

Cada mudança de estado gera um aviso no log ("Motores LIGADOS/DESLIGADOS pelo painel").

### Execução no core 0

O Wi-Fi, a pilha TCP/IP (`CONFIG_LWIP_TCPIP_TASK_AFFINITY_CPU0=y` em `sdkconfig.defaults`), o servidor HTTP (`cfg.core_id = 0`) e a task de telemetria (prioridade 2) rodam no core 0. As tasks de controle, borda e distância ficam sozinhas no core 1, então o tráfego do painel não preempta o controle.

### Sensores de corrente ACS712

**Código-fonte:** `embarcado/components/application/telemetry_task.c`

Há um ACS712-30A (66 mV/A) em série com cada motor, nos GPIO1 (esquerdo) e GPIO2 (direito), lidos pelo ADC1: o ADC2 do ESP32-S3 fica indisponível com o Wi-Fi ligado. A saída de 5 V passa por um divisor 2/3 antes do pino. O offset (corrente zero) é medido no boot, com os motores parados. Ver [Pinagem e hardware](pinagem-hardware.md).

A `telemetry_task` lê a corrente a cada 20 ms (50 Hz), calcula o pico em janelas de 1 s e publica em `events_publish_health`. Os sensores **só monitoram**: nenhuma ação sobre os motores. Quando o módulo da corrente atinge `CURRENT_ALERT_MA` (20000 mA, valor inicial a calibrar), a task emite um aviso no log, uma vez por subida. Falhas de leitura também geram aviso, uma vez por falha. Se um sensor falhar no init, isso aparece em "Inicialização" e o robô segue funcionando. Mesmo com o painel desligado, a task continua rodando e os avisos vão para o serial.

### Como usar

1. Ligar o robô. Os motores começam desligados.
2. No PC ou celular, conectar na rede `bumblebee-painel` (senha `bumblebee01`, ou a configurada).
3. Abrir `http://192.168.4.1`. O indicador do topo mostra "conectado".
4. Conferir "Inicialização" (sem falhas), sensores de borda e distância e o log.
5. Opcional: com os motores desligados, ler a matriz dos sensores de distância.
6. Posicionar o robô e clicar em "Ligar motores". Passam 5 s de espera e a luta começa.
7. Para parar, clicar em "Desligar motores". Para guardar o log, usar "Baixar .txt".

## Gravação OTA

### Partições

**Código-fonte:** `embarcado/partitions.csv`

A flash do ESP32-S3 N16R8 tem 16 MB e a tabela tem dois apps de 4 MB: a OTA grava no que não está rodando.

| Nome | Tipo | Subtipo | Offset | Tamanho |
| --- | --- | --- | --- | --- |
| nvs | data | nvs | 0x9000 | 0x6000 |
| otadata | data | ota | 0xf000 | 0x2000 |
| phy_init | data | phy | 0x11000 | 0x1000 |
| ota_0 | app | ota_0 | 0x20000 | 4 MB |
| ota_1 | app | ota_1 | 0x420000 | 4 MB |

/// caption | <
**Tabela 4** — Tabela de partições.
///

/// caption
Fonte: `embarcado/partitions.csv`.
///

### Fluxo do `ota.sh`

**Código-fonte:** `embarcado/ota.sh`

Com o PC conectado na rede do robô, `./ota.sh` (dentro de `embarcado/`):

1. Se o ESP-IDF não está ativado no terminal, carrega as variáveis do `activate_idf_*.sh` mais novo em `~/.espressif/tools/`.
2. Executa `idf.py build`.
3. Envia `build/embarcado-bumblebee.bin` com `curl --fail --data-binary` para `http://192.168.4.1/api/ota`. O `--fail` faz o script retornar erro se o robô responder com falha.

![Sequência da gravação OTA](../../assets/pc3/sequencia-ota.png){: .center}

/// caption | <
**Figura 1** — Sequência da gravação OTA.
///

/// caption
Fonte: elaborado pelos autores.
///

### O que o firmware faz ao receber

**Código-fonte:** `embarcado/components/infrastructure/telemetry/telemetry.c` (`ota_post`)

1. Escolhe a partição inativa (`esp_ota_get_next_update_partition`) e chama `esp_ota_begin`. Se falhar, responde 500 antes de mexer nos motores.
2. **Desliga os motores** (`motors_enable(false)`): a gravação leva segundos e o robô não pode andar sem controle.
3. Lê o corpo em blocos de 1 KiB e grava com `esp_ota_write`. Em erro de recepção ou escrita, aborta (`esp_ota_abort`) e responde 500; o app em execução não é alterado e o robô continua com os motores desligados.
4. `esp_ota_end` valida a imagem e `esp_ota_set_boot_partition` a seleciona. Se falhar, responde 500 ("imagem inválida").
5. Responde "ok, reiniciando", espera 500 ms para a resposta sair e chama `esp_restart()`.

### Rollback automático

`CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y` (`sdkconfig.defaults`) faz o bootloader tratar o app recém-gravado como `PENDING_VERIFY`. O app é marcado como válido (`esp_ota_mark_app_valid_cancel_rollback`) no final de `telemetry_start()`, depois de o Wi-Fi e o servidor HTTP estarem no ar. Se o novo firmware travar ou reiniciar antes desse ponto, o bootloader volta para o app anterior no próximo reset. A condição de "válido" é, portanto, "chegou a subir o painel", o que garante que ainda será possível regravar por Wi-Fi.

Limitações: o firmware não é validado quanto ao comportamento de luta; um app que sobe o painel mas controla mal os motores é considerado válido. Com `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` desligado, o ponto de validação nunca é executado (e também não há OTA), então o firmware deve ser gravado por USB.

### Primeira gravação

A primeira gravação com OTA, e qualquer uma depois de mudar `partitions.csv`, precisa ser por USB:

```bash
cd embarcado
idf.py flash
```

Depois disso, as atualizações podem ser feitas com `./ota.sh`.

### Cuidados

- **Robô parado:** o robô deve estar apoiado e sem ninguém perto das rodas. O firmware desliga os motores ao iniciar a gravação, mas o comando só vale a partir desse ponto. O firmware novo sobe com os motores desligados e só luta depois de ligado pelo painel.
- **Segurança:** o endpoint `/api/ota` não tem autenticação própria; a proteção é a rede WPA2 com senha. Mudar a senha padrão antes da competição e nunca deixar a rede aberta (senha vazia) em locais com outros participantes, já que qualquer cliente conectado pode regravar o robô ou ligar os motores.
- **Conexão estável:** manter o PC perto do robô durante o envio. Uma falha no meio aborta a gravação e o app atual segue válido.
- **Bateria:** usar bateria com carga suficiente; reinício no meio da gravação deixa o app anterior intacto, pois a troca de partição só acontece ao final.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- | --- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
