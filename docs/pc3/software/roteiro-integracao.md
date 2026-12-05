# Roteiro de Testes de Integração (v2)

## Introdução

Este documento atualiza o [roteiro de testes de integração original](../../software/testes/testes-integracao/roteiro.md) para o robô atual (PC3). Os testes validam o comportamento conjunto entre firmware, eletrônica de potência e sensores na arena real. O roteiro descreve **o que testar e o que se espera**; os resultados das execuções não são registrados aqui.

Principais mudanças em relação ao roteiro original:

- 3 sensores de distância VL53L1X (frente, esquerda, direita) atrás do multiplexador TCA9548A, em vez de 5.
- 4 sensores de borda TCRT5000 nas diagonais (frente-direita, trás-direita, trás-esquerda, frente-esquerda), em vez de 4 nos lados; a fuga usa a combinação das bordas vistas.
- Painel Wi-Fi (rede própria do robô) como meio de observação e de controle (liga/desliga dos motores), além do monitor serial.
- Gravação OTA com rollback, limite de tempo de luta, sinalização de falha de inicialização e sensores de corrente.
- Parâmetros de estratégia recalibrados (ver [Estratégia de luta](estrategia-luta.md)).

Documentos relacionados: [Arquitetura do firmware](arquitetura-firmware.md), [Pinagem do hardware](pinagem-hardware.md), [Painel de telemetria e OTA](painel-telemetria-ota.md), [Testes automatizados](testes-automatizados.md) e [Simulador](simulador.md).

Cada caso de teste segue o padrão:

- **ID** — Identificador único.
- **Título** — Nome da rotina testada.
- **Objetivo** — O que se quer validar.
- **Pré-requisitos** — Condições necessárias antes de executar.
- **Passos** — Procedimento de execução.
- **Resultado esperado** — Comportamento correto observável.

---

## Convenções e parâmetros de referência

### Meios de observação

- **Painel Wi-Fi**: conectar o PC/celular na rede do robô (SSID `bumblebee-painel`, senha `bumblebee01`, valores padrão do `menuconfig`) e abrir `http://192.168.4.1`. Mostra fase (`ESPERA`/`LUTA`), estado da estratégia (`PARADO`, `FUGA`, `ATAQUE`, `REPOSICIONA`, `BUSCA`), comando e potência dos motores, 4 bordas, 3 distâncias, corrente dos motores, falhas de inicialização e log.
- **Monitor serial**: `idf.py monitor`. Os logs de depuração do módulo `control` ficam desativados por padrão; para vê-los, habilitar `esp_log_level_set("control", ESP_LOG_DEBUG)` em `application.c` (o log `estado A -> B` usa o código numérico do estado: `0` PARADO, `1` FUGA, `2` ATAQUE, `3` REPOSICIONA, `4` BUSCA).
- A leitura da matriz de zonas dos sensores de distância só funciona com os motores desligados (ver `TP-03`).

### Índices e posições dos sensores

| Sensor | Índice | Posição | Canal do TCA9548A / GPIO |
| :--- | :---: | :--- | :--- |
| Distância 0 | `DIST_FRONT` | Frente | canal 5 |
| Distância 1 | `DIST_LEFT` | Esquerda | canal 7 |
| Distância 2 | `DIST_RIGHT` | Direita | canal 3 |
| Borda 0 | `BORDA_FRENTE_DIR` | Frente-direita | GPIO 6 |
| Borda 1 | `BORDA_TRAS_DIR` | Trás-direita | GPIO 4 |
| Borda 2 | `BORDA_TRAS_ESQ` | Trás-esquerda | GPIO 7 |
| Borda 3 | `BORDA_FRENTE_ESQ` | Frente-esquerda | GPIO 5 |

### Parâmetros atuais da estratégia (`strategy.h`)

| Parâmetro | Valor | Significado |
| :--- | :---: | :--- |
| `DISTANCE_DETECT_MM` | 800 mm | Leitura abaixo disso = oponente detectado |
| `PUSH_RANGE_MM` | 150 mm | Frontal abaixo disso: empurrão |
| `ATTACK_PUSH_SPEED` | 100 % | Potência do empurrão |
| `ATTACK_SPEED` | 40 % | Avanço em oponente ainda longe |
| `ATTACK_CURVA` | 30 % | Roda interna = 30 % da externa (12 % de potência) ao centralizar o alvo |
| `REPOSICIONA_EMPURRADO_MM` | 50 mm | Sensor lateral até este valor (inclusive) = empurrado de lado |
| `REPOSICIONA_GIRO_SPEED` | 50 % | Giro no lugar em direção ao oponente |
| `TRACK_SPEED` | 30 % | Giro em direção ao alvo visto/lembrado na lateral |
| `ALVO_MEMORIA_MS` | 600 ms | Tempo que o robô continua girando para o último lado visto após perder o alvo |
| `SEARCH_SPEED` / `SEARCH_TIMEOUT_MS` | 20 % / 3000 ms | Giro de varredura sem alvo |
| `POLY_SPEED` / `POLY_FORWARD_MS` | 30 % / 1500 ms | Avanço do polígono |
| `FUGA_INIMIGO_PERTO_MM` | 150 mm | Qualquer distância abaixo disso, com borda = fuga desesperada |
| `FUGA_GIRO_SPEED` / `FUGA_AVANCO_SPEED` | 40 % / 40 % | Fuga leve |
| `FUGA_GIRO_135_MS` / `FUGA_GIRO_90_MS` / `FUGA_AVANCO_MS` | 300 / 200 / 300 ms | Duração das manobras da fuga leve |
| `FUGA_DESESPERADA_SPEED` / `FUGA_DESESPERADA_MS` | 60 % / 200 ms | Fuga desesperada |
| `FUGA_EMPURRA_BORDA_MS` | 0 (desligado) | Tempo de empurrão mantido com a borda na frente |
| `RAMPA_RE_SPEED` / `RAMPA_RE_MS` | 100 % / 150 ms | Tranco de ré na largada |

Prioridade dos comportamentos: `FUGA` > `ATAQUE` > `REPOSICIONA` > `BUSCA`.

---

## 1. Testes dos sensores e atuadores

### TS-01: Sensores de distância

**ID**: `TS-01`

**Título**: Leitura dos sensores de distância

**Objetivo**: Confirmar que os 3 sensores de distância (frente, esquerda e direita) detectam a aproximação de obstáculos, reportam leituras válidas e correspondem aos canais corretos do multiplexador.

**Pré-requisitos**:

- Robô alimentado e firmware gravado.
- Painel Wi-Fi conectado (ou monitor serial aberto).
- Motores desligados (padrão no boot com o painel ativo) para o robô não se mover.

**Passos**:

1. Manter a área ao redor do robô livre de obstáculos.
2. Posicionar o objeto de teste a ~15 cm, ~40 cm, ~70 cm e ~90 cm na frente de cada sensor individualmente (Frente, Esquerda e Direita).
3. Remover o objeto do campo de visão de cada sensor.
4. Observar o bloco de sensores de distância no painel (ou o log `mm=[frente esq dir] valid=[...]` com depuração habilitada).

**Resultado esperado**:

- Cada sensor indica detecção apenas quando o obstáculo está no seu cone, e o valor aparece na posição correta do painel (frente, esquerda, direita), confirmando a ordem dos canais 5, 7 e 3.
- Leituras consistentes com a distância real (tolerância do VL53L1X).
- Abaixo de 800 mm o painel marca "oponente à vista"; acima disso (ou sem alvo) o campo fica vazio (`null`).
- Os 3 sensores com `valido = true`; nenhum aviso de falha de leitura I2C no log.
- Com a área livre, nenhum sensor acusa falso positivo.

---

### TS-02: Sensores de borda

**ID**: `TS-02`

**Título**: Detecção da linha de borda nas 4 diagonais

**Objetivo**: Validar que os 4 sensores ópticos de borda, posicionados nas diagonais, diferenciam a área preta da linha branca do dojô e que cada índice corresponde à posição física correta.

**Pré-requisitos**:

- Robô ligado, motores desligados.
- Superfície de teste com contraste (área preta e fita/linha branca do dojô).
- Sensores calibrados (nível do DO sobre o branco = 0, `BOARD_BORDA_WHITE_LEVEL`).
- Painel Wi-Fi conectado.

**Passos**:

1. Posicionar o robô com todos os 4 sensores sobre a área preta.
2. Mover manualmente o robô para posicionar cada sensor individualmente sobre a linha branca (frente-direita, trás-direita, trás-esquerda, frente-esquerda).
3. Posicionar dois sensores simultaneamente sobre a linha (par frontal, par traseiro, par lateral direito e par lateral esquerdo).
4. Retornar os sensores para a área preta.
5. Observar os LEDs dos módulos e o campo de bordas do painel.

**Resultado esperado**:

- Sobre a superfície preta: nenhum sensor acusa borda (LEDs dos módulos apagados; painel sem "linha detectada").
- Sobre a linha branca: apenas os sensores sobre a linha acusam detecção, e na posição correta do painel.
- Retorno imediato ao estado inativo ao sair da linha.
- Os 4 sensores com `borda_valida = true`.

---

### TS-03: Motores e Ponte H

**ID**: `TS-03`

**Título**: Sentido de rotação e acionamento dos motores

**Objetivo**: Confirmar que as pontes H BTS7960 acionam ambos os motores e que avanço, recuo e giro correspondem ao sentido físico correto das rodas.

**Pré-requisitos**:

- Robô apoiado em bancada com as rodas suspensas.
- Bateria de potência conectada às pontes H.
- Firmware de bancada que acione os motores em velocidade moderada (ex.: chamada temporária a `motor_set_speed` com ±30 %) ou estratégia com objeto à frente do sensor de distância frontal.

**Passos**:

1. Com as rodas suspensas, acionar avanço em velocidade moderada.
2. Observar o sentido de rotação das rodas esquerda e direita.
3. Acionar recuo e verificar a rotação reversa.
4. Acionar giro sobre o eixo (horário e anti-horário).
5. Acionar parada.

**Resultado esperado**:

- Avanço: ambas as rodas giram para frente.
- Recuo: ambas as rodas giram para trás.
- Giro: rodas giram em sentidos opostos correspondentes.
- Parada: rotação cessa imediatamente, sem travamentos ou ruídos anormais.
- O painel exibe o comando e a potência correspondentes aos sentidos acionados.

---

### TS-04: Sensores de corrente

**ID**: `TS-04`

**Título**: Leitura de corrente dos motores no painel

**Objetivo**: Validar que os sensores ACS712 (um por motor, GPIO 1 e 2 no ADC1) medem a corrente de cada motor e que o painel mostra corrente instantânea e pico do último 1 s.

**Pré-requisitos**:

- Robô ligado com os motores parados no boot (o offset do ACS712 é medido no boot com os motores parados).
- Rodas suspensas em bancada.
- Painel Wi-Fi conectado.

**Passos**:

1. Com os motores parados, observar a corrente de cada motor no painel.
2. Acionar os motores (ver `TS-03` ou `TP-05`) em avanço moderado e observar a corrente.
3. Frear manualmente uma roda por instantes (com cuidado) e observar o pico.
4. Parar os motores e verificar o retorno ao repouso.
5. Verificar o sentido do sinal (corrente em avanço e em ré).
6. Reiniciar o robô com um dos sensores de corrente desconectado.

**Resultado esperado**:

- Em repouso: corrente próxima de 0 mA nos dois motores, `valido = true`.
- Em movimento: corrente de cada motor correspondente ao motor acionado; o pico do último 1 s registra os trancos.
- Acima de 20 A (`CURRENT_ALERT_MA`) é gerado um aviso `Corrente alta no motor ...` no log (apenas aviso; nenhuma proteção atua nos motores).
- Sensor desconectado: `acs712_init()` registra um aviso (`ESP_LOGW`: `GPIO<N>: offset de ... mV, esperado ~... mV. Conferir alimentação e divisor.`) e retorna `ESP_OK`; o robô **não** reinicia, a luta segue normalmente e o sensor continua com `valido = true` (uma entrada `Sensor de corrente N` em `init_falhas` com `valido = false` só ocorre se houver falha na inicialização/calibração do ADC).

---

## 2. Painel Wi-Fi e gravação OTA

### TP-01: Conexão com o painel

**ID**: `TP-01`

**Título**: Rede Wi-Fi própria e acesso ao painel

**Objetivo**: Confirmar que o robô cria a rede Wi-Fi (modo AP) e serve o painel em `http://192.168.4.1`.

**Pré-requisitos**:

- Firmware com `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` ligado (padrão).
- PC ou celular com Wi-Fi.

**Passos**:

1. Ligar a chave de energia do robô.
2. Procurar a rede `bumblebee-painel` e conectar com a senha `bumblebee01`.
3. Abrir `http://192.168.4.1` no navegador.
4. Tentar conectar com senha errada.
5. Reiniciar o robô e repetir a conexão.

**Resultado esperado**:

- A rede aparece em poucos segundos após ligar e aceita conexão com a senha correta; senha errada é recusada.
- A página do painel abre e atualiza sozinha.
- O painel funciona após cada reinicialização.

---

### TP-02: Status e sensores no painel

**ID**: `TP-02`

**Título**: Fidelidade do status, sensores e inicialização

**Objetivo**: Verificar que o painel reflete o estado real do robô (fase, estado da estratégia, comando, sensores de borda e distância, motivo do último reset).

**Pré-requisitos**:

- `TP-01` aprovado.
- Robô em bancada com rodas suspensas.

**Passos**:

1. Com o robô recém-ligado, observar fase, estado, `motores_ligados`, uptime e motivo do reset.
2. Ligar os motores pelo painel (`TP-05`) e acompanhar a transição `ESPERA` → `LUTA`.
3. Durante a luta, aproximar objeto dos sensores de distância e passar a linha branca nos sensores de borda; acompanhar o estado da estratégia.
4. Observar o bloco "Inicialização" (erros desde o boot e falhas de init).

**Resultado esperado**:

- Fase `ESPERA` com estado `PARADO` até o fim da espera; depois `LUTA`.
- Estado do painel coerente com o comportamento observado (`BUSCA`, `ATAQUE`, `FUGA`, `REPOSICIONA`) e comando/potência de acordo com o movimento das rodas.
- Bordas e distâncias iguais às observadas fisicamente.
- Sem falhas de inicialização com o hardware completo; motivo do reset correto (ex.: power-on na primeira ligação).
- Atualização contínua, sem travamentos; `idade_ms` do controle permanece 0 (task de controle não travada).

---

### TP-03: Matriz de zonas dos sensores de distância

**ID**: `TP-03`

**Título**: Leitura da matriz dos VL53L1X

**Objetivo**: Validar o recurso do painel que mostra o que cada zona do cone dos 3 sensores de distância enxerga.

**Pré-requisitos**:

- `TP-01` aprovado.
- Objeto de teste.

**Passos**:

1. Com os motores **ligados** (após a espera), solicitar a matriz no painel.
2. Desligar os motores e solicitar a matriz novamente (a leitura leva ~3 s).
3. Posicionar o objeto em frente a cada sensor, em posições diferentes do cone, e repetir.
4. Ligar os motores logo após a leitura e verificar que o robô volta a operar normalmente.

**Resultado esperado**:

- Com os motores ligados, a matriz é recusada com a mensagem `desligue os motores para ler a matriz`.
- Com os motores desligados, retorna uma matriz 4x4 por sensor (frente, esquerda, direita), em milímetros; zonas sem alvo aparecem vazias (`null`); um sensor com falha aparece como `null`.
- O objeto aparece nas zonas correspondentes ao seu posicionamento no cone.
- A leitura não prejudica a operação após religar os motores.

---

### TP-04: Log ao vivo

**ID**: `TP-04`

**Título**: Log no painel, filtro e download

**Objetivo**: Confirmar que o painel mostra as mesmas linhas de `ESP_LOGx` do monitor serial, com filtro e download.

**Pré-requisitos**:

- `TP-01` aprovado.
- Monitor serial aberto em paralelo.

**Passos**:

1. Gerar eventos de log (ligar/desligar motores, `Tempo de luta esgotado`, avisos de sensor desconectado).
2. Comparar o log do painel com o do monitor serial.
3. Usar o filtro do painel por nível/texto.
4. Baixar o log.

**Resultado esperado**:

- As linhas aparecem no painel na mesma ordem e conteúdo do monitor serial (histórico das últimas linhas).
- O filtro mostra apenas as linhas correspondentes.
- O download contém o log exibido.

---

### TP-05: Liga/desliga dos motores pelo painel

**ID**: `TP-05`

**Título**: Controle de motores pelo painel

**Objetivo**: Confirmar que, com o painel ativo, os motores iniciam desligados, que o botão do painel liga/desliga os motores e que desligar para o robô imediatamente.

**Pré-requisitos**:

- `TP-01` aprovado.
- Robô na arena (ou bancada com rodas suspensas).

**Passos**:

1. Ligar a chave de energia e observar o robô sem tocar no painel: LED vermelho aceso, robô parado, log `Motores desligados: ligue pelo painel para começar`.
2. Conectar ao painel e verificar `motores_ligados = false`.
3. Ligar os motores pelo painel e observar o início da contagem de 5 s (log `ESPERA: 5s`).
4. Durante a luta, desligar os motores pelo painel.
5. Religar os motores pelo painel.
6. Alternar o botão rapidamente várias vezes.

**Resultado esperado**:

- Sem o painel acionado, o robô não inicia a espera nem se move.
- Ao ligar: `ESPERA: 5s`, depois `LUTA`, tranco de ré, e a estratégia assume.
- Ao desligar em luta: log `Motores DESLIGADOS pelo painel`, parada imediata e estado `PARADO`/comando (0, 0) no painel.
- Ao religar: a estratégia recomeça do zero (começa pelo avanço da busca, sem a espera de 5 s e sem novo tranco de ré, pois a fase de espera já ocorreu).
- Alternâncias rápidas não travam o robô nem o painel.
- Compilação com `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` desligado: motores ligados desde o boot (ver `TI-01`, cenário B).

---

### TO-01: Gravação OTA

**ID**: `TO-01`

**Título**: Atualização de firmware por Wi-Fi

**Objetivo**: Validar a gravação de firmware pelo script `ota.sh` (POST em `/api/ota`), com desligamento dos motores durante a gravação e reinício no firmware novo.

**Pré-requisitos**:

- Firmware com OTA já gravado por USB (a primeira gravação ou mudança em `partitions.csv` exige `idf.py flash`).
- PC conectado na rede do robô (`TP-01`).
- ESP-IDF disponível no PC.
- Uma alteração identificável no firmware novo (ex.: mensagem de log nova).

**Passos**:

1. Com o robô rodando (motores ligados e em luta, rodas suspensas), executar `./ota.sh` em `embarcado/`.
2. Observar o robô durante a gravação.
3. Aguardar o reinício e reconectar ao painel.
4. Verificar a mudança do firmware novo no log e o motivo do reset no painel.
5. Repetir o procedimento uma segunda vez (alternância entre `ota_0` e `ota_1`).

**Resultado esperado**:

- O build termina e o `curl` retorna `ok, reiniciando`.
- No início da gravação o log mostra `OTA: recebendo N bytes para ota_x` e os motores são desligados imediatamente.
- Ao final: `OTA ok, reiniciando em ota_x`; o robô reinicia, o painel volta e executa o firmware novo.
- Com o painel ativo, após o reinício os motores voltam desligados.
- A segunda gravação usa a outra partição e também funciona.

---

### TO-02: OTA com falha ou imagem inválida

**ID**: `TO-02`

**Título**: Envio interrompido ou arquivo inválido

**Objetivo**: Confirmar que uma OTA que falha não corrompe o firmware em execução.

**Pré-requisitos**:

- `TO-01` aprovado.

**Passos**:

1. Enviar um arquivo que não é imagem de firmware: `curl --data-binary @arquivo.txt http://192.168.4.1/api/ota`.
2. Iniciar um envio do `.bin` real e interromper a conexão no meio (ex.: `Ctrl+C` no `curl` ou sair da rede Wi-Fi).
3. Reconectar ao painel.

**Resultado esperado**:

- Resposta de erro HTTP 500 (`imagem inválida` ou `falha ao receber/gravar`).
- O robô **não** reinicia na imagem inválida e continua rodando o firmware anterior; o painel permanece acessível.
- Os motores ficam desligados após a tentativa (a OTA os desliga ao começar); religar pelo painel.

---

### TO-03: Rollback automático

**ID**: `TO-03`

**Título**: Retorno ao firmware anterior após firmware novo defeituoso

**Objetivo**: Validar que, se o firmware gravado por OTA reinicia antes de subir o Wi-Fi/servidor, o bootloader volta para o firmware anterior (`CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE`). O firmware novo só é marcado como válido ao chegar ao `telemetry_start` com o Wi-Fi no ar.

**Pré-requisitos**:

- `TO-01` aprovado.
- Um firmware de teste defeituoso (ex.: `abort()` no início de `app_main`) compilado em um build separado.

**Passos**:

1. Anotar o comportamento/versão do firmware em execução (marca no log).
2. Gravar o firmware defeituoso via OTA (`TO-01`).
3. Observar o monitor serial durante e após a gravação.
4. Reconectar ao painel.

**Resultado esperado**:

- A gravação conclui (`OTA ok`) e o robô reinicia no firmware defeituoso, que reinicia novamente.
- O bootloader reverte para a partição anterior; o robô sobe com o firmware anterior, o painel volta a ficar disponível e o log mostra o comportamento anterior.
- Um firmware novo **correto** (`TO-01`) permanece após reiniciar novamente (foi marcado como válido).

---

## 3. Testes iniciais (sem inimigo)

### TI-01: Largada e espera obrigatória

**ID**: `TI-01`

**Título**: Largada, espera de 5 segundos e tranco de ré

**Objetivo**: Confirmar a sequência de largada: ligar a chave de energia, (com painel) ligar os motores, espera de 5 s com LED vermelho, LED verde na luta e tranco de ré para descer a rampa, antes de iniciar a estratégia.

**Pré-requisitos**:

- Robô montado com bateria carregada e firmware gravado.
- Monitor serial e/ou painel Wi-Fi.
- Robô desligado pela chave de energia (a largada é ligar a chave, que inicia a ESP32).
- Para o cenário B, firmware compilado com `CONFIG_BUMBLEBEE_TELEMETRY_WIFI` desligado.

**Passos**:

**Cenário A - Com painel (padrão):**

1. Ligar a chave de energia. Verificar LED vermelho aceso e robô parado, sem iniciar nada (log `Motores desligados: ligue pelo painel para começar`).
2. Conectar ao painel e ligar os motores, iniciando um cronômetro externo.
3. Verificar o log `ESPERA: 5s` e observar o robô durante os 5 s: sem movimento, LED vermelho aceso.
4. Aos 5 s, verificar o log `LUTA`, o LED vermelho apagado, o LED verde aceso e o tranco de ré curto (~150 ms, 100 %).
5. Observar o início da estratégia (BUSCA) e a fase `LUTA` no painel.

**Cenário B - Sem painel:**

1. Ligar a chave de energia com o firmware sem Wi-Fi: os motores já estão habilitados; contar 5 s a partir de `ESPERA: 5s`.
2. Verificar o mesmo comportamento a partir do passo 3 do cenário A.

**Resultado esperado**:

- Imobilidade total antes de ligar os motores (cenário A) e durante os 5 s de espera.
- LED vermelho aceso na espera; LED vermelho apagado e verde aceso na luta (amarelo apagado).
- Logs na ordem: `ESPERA: 5s` → `LUTA`.
- Tranco de ré ao iniciar a luta (joga a rampa para frente por inércia), seguido imediatamente de `BUSCA`.
- O tranco só ocorre se os motores estiverem ligados no fim da espera.
- Se o painel Wi-Fi falhar ao subir, o firmware liga os motores automaticamente (segue como sem painel) e registra a falha na inicialização.

---

### TI-02: Movimentação em modo de busca

**ID**: `TI-02`

**Título**: Busca por polígono (avanço e giro de varredura)

**Objetivo**: Confirmar o comportamento de busca sem oponente nem borda: alternância entre avanço reto e giro no lugar de varredura.

**Pré-requisitos**:

- `TI-01` aprovado.
- Arena limpa e desobstruída.
- Robô próximo ao centro da arena.
- Painel Wi-Fi conectado.

**Passos**:

1. Iniciar o robô e aguardar os 5 s de espera e o tranco de ré.
2. Cronometrar a partir do log `LUTA`.
3. Observar o estado `BUSCA` no painel e a primeira fase: avanço reto de ~1,5 s a ~30 %.
4. Em seguida, observar o giro no lugar de ~3 s a ~20 % (≈ 1 volta), com o robô girando para a direita (nunca viu oponente).
5. Acompanhar pelo menos 4 ciclos (avanço, giro).

**Resultado esperado**:

- Estado `BUSCA` o tempo todo no painel; sem borda nem oponente.
- A busca começa pelo avanço (para se afastar da borda e se aproximar do oponente que começa à frente) e depois alterna avanço (1500 ms, 30 %) e giro (3000 ms, 20 %).
- O robô não para, não anda em linha reta indefinidamente e não repete sempre o mesmo trajeto.
- Se um oponente já foi visto por um sensor lateral, o giro de varredura é para o último lado visto (ver `TC-03`).

---

### TI-03: Fuga de borda

**ID**: `TI-03`

**Título**: Detecção da linha branca e manobra evasiva por combinação de bordas

**Objetivo**: Confirmar que, ao tocar a linha branca, o robô executa a manobra evasiva escolhida pela combinação dos 4 sensores de borda diagonais e retorna à busca. A manobra sai do vetor das bordas vistas: *x* = (sensores de trás) − (sensores da frente) na linha, *y* = direita − esquerda.

**Pré-requisitos**:

- Dojô com linha branca claramente demarcada.
- Sensores de borda calibrados (`TS-02` aprovado).
- Nenhum oponente ou obstáculo na arena (nenhum sensor de distância abaixo de 150 mm).
- Painel Wi-Fi conectado.

**Passos**:

**Cenário A - Borda na frente (um sensor frontal):**

1. Orientar o robô em direção à borda e iniciar o combate.
2. Quando um único sensor frontal tocar a linha, observar `FUGA` no painel e a manobra.

**Cenário B - Borda atrás:**

1. Levar manualmente um sensor traseiro à linha com o robô em luta (ou aguardar o polígono levá-lo até lá).
2. Observar o avanço para longe da borda.

**Cenário C - Borda em um dos lados (par frente+trás do mesmo lado):**

1. Posicionar o robô com o par de sensores esquerdo (frente-esquerda e trás-esquerda) sobre a linha; depois o par direito.

**Cenário D - Frente e traseira na linha ao mesmo tempo (montado na linha):**

1. Posicionar o robô sobre uma faixa branca com a frente e a traseira na linha.

**Cenário E - Borda durante a manobra:**

1. Durante o giro da fuga, passar a linha novamente em um sensor.

**Resultado esperado**:

- Reação imediata ao tocar a linha; `FUGA` (`1`) assume a prioridade sobre qualquer outro estado.
- Cenário A (*x* < 0, borda só na frente): gira no lugar a 40 % por ~300 ms (≈ 135°), afastando-se do lado da borda (borda frente-esquerda: giro horário; frente-direita: giro anti-horário; sem lado definido: anti-horário).
- Cenário B (*x* > 0): avança a 40 % por ~300 ms, curvando para longe do lado da borda (curva a 20 % na roda interna se há lado definido).
- Cenário C (*x* = 0, *y* ≠ 0): giro no lugar a 40 % por ~200 ms (≈ 90°), para longe do lado: borda esquerda → giro horário (direita); borda direita → giro anti-horário (esquerda).
- Cenário D: o robô não recua só porque a frente vê a linha; a combinação dos sensores define a saída (frente e traseira juntas = *x* = 0), girando 90° (sem fugir para fora da arena).
- Cenário E: a borda vista durante o giro não reinicia a manobra (o giro completa o ângulo calibrado); só é reiniciada se a manobra em andamento leva para a borda vista.
- Em nenhuma hipótese o robô ultrapassa a borda ou cai da arena.
- Após a manobra, retorna a `BUSCA` começando pelo avanço (sem alvo recente).
- Sensor de borda com falha (`borda_valida = false`) é ignorado: conta como "sem borda".

---

### TI-04: Falha de inicialização (LED amarelo)

**ID**: `TI-04`

**Título**: Sinalização de falha em sensor essencial na inicialização

**Objetivo**: Confirmar que a falha na inicialização de um sensor essencial é sinalizada pelo LED amarelo e pelo log, e que o robô não parte para a luta com hardware incompleto.

**Pré-requisitos**:

- Robô em bancada, rodas suspensas.
- Monitor serial aberto.
- Robô desligado.

**Passos**:

1. Desconectar o cabo I2C de um sensor de distância (ou o canal correspondente do multiplexador) e ligar o robô.
2. Observar os LEDs e o log.
3. Reconectar o sensor e repetir a partida.
4. Repetir desconectando o multiplexador I2C (TCA9548A). *(Nota: desconectar fisicamente sensores de borda TCRT5000 ou pontes H BTS7960 não falha a inicialização, pois `tcrt5000_init()` e `bts7960_init()` apenas configuram pinos GPIO/LEDC sem comunicação de retorno.)*
5. Repetir desconectando um sensor de corrente (não essencial).

**Resultado esperado**:

- Sensor de distância ou mux I2C ausente: log de erro (`Falha ao inicializar o sensor de distância N (canal X)`), LED amarelo aceso e reinício do chip (`ESP_ERROR_CHECK` em `app_main`), repetindo a sequência a cada reinício (LED amarelo piscando por causa dos resets). O robô não chega à espera nem à luta.
- Com o sensor reconectado: partida normal, LED amarelo apagado, sem falhas de inicialização no painel.
- Sensor de corrente ausente: sem LED amarelo e sem reinício; `acs712_init()` apenas emite aviso (`ESP_LOGW`) de offset fora da faixa esperada no log e segue com `valido = true` (a falha só entra em `init_falhas` do painel se falhar a inicialização/calibração do ADC, ver `TS-04`).
- O motivo do reset aparece no painel após o reinício (campos de motivo do reset e último erro antes do reset).

---

### TI-05: Limite de tempo de luta

**ID**: `TI-05`

**Título**: Desligamento dos motores ao fim do tempo de luta

**Objetivo**: Validar a opção `CONFIG_BUMBLEBEE_FIGHT_TIME_LIMIT` (desligada por padrão): após `CONFIG_BUMBLEBEE_FIGHT_TIME_LIMIT_S` segundos do início da luta, os motores são desligados como se o botão do painel fosse pressionado.

**Pré-requisitos**:

- Firmware compilado com `Bumblebee → Desligar os motores após o tempo de luta` ligado e tempo curto (ex.: 20 s para o teste).
- Painel Wi-Fi conectado.

**Passos**:

1. Ligar os motores (painel) e cronometrar a partir do log `LUTA`.
2. Aguardar o tempo configurado em arena livre.
3. Observar o robô, o painel e o log.
4. Religar os motores pelo painel.
5. Repetir o teste com a opção desligada (padrão) por mais que o tempo configurado.

**Resultado esperado**:

- No tempo configurado (± o período do ciclo de controle): log `Tempo de luta esgotado (Ns)` e `Motores DESLIGADOS pelo painel`; o robô para imediatamente e o painel mostra `motores_ligados = false`.
- Ao religar pelo painel, a luta volta a funcionar e o limite **não** é reaplicado (dispara uma vez só).
- Com a opção desligada: o robô luta indefinidamente.
- A contagem inclui o tempo apenas depois da espera de 5 s (parte do `LUTA`).

---

### TI-06: Watchdog de borda

**ID**: `TI-06`

**Título**: Parada segura se a leitura de borda deixa de chegar

**Objetivo**: Verificar que, se a task de controle não recebe amostras de borda por 50 ms (`CONTROL_WATCHDOG_MS`), os motores são parados imediatamente (falha segura), e que o robô volta a operar quando as leituras retornam.

**Observação**: o teste exige provocar a falta de dados de borda, o que não é possível com o firmware padrão; é aplicável apenas em build de teste.

**Pré-requisitos**:

- Rodas suspensas em bancada.
- Build de teste em que a `boundary_task` seja suspensa por um comando/condição (ex.: `vTaskSuspend` temporário ou atraso longo no laço), com motores ligados em luta.

**Passos**:

1. Iniciar a luta com os motores girando (ex.: `BUSCA`).
2. Suspender a `boundary_task`.
3. Observar as rodas e o painel.
4. Retomar a task.

**Resultado esperado**:

- Em até ~50 ms após a suspensão, os motores param (`motor_stop`); nada é publicado ao painel nesse caso, que mantém o último comando.
- Ao retomar as leituras, a estratégia volta a atuar.
- Em operação normal (firmware padrão) o watchdog nunca dispara: nenhuma parada espúria em luta.

---

## 4. Testes com inimigo

### TC-01: Ataque

**ID**: `TC-01`

**Título**: Investida contra oponente à frente

**Objetivo**: Confirmar que, ao detectar o oponente com o sensor frontal a menos de 800 mm, o robô avança contra ele, passa à potência máxima abaixo de 150 mm, centraliza o alvo quando ele também aparece num sensor lateral, e que a fuga de borda tem prioridade sobre o ataque.

**Pré-requisitos**:

- `TI-01`, `TI-02` e `TI-03` aprovados.
- Oponente de teste (robô inerte ou bloco com dimensões/massa de um robô de sumô) na arena.
- Painel Wi-Fi conectado (estado e distâncias) e/ou log de depuração da task `control`.

**Passos**:

**Cenário A - Oponente à frente, longe:**

1. Posicionar o oponente a ~60 cm, alinhado com o sensor frontal.
2. Iniciar o combate e aguardar os 5 s de espera.
3. Observar o estado `ATAQUE` e o avanço do robô.

**Cenário B - Oponente deslocado (aparece também numa lateral):**

1. Posicionar o oponente a ~50 cm, de modo que seja visto pelo sensor frontal e pelo sensor esquerdo; depois pelo sensor frontal e pelo direito.

**Cenário C - Empurrão:**

1. Deixar o robô avançar até ficar a menos de ~15 cm do oponente.
2. Observar o aumento de potência e o empurrão até o oponente sair da arena.

**Cenário D - Oponente fora do alcance:**

1. Posicionar o oponente à frente a mais de ~90 cm.
2. Iniciar o combate.

**Cenário E - Oponente empurrando o robô contra a borda:**

1. Posicionar o robô com um sensor de borda traseiro próximo à linha e o oponente à frente, a menos de 15 cm.
2. Empurrar manualmente o oponente contra o robô até o sensor traseiro tocar a linha.

**Cenário F - Oponente e borda na frente (robô empurrando o oponente na linha):**

1. Empurrar o oponente até a frente do robô alcançar a linha com o oponente a menos de 15 cm.

**Resultado esperado**:

- Cenário A: transição para `ATAQUE` (`2`) assim que o oponente entra a menos de 800 mm; avanço reto a ~40 % de potência.
- Cenário B: avanço curvando para o lado do oponente (roda interna a 30 % da externa, ~12 % contra 40 %) para centralizá-lo; ao entrar a menos de 150 mm, a curva é desfeita e o avanço é reto a 100 %.
- Cenário C: abaixo de 150 mm, avanço em potência máxima (100 %) até empurrar o oponente para fora.
- Cenário D: o robô permanece em `BUSCA` (`4`) até o oponente entrar no alcance.
- Cenário E: `FUGA` assume imediatamente em fuga desesperada: avanço a 60 % para longe da borda traseira (curva, com a roda interna a 30 %, se só um sensor traseiro vê a linha), mantido por ~200 ms após a linha sumir; o robô não sai da arena.
- Cenário F: com `FUGA_EMPURRA_BORDA_MS = 0`, a `FUGA` assume imediatamente ao ver a borda na frente (sem prolongar o empurrão); com oponente a menos de 150 mm, é a fuga desesperada (ré a 60 % durante ~200 ms). Se o valor for ajustado para > 0, o ataque segue empurrando por esse tempo antes de recuar.
- Ao perder o oponente (saída da arena ou fora do alcance), o robô volta à `BUSCA`.

---

### TC-02: Reposicionamento

**ID**: `TC-02`

**Título**: Orientação para oponente colado ou visto nas laterais

**Objetivo**: Confirmar o tratamento de oponente nas laterais: (a) oponente colado (≤ 50 mm) no sensor lateral = robô empurrado de lado: `REPOSICIONA` gira no lugar para o lado do oponente a 50 %; (b) oponente visto mais longe (< 800 mm) apenas por um lateral: a `BUSCA` gira para ele a 30 % até o sensor frontal pegar, quando o `ATAQUE` assume.

**Pré-requisitos**:

- `TC-01` aprovado.
- Oponente de teste disponível.
- Painel Wi-Fi conectado e/ou log de depuração.

**Passos**:

**Cenário A - Oponente à esquerda, distante:**

1. Posicionar o oponente a ~40 cm, alinhado com o sensor esquerdo.
2. Iniciar o combate e aguardar os 5 s de espera.
3. Observar o sentido do giro e o momento em que o robô passa a avançar.

**Cenário B - Oponente à direita, distante:**

1. Repetir o Cenário A com o oponente alinhado ao sensor direito.

**Cenário C - Oponente nas duas laterais:**

1. Posicionar dois obstáculos, um a ~30 cm do sensor esquerdo e outro a ~50 cm do direito.
2. Iniciar o combate.

**Cenário D - Oponente lateral durante o polígono:**

1. Iniciar o combate com a arena livre e aguardar um avanço ou giro da busca.
2. Aproximar o oponente pela lateral a menos de 60 cm.

**Cenário E - Oponente colado numa lateral (≤ 50 mm):**

1. Encostar o oponente no sensor lateral esquerdo (≤ 50 mm) e depois no direito.
2. Posicionar o oponente colado nos dois lados.

**Resultado esperado**:

- Cenário A: giro anti-horário (para a esquerda) a ~30 % em `BUSCA`.
- Cenário B: giro horário (para a direita) a ~30 % em `BUSCA`.
- Cenário C: giro em direção ao obstáculo mais próximo (esquerda).
- Cenário D: o polígono é interrompido imediatamente e o robô gira em direção ao oponente.
- Cenário E: estado `REPOSICIONA` (`3`); giro no lugar a 50 % para o lado do oponente (esquerda: anti-horário; direita: horário); com os dois lados colados, gira para o mais próximo e, em empate, para a direita.
- Em todos os cenários: assim que o oponente entra no campo do sensor frontal, transição para `ATAQUE` (`... -> 2`) e avanço; `FUGA` continua com prioridade sobre `REPOSICIONA`.

---

### TC-03: Buscar e encontrar

**ID**: `TC-03`

**Título**: Localização do oponente fora do alcance inicial, memória do alvo e retorno à busca

**Objetivo**: Validar o ciclo completo da luta (busca, detecção, ataque e retorno à busca) com o oponente posicionado onde nenhum sensor o detecta no início, incluindo a memória do último lado visto (600 ms).

**Pré-requisitos**:

- `TC-01` e `TC-02` aprovados.
- Oponente de teste disponível.
- Painel Wi-Fi conectado e/ou log de depuração.

**Passos**:

**Cenário A - Oponente atrás do robô:**

1. Posicionar o robô no centro da arena e o oponente atrás dele, a ~40 cm (fora do campo de todos os sensores).
2. Iniciar o combate e cronometrar a partir do log `LUTA`.
3. Observar a busca até a detecção do oponente.

**Cenário B - Oponente distante:**

1. Posicionar o robô próximo a uma borda e o oponente na borda oposta (a mais de 90 cm).
2. Iniciar o combate e observar a alternância avanço/giro até a detecção.

**Cenário C - Oponente reposicionado durante a luta:**

1. Com o robô atacando, retirar o oponente do campo de visão e recolocá-lo em outro ponto da arena.
2. Repetir 3 vezes.

**Cenário D - Memória do alvo:**

1. Posicionar o oponente em um lateral (ex.: esquerda) e deixar o robô girar em direção a ele.
2. Retirar o oponente do cone do sensor lateral antes de o sensor frontal pegá-lo.
3. Observar o giro por ~600 ms para o mesmo lado.

**Resultado esperado**:

- Cenário A: o robô avança 1,5 s e gira (varredura ≈ 1 volta em 3 s); o oponente é encontrado e atacado.
- Cenário B: o robô alterna avanço e giro, desloca-se pela arena e encontra o oponente; ao detectá-lo, gira/avança em sua direção.
- Cenário C: ao perder o oponente, o robô continua girando para o último lado visto por até 600 ms, depois volta à `BUSCA` normal (`2 -> 4`); reencontra o oponente em todas as repetições.
- Cenário D: o robô continua girando a 30 % para o lado do último alvo visto por ~600 ms, sem oscilar, e o sensor frontal o encontra e passa a `ATAQUE`; passados 600 ms sem alvo, retoma a varredura.
- Em nenhum cenário o robô sai da arena; ao tocar a linha durante a busca, executa a fuga (`TI-03`) e retoma a busca (começando pelo avanço).

---

### TC-04: Fuga desesperada

**ID**: `TC-04`

**Título**: Fuga de borda com oponente colado em qualquer sensor

**Objetivo**: Confirmar que, com borda vista e qualquer sensor de distância abaixo de 150 mm (robô sendo empurrado), a `FUGA` executa a manobra desesperada a 60 % por ~200 ms depois da linha sumir, sempre reaplicada mesmo no meio de outra manobra, em vez da fuga leve.

**Pré-requisitos**:

- `TI-03` e `TC-01` aprovados.
- Oponente de teste disponível.
- Painel Wi-Fi conectado.

**Passos**:

**Cenário A - Borda na frente, oponente colado:**

1. Posicionar o robô com a frente na linha e o oponente a menos de 15 cm (em qualquer sensor de distância).

**Cenário B - Borda atrás, oponente colado:**

1. Repetir com a traseira na linha.

**Cenário C - Borda lateral, oponente colado:**

1. Posicionar o robô com um par lateral na linha e o oponente a menos de 15 cm.

**Cenário D - Fuga leve em andamento e oponente chega:**

1. Provocar uma fuga leve (`TI-03`, cenário A) e aproximar o oponente a menos de 15 cm durante a manobra.

**Resultado esperado**:

- Cenário A: ré total a 60 % por ~200 ms, afastando a frente da linha.
- Cenário B: avanço total a 60 % por ~200 ms.
- Cenário C: curva para longe da lateral com a roda externa a 60 % e a interna parada (ou a 30 % se há mais sensores traseiros que dianteiros na linha), sem sair da arena.
- Cenário D: a manobra leve é substituída pela desesperada.
- O robô não sai da arena em nenhum cenário; após a manobra, retorna a `BUSCA` ou `ATAQUE` conforme a leitura dos sensores.

---

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| :---: | :---: | :--- | :--- | :--- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
