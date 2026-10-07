# Contratos de sensores e motores e preparação dos fakes

Este documento consolida os comportamentos de `motor_t`, `distance_sensor_t`
e `boundary_sensor_t` e especifica cenários para a futura etapa de testes.
A matriz abaixo é uma especificação: não representa testes implementados ou
executados nem validação em hardware.

## Regras comuns

- Usar os wrappers públicos `motor_set_speed`, `motor_stop`,
  `distance_sensor_read_mm` e `boundary_sensor_is_on_boundary`.
- As interfaces não possuem o estado: `ctx` pertence ao chamador/driver e
  precisa permanecer vivo e no mesmo endereço durante todo o uso. Copiar a
  interface compartilha esse estado; não cria outro sensor ou motor.
- Ponteiros de interface, contexto, callbacks e saídas devem ser válidos e
  não nulos. Essa é uma precondição; os wrappers não verificam `NULL`.
- As chamadas são síncronas e devem ocorrer em contexto de task, não em ISR.
  O chamador deve serializar chamadas à mesma instância e alterações no estado
  dos fakes. Não há locks nos wrappers ou nos fakes.
- Cada driver real deve documentar o limite de bloqueio das operações. Recursos
  compartilhados entre instâncias, como o multiplexador I2C, também exigem
  coordenação na implementação: selecionar o canal e acessar o sensor precisam
  fazer parte da mesma operação protegida contra acesso concorrente.
- `ESP_OK` indica sucesso. Nos sensores, qualquer erro mantém o valor da saída
  anterior; o chamador deve conferir o retorno antes de usar a leitura.

## Significado dos resultados

| Operação | Sucesso | Erro |
| --- | --- | --- |
| Distância | Milímetros de `0` a `65534`, ou `DISTANCE_SENSOR_NO_TARGET` (`UINT16_MAX`) para ausência de alvo identificada pelo driver. A faixa física depende do sensor. | Retorna o erro e preserva a saída. Timeout, falha de barramento e amostra inválida não devem ser convertidos automaticamente em ausência de alvo. |
| Borda | `true` sobre a borda, `false` fora dela. | Retorna o erro e preserva a saída; falha não equivale a `false`. |
| Velocidade | Aceita cada lado entre `-100` e `100`, inclusive. Negativo é ré; ambos em zero comandam parada. | Fora da faixa, retorna `ESP_ERR_INVALID_ARG` antes de atuar e preserva o comando anterior. Essa validação precede falhas operacionais. |
| Parada | Aceita o comando de parada para ambos os lados, mesmo se já estiverem parados. | Retorna o erro; não se pode assumir que o motor parou. |

No motor real, `ESP_OK` confirma aceitação do comando, não velocidade medida
ou imobilidade física. O driver deve documentar frenagem/roda livre. Uma falha
operacional pode ocorrer após atuação parcial; preservar o estado do fake em
caso de erro não garante esse comportamento no hardware.

## Configuração e observação dos fakes

Os arquivos continuam usando o prefixo `mock_` por compatibilidade. São
implementações falsas com estado configurável e contadores de chamadas.

| Fake | Estado inicial após `create` | Como configurar/observar |
| --- | --- | --- |
| Distância | Sem alvo, `read_calls = 0`, `error = ESP_OK`. | Alterar `distance_mm` para configurar a próxima leitura e as seguintes. |
| Borda | Fora da borda, `read_calls = 0`, `error = ESP_OK`. | Alterar `on_boundary` para configurar a próxima leitura e as seguintes. |
| Motor | `left = right = 0`, `stopped = true`, contadores zerados, `error = ESP_OK`. | Ler `left`, `right` e `stopped` após comandos. Usar a interface para comandar velocidades; esses campos registram o último comando aceito. |

- Definir `error` como um código diferente de `ESP_OK` injeta uma falha
  persistente. Restaurar `ESP_OK` permite que as operações voltem a funcionar.
  Uma velocidade inválida continua retornando `ESP_ERR_INVALID_ARG`, mesmo
  com erro injetado.
- Cada chamada com as precondições satisfeitas incrementa seu contador uma
  vez, inclusive se resultar em erro ou velocidade inválida. Os contadores
  `uint32_t` voltam a zero após `UINT32_MAX`; não são contadores ilimitados.
- Leituras não consomem o valor configurado. Nos sensores não há espera;
  no motor não há espera deliberada, mas o logging segue a configuração do
  projeto.
- Falhas de leitura preservam a variável de saída. Falhas de comando no motor
  falso preservam `left`, `right` e `stopped`, mas incrementam o contador.
- `stopped` representa ambos os comandos em zero, independentemente de terem
  vindo de `stop()` ou de `set_speed(0, 0)`. Não simula inércia ou frenagem.
- `create` não aloca memória e exige um ponteiro válido para o estado do fake.
  Chamá-lo novamente reinicia todo esse estado; interfaces antigas que apontam
  para o mesmo fake passam a observar o estado reiniciado. Não reinicializar
  enquanto houver uma operação em andamento.

## Matriz de comportamentos para os futuros testes

Cada cenário deve começar com estados conhecidos. Salvo indicação contrária,
usar instâncias recém-criadas e `error = ESP_OK`. Conferir tanto o retorno
quanto as saídas, o estado e os contadores relevantes.

| ID | Cenário | Resultado esperado |
| --- | --- | --- |
| D01 | Criar e ler sensor de distância. | `ESP_OK`, sem alvo, `read_calls = 1`. |
| D02 | Configurar distância em `0`, `250` e `65534`, em cenários separados. | Cada leitura retorna exatamente o valor configurado; zero não significa falha. |
| D03 | Configurar `DISTANCE_SENSOR_NO_TARGET`. | `ESP_OK` e sentinela; não é erro. |
| D04 | Configurar distância `250`, saída inicial `777` e `error = ESP_ERR_TIMEOUT`; ler duas vezes. | Ambos os retornos são timeout, saída permanece `777`, contador chega a `2`. |
| D05 | Após D04, restaurar `error = ESP_OK` e ler. | Retorna `250`, contador chega a `3`; erro não consumiu nem apagou a configuração. |
| B01 | Criar e ler sensor de borda. | `ESP_OK`, saída `false`, `read_calls = 1`. |
| B02 | Configurar `true` e depois `false`, lendo após cada alteração. | Saída acompanha a configuração; contador incrementa em cada leitura. |
| B03 | Injetar erro com saída inicial diferente do valor configurado; repetir para os dois valores booleanos. | Retorna o erro, preserva a saída e incrementa o contador. |
| B04 | Restaurar `ESP_OK` após erro de borda e ler novamente. | Retorna o valor configurado normalmente. |
| M01 | Criar motor. | Velocidades zero, `stopped = true` e ambos os contadores zero. |
| M02 | Comandar `(-100, 100)` e `(100, -100)`. | Ambos são aceitos; velocidades registradas exatamente e `stopped = false`. |
| M03 | Comandar `(0, 60)` e `(-60, 0)`. | Comandos aceitos, `stopped = false`; um lado parado não significa ambos parados. |
| M04 | Após movimento, comandar `(0, 0)`. | `ESP_OK`, velocidades zero e `stopped = true`; incrementa apenas `set_speed_calls`. |
| M05 | Após comando válido, tentar `(-101, 0)`, `(101, 0)`, `(0, -101)` e `(0, 101)`. | Cada tentativa retorna `ESP_ERR_INVALID_ARG`, preserva todo o estado do comando anterior e incrementa `set_speed_calls`. |
| M06 | Repetir velocidade inválida com `error = ESP_FAIL`. | `ESP_ERR_INVALID_ARG` tem prioridade; estado preservado. |
| M07 | Após movimento, injetar `ESP_FAIL` e tentar velocidade válida e parada. | Cada operação retorna `ESP_FAIL`, mantém velocidades e `stopped` anteriores, e incrementa seu contador. |
| M08 | Restaurar `ESP_OK` após M07 e parar duas vezes. | Ambas as chamadas retornam sucesso; velocidades zero, `stopped = true`, dois novos incrementos em `stop_calls`. |
| G01 | Criar duas instâncias com estados separados de cada tipo; alterar/comandar somente uma. | Configurações, erros, estados e contadores da outra instância não mudam. |
| G02 | Copiar uma interface mantendo o mesmo `ctx`; chamar por ambas as cópias. | Ambas acessam o mesmo estado e compartilham contadores. |
| G03 | Modificar um fake e chamar `create` novamente no mesmo estado. | Volta aos valores iniciais, inclusive erros e contadores; interfaces que o referenciam observam a reinicialização. |

Ponteiros nulos e uso concorrente sem sincronização violam as precondições:
não há retorno de erro definido para esses casos nesta versão do contrato.

## Integrações pendentes com outras frentes

Estas tarefas ainda não estão implementadas por esta consolidação:

1. **Aplicação/arquitetura:** receber as interfaces por uma configuração de
   dependências e escolher fakes ou drivers no ponto de montagem da aplicação.
2. **Aplicação/board:** separar a demonstração de `application_start()` e permitir
   inicialização com fakes sem configurar I2C. Atualmente, `application_init()`
   chama `board_init()` mesmo ao usar fakes.
3. **Driver VL53L1X:** fornecer um adaptador para `distance_sensor_t`, preservando
   os erros de leitura e a distinção entre ausência de alvo e amostra inválida.
   A função atual `sensor_distancia_ler_filtrado()` agrega falhas em
   `SENSOR_DISTANCIA_SEM_LEITURA`; converter esse número para `uint16_t` não
   implementa o contrato. É necessário preservar o motivo da falha no caminho
   de leitura antes de expor a interface.
4. **Drivers/FreeRTOS:** definir limites de bloqueio e coordenar o uso do
   multiplexador entre sensores/tasks, cobrindo seleção do canal e acesso ao
   sensor na mesma região protegida.

Os fakes permitem preparar cenários funcionais, mas não validam temporização,
concorrência, comportamento elétrico ou resposta física dos atuadores.
