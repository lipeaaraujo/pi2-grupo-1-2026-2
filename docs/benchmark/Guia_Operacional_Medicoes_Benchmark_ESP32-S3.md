# Guia operacional de medições — Benchmark C × Rust no ESP32-S3

## 1. Finalidade

Este guia explica como executar as medições da ficha `Ficha_Benchmark_C_vs_Rust_ESP32-S3.md` com os recursos disponíveis pela equipe:

- ESP32-S3;
- computador com monitor serial;
- leitor/conversor UART;
- multímetros;
- opcionalmente, analisador lógico ou osciloscópio emprestado.

O plano foi dividido em dois níveis:

- **Plano mínimo:** executável somente com ESP32-S3, UART e multímetro;
- **Plano ideal:** usa analisador lógico ou osciloscópio para validar tempos elétricos reais.

> Um multímetro não mede latências de microssegundos ou jitter. Ele é útil para tensão, corrente média e verificações estáticas. As medições temporais mínimas deverão ser feitas pelo temporizador interno da ESP32 e exportadas pela UART depois do teste.

## 2. Antes de começar

### 2.1 Verificar o adaptador UART

Confirmar se o dispositivo chamado pela equipe de “UART RS232” fornece níveis lógicos de **3,3 V TTL** ou níveis RS-232 verdadeiros.

- UART da ESP32-S3: níveis lógicos de 3,3 V.
- RS-232 verdadeiro: usa tensões positivas e negativas e **não deve ser conectado diretamente** à ESP32.
- Se for RS-232 verdadeiro, usar um conversor de nível, como MAX3232.

Ligações típicas para adaptador USB–TTL 3,3 V:

| Adaptador | ESP32-S3 |
|---|---|
| GND | GND |
| TX | RX |
| RX | TX |

Não ligar o pino de 5 V do adaptador ao GPIO da ESP32.

### 2.2 Fixar as condições

Registrar:

| Item | Valor |
|---|---|
| Placa/revisão |  |
| Fonte e tensão |  |
| Frequência da CPU |  |
| Frequência I²C |  |
| Quantidade/modelo dos ToF |  |
| Multiplexador |  |
| Versão do firmware C |  |
| Versão do firmware Rust |  |
| Otimização de compilação |  |

### 2.3 Usar a mesma lógica

As implementações devem:

- receber as mesmas entradas;
- usar os mesmos tipos numéricos quando possível;
- tomar as mesmas decisões;
- controlar os mesmos pinos;
- usar as mesmas frequências e timeouts;
- produzir um checksum ou contagem final idêntica.

## 3. Como coletar tempo sem instrumento externo

### 3.1 Estrutura da medição

Usar um relógio monotônico de microssegundos da plataforma:

```text
aquecer o sistema
desativar impressão dentro do teste

para cada ciclo:
    inicio = tempo_em_microssegundos()
    executar_operacao_medida()
    fim = tempo_em_microssegundos()
    amostras[i] = fim - inicio

depois do último ciclo:
    enviar amostras ou estatísticas pela UART
```

No ESP-IDF, uma opção comum é `esp_timer_get_time()`. Em Rust com integração ESP-IDF, usar a mesma base de tempo ou equivalente documentado.

### 3.2 Não contaminar a medição

Não executar `printf`, `println!`, gravação em flash ou transmissão UART entre `inicio` e `fim`. Essas operações podem ser muito mais lentas que o código avaliado.

Opções de armazenamento:

1. armazenar as durações em um vetor na RAM;
2. manter apenas contadores, soma, mínimo, máximo e histograma;
3. enviar os dados em blocos somente depois do ensaio.

Se 10.000 amostras de 32 bits forem armazenadas, o vetor ocupa cerca de 40.000 bytes. Caso seja muita RAM, usar lotes de 1.000 amostras ou histogramas.

### 3.3 Resolução e sobrecarga do temporizador

Medir o custo de duas leituras consecutivas do relógio:

```text
inicio = tempo_em_microssegundos()
fim = tempo_em_microssegundos()
overhead = fim - inicio
```

Repetir muitas vezes e registrar o valor típico. Para operações muito rápidas, medir um bloco de 100 ou 1.000 execuções e dividir pelo número de execuções. Não subtrair cegamente um único valor instável.

## 4. Aquecimento

O aquecimento não significa aquecer fisicamente a placa com uma fonte de calor. Significa executar o firmware antes de começar a salvar os resultados.

Procedimento sugerido:

1. ligar ou reiniciar a placa;
2. inicializar I²C, sensores, tarefas e PWM;
3. aguardar 2 segundos;
4. executar 500 ciclos completos sem registrar;
5. zerar contadores e buffers;
6. iniciar a coleta oficial.

Usar exatamente o mesmo procedimento em C e Rust. Se 500 ciclos demorarem demais, usar 10 segundos de execução e registrar essa escolha.

## 5. O que significa 10.000 ciclos

Um ciclo depende do ensaio:

| Ensaio | Um ciclo significa |
|---|---|
| B1 | Ler todos os sensores, decidir e atualizar PWM |
| B2 | Receber evento de borda e emitir comando de escape |
| B3 | Selecionar canal e ler um ToF, ou varrer todos conforme o cenário |
| B5 | Processar um estado do dataset e produzir uma decisão |
| B6 | Aplicar um comando às saídas da ponte H |
| B7 | Uma execução periódica completa do loop |

Dez mil ciclos geram uma distribuição razoável para observar eventos raros, como atrasos ocasionais. Não é número mágico. Se um ciclo ToF durar 20 ms, 10.000 ciclos levariam cerca de 200 segundos; isso ainda pode ser aceitável. Se ficar inviável, usar ao menos 1.000 e justificar.

## 6. Plano mínimo por ensaio

### B1 — Loop completo

**Equipamento:** ESP32-S3 + UART.

1. Criar função única para a sequência completa.
2. Aquecer por 500 ciclos.
3. Medir início/fim com temporizador interno.
4. Guardar 1.000 a 10.000 durações.
5. Exportar CSV pela UART após o teste.
6. Calcular média, mediana, P95, P99, máximo e deadlines perdidos.

Formato sugerido:

```csv
linguagem,execucao,ciclo,duracao_us,deadline_perdida
C,1,1,1830,0
C,1,2,2015,1
```

### B2 — Borda para escape

**Sem instrumento externo:** medir no software entre a detecção da entrada e a chamada que atualiza GPIO/PWM. Isso mede **latência de software**, não confirma o instante elétrico exato.

1. Usar outro GPIO ou um botão para simular o sensor de borda.
2. Detectar por interrupção ou pela estratégia real do projeto.
3. Registrar timestamp ao detectar.
4. Registrar timestamp imediatamente após atualizar a saída.
5. Repetir pelo menos 1.000 vezes.

**Com analisador/osciloscópio:** observar simultaneamente o GPIO de entrada e um GPIO marcador alterado junto ao PWM. Essa é a medição preferível.

### B3/B4 — I²C e multiplexador

**Equipamento mínimo:** ESP32-S3 + UART.

Para cada leitura:

1. iniciar o cronômetro;
2. enviar ao multiplexador a seleção do canal;
3. solicitar/obter a medida do ToF;
4. parar o cronômetro;
5. incrementar contadores de sucesso, timeout e erro.

Repetir separadamente em 100 kHz e 400 kHz. Não aumentar além do suportado pelos datasheets e pela montagem.

> Selecionar canal significa escrever no registrador do multiplexador qual saída I²C ficará conectada. Em um TCA9548A, por exemplo, cada bit corresponde a um canal. O comando exato depende do modelo usado.

### B5 — Algoritmo isolado

**Equipamento:** somente ESP32-S3 + UART.

1. Criar um dataset fixo de entradas.
2. Carregar o mesmo dataset nos dois firmwares.
3. Executar o dataset repetidamente até atingir pelo menos 100.000 decisões.
4. Cronometrar blocos inteiros, evitando medir decisões individuais muito curtas.
5. Calcular e imprimir um checksum das decisões para provar equivalência.

### B6 — Atualização das pontes H

**Sem instrumento:** medir o tempo gasto pelas chamadas de software que atualizam os registradores/pinos. Não ligar os motores durante esse teste.

**Com analisador/osciloscópio:** usar GPIO marcador antes da chamada e observar a saída PWM. Assim é possível medir a latência real até o pino.

Multímetro serve apenas para confirmar níveis estáticos e tensão média aproximada do PWM; não serve para medir a troca rápida entre comandos.

### B7 — Jitter e deadlines

Se a meta for 500 Hz, cada ciclo tem prazo de:

`1 ÷ 500 Hz = 0,002 s = 2 ms`

Para cada início de loop, salvar o timestamp. Depois calcular o intervalo entre inícios consecutivos.

- esperado: próximo de 2.000 µs;
- deadline perdida: ciclo que ultrapassa o período estabelecido;
- exemplo: duração de 2.250 µs para deadline de 2.000 µs = uma perda.

Também registrar quantos períodos inteiros ficaram atrasados, caso uma execução seja muito longa.

### B8 — RAM, heap e stack

**Equipamento:** UART.

Registrar no boot, após inicialização e após 10 minutos:

- heap livre;
- menor heap livre já observado;
- high-water mark da stack de cada tarefa;
- RAM estática a partir do relatório de compilação/map file.

Não usar a memória total anunciada pela placa como resultado do firmware. O que interessa é quanto o programa usa e qual margem permanece.

### B9 — Tamanho do firmware

Não exige instrumento. Usar o relatório de compilação das toolchains e registrar `.text`, `.data`, `.bss` e tamanho final. Garantir builds equivalentes, ambos em release.

### B10 — Endurance

**Equipamento:** UART; multímetro opcional.

1. Criar um contador de boot mantido em memória não volátil ou imprimir a causa do reset no boot.
2. Executar o firmware completo por 30 a 60 minutos inicialmente.
3. Emitir uma linha de status fora do loop crítico a cada 5 ou 10 segundos.
4. Registrar ciclos, erros I²C, timeouts, heap mínimo e causa de reset.

Uma **reinicialização no endurance** é quando a ESP32 reinicia sozinha durante o ensaio. Possíveis causas: watchdog, crash, panic, brownout ou erro do firmware. Queda intencional de energia não conta, mas deve ser anotada se ocorrer acidentalmente.

### B11 — Falha de sensor

Evitar desconectar fios energizados se isso puder causar curto. A forma mais segura é:

1. desabilitar um canal pelo multiplexador; ou
2. simular no driver um timeout/erro controlado.

Depois, quando a montagem estiver segura, testar uma desconexão física planejada. Medir tempo de detecção e recuperação pelo temporizador interno e exportar pela UART.

### B12 — Segurança de memória

Não requer instrumento. Compilar pequenos programas deliberadamente defeituosos separados do firmware. Registrar:

- se compilou;
- mensagem do compilador;
- comportamento em execução;
- necessidade de `unsafe` em Rust;
- possibilidade de comportamento indefinido.

### B13 — Concorrência

Executar as tarefas reais e aplicar o mesmo método de B1/B7. Adicionar contadores para:

- falha ao obter mutex/semaforo;
- fila cheia;
- timeout;
- dados descartados;
- deadline perdida.

### B14 — Logging

Repetir B1 três vezes:

1. logging desativado;
2. uma mensagem de status a cada segundo;
3. logging intenso.

O logging intenso serve para demonstrar o impacto, não como configuração recomendada.

### B15 — Consumo

Um multímetro pode medir corrente média, mas exige ligação correta.

1. separar, se possível, alimentação da lógica e dos motores;
2. colocar o multímetro em **corrente DC** e conectar **em série** com a alimentação da lógica;
3. começar pela maior escala/entrada de corrente do multímetro;
4. nunca colocar o multímetro configurado para corrente diretamente em paralelo com a fonte;
5. medir ocioso e executando o loop completo;
6. repetir e calcular a média.

Limitações: o multímetro comum não captura picos rápidos. Relatar o resultado como corrente média aproximada. Para comparar energia durante um período fixo, pode-se aproximar:

`energia (J) ≈ tensão média (V) × corrente média (A) × tempo (s)`

### B16 — Esforço de desenvolvimento

Cada participante registra diariamente:

| Data | Linguagem | Atividade | Início | Fim | Tempo útil | Bloqueio/erro |
|---|---|---|---|---|---|---|
|  |  |  |  |  |  |  |

Não reconstruir essas horas de memória no fim do projeto.

## 7. Como definir metas antes dos resultados

Há três classes de meta:

### 7.1 Meta derivada de requisito físico

Se a distância útil até a borda for `d` e a velocidade for `v`, o tempo máximo teórico antes de cruzar a distância é:

`tempo = distância ÷ velocidade`

Exemplo: `0,05 m ÷ 1 m/s = 50 ms`.

O tempo disponível ao software será menor porque motor, ponte H e mecânica também demoram a reagir. Medir depois o tempo mecânico do protótipo e aplicar margem de segurança.

### 7.2 Meta derivada do componente

Usar datasheets para:

- frequência máxima e período de medição do ToF;
- frequência I²C suportada;
- limites de corrente/tensão;
- memória disponível;
- frequência admissível de PWM.

### 7.3 Meta exploratória

Quando ainda não existe requisito ou protótipo mecânico:

1. declarar que a meta ainda é exploratória;
2. fazer um piloto separado;
3. definir uma meta provisória e justificá-la;
4. congelar a meta;
5. somente então executar a comparação oficial C × Rust.

Não escolher como limite “o resultado da linguagem vencedora”.

## 8. Plano mínimo recomendado para a equipe

Nem todos os 16 ensaios precisam ter o mesmo peso. Com os recursos atuais, priorizar:

| Prioridade | Ensaio | Instrumentação mínima |
|---:|---|---|
| 1 | B1 — loop completo | Timer interno + UART |
| 1 | B3/B4 — I²C/ToF | Timer interno + UART |
| 1 | B7 — jitter/deadlines | Timer interno + UART |
| 1 | B8/B9 — memória e firmware | Relatórios de software |
| 1 | B10/B11 — robustez | UART |
| 1 | B16 — desenvolvimento | Diário da equipe |
| 2 | B2/B6 — latência de GPIO/PWM | Timer interno; validar com instrumento se obtido |
| 2 | B12/B13 — segurança/concorrência | Compilador + UART |
| 3 | B15 — consumo | Multímetro em série |

Se conseguirem analisador lógico ou osciloscópio por pouco tempo, reservem-no principalmente para **B2, B6 e validação de B7**. Os demais testes podem ser defendidos com temporização interna, desde que suas limitações sejam declaradas.

## 9. Checklist de uma execução

- [ ] Firmware e commit registrados.
- [ ] Build release/otimizado.
- [ ] Configuração de CPU e I²C confirmada.
- [ ] UART funcionando sem imprimir no trecho cronometrado.
- [ ] Sensores inicializados.
- [ ] Aquecimento concluído.
- [ ] Contadores zerados depois do aquecimento.
- [ ] Quantidade de ciclos definida.
- [ ] Arquivo de saída identificado com linguagem e execução.
- [ ] Erros e resets mantidos no registro.
- [ ] Mesmo procedimento repetido na outra linguagem.

## 10. Registro de limitações

Texto-base para o relatório:

> As medições temporais foram realizadas prioritariamente com o temporizador monotônico interno do ESP32-S3 e os resultados foram transmitidos por UART somente após as regiões cronometradas. Esse método mede a duração observada pelo software e pode não capturar integralmente atrasos elétricos entre a escrita em registradores e a alteração física dos pinos. Quando disponível, um analisador lógico ou osciloscópio foi utilizado para validar as medições de entrada/saída. O multímetro foi empregado apenas em medidas estáticas e de corrente média, pois sua largura de banda não permite caracterizar latências, jitter ou picos rápidos.

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 24/09/2026 | Adicionado ao pages, md criado por Marcos Castilhos | [Laís Cecília](https://gitlab.com/laisczt) | |