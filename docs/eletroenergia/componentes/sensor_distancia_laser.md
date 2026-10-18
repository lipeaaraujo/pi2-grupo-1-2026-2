# Sensor de distância à Laser VL53L1X

## Introdução

Este sensor infravermelho estima a distância entre ele mesmo e o primeiro alvo que foi detectado através da tecnologia *Time of Flight (TOF)*. Esta tecnologia emite um laser e a distância é calculada a partir do tempo de recepção.

O sensor VL53L1X foi escolhido como nosso sensor de distância. A escolha, integração e controle do sensor foi feita obedecendo os seguintes requisitos elicitados:

- **RF49**: O sistema deve possuir filtro via software (debounce ou média móvel) contra falsos positivos nos sensores.
- **RNF01**: O sistema deve processar novas leituras dos sensores e atualizar suas decisões em intervalos de até **100 ms**, mantendo a atualização da posição do oponente em pelo menos **10 Hz** quando detectado.
- **RNF20**: O sistema deve detectar a indisponibilidade ou leitura inválida de sensores essenciais em até **1 segundo** e possuir tratamento adequado para essas falhas.

## Especificações Técnicas

![sensor_distancia](../../assets/sensor-VL53L1X.png)

* **Tipo de sensor:** Laser VL53L1X
* **Emissor Laser:** 940 nm (Classe 1)
* **Alcance de medição de distância:**
    * curto (~136 cm).
    * médio(~290cm), mas só em ambientes escuros.
    * longo(~400cm), mas só em ambientes escuros.
* **Frequência de medição de distância:** 50 Hz.
* **Campo de visão (FoV):** 15° até 27°.
* **Interface:** I2C
* **Endereço I2C:** o padrão é 0x52
* **Erro de variação:** 20 a 25mm
* **Tensão de Alimentação:** 3 a 5V
* **Corrente de operação:** 35mA
* **Temperatura de Operação:** -20°C a 70°C
* **Dimensões:** 25 x 12.5 x 4mm

O sensor foi comprado a partir desse site: [sensor_VL53L1X](https://www.makerhero.com/produto/sensor-de-distancia-a-laser-vl53l1x-de-alta-precisao/?srsltid=AU7gw4UKZ_2XnfUJIYuet4HqAe861Yu_nniVi0U0qFirRZm72tq3Vs4A ).


O seu datasheet pode ser encontrado aqui: [datasheet_VL53L1X](https://makerhero.com/img/files/download/VL53L1X-Datasheet.pdf). 


## Conexão com o ESP32-S3

A conexão com a ESP32-S3 será feita de acordo com [Figura 6](https://software-be27af.gitlab.io/eletroenergia/sensoriamento.png) da página [Subsistema de Energia](https://software-be27af.gitlab.io/eletroenergia/1subsistema_energia/).

Os pinos SDA e SCL servem para o protocolo de comunicação I2C, com o SDA sendo a linha de dados e o SCL a linha de clock. O pino GND é conectado à terra e o pino VCC é conectado à alimentação. Os pinos GPIO1 e XSHUT são de uso opcional, o primeiro para interrupções e o segundo para desligamento do módulo.

## Driver

- **Driver:** [grrtzm/vl53l1x_library](https://components.espressif.com/components/grrtzm/vl53l1x_library/versions/0.3.1/readme)
- **Versão:** 0.3.1
- **Suporta:**
    * SoCs: ESP32, ESP32-S2, ESP32-S3 e ESP32-C3.
    * Framework: ESP-IDF >= v5.5
- **Drivers I2C utilizados:** novo I2C master driver.
- **Incluir o driver do sensor:**

```bash
idf.py add-dependency "grrtzm/vl53l1x_library^0.3.1"
```

As funções do driver foram utilizadas pela dupla do grupo de pesquisa de drivers para desenvolver uma abstração mais simples e direta ao ponto para o grupo de desenvolvimento.

## Implementação 

O driver é de baixo nível, exigindo conhecimentos de protocolo I2C, a leitura das especificações técnicas do sensor no datasheet e o conhecimento sobre o funcionamento de sensores em geral para configurá-lo corretamente. Os desenvolvedores que forem implementar as rotinas de comportamento do robô não precisam saber desses detalhes que portanto foram abstraídos em novas funções apresentadas logo abaixo:

```c

/**
* Inicia os 3 sensores de distância VL53L1X já com os argumentos definidos
* Retorna os sensores inicalizados ou NULL se já tiver sido inicializado.
*/
void sensor_distancia_iniciar_sensores(void);

/**Configura modos de distância e inicializa a 
* Há 3 modos:
* CURTO (modo 0): lê até ~1.3m.
* MÉDIO (modo 1): lê até ~2.9m em ambientes escuros.
* LONGO (modo 2): lê até ~4m em ambientes escuros.
*
* Não há um modo por padrão, a função é necessária ser chamada.
* 
* Retorna 1 em sucesso, 0 caso o modo seja inválido.
*/
int sensor_distancia_definir_modo_de_distancia(sensor_distancia_t *sensor, int modo);

/** 
*Começa a leitura de n sensores. Retorna 1 em sucesso, 0 em falha.
*/
int sensor_distancia_iniciar_leitura(sensor_distancia_t *sensores, unsigned int n)

/** 
*Lê as amostras que o sensor capturou. Conforme o modo de distância escolhido, filtra n amostras para alcançar sempre cerca de 100ms.
* Retorna o valor de distância tratado.
*/
unsigned int sensor_distancia_ler(sensor_distancia_t *sensor)

/**
*Finaliza a leitura de n sensores.  Retorna 1 em sucesso, 0 em falha.
*/
int sensor_distancia_parar_leitura(sensor_distancia_t *sensores, unsigned int n);

/**
*Limpa os n sensores.
*/
void sensor_distancia_liberar(sensor_distancia_t *sensores, unsigned int n)
```

Os script completo dessas funções podem ser observadas em [Script_Driver_Sensor_Distancia](colocarcaminho).

## Testes das funções

### Primeira sessão

Foram realizados em 09/08/2026 testes com as funções do driver e da abstração. O teste consistiu em compilar o programa, executa-lo com um sensor de distância conectado e apurar os logs para calibrar os parâmetros de *macro timing* e *inter measurement period*, atributos que o driver pede, mas que são ocultos na abstração. Os resultados apresentaram uma calibragem suficiente e ainda revelaram alguns detalhes de implementação que foram posteriormente inclusos no código.

Foram testados:

* Leitura de distância no modo curto
    * Objetos próximos
    * Objetos dentro do escopo
    * Objetos além do escopo
* Leitura de distância no modo médio
    * Objetos próximos
    * Objetos dentro do escopo
    * Objetos além do escopo
* Leituar de distância no modo longo
    * Objetos próximos
    * Objetos dentro do escopo
    * Objetos além do escopo


Entre os resultados:
* Modo curto: vai até 1.3m com dificuldade, ficando no 1.25m.
* Modo médio: foi até 1.8m. Nos contentamos com isso, não tentamos calibrar além disso.
* Modo longo: foi mais do que 2.2m, o que já é bom o suficiente por nós (maior do que a arena). Não testamos além, porque não havia espaço.
* Todos os modos têm dificuldade de capturar dados abaixo de 4cm, como documentado no datasheet.
* A partir de 1.3m, os modos médio e longo retornam status 4, o que é válido em certas condições, mas menos milimetricamente preciso.

Todos os resultados foram incorporados a implementação da abstração.

## Bibliografia

> GRRTZM. *VL53L1X_Library (ESP-IDF): v0.3.1*. ESP Component Registry, 2026. Disponível em: https://components.espressif.com/components/grrtzm/vl53l1x_library/versions/0.3.1/readme. Acesso em: 5 out. 2026.

> STMicroelectronics. *VL53L1X: a new generation, long distance ranging Time-of-Flight sensor based on ST's FlightSense technology: datasheet*. Rev. 2. [S. l.]: STMicroelectronics, 2018. Disponível em: https://makerhero.com/img/files/download/VL53L1X-Datasheet.pdf. Acesso em: 5 out. 2026.

> MAKERHERO. *Sensor de Distância a Laser VL53L1X de Alta Precisão*. [S. l.]: MakerHero, [s. d.]. Disponível em: https://www.makerhero.com/produto/sensor-de-distancia-a-laser-vl53l1x-de-alta-precisao/. Acesso em: 5 out. 2026.

> *SUBSISTEMA DE ENERGIA*. [S. l.]: GitLab, [s. d.]. Disponível em: https://software-be27af.gitlab.io/eletroenergia/1subsistema_energia/. Acesso em: 5 out. 2026.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 05/10/2026 | Desenvolvimento das funções + conteúdo das seções | [Maria Barbosa](https://gitlab.com/m4dud01) e [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) |  |
| 0.2 | 12/10/2026 | Adição da seção "Testes das funções" | [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) e [Maria Barbosa](https://gitlab.com/m4dud01) |  |