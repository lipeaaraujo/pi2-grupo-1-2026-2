## Introdução

O sensor de borda TCRT5000 é um sensor ótico reflexivo, ele emite uma luz infravermelho, e ele possui um fototransistor, que mede a luz refletida.

Quando ele detectar a cor branca, a luz vai ser refletida de volta ao receptor. O sensor altera seu sinal elétrico instantaneamente. E quando ele detectar essa alteração, ele realiza uma ação de emergência para dar ré, virar, ir para frente e afins.

---

## Onde Codificar:

Pode codar usando o [VsCode](https://code.visualstudio.com) + [PlatformIO](https://platformio.org);

- O VsCode é o lugar aonde você vai escrever/editar o texto do código;
- O PlatfmorlO é uma extensão do VsCode, ele vai baixar as ferramentas da ESP32, compilar o código e enviar o programa;
- O controlador considerado neste projeto é o **ESP32-S3**, usando **C com ESP-IDF 5.2 ou superior na série 5.x**. No PlatformIO, configure o framework como `espidf`; exemplos que usam o framework Arduino podem exigir outro código.

### Lingaguem

Pode ser usado tanto C quanto C++;

---

## Código

As principais bibliotecas encontradas na sua progração são:

```c

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

#include "esp_log.h"
#include "esp_err.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

```

OBS: talvez não seja necessário usar todas, ou então talvez precise usar algumas a mais, mas as principais encontradas foram essas.

### Utilidades das Bibliotecas

| Biblioteca | Uso |
| --- | --- |
|`driver/gpio.h` | Configura e lê pinos digitais; gerencia interrupções instantâneas da borda. |
| `esp_adc/adc_oneshot.h` | Faz a leitura analógica (\(A0\)) do TCRT5000 para medir o contraste do piso. |
| `esp_log.h` | Envia mensagens coloridas no terminal para calibração e diagnóstico|
| `esp_err.h` | Valida se a inicialização dos pinos e periféricos ocorreu sem erros (`ESP_OK`).|
| `freertos/FreeRTOS.h` | Base do sistema operacional para suporte a multitarefas na ESP32. |
| `freertos/task.h` | Gerencia tarefas em paralelo e pausas sem travar o chip (`vTaskDelay`). |
| `esp_timer.h` | Mede tempos precisos em microssegundos (ex.: temporização de 5s da largada). |


### Principais variáveis para o sensor do TCRT5000

A seguir, é mostrado as principais variáveis encontradas ao longo da pesquisa, existiam outras, mas essas foram julgadas as mais importantes:

| Nome no código | Significado |
| --- | --- |
| `TCRT5000_USAR_AO` | Escolhe o tipo de saída: `1` para analógica (AO) ou `0` para digital (DO). |
| `limiares` | No modo AO, valor de referência de cada sensor para distinguir branco de preto. Os valores de exemplo precisam ser calibrados na montagem real. |
| `branco_acima_do_limiar` | No modo AO, indica se o branco gera uma leitura acima (`true`) ou abaixo (`false`) do limiar de cada sensor. |
| `nivel_branco` | No modo DO, indica o nível digital (`0` ou `1`) que cada módulo produz sobre a linha branca. |
| `valores_brutos` | Guarda as leituras atuais dos cinco sensores: valores de 0 a 4095 no modo AO, ou 0 e 1 no modo DO. |
| `mascara_branco` | Informa quais sensores confirmaram branco. Cada bit corresponde a um sensor; por exemplo, `0x05` indica os sensores 0 e 2. |
| `estados_validos` | Indica se os cinco sensores já tiveram seus estados confirmados. Confira este valor antes de interpretar a máscara. |
| `estados_candidatos` | Guarda a detecção mais recente de cada sensor, antes de o filtro confirmá-la. |
| `contagens_confirmacao` | Conta as leituras consecutivas iguais usadas pelo filtro para confirmar o estado de cada sensor. |

### Calibração e filtro

- No modo AO, meça cada sensor sobre as partes preta e branca na altura de instalação. O limiar inicial pode ser o ponto médio entre as duas leituras. Confirme também se o branco produz valor ADC maior ou menor: isso varia entre módulos.
- No modo DO, ajuste o potenciômetro do módulo, se houver, e verifique no monitor serial se o branco corresponde ao nível `0` ou `1`.
- O exemplo exige duas leituras consecutivas iguais para confirmar cada estado. O período real entre leituras depende da configuração do FreeRTOS.
- Os valores de exemplo no código não substituem a calibração na arena.

---

## Referências Bibliográficas

1. Uso básico de um TCRT5000. Disponível em: https://docs.cirkitdesigner.com/component/98269cf5-7916-4e0c-972c-1bddcc24affe/tcrt5000. Acesso em: 04/10/2026;;
2. Github com uma demo de TCRT5000. Disponível em: https://github.com/RobTillaart/TCRT5000. Acesso em: 04/10/2026;
3. Github com mais informações a respeito do TCRT e de arduino/esp32. Disponível em: https://github.com/eletrogate?q=tcrt&type=all&language=&sort=. Acesso em: 04/10/2026;
4. Exemplo de código de uma TCRT5000 em uma ESP32. Disponível em: https://www.oceanlabz.in/esp32-tcrt5000-infrared-line-tracking-sensor-with-arduino-ide/?srsltid=AU7gw4XfMjQTryZAO5Cpzo-6MBlT5uCBatGya6PCSohtiKeGaVtIbLsd. Acesso em: 04/10/2026;

---

## Histórico de Versões
| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 05/10/2026 | Análise do Software necessário para codificação do TCRT5000 | [André Gomes](https://gitlab.com/andrezinhojoao3) | |


