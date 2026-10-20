# Integração dos Sensores -- Alimentação, reset da ESP32 e proteção dos GPIOs

## 1. Objetivo

Registrar a integração dos sete sensores do Zangão (3 de distância e 4 de borda) em uma única ESP32: o problema de reset observado na bancada, as hipóteses levantadas e testadas, a solução adotada e as evidências medidas. O documento também separa o que foi comprovado do que continua sendo hipótese e consolida as medições definitivas que embasam o design da placa final.

## 2. Sistema estudado

A bancada usa um devkit ESP32 alimentado pela porta USB do computador, que também serve de terminal serial (ESP-IDF v6.0.1).

![Vista diagonal do robô](imagens_pc2/sensores_integrados1.jpeg){: .center}

/// caption
**Figura 1** — Imagem dos testes do sistema de sensores na ESP32.
///

/// caption
Fonte: Ian Lima.
///


| Componente | Qtd. | Função | Ligação |
| :---- | :---- | :---- | :---- |
| **ESP32 (devkit)** | 1 | Processamento e leitura dos sensores | USB (5 V); pinos 3V3 e 5V |
| **TCA9548A** | 1 | Multiplexador I2C (endereço 0x70) | I2C: SDA GPIO21, SCL GPIO22 |
| **VL53L1X (ToF)** | 3 | Distância frontal (mesmo endereço 0x29, separados pelo MUX) | Canais 7, 3 e 5 do MUX |
| **TCRT5000** *(módulo com comparador LM393)* | 4 | Detecção de borda (faixa branca) | Saída digital (DO) nos GPIO 14, 32, 33 e 34 |

Pinagem trabalhada: 
1. gpio 4: sensor de borda 1
2. gpio 5: sensor de borda 2
3. gpio 6: sensor de borda 3
4. gpio 7: sensor de borda 4
5. gpio 8: SDA MUX
6. gpio 9: SCL MUX
7. 3V3: VCC do MUX e ToFs
8. 5V: VCC dos sensores de borda
9. GND: gnd de todos

## 3. Sintoma observado

Com todos os sensores alimentados pelo pino 3V3 do devkit, a ESP reiniciava: o monitor serial perdia a porta COM (erro *"GetOverlappedResult failed"*) e o log recomeçava.

O corte ocorria em um instante repetível para cada firmware: cerca de 2,3 s após o boot com 2 ToF e cerca de 1,85 s com 3 ToF. As leituras dos ToF eram válidas até o corte, sem timeouts nem erros de I2C.

Com a alimentação dos módulos de borda desconectada, os 3 ToF funcionavam normalmente. Com 2 módulos de borda no 3V3 ainda funcionava; a partir de 3 o problema voltava.

![Vista diagonal do robô](imagens_pc2/sensores_integrados2.jpeg){: .center}

/// caption
**Figura 2** — Execução visível pelo terminal.
///

/// caption
Fonte: Ian Lima.
///

## 4. Linha de raciocínio: hipóteses e testes

Cada hipótese foi testada isolando uma variável por vez:

- **Erro no firmware dos ToF:** Descartada (ocorreu em diferentes versões).
- **Cabo/USB:** Descartada (firmware sem sensores rodou por 12,6s).
- **Falha ToF/MUX:** Descartada (não carregam o 3V3 de forma mensurável).
- **Carga excessiva no 3,3V:** Hipótese principal sustentada pelos testes de tensão.

## 5. Medições na protoboard

### 5.1 Tensão do pino 3V3 conforme a carga

A queda é pequena com 1 e 2 módulos e se acentua com 3 e 4, chegando a ~2,85 V, abaixo dos ~3,0 V recomendados para o ESP32.

### 5.2 Tensão do pino 5V

Nas configurações que resetavam, o pino 5V permaneceu estável em 5,08 V enquanto o 3V3 variava, provando que o gargalo era interno ao regulador da ESP32 e não na USB.

## 6. Solução adotada e Validação do Hardware

### 6.1 Separação dos ramos de alimentação

ESP, MUX e os 3 ToF permaneceram no 3V3 do devkit. Os 4 módulos de borda passaram a ser alimentados pelo pino 5V. Resultado: o 3V3 voltou a 3,29 V e a ESP deixou de reiniciar.

### 6.2 Falha do Divisor de tensão nas saídas digitais

A premissa inicial era usar um divisor com R1 = 1 kΩ em série e R2 = 2 kΩ para o GND, visando rebaixar o sinal de 5 V para 3,3 V. Porém, medições em bancada invalidaram essa solução.

Como a saída DO do LM393 é de coletor aberto, o sinal alto depende de um resistor de pull-up interno (medido em 10,07 kΩ). Ao adicionar o divisor, formou-se um circuito paralelo que esmagou a tensão de saída.

Resultados medidos no divisor conectado à ESP32:

- **Resistências (Isoladas vs. No circuito):** R1 (977 Ω vs 822 Ω) e R2 (1983 Ω vs 1053 Ω).
- **Nível Lógico Baixo (Com detecção):** 130 mV (adequado).
- **Nível Lógico Alto (Sem detecção):** 1,7 V (inadequado).

Como a ESP32 requer no mínimo ~2,5 V para um nível Alto seguro, o divisor cega o robô. A corrente confirmou o desvio: 0,9 mA sem detecção e 0,1 mA com detecção.

### 6.3 Firmware unificado

Firmwares unidos com tarefas FreeRTOS separadas. Borda roda em núcleo 1 (prioridade 6) a cada 10ms. ToF roda em núcleo 0 (prioridade 2) a cada ~110ms.

## 7. Resultados das Medições de Corrente (Validação Final)

As medições atestaram a causa do Brownout Reset e validaram a nova arquitetura:

- **Consumo ToF + MUX (3V3):** 0,4 mA por módulo (1,2 mA total). Carga insignificante.
- **Consumo Borda no arranjo antigo (3V3):** 15 mA por módulo (60 mA total contínuo). Esse dreno esgotava a margem do regulador da ESP32 durante os picos de boot.
- **Consumo Borda no arranjo novo (5V):** 32,5 mA por módulo (130 mA total). Além de isolar o consumo, a corrente mais alta maximiza a emissão do LED IR e a detecção.

## 8. Conclusões

- **Causa do Reset Comprovada:** O regulador de 3,3 V não suportava a carga de 60 mA das bordas somada aos picos da ESP32.
- **Solução de Alimentação:** Separar os módulos para 5V resolveu o reset.
- **Solução de Sinal Refutada:** O divisor de tensão protege a placa, mas inviabiliza a leitura ao derrubar o sinal Alto para 1,7 V.

## 9. Implicações para a placa final (ESP32-S3)

- **Alimentação:** Usar regulador step-down dedicado ajustado para 5 V para alimentar os módulos de borda.
- **Sinal Lógico:** Descartar divisores resistivos. Utilizar módulos conversores de nível lógico (Level Shifters) bidirecinais entre os sensores de borda e a ESP32-S3 para garantir 3,3 V cravados, ou modificar o módulo fisicamente.
- **Pinos:** Reatribuir os GPIOs, evitando pinos de strapping.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 19/10/2026 | Elaboração | [Ian Lima](https://gitlab.com/ianlima02) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) |
| 0.2 | 19/10/2026 | Adição de imagens | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) | | 