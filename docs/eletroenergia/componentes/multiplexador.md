# Multiplexador TCA9548A I2C 1 a 8 Canais

## Introdução

O TCA9548A é um circuito integrado comutador bidirecional de 1 para 8 canais projetado para barramentos I2C e SMBus. No robô Zangão, a arquitetura do subsistema de sensoriamento integra 3 sensores de distância a laser VL53L1X no circuito lógico. Em conformidade com as diretrizes de projeto em que o optoacoplador isola os sistemas de lógica do sistema de alimentação e potência dos motores, o multiplexador TCA9548A atua no domínio lógico protegido para organizar os sinais de sensoriamento. Como os sensores VL53L1X possuem o mesmo endereço I2C de fábrica por padrão, a conexão direta ao mesmo barramento causaria colisão de endereçamento. Assim, o TCA9548A será utilizado como elemento de expansão e chaveamento entre o microcontrolador ESP32-S3 e os sensores VL53L1X, viabilizando o acesso individual a cada canal de medição e isolando as linhas de comunicação.

## Especificações Técnicas

![Multiplexador TCA9548A I2C](multiplexador.jpg){: .center}

/// caption | <
**Figura 1** — Multiplexador TCA9548A I2C 1 a 8 Canais. 
///
/// caption
Fonte: [UsinaInfo](https://www.usinainfo.com.br/conversores-de-sinal/multiplexador-tca9548a-i2c-1-a-8-canais-5986.html?srsltid=AfmBOorOWmZJCuq73xI-8kklJG5auG6m6dfGrp7yDrOy9Iv2Ps6dQGmWJg8).
///

* **Modelo:** TCA9548A / PCA9548A
* **Chip:** PD548A
* **Canais:** 1 a 8 (Bidirecional)
* **Barramento:** I2C e SMBus
* **Tensão operacional:** 1,65 V a 5,5 V
* **Frequência de clock:** 0 a 400 kHz (Standard e Fast-mode)
* **Consumo de corrente:** Típico de ~0,1 µA (Standby) a ~100 µA (Ativo a 3,3 V), dimensionado no subsistema com consumo médio de ~1 mA
* **Resistência dos switches em condução ($R_{ON}$):** Típica entre 4 Ω e 10 Ω
* **Translação de nível de tensão:** Conversão bidirecional entre barramentos de 1,8 V, 2,5 V, 3,3 V e 5 V
* **Linha de reset:** Entrada ativa em nível lógico baixo (*Active-Low*)
* **Endereçamento I2C:** 0x70 a 0x77 (configurável por meio dos pinos A0, A1, A2)
* **Dimensões:** 31 x 21 x 3 mm
* **Peso:** 3,5 g

## Conexão com ESP32-S3

### Função dos Pinos do Módulo
* **VIN:** Alimentação do módulo (1,65 V a 5,5 V).
* **GND:** Referência de 0 V.
* **SDA:** Linha de dados I2C upstream (conectada ao mestre).
* **SCL:** Linha de clock I2C upstream (conectada ao mestre).
* **RST (/RESET):** Reinício assíncrono do dispositivo (ativo em nível baixo; desmarca todos os canais quando acionado).
* **A0, A1, A2:** Entradas de seleção de endereço de hardware (definem o endereço entre 0x70 e 0x77).
* **SD0/SC0 até SD7/SC7:** Linhas de dados (SDx) e clock (SCx) dos 8 canais I2C secundários downstream.

### Conexão Planejada no Projeto
Conforme a documentação e os diagramas esquemáticos presentes em [Subsistema de Energia](https://software-be27af.gitlab.io/eletroenergia/1subsistema_energia/), o componente está presente na  **Figura 6 — Estrutura dos sensores no circuito** (detalhado no esquemático do circuito de controle/sensores):
* **VIN:** Conectado à linha de alimentação lógica de **3.3V_SENS**.
* **GND:** Conectado ao plano de referência de lógica comum **GND_LOGICA**.
* **SDA:** Conectado ao pino **IO18** do ESP32-S3.
* **SCL:** Conectado ao pino **IO8** do ESP32-S3.
* **A0, A1, A2:** Conectados ao GND para fixar o endereço base I2C em **0x70**.
* **Canais downstream:** Os pinos **SD0/SC0**, **SD1/SC1** e **SD2/SC2** conectam-se, respectivamente, aos sinais de SDA e SCL dos três sensores de distância VL53L1X (U2, U3 e U4).

## Driver e Biblioteca

* **Driver selecionado:** `esp-idf-lib/tca9548`, mantido pela organização `esp-idf-lib` no ESP Component Registry.
* **Versão:** 1.0.7.
* **Licença:** BSD-3-Clause.
* **Alvos suportados:** ESP32-S3, ESP32, ESP32-C3, ESP32-C6, ESP32-S2, ESP32-H2, ESP32-P4.
* **Dependências diretas:** `esp-idf-lib/i2cdev` e `esp-idf-lib/esp_idf_lib_helpers`.
* **Restrições e Compatibilidade:**
  * Requer ESP-IDF em versão **>= 5.0.0** (compatível com v5.0, v5.1, v5.2, v5.3 e v5.4).
  * Exige a inicialização do módulo com `i2cdev_init()` antes da execução das chamadas I2C, garantindo gerenciamento thread-safe por mutex do FreeRTOS.
  * Como os comutadores são baseados em transistores pass-gate, os barramentos secundários downstream demandam resistores de pull-up dedicados nas linhas ativas (evitando confiar unicamente nos pull-ups fracos internos do ESP32-S3).

## Implementação

### Inclusão de Dependência
Adicionar o componente ao projeto via terminal do ESP-IDF:
```bash
idf.py add-dependency "esp-idf-lib/tca9548^1.0.7"
```

### Funções da Biblioteca
* `i2cdev_init()`: Inicializa o subsistema I2C da biblioteca e os mecanismos de sincronização.
* `tca9548_init_desc(i2c_dev_t *dev, uint8_t addr, i2c_port_t port, gpio_num_t sda_gpio, gpio_num_t scl_gpio)`: Configura o descritor do TCA9548A com endereço (0x70), porta I2C e pinos GPIO correspondentes.
* `tca9548_set_channels(i2c_dev_t *dev, uint8_t channels)`: Habilita um ou mais canais via máscara de bits (`TCA9548_CHANNEL0` a `TCA9548_CHANNEL7`), ou desativa todos passando `0`.
* `tca9548_get_channels(i2c_dev_t *dev, uint8_t *channels)`: Lê o registrador interno e retorna os canais atualmente habilitados.
* `tca9548_free_desc(i2c_dev_t *dev)`: Libera os recursos alocados pelo descritor do componente.

## Bibliografia

ESPRESSIF SYSTEMS. **ESP Component Registry: esp-idf-lib/tca9548**. Versão 1.0.7. Xangai: Espressif Systems, 2026. Disponível em: https://components.espressif.com/components/esp-idf-lib/tca9548. Acesso em: 3 out. 2026.

PROJETO ELETROENERGIA. **Subsistema de Energia - Documentação e Esquema de Conexões**. Robô Zangão, 2026. Disponível em: https://software-be27af.gitlab.io/eletroenergia/1subsistema_energia/. Acesso em: 3 out. 2026.

TEXAS INSTRUMENTS. **TCA9548A Low-Voltage 8-Channel I2C Switch with Reset**. Datasheet SCPS207H. Dallas: Texas Instruments, maio 2012. Revisado em set. 2024. Disponível em: https://www.ti.com/lit/ds/symlink/tca9548a.pdf. Acesso em: 3 out. 2026.

UNCLERUS. **esp-idf-lib: Component library for ESP32-xx and ESP8266**. Documentação oficial da biblioteca. 2026. Disponível em: https://esp-idf-lib.readthedocs.io/. Acesso em: 3 out. 2026.

USINAINFO. **Multiplexador TCA9548A I2C 1 a 8 Canais**. Especificações técnicas comerciais do componente. Porto Alegre: UsinaInfo, 2026. Disponível em: https://www.usinainfo.com.br/conversores-de-sinal/multiplexador-tca9548a-i2c-1-a-8-canais-9018.html. Acesso em: 3 out. 2026.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 04/10/2026 | Criação de documentação do multiplexador. | [Brunna Louise Martins Rocha](https://gitlab.com/brunna-martins) |  |