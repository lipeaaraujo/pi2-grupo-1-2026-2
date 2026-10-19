# Diário de bordo: ensaios da ponte H BTS7960

**Projeto:** robô de sumô (motor DC de parafusadeira, ponte H BTS7960 e ESP32)

**Período:** 2 a 19 de outubro de 2026

**Objetivo:** validar o acionamento do motor, caracterizar seu consumo e avaliar uma proteção contra sobrecorrente a partir de R_IS e de um sensor externo.

O vídeo a seguir apresenta um teste de carga realizado no dia 16/10/2026, com os resultados descritos a seguir. 

<iframe 
  width="560" 
  height="315" 
  src="https://youtube.com/embed/orDieEtjdjA" 
  title="YouTube video player" 
  frameborder="0" 
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" 
  allowfullscreen>
</iframe>



## Contexto dos ensaios

O sistema de tração precisa acionar um motor DC com correntes e transitórios maiores do que o ESP32 pode fornecer ou medir diretamente. A BTS7960 cumpre a função de estágio de potência: recebe comandos PWM do microcontrolador e comuta a alimentação de 12 V do motor. Além de verificar se esse acionamento funcionava, os ensaios buscaram responder três perguntas:

1. como o motor se comporta, sem carga mecânica relevante, em diferentes valores de *duty cycle*;
2. se o sinal de diagnóstico R_IS pode ser lido com segurança pelo ADC do ESP32 e usado para estimar corrente;
3. se o conjunto consegue registrar os eventos rápidos que ocorrem quando o comando muda bruscamente.

O motor tem identificação aproximada `550VC` e pertence à família RS-550, mas seu *datasheet* não foi confirmado. Assim, valores genéricos encontrados para outros motores dessa família não são tratados como especificações deste exemplar. Também não se assume que os “43 A” associados comercialmente ao BTS7960 representem corrente contínua garantida para o módulo completo.

O trabalho não seguiu uma linha contínua: falhas de hardware interromperam a primeira montagem e levaram à troca da ponte e do microcontrolador. Por isso, este diário organiza os acontecimentos como uma evolução experimental, mantendo as datas como marcos sem forçar uma data individual para cada ensaio realizado entre 5 e 7 de outubro.

## Visão geral da evolução

| Data | Etapa | Consequência para os testes |
|---|---|---|
| 2 de outubro | Primeiro controle PWM e planejamento da telemetria | Estabeleceu a estratégia inicial com ESP32-S3 |
| 3 de outubro | Falha do conversor CH343P | A USB nativa passou a ser usada para continuar o desenvolvimento |
| 4 de outubro | Falha de uma BTS7960 | Impediu a continuação com a primeira ponte e motivou a substituição do módulo |
| 5 de outubro | Migração para ESP32 DevKit V1 e nova ponte | Criou uma nova configuração de referência e levou à revisão da energização |
| 5 a 7 de outubro | Caracterização em regime e desenvolvimento da captura transitória | Produziu as medições de PWM, calibração de R_IS e ensaios 30% → 100% |
| 7 de outubro | Pausa para consolidação | Registrou resultados, limitações e próximos passos |
| 8 a 19 de outubro | Filtro RC, máquina de estados e ensaios com carga | Avaliou R_IS como entrada de uma possível proteção |
| 19 de outubro | Revisão da estratégia de medição | Motivou a aquisição de um ACS712 de 30 A; o módulo ainda não foi instalado nem validado |

---

## Primeira fase: estabelecer o controle do motor — 2 de outubro

O primeiro objetivo foi produzir um comando PWM previsível antes de tentar medir corrente. O ESP32-S3 foi configurado com o periférico LEDC, inicialmente a 10 kHz em `LEDC_LOW_SPEED_MODE`. Também foram preparados scripts de rampa de aceleração e teste de carga.

Nessa fase, R_IS e L_IS foram identificados como possíveis fontes de telemetria e a leitura analógica foi inicialmente configurada com atenuação de 12 dB. Uma regressão preliminar relacionou o *duty cycle* à tensão medida no motor:

$$V_{motor} \approx 0{,}1066 \cdot PWM_{\%} - 0{,}101$$

A equação serviu como descrição das observações iniciais, não como modelo universal do conjunto. Estado da bateria, carga mecânica, queda de tensão nos cabos e instrumentos podem alterar essa relação.

---

## Interrupções que mudaram a bancada — 3 e 4 de outubro

### Falha do CH343P — 3 de outubro

Durante o transporte e a remontagem, o conversor USB/UART CH343P da placa ESP32-S3 apresentou sobreaquecimento e fumaça ao energizar. Depois do evento, a saída de 5 V foi medida entre aproximadamente 0,2 V e 0,48 V, comportamento compatível com uma carga anormal nessa linha.

Para recuperar a placa, o CH343P foi removido com estação de retrabalho, a aproximadamente 360 °C e com fluxo de solda. O ESP32-S3 continuou utilizável pela interface USB nativa USB-JTAG/Serial. Durante essa etapa, o VCC lógico da BTS7960 chegou a ser alimentado pelos 5 V da USB.

O registro original atribuía a falha à combinação de *ground loop* e descarga eletrostática. Como não houve instrumentação capaz de demonstrar essa causa, ambas permanecem hipóteses. O fato comprovado é apenas que a falha ocorreu durante a remontagem e energização do sistema.

### Tentativa de retomada e falha da ponte — 4 de outubro

Após recuperar o acesso ao ESP32-S3, foi organizado o seguinte pinout:

| Função | GPIO no ESP32-S3 |
|---|---:|
| R_EN | 10 |
| L_EN | 9 |
| RPWM | 11 |
| LPWM | 12 |
| R_IS / ADC1_CH0 | 1 |
| L_IS / ADC1_CH1 | 2 |

Esse mapeamento pertence à primeira bancada e não deve ser confundido com o pinout posterior do ESP32 DevKit V1.

Como verificação exploratória do consumo, dois multímetros foram conectados em caminhos paralelos, ambos em série com a alimentação. A soma indicada ficou entre 2 A e 3 A com o motor girando livremente. A montagem, porém, criou dois caminhos de corrente e adicionou as resistências dos instrumentos e das pontas de prova. Por isso, esse resultado foi mantido apenas como observação preliminar, e não como medição de referência. Também não foi obtida uma medição confiável da corrente de travamento (*stall*).

A continuidade dos ensaios foi novamente interrompida quando a BTS7960 deixou de acionar o motor adequadamente. Foi observado aquecimento anormal na região do buffer lógico 74HC244. Isso sustenta a conclusão de que o módulo estava defeituoso, mas não permite afirmar que o 74HC244 foi a causa-raiz nem que o defeito foi provocado pelo mesmo evento que atingiu o CH343P. A associação entre os incidentes é somente temporal.

---

## Reconstrução da bancada — 5 de outubro

No início do dia, o cenário era o seguinte: o ESP32-S3 ainda funcionava pela USB nativa, a primeira BTS7960 estava inoperante e o firmware preservava o pinout com GPIOs 1, 2, 9, 10, 11 e 12. Para prosseguir com menor incerteza sobre o hardware, foram introduzidos uma segunda BTS7960 funcional e um **ESP32 DevKit V1**, executando ESP-IDF 6.0.2.

### Nova configuração de referência

| Função | GPIO no DevKit V1 |
|---|---:|
| RPWM | 25 |
| LPWM | 26 |
| R_EN | 27 |
| L_EN | 14 |
| R_IS / ADC1_CH6 | 34 |

O PWM passou a usar LEDC a 20 kHz, resolução de 10 bits e valores de *duty* entre 0 e 1023. No sentido escolhido para os ensaios, RPWM recebeu o PWM, LPWM permaneceu em zero e R_EN e L_EN ficaram habilitados.

O arquivo [`src/01_acionamento_basico_bts7960.c`](src/01_acionamento_basico_bts7960.c) registra essa validação. Ele habilita a ponte, aplica `1023` a RPWM, mantém LPWM em zero e deixa a tarefa em espera. Sua finalidade era confirmar o acionamento contínuo em um sentido; reversão, frenagem e proteção por corrente ainda não faziam parte dessa versão.

### Revisão da alimentação e do aterramento

Os incidentes anteriores mostraram que não bastava definir GPIOs: era necessário tornar explícito o caminho das correntes de potência e a ordem de energização.

Foi adotada referência comum entre o negativo da bateria, B-, o GND lógico da ponte e o GND do ESP32. Esse terra comum fornece a referência dos sinais, mas a corrente principal do motor deve circular pelos cabos de potência, sem retornar pelo GND do ESP32. O VCC lógico da ponte foi alimentado com 5 V, enquanto o ESP32 permaneceu alimentado por USB.

Para medir a corrente fornecida ao conjunto, o multímetro foi colocado em série no lado positivo:

`bateria + → chave → amperímetro → B+ da BTS7960`

O negativo da bateria foi conectado diretamente a B-. A chave passou a ser tratada como corte geral e emergencial, e não como mecanismo normal de controle PWM.

A recomendação anterior de aplicar primeiro os 12 V foi substituída pela seguinte sequência:

1. montar todas as conexões com as fontes desligadas;
2. estabelecer o GND comum e as conexões de potência, mantendo B+ desenergizado;
3. energizar a lógica de 5 V da BTS7960;
4. energizar o ESP32;
5. aplicar 12 V à entrada de potência da ponte.

No desligamento, remove-se primeiro a alimentação de potência. Essa sequência procura reduzir o risco de alimentação parasita pelas entradas lógicas, mas não é uma proteção absoluta e não substitui fusíveis, limitação de corrente ou um projeto adequado de distribuição de potência.

---

## Campanha de medições — 5 a 7 de outubro

Os registros permitem reconstruir a ordem técnica dos ensaios, mas não associar cada medição a um dia exato entre 5 e 7 de outubro. As subseções seguintes seguem a sequência lógica: primeiro confirmar o funcionamento em regime, depois tornar R_IS seguro para o ADC e, por fim, investigar os transitórios.

### Pergunta 1: qual é o comportamento do motor em regime e sem carga?

Antes de estudar picos, era necessário conhecer a faixa normal de operação. O motor foi acionado sem carga mecânica relevante enquanto tensão e corrente eram observadas em diferentes valores de *duty*. Ele não entrou em movimento a 5% e começou a girar por volta de 15%.

| Duty | Corrente aproximada | Tensão no motor |
|---:|---:|---:|
| 15% | 0,12 A | 0,54 V |
| 20% | 0,30 A | 1,69 V |
| 25% | 0,42 A | 2,39 V |
| 30% | 0,51 A | 3,04 V |
| 40% | 0,71 A | 4,21 V |
| 50% | 0,93 A | 5,31 V |
| 60% | 1,15 A | 6,40 V |
| 70% | 1,40 A | 7,48 V |
| 80% | 1,70 A | 8,74 V |
| 90% | 2,30 A | 10,65 V |
| 100% | 2,30 A | 10,84 V |

Em uma medição posterior, com a bateria mais carregada, 100% de PWM resultou em aproximadamente 11,27 V no motor e 2,40 A em regime. A diferença em relação à tabela é coerente com mudanças no estado da bateria, estabilização do motor e limitações dos instrumentos. Esses valores descrevem o motor girando livremente e não podem ser usados como corrente de *stall*.

### Pergunta 2: R_IS pode ser conectado ao ADC?

R_IS foi inicialmente medido diretamente com o multímetro para determinar sua faixa antes de conectá-lo ao ESP32:

| Duty | Corrente | R_IS sem divisor |
|---:|---:|---:|
| 0% | 0 A | 0 V |
| 30% | 0,47 A | 1,08 V |
| 50% | 0,87 A | 1,83 V |
| 70% | 1,37 A | 2,75 V |
| 100% | 2,35–2,40 A | 4,45 V |

O resultado de 4,45 V mostrou que a ligação direta ao ADC de 3,3 V não era adequada. Foi instalado o divisor:

`R_IS → 22 kΩ → GPIO34 → 8,2 kΩ → GND`

$$V_{ADC}=V_{R\_IS}\frac{8{,}2}{22+8{,}2}$$

O fator teórico para reconstruir a tensão de R_IS a partir do nó ADC é aproximadamente 3,683. Na validação do circuito a 100%, foram medidos 3,22 V em R_IS, 0,901 V no GPIO34 e 2,25 A.

R_IS caiu de valores anteriores próximos a 4,45 V para 3,22 V depois da instalação do divisor. Isso indica que a saída foi carregada pelo circuito de medição. Como consequência, os dados obtidos sem o divisor não podem ser usados diretamente para calibrar a montagem definitiva.

### Pergunta 3: qual configuração do ADC é mais adequada?

A integração foi feita com as APIs modernas do ESP-IDF:

- `esp_adc/adc_oneshot.h`;
- `esp_adc/adc_cali.h`;
- `esp_adc/adc_cali_scheme.h`.

O canal usado foi ADC1_CH6 no GPIO34, com calibração por *line fitting*. Foram comparadas atenuações de 0 dB e 12 dB para equilibrar sensibilidade em tensões baixas e faixa útil durante os transitórios.

| Duty | Corrente | VADC a 0 dB | VADC a 12 dB |
|---:|---:|---:|---:|
| 30% | 0,43 A | 0,260 V | 0,306 V |
| 50% | 0,80–0,81 A | 0,384 V | 0,435 V |
| 70% | 1,23–1,24 A | 0,540 V | 0,589 V |
| 100% | 2,15 A | 0,860 V | 0,883 V |

Na faixa medida, foram obtidas as relações empíricas aproximadas:

$$I_{0\,dB} \approx 2{,}852V_{ADC}-0{,}300$$

$$I_{12\,dB} \approx 3{,}0V_{ADC}-0{,}50$$

A atenuação de 0 dB apresentou melhor concordância com o multímetro em algumas leituras baixas, mas atingiu `raw = 4095` durante transitórios de partida. A saturação impedia observar a amplitude desses eventos, então 12 dB foi escolhido para as capturas seguintes.

As duas regressões descrevem apenas a faixa em regime que foi efetivamente medida, até aproximadamente 2,15 A. Elas não devem ser usadas para converter picos de 2,5 V a 2,75 V em amperes. A calibração do ADC corrige a conversão de código bruto para tensão; ela não equivale a calibrar toda a relação entre R_IS e a corrente do motor.

### Pergunta 4: como capturar um evento que começa junto com o comando?

A primeira abordagem adquiria milhares de amostras e depois as imprimia pela UART. Dois problemas ficaram evidentes. Quando o motor era acionado manualmente pela chave, não havia uma referência temporal precisa entre o início elétrico e a captura. Além disso, chamadas `printf` executadas entre a atualização do PWM e a primeira leitura atrasavam a aquisição justamente na região de maior interesse.

A solução foi manter os 12 V conectados e transformar o próprio degrau de PWM no evento de referência. Foi criada a função `set_motor_duty_fast(uint32_t duty)`, que atualiza o LEDC sem imprimir. A partir daí, cada repetição passou a:

1. estabilizar o motor no *duty* inicial;
2. alterar o PWM por software;
3. iniciar imediatamente as leituras do ADC;
4. processar e imprimir apenas depois da aquisição.

#### Captura por blocos

Para observar cerca de um segundo sem armazenar todas as leituras individualmente, foram adotadas 22.800 amostras, blocos de 500 e aproximadamente 46 blocos por execução, sendo o último parcial. O período médio observado foi próximo de 44 µs por leitura, de modo que cada bloco representava cerca de 22 ms.

O firmware acumulava soma, mínimo e máximo de cada bloco. `taskYIELD()` era chamado entre blocos para não monopolizar a CPU, e pequenos atrasos eram usados durante a impressão, quando a aquisição já havia terminado.

Os instantes das amostras não foram registrados individualmente por hardware. O período foi calculado dividindo o tempo total pelo número de leituras. Por isso, os tempos apresentados são estimativas e incluem o custo da atualização do PWM, das chamadas `adc_oneshot_read()` e das pequenas interrupções de escalonamento entre os blocos. Não foi utilizado ADC contínuo nem DMA.

#### Captura detalhada do início

As médias por bloco mostravam a evolução geral, mas podiam esconder eventos muito curtos. Uma versão intermediária passou a guardar individualmente as primeiras 500 amostras, correspondentes a aproximadamente 22 ms, enquanto resumia o restante por blocos. Em algumas execuções, essa versão revelou leituras próximas de 2,6 V já nos primeiros 44–100 µs após o comando.

O arquivo [`src/02_captura_transitorio_ris.c`](src/02_captura_transitorio_ris.c) preserva essa etapa. Ele contém tanto a estratégia das primeiras 500 amostras quanto trechos intermediários que usam `CAPTURE_SAMPLES` comentado/não definido e `adc_handle`, enquanto a inicialização posterior usa `adc1_handle`. Portanto, serve como registro da evolução, mas requer revisão antes de ser considerado diretamente compilável.

#### Detector otimizado de pico

Depois de confirmar que havia informação relevante no início, a captura foi otimizada para não manter todas as 22.800 amostras em RAM. A versão final calcula as estatísticas por bloco, mantém o maior `raw` global e seu índice e descarta as leituras individuais. A conversão do máximo para milivolts ocorre somente depois da aquisição.

O arquivo [`src/03_detector_pico_ris_otimizado.c`](src/03_detector_pico_ris_otimizado.c) implementa:

- `TOTAL_SAMPLES = 22800` e `BLOCK_SIZE = 500`;
- estabilização por 5 s em `duty = 307`, aproximadamente 30% de 1023;
- início da medição temporal antes da atualização para `duty = 1023`;
- leitura por `adc_oneshot_read()` em ADC1_CH6, com 12 dB e largura padrão;
- retorno a 30% imediatamente depois da coleta;
- conversão para milivolts e impressão apenas após a janela crítica;
- espera adicional de 5 s antes de repetir automaticamente o teste.

O instante do pico é calculado como `índice × período médio`. O tempo de cada bloco corresponde ao centro estimado daquele bloco. Nenhum dos dois representa um *timestamp* individual obtido por hardware.

### Pergunta 5: o que acontece durante um degrau de PWM?

#### Partida de 0% para 100%

Nas capturas de partida, R_IS apresentou comportamento pulsante. A média por bloco aumentou durante aproximadamente os primeiros 100–130 ms, chegou perto de 2,40 V nessa região e depois diminuiu, aproximando-se de 0,9 V após cerca de 600 ms.

Esse resultado descreve o envelope médio de R_IS. Ele não significa que tenha existido um único pico instantâneo de corrente aos 100–130 ms, pois cada média agrega centenas de leituras.

#### Degrau de 30% para 100%

Para verificar se o comportamento era exclusivo da partida a partir do repouso, o motor passou a ser estabilizado em 30% antes do degrau. O ciclo experimental foi:

1. manter 30% durante 5 s;
2. mudar imediatamente para 100%;
3. capturar por aproximadamente 1 s;
4. retornar a 30%;
5. aguardar antes da repetição.

Mesmo com o motor já girando, o sinal voltou a apresentar elevação média nos primeiros ~100 ms, seguida de redução. Isso mostra que o comportamento não depende exclusivamente da partida a partir do repouso, embora o ensaio não determine sua causa física.

### Pergunta 6: os máximos se repetem entre ensaios?

Foram pareadas nove execuções do degrau 30% → 100% com valores máximos observados visualmente no multímetro. O pareamento foi manual e os instrumentos não compartilharam uma base de tempo.

| Teste | Pico observado no DMM | Pico R_IS no ADC | Tempo estimado do pico |
|---:|---:|---:|---:|
| 1 | 3,87 A | 2,545 V | 126,379 ms |
| 2 | 4,58 A | 2,695 V | 0,044 ms |
| 3 | 5,65 A | 2,634 V | 0,088 ms |
| 4 | 7,03 A | 2,745 V | 0,044 ms |
| 5 | 8,61 A | 2,737 V | 0,044 ms |
| 6 | 9,43 A | 2,631 V | 0,088 ms |
| 7 | 7,32 A | 2,744 V | 0,044 ms |
| 8 | 4,57 A | 2,634 V | 0,088 ms |
| 9 | 2,37 A | 2,671 V | 107,371 ms |

Há outras execuções no registro, mas não foi possível associá-las a uma observação correspondente no multímetro.

Os valores do DMM variaram de 2,37 A a 9,43 A, enquanto os máximos do ADC ficaram em uma faixa mais estreita, de aproximadamente 2,545 V a 2,745 V. Os testes 6 e 8 ilustram a diferença: o multímetro mostrou 9,43 A e 4,57 A, respectivamente, enquanto o ADC registrou 2,631 V e 2,634 V.

Essa discrepância é compatível com instrumentos que observam janelas temporais e grandezas diferentes, além da baixa taxa de atualização visual do multímetro, mas essa hipótese não foi comprovada quantitativamente. Os dados também não permitem concluir que a corrente real teve exatamente a mesma variação do máximo de R_IS.

Em vários ensaios, o máximo ADC apareceu na primeira ou segunda leitura, aproximadamente 44–88 µs após o comando. Em outros, surgiu entre 107 e 126 ms. Em conjunto com as médias por bloco, isso sugere dois comportamentos relevantes: um evento rápido imediatamente após o degrau e uma elevação mais lenta do envelope. Sem instrumentação adicional, não se pode afirmar que esses comportamentos correspondam a correntes físicas distintas.

---

## Estado do trabalho em 7 de outubro

Os experimentos foram pausados voluntariamente para consolidar a documentação. Até esse ponto, foram concluídos:

- acionamento funcional do motor com a BTS7960 substituta;
- controle PWM pelo ESP32 DevKit V1;
- caracterização preliminar de corrente e tensão em vazio;
- integração de R_IS ao ADC por divisor resistivo;
- calibração empírica em regime na faixa medida;
- comparação das atenuações de 0 dB e 12 dB;
- captura de transitórios por blocos e das primeiras amostras;
- detecção automática do máximo ADC;
- nove repetições pareadas do degrau 30% → 100%.

### O que os ensaios permitem concluir

A nova ponte acionou o motor de forma funcional, e o ESP32 conseguiu controlar seu *duty cycle*. R_IS forneceu um sinal observável tanto em regime quanto durante mudanças rápidas, mas precisou de divisor resistivo para ser conectado com segurança ao ADC. O método desenvolvido conseguiu localizar máximos e acompanhar a evolução aproximada do sinal durante cerca de um segundo.

Esses resultados caracterizam a bancada e o comportamento de R_IS; eles ainda não constituem uma medição de corrente transitória calibrada. Em especial, o valor de 9,43 A visto no multímetro não foi demonstrado como a corrente máxima real, e os máximos de tensão no ADC não podem ser convertidos pelas regressões obtidas em regime.

### Limitações que permanecem

- Não foi realizada medição confiável da corrente de travamento.
- Não foram usados osciloscópio, sensor externo de corrente de alta largura de banda nem *shunt* calibrado para os transitórios.
- O multímetro tem baixa resolução temporal para esses eventos e suas anotações não foram sincronizadas automaticamente.
- O circuito R_IS do módulo comercial não foi completamente caracterizado.
- A relação entre R_IS e corrente pode depender do estado de chaveamento, do *duty*, das características internas da ponte e do circuito de condicionamento.
- As regressões empíricas são válidas somente na faixa ensaiada em regime; não há calibração confiável acima de aproximadamente 2,15 A.
- O pico real pode ocorrer entre amostras e não coincidir com o maior ponto registrado pelo ADC.
- Os tempos dos picos são estimados a partir do período médio.
- Não há comprovação de que 9,43 A seja a corrente máxima real.
- Os “43 A” comerciais do BTS7960 não devem ser tratados como capacidade contínua garantida do módulo completo.

### Próximos passos

- medir corrente sob carga mecânica controlada;
- avaliar termicamente a ponte e o motor;
- estimar a corrente de *stall* com instrumentação e proteções adequadas;
- desenvolver e validar uma estratégia de limitação de corrente por software ou hardware;
- verificar a robustez elétrica e o comportamento sob carga real no robô.

Esses eram os próximos passos registrados em 7 de outubro. A fase seguinte avançou na aplicação de carga e na lógica de desligamento, mas também expôs limitações de R_IS que levaram à revisão da estratégia.

---

## Nova fase: monitoramento e proteção — 8 a 19 de outubro

O motor de aproximadamente 12 V, retirado de uma furadeira/parafusadeira e mantido com sua redução mecânica, foi confirmado para uso no robô definitivo. A prioridade passou a ser detectar esforço excessivo e desligar o acionamento antes que uma sobrecorrente danifique motor, ponte ou alimentação. A bancada continuou com o ESP32 DevKit V1 (ESP32-WROOM-32), ESP-IDF 6.0.2 e firmware em C.

Nesta fase, três grandezas foram tratadas separadamente:

- corrente fornecida pela bateria à ponte, medida pelo multímetro em série com B+;
- corrente instantânea nos enrolamentos, afetada pela comutação e pela recirculação durante o PWM;
- tensão de diagnóstico R_IS, relacionada ao canal ativo da BTS7960, mas ainda não calibrada como corrente do motor.

O multímetro não mede diretamente a corrente dos enrolamentos em todos os estados do PWM. Da mesma forma, R_IS não pode ser convertido em amperes por uma constante única sem validação.

### Bancada e filtro de R_IS

O pinout permaneceu RPWM no GPIO25, LPWM no GPIO26, R_EN no GPIO27, L_EN no GPIO14 e R_IS no GPIO34/ADC1_CH6; L_IS não foi conectado. A ponte recebeu cerca de 12 V na potência e 5 V na lógica, o ESP32 foi alimentado por USB e os três circuitos compartilharam o GND. O multímetro continuou em série com a entrada positiva da ponte, e a chave de potência permaneceu acessível para corte manual.

Ao divisor de 22 kΩ e 8,2 kΩ foi acrescentado um capacitor entre o GPIO34 e o GND, em paralelo com o resistor de 8,2 kΩ. A resistência equivalente de Thévenin é:

$$R_{eq}=22\,k\Omega\parallel8{,}2\,k\Omega\approx5{,}97\,k\Omega$$

Como $\tau=R_{eq}C$, as duas configurações ensaiadas foram:

| Capacitor | Constante de tempo aproximada | Finalidade na evolução |
|---:|---:|---|
| 10 µF / 400 V | 59,7 ms | Primeira filtragem do sinal PWM |
| 2,2 µF / 50 V | 13,1 ms | Resposta mais rápida, mantendo alguma atenuação |

Esses valores descrevem apenas o filtro RC. Não correspondem à latência total do detector, que também depende da amostragem, da média móvel e da persistência configurada no firmware.

### Máquina de estados e desligamento seguro

Foi implementada uma máquina de estados para separar o comando normal do tratamento de falhas:

| Estado | Comportamento |
|---|---|
| `STATE_OFF` | Motor desligado; permite iniciar um teste |
| `STATE_RUNNING` | PWM ativo e ADC monitorado |
| `STATE_FAULT` | PWM zerado, habilitações desligadas e novo acionamento bloqueado |

Ao entrar em `STATE_FAULT`, `motor_fault()` desabilita R_EN e L_EN, zera RPWM e LPWM, registra a causa e impede religamento automático. `motor_start()` só aceita uma partida a partir de `STATE_OFF`.

O desligamento e o bloqueio foram verificados com falha simulada por temporizador, inicialmente após cerca de 2 s e depois com *timeout* de 5 s. Portanto, a lógica de estados foi validada, mas não a proteção elétrica: nesses testes, a entrada em `FAULT` ocorreu pelo temporizador, não por sobrecorrente detectada no ADC. O monitoramento apenas registrava cruzamentos de limiar e alertas sustentados.

### Aquisição usada nos novos ensaios

| Parâmetro | Configuração |
|---|---|
| PWM | 20 kHz, 10 bits |
| ADC | ADC1_CH6 / GPIO34, 12 dB |
| API | `adc_oneshot_read()` |
| Amostragem nominal | 10 ms / 100 Hz |
| Média móvel | 10 amostras |
| Limiar experimental | 350 RAW |
| Persistência do alerta | 200 ms |
| *Timeout* padrão | 5000 ms |

O limiar de 350 RAW era apenas experimental e não representava uma corrente calibrada. Para reduzir a influência da partida, o firmware passou a calcular separadamente, após 300 ms, quantidade de leituras, erros, RAW médio, mínimo e máximo e extremos da média móvel. Também manteve a média geral, que inclui o transitório inicial.

### Dependência do sinal com o PWM

Com o filtro de 2,2 µF e o motor sem carga mecânica relevante, foram comparados dois pontos:

| Duty | Corrente da bateria | RAW médio geral |
|---:|---:|---:|
| 20% | 0,28 A | 34,4 |
| 30% | 0,52 A | 144,6 |

A corrente da bateria cresceu cerca de 86%, enquanto o RAW médio aumentou aproximadamente 320%. A diferença mostrou que uma única constante RAW → corrente da bateria não seria válida para valores distintos de PWM; o sinal também depende das condições de chaveamento da ponte.

### Referência sem carga a 30%

Foi então fixada uma condição de referência: 30% de PWM, filtro de 2,2 µF, motor sem carga relevante e janela de 5 s.

| Grandeza | Resultado |
|---|---:|
| Corrente da bateria | 0,51 A |
| RAW médio geral | 143,1 |
| RAW médio após 300 ms | 133,3 |
| RAW mínimo / máximo em regime | 75 / 201 |
| Média móvel mínima / máxima em regime | 123,1 / 156,9 |
| Leituras em regime | 470 |
| Erros do ADC | 0 |

Na partida, a média móvel cruzou 350 RAW aos 89 ms, com 506,6 RAW, e voltou abaixo do limiar aos 159 ms. Não houve novo cruzamento depois do transitório. Esse resultado confirmou a necessidade de separar partida e regime ao avaliar uma possível sobrecarga.

### Carga mecânica controlada

Para variar o esforço mantendo o PWM, foi montado um mecanismo de levantamento de pesos com o motor, sua redução e o mandril. Antes de padronizar o filtro e a aquisição, foram obtidas referências exploratórias:

| Carga aproximada | Corrente da bateria |
|---:|---:|
| Sem carga | 0,53–0,65 A |
| 255 g | 0,64 A |
| 495 g | 0,76 A |
| 695 g | 0,81 A |
| 1065 g | 0,95 A |

Como as condições ainda não estavam completamente controladas, essa série mostra uma tendência, mas não constitui calibração.

Com o procedimento já padronizado — 30% de PWM, 255 g, filtro de 2,2 µF e 5 s de aquisição — foram feitas três repetições:

| Grandeza | Ensaio 1 | Ensaio 2 | Ensaio 3 |
|---|---:|---:|---:|
| Corrente da bateria | 0,61 A | 0,61 A | 0,61 A |
| RAW médio geral | 182,2 | 158,5 | 178,9 |
| RAW médio em regime | 174,7 | 148,6 | 171,1 |
| RAW mínimo | 112 | 0 | 0 |
| RAW máximo | 238 | 221 | 212 |
| Média móvel mínima | 141,3 | 0,0 | 0,0 |
| Média móvel máxima | 192,2 | 199,9 | 194,0 |
| Erros do ADC | 0 | 0 | 0 |

A média dos três valores em regime foi 164,8 RAW. Em relação à referência sem carga, a corrente subiu de 0,51 A para 0,61 A (19,6%) e o RAW médio de 133,3 para 164,8 (23,6%). Considerando somente o primeiro ensaio, o aumento de RAW foi 31,1%. R_IS respondeu ao esforço, mas a dispersão entre repetições impede tratá-lo como medição estável sem investigação adicional.

#### Sequências de zero

Nos ensaios 2 e 3, tanto o RAW mínimo quanto a menor média móvel foram zero. Como a janela móvel contém dez amostras, uma média nula exige dez leituras consecutivas iguais a zero. O motor, entretanto, levantou os 255 g continuamente, sem hesitação perceptível, e a API não informou erros.

A causa permanece desconhecida. Entre as hipóteses estão estados de condução ou recirculação da BTS7960, falha de aquisição, intermitência elétrica e comportamento específico do módulo comercial. Não há evidência para atribuir os zeros definitivamente ao PWM. Foi proposta uma versão diagnóstica para contar amostras nulas e a maior sequência consecutiva, mas ainda não há resultados que validem essa abordagem.

### Uso exploratório como furadeira a 100%

O motor foi temporariamente usado, com sua função original, para perfurar madeira. O PWM foi mantido em 100% e, apenas nesse ensaio, o *timeout* foi elevado de 5000 ms para 500000 ms. O multímetro indicou cerca de 2,2 A em rotação livre e 2,4 A durante a perfuração.

Trecho relevante do registro:

```text
[TESTE] Iniciando motor a 100.0%
[ESTADO] OFF -> RUNNING
[LIMIAR] t=3759 ms | media=473.7
[ALERTA SUSTENTADO] t=3959 ms | media=2180.8
[NORMAL] t=106929 ms
```

O primeiro cruzamento pode ter coincidido com o início da perfuração, mas não houve marcação temporal independente. O alerta sustentado veio 200 ms depois, conforme configurado, e o retorno abaixo do limiar ocorreu por volta de 106,9 s. Esse intervalo não prova sobrecarga mecânica contínua. A pequena variação indicada pelo multímetro, diante da grande variação de RAW, reforça que as grandezas não são diretamente proporcionais; também não se pode descartar a função de diagnóstico de falhas de R_IS.

### Referência sem carga a 100%

Para separar o efeito do *duty* daquele da perfuração, foi feito um ensaio controlado de 5 s, a 100% e sem carga mecânica relevante:

| Grandeza | Resultado |
|---|---:|
| Corrente da bateria | 2,23 A |
| RAW médio geral / em regime | 994,6 / 934,9 |
| RAW mínimo / máximo em regime | 855 / 1327 |
| Média móvel mínima / máxima em regime | 894,6 / 1576,9 |
| Leituras totais / em regime | 501 / 470 |
| Erros do ADC | 0 |

Na partida, o limiar foi cruzado aos 89 ms, com média de 1509,0 RAW; aos 299 ms, o alerta sustentado registrou 1644,7 RAW. O mínimo de 855 mostra que não houve leitura nula na janela de regime. A máxima média móvel após 300 ms pode ainda incluir amostras próximas da partida, pois a janela contém valores anteriores ao instante em que é avaliada.

O alerta apareceu mesmo sem carga porque 350 RAW fica muito abaixo do nível normal observado a 100%. Portanto, um único limiar RAW não distingue sobrecarga em toda a faixa de PWM.

### Resultado desta fase

Os testes mostraram que R_IS reage à carga, mas também varia fortemente com o *duty* e apresentou sequências nulas ainda sem explicação. A aquisição a cada 10 ms, a média de dez amostras, a persistência de 200 ms e o filtro RC de 13,1 ms ainda introduzem resposta temporal que pode ser excessiva para eventos rápidos. Esses tempos não devem ser somados como se representassem uma latência medida; a resposta total precisa de caracterização própria.

A máquina `OFF/RUNNING/FAULT`, o desligamento lógico e o bloqueio de religamento funcionaram com falhas simuladas. A entrada em `FAULT` comandada pelo ADC, porém, não foi ativada nem validada. R_IS, no estado atual, não demonstrou confiabilidade para ser a proteção primária, e a corrente de *stall* continua desconhecida.

### Decisão por um sensor externo

Foi decidida a compra de um módulo ACS712 de 30 A, considerando disponibilidade, prazo, custo e integração simples. A compra não significa que o sensor já tenha sido recebido, instalado ou validado.

| Característica nominal do ACS712-30A | Valor |
|---|---:|
| Princípio | Hall, bidirecional |
| Faixa | ±30 A |
| Alimentação | 5 V |
| Saída sem corrente | VCC/2, aproximadamente 2,5 V |
| Sensibilidade | 66 mV/A |
| Largura de banda do CI | Até 80 kHz |

O desempenho dependerá do módulo adquirido, inclusive bornes, trilhas, filtro e capacidade real de condução. A saída pode exceder a faixa do ADC do ESP32 e deverá ser condicionada antes da conexão. A faixa de ±30 A também precisará ser confrontada com a partida e com a corrente de travamento ainda desconhecida do motor definitivo.

Quando o módulo estiver disponível, a sequência prevista é conferir sua pinagem e alimentação, calibrar o *offset* sem corrente, adequar a saída ao ADC e instalá-lo em série com um condutor do motor. Depois, suas leituras serão comparadas com o multímetro e R_IS nas condições já ensaiadas; também serão avaliados o ruído sob PWM e a resposta temporal. Só então poderão ser definidos limites, integrado o disparo à máquina de estados e validado o desligamento em situações controladas. A proteção física deve permanecer independente do firmware.

## Estado consolidado em 19 de outubro

Além do acionamento e da caracterização inicial concluídos até 7 de outubro, esta fase entregou o filtro RC, a máquina de estados, o desligamento lógico com bloqueio, medições sob diferentes PWM e cargas e uma avaliação das limitações de R_IS.

Ainda precisam ser realizados:

- medição calibrada da corrente real do motor, inclusive partida e *stall*;
- investigação das sequências de RAW igual a zero;
- caracterização do tempo total de resposta da proteção;
- determinação de limites seguros para motor, ponte e alimentação;
- recebimento, inspeção, condicionamento e calibração do ACS712;
- integração do desligamento automático por corrente;
- ensaios térmicos e testes seguros de robustez sob carga.

## Arquivos de firmware associados

| Arquivo | Papel na evolução | Estado observado no repositório |
|---|---|---|
| [`src/01_acionamento_basico_bts7960.c`](src/01_acionamento_basico_bts7960.c) | Validar pinout, LEDC e acionamento a 100% | Não realiza leitura de corrente |
| [`src/02_captura_transitorio_ris.c`](src/02_captura_transitorio_ris.c) | Revelar as primeiras 500 amostras e resumir a janela completa por blocos | Registro intermediário; requer revisão antes de compilar |
| [`src/03_detector_pico_ris_otimizado.c`](src/03_detector_pico_ris_otimizado.c) | Detectar o máximo global sem armazenar todas as amostras | Implementação que melhor representa o procedimento final |

Os cabeçalhos dos arquivos registram ESP-IDF 6.0.2. Não há, junto deles, um projeto ESP-IDF completo, configuração de compilação ou logs brutos. Também não foi localizado em `src/` o firmware mais recente da máquina de estados e do filtro por média móvel. Assim, foi possível inspecionar estaticamente as três versões anteriores, mas não recompilar o firmware, reprocessar os ensaios nem conferir no código a implementação posterior a 7 de outubro.

## Revisões de interpretação aplicadas ao histórico

1. *Ground loop*, ESD e um possível surto comum foram mantidos como hipóteses, não como causas comprovadas das falhas.
2. O aquecimento próximo ao 74HC244 foi registrado como evidência de defeito da primeira ponte, sem atribuir conclusivamente a causa ao CI.
3. A sequência “12 V primeiro” foi substituída por lógica antes da potência, sem apresentá-la como proteção absoluta.
4. Os pinouts do ESP32-S3 e do ESP32 DevKit V1 foram separados.
5. Corrente em vazio e corrente de *stall* foram tratadas como grandezas diferentes; nenhuma corrente de travamento foi declarada.
6. As regressões de R_IS foram limitadas às faixas calibradas e não extrapoladas para os transitórios.
7. Os tempos dos picos foram identificados como estimativas, e não como *timestamps* individuais de hardware.

## Histórico de versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
|---|---|---|---|---|
| 1.0 | 05/10/2026 | Criação do diário com os primeiros ensaios, incidentes de hardware e configuração inicial do ESP32-S3. | Marcos Castilhos |  |
| 1.1 | 07/10/2026 | Inclusão dos ensaios com o ESP32 DevKit V1, medições de R_IS, integração com o ADC e capturas transitórias. | Marcos Castilhos |  |
| 1.2 | 07/10/2026 | Inclusão e organização das referências aos códigos-fonte usados nas diferentes etapas dos testes. | Marcos Castilhos |  |
| 2.0 | 07/10/2026 | Reorganização do conteúdo como narrativa experimental, preservando medições, cronologia, limitações e revisões técnicas. | Marcos Castilhos |  |
| 2.1 | 19/10/2026 | Inclusão do filtro RC, máquina de estados, ensaios sob carga, limitações de R_IS e decisão de adquirir o ACS712-30A. | Marcos Castilhos |  |
| 2.2 | 19/10/2026 | Adição de Vídeo de teste de carga | [Rodrigo Orlandi](https://gitlab.com/orlandirodrigo) |  |
