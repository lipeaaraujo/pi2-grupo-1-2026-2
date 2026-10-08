# Ponte H BTS7960

## Introdução

O módulo comercial BTS7960, também encontrado como IBT-2 ou HW-039, é um acionador bidirecional para motores DC escovados. No robô Bumblebee, ele faz a interface entre os sinais lógicos do microcontrolador e o circuito de potência do motor de tração de 12 V.

O circuito integrado BTS7960 da Infineon é uma **meia ponte** inteligente. Os módulos comerciais normalmente empregam dois desses circuitos para formar uma ponte H completa, permitindo aplicar tensão ao motor nos dois sentidos. Essa distinção é importante: características do CI isolado não são automaticamente garantidas para o módulo completo, pois conectores, trilhas, dissipadores, montagem e refrigeração também limitam a corrente utilizável.

![ponte-h](modulo_driver_ponte_h_43a_bts7960.jpg)

**Figura 1** — Modulo Driver Ponte H BTS7960.

Fonte: [Casa da robotica](https://www.casadarobotica.com/sensores-modulos/modulos/outros/modulo-driver-ponte-h-43a-bts7960).

## Especificações técnicas

Segundo o datasheet do CI BTS7960, suas características principais são:

* **Fabricante do CI:** Infineon Technologies.
* **Família:** NovalithIC™.
* **Topologia do CI:** meia ponte integrada; são necessários dois CIs para uma ponte H completa.
* **Faixa funcional de alimentação:** 5,5 V a 27,5 V.
* **Faixa nominal caracterizada:** 8 V a 18 V.
* **Resistência típica do caminho de condução:** aproximadamente 16 mΩ a 25 °C, somando as parcelas de alta e baixa.
* **Frequência PWM:** até 25 kHz nas condições indicadas pelo fabricante.
* **Limitação de corrente interna:** 43 A típicos no CI.
* **Corrente quiescente:** aproximadamente 7 µA a 25 °C.
* **Diagnóstico:** sinal proporcional de corrente e indicação de falha pelo pino IS.
* **Proteções integradas:** sobrecorrente, curto-circuito, sobretemperatura, subtensão e sobretensão.
* **Recursos de acionamento:** geração de tempo morto, ajuste de *slew rate* e roda livre ativa.

O valor de 43 A corresponde ao nível típico de limitação de corrente do semicondutor em condições específicas do datasheet. Ele **não deve ser interpretado como corrente contínua garantida** para uma placa IBT-2/HW-039 sem análise térmica e elétrica do módulo real. Os ensaios do projeto ainda não validaram operação contínua nessa corrente.

## Função dos terminais do módulo

### Interface lógica

| Terminal | Função |
|---|---|
| `VCC` | Alimentação da lógica do módulo, utilizada em 5 V no ensaio |
| `GND` | Referência da interface lógica; deve compartilhar referência com o ESP32 |
| `RPWM` | Comando PWM associado a um sentido de rotação |
| `LPWM` | Comando PWM associado ao sentido oposto |
| `R_EN` | Habilitação do canal direito |
| `L_EN` | Habilitação do canal esquerdo |
| `R_IS` | Diagnóstico/sensoriamento relacionado ao canal direito |
| `L_IS` | Diagnóstico/sensoriamento relacionado ao canal esquerdo |

### Interface de potência

| Terminal | Função |
|---|---|
| `B+` | Positivo da alimentação do motor |
| `B-` | Negativo da alimentação de potência |
| `M+` e `M-` | Terminais de saída para o motor |

A nomenclatura e a disposição física podem variar entre fabricantes do módulo. A serigrafia da placa deve ser conferida antes da energização.

## Conexão usada nos ensaios

Os testes mais recentes empregaram um ESP32 DevKit V1 com ESP-IDF 6.0.2:

| Função | GPIO |
|---|---:|
| RPWM | 25 |
| LPWM | 26 |
| R_EN | 27 |
| L_EN | 14 |
| R_IS / ADC1_CH6 | 34 |

O LEDC foi configurado em 20 kHz, com resolução de 10 bits. No sentido ensaiado, RPWM recebeu o sinal PWM, LPWM permaneceu em zero e `R_EN` e `L_EN` foram mantidos em nível alto. O pinout usado anteriormente no ESP32-S3 era diferente e está registrado no [diário de testes](../testes/docs-testes-ponte-h.md).

### Alimentação e referência comum

O arranjo validado em bancada foi:

* `VCC` da ponte alimentado em 5 V;
* ESP32 alimentado pela USB;
* negativo da bateria ligado diretamente a `B-`;
* GND do ESP32, GND lógico da ponte, `B-` e negativo da bateria com referência comum;
* corrente principal do motor conduzida pelos cabos de potência, sem usar o GND do ESP32 como caminho de retorno;
* amperímetro em série no percurso `bateria + → chave → amperímetro → B+`.

Sequência adotada para energização:

1. montar todas as conexões com as fontes desligadas;
2. estabelecer a referência comum e as conexões de potência, mantendo `B+` desenergizado;
3. energizar os 5 V da lógica da ponte;
4. energizar o ESP32;
5. aplicar 12 V a `B+`.

No desligamento, a potência deve ser removida primeiro. Essa sequência reduz a possibilidade de alimentação parasita pelas entradas lógicas, mas não substitui fusível, corte de emergência, dimensionamento dos cabos e outras proteções.

## Controle por PWM

Para girar no sentido usado nos testes, o firmware mantém LPWM em zero e altera o *duty cycle* de RPWM entre 0 e 1023. O programa básico está em [`../testes/src/01_acionamento_basico_bts7960.c`](../testes/src/01_acionamento_basico_bts7960.c).

Uma inversão de sentido segura não foi validada nesses ensaios. A implementação final deve evitar comandar simultaneamente os dois sentidos e deve considerar desaceleração, frenagem ou tempo de espera antes da reversão, principalmente enquanto o motor ainda possui energia mecânica.

## Sensoriamento de corrente

Os terminais `R_IS` e `L_IS` fornecem sinais de diagnóstico associados às duas meias pontes do módulo. No sentido de rotação utilizado nos ensaios, o motor foi comandado por RPWM e a leitura foi feita em `R_IS`. Caso o sentido de acionamento seja invertido, `L_IS` também deverá ser considerado. Esses sinais permitem acompanhar variações de corrente, como as ocorridas durante a partida ou uma mudança brusca de *duty cycle*.

`R_IS` não deve ser interpretado como uma leitura direta em amperes. Ele fornece uma tensão relacionada ao estado e à corrente do canal, mas a relação final depende das características do CI, dos componentes presentes no módulo comercial e do circuito conectado à saída. Para obter corrente em amperes, é necessária uma calibração experimental comparando a tensão lida no ADC com um instrumento de referência.

Na placa testada, `R_IS` chegou a aproximadamente 4,45 V quando medido sem carga adicional. Como esse valor é superior à faixa de entrada do ADC do ESP32, o sinal não foi conectado diretamente ao GPIO34. Foi utilizado o seguinte divisor resistivo:

`R_IS → 22 kΩ → GPIO34 → 8,2 kΩ → GND`

$$V_{ADC}=V_{R\_IS}\frac{8{,}2}{22+8{,}2}$$

Com esses resistores, o ADC recebe teoricamente cerca de 27,15% da tensão de `R_IS`. O fator inverso é aproximadamente 3,683:

$$V_{R\_IS}\approx 3{,}683\,V_{ADC}$$

Assim, uma tensão de 4,45 V em `R_IS` seria reduzida teoricamente para cerca de 1,21 V no GPIO34. O resistor de 22 kΩ limita a corrente que chega ao nó de medição, enquanto o resistor de 8,2 kΩ estabelece a referência desse nó ao GND. O GPIO34 foi configurado como `ADC1_CH6`, com o mesmo GND de referência utilizado pela ponte.

Durante os testes, a tensão de `R_IS` mudou após a instalação do divisor, indicando que o circuito de medição carrega a saída do módulo. Portanto, o divisor não serve apenas para proteger o ADC: ele passa a fazer parte da cadeia de medição. A calibração deve ser realizada com os mesmos resistores, conexões e configuração do ADC que serão usados no robô.

Nos ensaios transitórios, o ADC foi usado para observar a forma relativa do sinal e localizar máximos. Esses máximos não foram convertidos diretamente em amperes, pois a calibração disponível foi feita somente em uma faixa limitada de corrente em regime permanente. Os procedimentos, medições e limitações dessa caracterização estão registrados no [diário de bordo dos ensaios](../testes/docs-testes-ponte-h.md).

## Firmware de teste

| Etapa | Arquivo | Evolução registrada |
|---:|---|---|
| 1 | [`01_acionamento_basico_bts7960.c`](../testes/src/01_acionamento_basico_bts7960.c) | Validação do pinout e acionamento contínuo a 100% |
| 2 | [`02_captura_transitorio_ris.c`](../testes/src/02_captura_transitorio_ris.c) | Captura das primeiras 500 amostras e estatísticas por blocos; versão intermediária |
| 3 | [`03_detector_pico_ris_otimizado.c`](../testes/src/03_detector_pico_ris_otimizado.c) | Detector do máximo global sem armazenar todas as 22.800 amostras |

O segundo arquivo preserva uma etapa do desenvolvimento e requer revisão antes de compilação, pois contém símbolos inconsistentes. O terceiro é o que melhor representa o procedimento final de captura 30% → 100%. Resultados, limitações e incidentes estão detalhados no [diário de bordo dos ensaios](../testes/docs-testes-ponte-h.md).

## Limitações e cuidados de projeto

* O motor utilizado não possui datasheet confirmado; não se deve assumir sua corrente de *stall* com base apenas em outros motores RS-550.
* A corrente sem carga medida em bancada não representa corrente de travamento.
* As proteções internas do BTS7960 protegem prioritariamente o CI e não garantem a proteção do motor, bateria, conectores ou capacitores externos.
* Dissipação térmica e corrente admissível dependem da placa comercial, do dissipador, do fluxo de ar e do ciclo de trabalho.
* Não foi validada operação contínua a 43 A nem medição de *stall*.
* A chave da bateria deve ser usada como corte geral/emergencial, não como forma normal de modular o motor.
* A versão final deve prever fusível ou disjuntor adequadamente dimensionado, condutores compatíveis e limitação de corrente validada.

## Bibliografia

INFINEON TECHNOLOGIES. **BTS 7960: High Current PN Half Bridge — Data Sheet, Rev. 1.1**. Munique: Infineon Technologies AG, 7 dez. 2004. Disponível em: https://www.infineon.com/assets/row/public/documents/10/57/infineon-bts7960-ds-en.pdf. Acesso em: 7 out. 2026.

PROJETO ZANGÃO. **Diário de bordo: ensaios da ponte H BTS7960**. 2026. Disponível em: [documentação local dos testes](../testes/docs-testes-ponte-h.md). Acesso em: 7 out. 2026.

## Histórico de versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
|---|---|---|---|---|
| 1.0 | 07/10/2026 | Criação da documentação da ponte H BTS7960 e integração dos resultados de bancada. | Marcos Castilhos |  |
| 1.1 | 07/10/2026 | Ampliação da explicação sobre o sensoriamento de corrente e o divisor resistivo de R_IS. | Marcos Castilhos |  |
