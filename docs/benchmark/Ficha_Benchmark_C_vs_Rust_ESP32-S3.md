# Ficha de Benchmark — C × Rust no ESP32-S3

## 1. Identificação

| Campo | Preenchimento |
|---|---|
| Projeto | Robô de sumô |
| Disciplina | Projeto Integrador em Engenharia |
| Equipe | Grupo 01 |
| Data | 22/09/2026 |
| Microcontrolador | ESP32 S3  |
| Revisão da ficha | 1.0 |

## 2. Objetivo

Comparar C e Rust para determinar qual linguagem é mais adequada ao software embarcado do robô de sumô baseado em ESP32-S3. A avaliação considera desempenho temporal, previsibilidade, uso de recursos, robustez, segurança, suporte aos periféricos e custo de desenvolvimento.

> **Pergunta de pesquisa:** Qual linguagem oferece a melhor adequação global aos requisitos do robô, e não apenas o menor tempo de execução em testes sintéticos?

## 3. Sistema avaliado

O firmware deverá representar, tanto quanto possível, o funcionamento real do robô:

1. selecionar o canal do multiplexador I²C;
2. ler os sensores de distância ToF;
3. ler os sensores infravermelhos de borda;
4. processar as entradas;
5. escolher uma ação;
6. atualizar direção e PWM das duas pontes H;
7. registrar telemetria fora do caminho crítico, quando aplicável.

### O que significa selecionar o canal do multiplexador I²C?

Sensores ToF iguais normalmente usam o mesmo endereço I²C. O multiplexador funciona como uma chave eletrônica: o ESP32 envia ao multiplexador um comando para conectar **apenas um canal** ao barramento e, em seguida, conversa com o ToF ligado àquele canal.

Exemplo para quatro sensores:

1. enviar ao multiplexador o comando “ativar canal 0”;
2. ler o ToF frontal;
3. ativar canal 1;
4. ler o ToF esquerdo;
5. ativar canal 2;
6. ler o ToF direito;
7. ativar canal 3;
8. ler o ToF traseiro.

O benchmark deve incluir a troca de canal porque ela faz parte do tempo real de uma varredura. Caso os sensores acabem ligados sem multiplexador ou tenham endereços diferentes configuráveis, esta etapa deve ser adaptada.

### 3.1 Componentes e interfaces

| Item | Modelo/quantidade | Interface | Observações |
|---|---|---|---|
| Microcontrolador | ESP32-S3:  | — |  |
| Sensores ToF |  | I²C |  |
| Multiplexador |  | I²C |  |
| Sensores de borda IR |  | GPIO/ADC |  |
| Pontes H | 2 × BTS7960 ou modelo final:  | GPIO/PWM |  |
| Motores | 12 V:  | — | Não incluir consumo dos motores no teste do MCU |
| Alimentação lógica |  | — |  |
| Instrumentação |  | — | Osciloscópio/analisador lógico/medidor |

## 4. Hipóteses

Preencher antes dos ensaios. Isso registra o que a equipe esperava encontrar **antes de conhecer os números**. Assim, depois de ver que uma linguagem ganhou determinado teste, a equipe não muda a hipótese, o peso ou o critério para favorecer a conclusão desejada. Uma hipótese não confirmada não representa fracasso: ela também produz conhecimento.

| ID | Hipótese | Resultado esperado | Confirmada? |
|---|---|---|---|
| H1 | O barramento I²C e o tempo interno dos ToF dominarão a latência de varredura. | Diferença pequena entre linguagens em B3/B4. |  |
| H2 | Ambas atenderão ao prazo do loop de controle. | Zero perda de deadline no cenário nominal. |  |
| H3 | Rust oferecerá mais garantias contra falhas de memória no código seguro. | Mais erros detectados em compilação. |  |
| H4 | C terá maior maturidade de drivers e integração com ESP-IDF. | Menor esforço de integração. |  |
| H5 |  |  |  |

## 5. Controle experimental

### 5.1 Condições obrigatoriamente equivalentes

| Parâmetro | C | Rust |
|---|---|---|
| Placa e revisão |  |  |
| Frequência da CPU |  |  |
| Frequência do barramento I²C |  |  |
| Quantidade/modelo dos sensores |  |  |
| Canal e configuração do PWM |  |  |
| Algoritmo de decisão |  |  |
| Entradas/dataset |  |  |
| Número de núcleos utilizado |  |  |
| Wi-Fi/Bluetooth | Desativado | Desativado |
| Logging durante medição | Desativado | Desativado |
| Build otimizado/release | Sim | Sim |
| Temperatura/tensão de alimentação |  |  |

### 5.2 Toolchains

| Campo | C | Rust |
|---|---|---|
| Framework/stack | ESP-IDF:  | `std` + ESP-IDF / `no_std` + HAL:  |
| Compilador e versão |  |  |
| SDK/HAL e versão |  |  |
| Perfil/flags de otimização |  |  |
| FreeRTOS e versão |  |  |
| Dependências relevantes |  |  |
| Código `unsafe` utilizado | N/A |  |

> A stack Rust deve ser definida antes dos testes. Comparar C + ESP-IDF com Rust `no_std` sem registrar essa diferença mistura o efeito da linguagem com o efeito dos frameworks.

### 5.3 Aquecimento, repetições e ordem

- Antes de registrar os resultados, executar o mesmo teste por **5 a 30 segundos** ou por **100 a 1.000 ciclos**, descartando essas amostras. Essa é a etapa de aquecimento: permite terminar inicializações, preencher caches e estabilizar o estado do sistema. Ela deve ser idêntica nas duas linguagens.
- Um **ciclo** é uma repetição completa da operação medida. Em B1, um ciclo é: selecionar os canais, ler todos os sensores, decidir e atualizar o PWM. Em B5, um ciclo é processar uma entrada e produzir uma decisão.
- Usar como alvo **10.000 ciclos** nos testes rápidos. Se cada ciclo for demorado, reduzir a quantidade e justificar; por exemplo, 1.000 ciclos ainda podem ser úteis. O importante é obter amostras suficientes e usar a mesma quantidade nas duas implementações.
- Fazer pelo menos **30 execuções independentes** quando viável.
- Alternar ou aleatorizar a ordem C/Rust para reduzir viés térmico e temporal.
- Usar as mesmas entradas, ligações e instrumentos.
- Registrar todos os resultados, inclusive falhas e valores discrepantes.
- Calcular média, mediana, desvio padrão, mínimo, máximo, P95 e P99.
- Não usar o Wokwi como fonte dos resultados finais de desempenho; usar a placa física.

## 6. Critérios de aceitação do robô

Definir antes da coleta sempre que houver requisito, regra da competição, datasheet ou cálculo físico que sustente o limite. Quando ainda não for possível definir um valor defensável, não inventar um número: marcar como **“meta exploratória”**, executar um ensaio piloto e justificar a meta posteriormente. O ensaio piloto não deve ser misturado aos resultados finais.

Fontes possíveis para estabelecer limites:

- regras da competição e dimensões do dojô;
- velocidade máxima medida ou estimada do robô;
- distância entre o sensor de borda e a extremidade física do robô;
- tempo de frenagem/inversão dos motores;
- frequência máxima de atualização especificada no datasheet do ToF;
- limites de memória da placa;
- requisito acordado pela equipe, identificado explicitamente como decisão de projeto.

Exemplo: se o robô percorre 1 m/s e dispõe de apenas 5 cm para reagir, o orçamento teórico total é `0,05 m ÷ 1 m/s = 0,05 s = 50 ms`. Esse valor ainda deve considerar o tempo mecânico do motor; portanto, o firmware precisa reagir em uma fração desses 50 ms.

| Requisito | Limite/meta | Justificativa |
|---|---:|---|
| Período do loop de controle |  µs/ms |  |
| Latência borda → comando de escape |  µs/ms |  |
| Deadlines perdidos | 0 ou  |  |
| Taxa máxima de erro I²C |  |  |
| Heap mínimo livre |  bytes |  |
| Tempo máximo de recuperação de sensor |  ms |  |
| Reinicializações no endurance | 0 |  |

**Deadline:** instante máximo permitido para concluir uma operação. Se o loop precisa terminar a cada 2 ms e uma execução leva 2,4 ms, ocorreu uma **deadline perdida**. Contem quantas vezes `tempo do ciclo > período máximo permitido`.

**Reinicialização no endurance:** reboot inesperado da ESP32 durante o teste prolongado, por exemplo por watchdog, crash, panic, brownout ou falha do firmware. Reiniciar manualmente ao começar ou terminar o teste não conta.

## 7. Instrumentação e método de medição

| Grandeza | Método preferencial | Método alternativo |
|---|---|---|
| Latência sensor → atuação | GPIO de marcação + analisador lógico/osciloscópio | Timer monotônico interno |
| Latência de ISR | Borda no GPIO de entrada e alternância na saída | Timer interno na ISR |
| Período/jitter do loop | GPIO alternado em cada ciclo | Timestamp por ciclo em buffer RAM |
| I²C | Analisador lógico + contadores no firmware | Contadores e timestamps internos |
| RAM/heap/stack | APIs do ESP-IDF/FreeRTOS | Map file e ferramentas da stack |
| Flash/seções | Ferramentas de tamanho do binário | Map file |
| Energia do MCU | Medidor em série na alimentação da lógica | Shunt + osciloscópio |

> Não imprimir por serial dentro da região temporizada. Armazenar amostras em RAM e exportá-las depois.

---

# 8. Ensaios

## B1 — Latência do loop completo

**Objetivo:** medir o ciclo real de percepção, decisão e atuação.

**Sequência:** multiplexador → ToFs → sensores IR → decisão → GPIO/PWM.

**Amostras:** ________ ciclos por execução × ________ execuções.

| Métrica | C | Rust | Diferença (%) |
|---|---:|---:|---:|
| Média (µs) |  |  |  |
| Mediana (µs) |  |  |  |
| Desvio padrão (µs) |  |  |  |
| P95 (µs) |  |  |  |
| P99 (µs) |  |  |  |
| Máximo (µs) |  |  |  |
| Loops/s |  |  |  |
| Deadlines perdidos |  |  |  |

**Conclusão de B1:**  

## B2 — Latência borda → comando de escape

**Objetivo:** medir a resposta ao evento de maior prioridade: evitar a saída do dojô.

**Método:** gerar uma transição elétrica conhecida na entrada IR e medir até a alteração efetiva do sinal de direção/PWM.

| Métrica | C | Rust | Limite do requisito |
|---|---:|---:|---:|
| Média (µs) |  |  |  |
| P99 (µs) |  |  |  |
| Máximo (µs) |  |  |  |
| Jitter máximo–mínimo (µs) |  |  |  |
| Eventos perdidos |  |  | 0 |

**Conclusão de B2:**  

## B3 — I²C e multiplexador

**Objetivo:** medir o custo e a confiabilidade do subsistema que contém os sensores ToF.

| Cenário | Métrica | C | Rust |
|---|---|---:|---:|
| Um ToF | Latência média (µs) |  |  |
| Um ToF | P99 (µs) |  |  |
| Varredura completa | Latência média (µs) |  |  |
| Varredura completa | P99 (µs) |  |  |
| Carga contínua | Varreduras/s |  |  |
| 100.000 leituras | Erros I²C |  |  |
| 100.000 leituras | Timeouts |  |  |

**Conclusão de B3:**  

## B4 — Frequência e confiabilidade do I²C

**Objetivo:** identificar a frequência mais rápida que permaneça confiável no conjunto físico real.

| Frequência | Linguagem | Varreduras/s | P99 (µs) | Erros/100 mil | Timeouts |
|---:|---|---:|---:|---:|---:|
| 100 kHz | C |  |  |  |  |
| 100 kHz | Rust |  |  |  |  |
| 400 kHz | C |  |  |  |  |
| 400 kHz | Rust |  |  |  |  |
| ______ kHz | C |  |  |  |  |
| ______ kHz | Rust |  |  |  |  |

**Frequência escolhida e justificativa:**  

## B5 — Algoritmo de decisão isolado

**Objetivo:** comparar o processamento sem o tempo dos periféricos.

**Dataset:** ________ estados fixos, versionados e idênticos.  
**Verificação:** hash/saída esperada idêntica nas duas implementações.

| Métrica | C | Rust | Diferença (%) |
|---|---:|---:|---:|
| Tempo total |  |  |  |
| Decisões/s |  |  |  |
| Média por decisão |  |  |  |
| P99 |  |  |  |
| Saídas corretas |  |  |  |

**Conclusão de B5:**  

## B6 — Atualização das pontes H

**Objetivo:** medir decisão → alteração efetiva de GPIO/PWM sem a influência mecânica dos motores.

**Sequência repetida:** frente → esquerda → direita → frente → ré → parar.

| Métrica | C | Rust |
|---|---:|---:|
| Média (µs) |  |  |
| P99 (µs) |  |  |
| Máximo (µs) |  |  |
| Comandos incorretos/perdidos |  |  |

**Conclusão de B6:**  

## B7 — Periodicidade, jitter e deadlines

**Frequência-alvo:** ________ Hz  
**Período ideal:** ________ ms

| Métrica | C | Rust |
|---|---:|---:|
| Período médio |  |  |
| Desvio padrão |  |  |
| P95 |  |  |
| P99 |  |  |
| Máximo |  |  |
| Jitter máximo–mínimo |  |  |
| Deadlines perdidos |  |  |

**Conclusão de B7:**  

## B8 — Memória RAM, heap e stack

**Condição:** boot → inicialização → 10 min de operação representativa.

| Métrica | C | Rust | Unidade |
|---|---:|---:|---|
| RAM estática |  |  | bytes |
| Heap livre após boot |  |  | bytes |
| Heap mínimo livre |  |  | bytes |
| Stack máxima da tarefa de controle |  |  | bytes |
| Stack máxima da tarefa de sensores |  |  | bytes |
| Stack total alocada |  |  | bytes |
| Variação do heap no ensaio |  |  | bytes |

**Conclusão de B8:**  

## B9 — Tamanho do firmware

| Seção | C | Rust | Diferença (%) |
|---|---:|---:|---:|
| `.text` |  |  |  |
| `.data` |  |  |  |
| `.bss` |  |  |  |
| Binário/firmware total |  |  |  |
| Flash utilizada |  |  |  |

**Conclusão de B9:**  

## B10 — Endurance

**Duração:** ________ min/h  
**Carga:** leitura completa + decisão + atualização PWM contínuas.

| Métrica | C | Rust |
|---|---:|---:|
| Ciclos executados |  |  |
| Erros I²C |  |  |
| Timeouts |  |  |
| Reinicializações |  |  |
| Crashes/panics |  |  |
| Heap inicial/final |  |  |
| Maior latência observada |  |  |
| Deadlines perdidos |  |  |

**Conclusão de B10:**  

## B11 — Falha e recuperação de sensor

**Procedimento:** durante a operação, desconectar um ToF ou bloquear um canal; depois reconectar. Repetir ________ vezes.

| Comportamento | C | Rust |
|---|---|---|
| Detectou a falha? |  |  |
| Tempo de detecção |  |  |
| Loop permaneceu responsivo? |  |  |
| Outros sensores continuaram? |  |  |
| Entrou em estado seguro? |  |  |
| Recuperou após reconexão? |  |  |
| Tempo de recuperação |  |  |

**Conclusão de B11:**  

## B12 — Segurança de memória

Executar somente em programas de teste separados. Não introduzir falhas deliberadas no firmware final.

| Caso defeituoso | C: compilação | C: execução | Rust seguro: compilação | Rust: execução/observação |
|---|---|---|---|---|
| Índice fora de array |  |  |  |  |
| Uso após liberação |  |  |  |  |
| Liberação dupla |  |  |  |  |
| Ponteiro/referência inválida |  |  |  |  |
| Data race entre tarefas |  |  |  |  |

**Quantidade de código Rust `unsafe` no firmware:** ________ linhas/blocos.  
**Justificativa de cada bloco `unsafe`:**  

**Conclusão de B12:**  

## B13 — Concorrência e FreeRTOS

**Tarefas:** aquisição ToF, aquisição IR, controle, motores e telemetria/debug.

| Métrica | C | Rust |
|---|---:|---:|
| Latência média do controle |  |  |
| P99 |  |  |
| Jitter |  |  |
| Deadlines perdidos |  |  |
| Stack total |  |  |
| Falhas de sincronização observadas |  |  |
| Mecanismo de sincronização |  |  |

**Conclusão de B13:**  

## B14 — Impacto do logging

| Nível | Linguagem | Latência média | P99 | Deadlines perdidos |
|---|---|---:|---:|---:|
| Desativado | C |  |  |  |
| Desativado | Rust |  |  |  |
| Mínimo | C |  |  |  |
| Mínimo | Rust |  |  |  |
| Intenso | C |  |  |  |
| Intenso | Rust |  |  |  |

**Regra arquitetural derivada:**  

## B15 — Consumo energético da lógica

Medir ESP32-S3 e circuito lógico sem os motores, ou separar claramente os domínios de alimentação.

| Cenário | Métrica | C | Rust |
|---|---|---:|---:|
| Ocioso | Corrente média |  |  |
| Loop completo | Corrente média |  |  |
| Loop completo | Corrente de pico |  |  |
| Ensaio de ______ s | Energia consumida |  |  |

**Conclusão de B15:**  

## B16 — Tempo e esforço de desenvolvimento

Registrar durante o trabalho, não estimar retrospectivamente.

| Métrica | C | Rust | Observação |
|---|---:|---:|---|
| Configuração do ambiente (h) |  |  |  |
| Implementação dos drivers (h) |  |  |  |
| Implementação do firmware (h) |  |  |  |
| Depuração (h) |  |  |  |
| Erros de compilação |  |  |  |
| Bugs em execução |  |  |  |
| Problemas de integração |  |  |  |
| Pessoas com experiência prévia |  |  |  |

> Interpretar os tempos considerando a experiência anterior da equipe. Curva de aprendizado não é uma propriedade isolada da linguagem, mas é um custo real do projeto atual.

**Conclusão de B16:**  

---

# 9. Avaliação qualitativa

Usar escala de 1 a 5 e preencher obrigatoriamente a evidência.

| Nota | Definição |
|---:|---|
| 1 | Inadequado; impede ou ameaça seriamente o requisito |
| 2 | Fraco; exige contornos importantes |
| 3 | Adequado; atende com limitações aceitáveis |
| 4 | Bom; atende de forma consistente |
| 5 | Excelente; atende plenamente e oferece vantagem clara |

| Critério | C | Rust | Evidência verificável |
|---|---:|---:|---|
| Drivers para ESP32-S3 |  |  |  |
| Suporte I²C |  |  |  |
| Driver do ToF escolhido |  |  |  |
| Suporte ao multiplexador |  |  |  |
| GPIO/interrupções |  |  |  |
| PWM/controle das pontes H |  |  |  |
| Integração FreeRTOS |  |  |  |
| Ferramentas de depuração |  |  |  |
| Documentação |  |  |  |
| Segurança de memória |  |  |  |
| Concorrência segura |  |  |  |
| Manutenibilidade |  |  |  |
| Curva de aprendizado da equipe |  |  |  |
| Comunidade/ecossistema |  |  |  |

# 10. Matriz de decisão

Os pesos devem ser aprovados **antes** da execução. Nota: 1 a 5.

| Critério | Peso | Nota C | C × peso | Nota Rust | Rust × peso | Evidência principal |
|---|---:|---:|---:|---:|---:|---|
| Latência sensor → atuação | 15% |  |  |  |  | B1/B2 |
| Determinismo/jitter | 15% |  |  |  |  | B7/B13 |
| Robustez e recuperação | 10% |  |  |  |  | B10/B11 |
| I²C + ToF | 10% |  |  |  |  | B3/B4 |
| Segurança de memória | 10% |  |  |  |  | B12 |
| Concorrência | 10% |  |  |  |  | B13 |
| Drivers/ecossistema | 10% |  |  |  |  | Seção 9 |
| RAM | 5% |  |  |  |  | B8 |
| Flash | 3% |  |  |  |  | B9 |
| Tooling/debugging | 5% |  |  |  |  | Seção 9 |
| Desenvolvimento/manutenção | 5% |  |  |  |  | B16 |
| Consumo energético | 2% |  |  |  |  | B15 |
| **Total** | **100%** | — |  | — |  |  |

## 10.1 Cálculo

Para pesos percentuais e notas de 1 a 5:

`S = Σ(pesoᵢ × notaᵢ)`

O peso deve ser convertido para decimal: 15% = 0,15. Por exemplo, nota 4 em um critério de 15% contribui `0,15 × 4 = 0,60` ponto. Somando todas as contribuições, o resultado final varia de 1 a 5.

**Pontuação C:** ________/5  
**Pontuação Rust:** ________/5

# 11. Validade e limitações

Marcar os itens atendidos:

- [ ] Mesma placa física ou placas comprovadamente equivalentes.
- [ ] Mesma frequência de CPU e configurações de energia.
- [ ] Mesmos periféricos e ligações.
- [ ] Builds otimizados.
- [ ] Código-fonte e configurações versionados.
- [ ] Dataset idêntico e resultados funcionais equivalentes.
- [ ] Ordem dos ensaios alternada/aleatorizada.
- [ ] Logs removidos da região crítica.
- [ ] Instrumento e resolução registrados.
- [ ] Dados brutos preservados.
- [ ] Valores discrepantes mantidos e discutidos.
- [ ] Experiência prévia da equipe declarada.
- [ ] Diferenças entre frameworks declaradas.

**Ameaças à validade identificadas:**

1.  
2.  
3.  

# 12. Síntese dos resultados

| Dimensão | Vencedor ou empate | Evidência | Relevância para o robô |
|---|---|---|---|
| Desempenho temporal |  |  |  |
| Previsibilidade |  |  |  |
| Recursos |  |  |  |
| Robustez |  |  |  |
| Segurança |  |  |  |
| Ecossistema |  |  |  |
| Desenvolvimento |  |  |  |

# 13. Conclusão

**Linguagem selecionada:**  

**Justificativa baseada nos requisitos e nas evidências:**

> 

**Compromissos aceitos pela equipe:**

> 

**Condições que poderiam alterar a decisão:**

> 

# 14. Anexos recomendados

- códigos-fonte das duas implementações;
- arquivos de configuração e versões das toolchains;
- dataset usado em B5 e respectivo hash;
- dados brutos em CSV;
- scripts de cálculo de percentis e gráficos;
- capturas do analisador lógico/osciloscópio;
- mapa de memória e relatório do tamanho dos binários;
- diário de desenvolvimento usado em B16;
- esquema elétrico da bancada de testes.

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 24/09/2026 | Adicionado ao pages, md criado por Marcos Castilhos | [Laís Cecília](https://gitlab.com/laisczt) | |