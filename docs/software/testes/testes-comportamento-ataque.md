## Testes do comportamento ATAQUE

O ATAQUE é o comportamento da estratégia (`embarcado/components/application/strategy.c`) que leva o robô para cima do oponente quando um dos três sensores de distância da frente (S1 frente, S2 frente-esquerda, S3 frente-direita) vê algo perto. Vale a menor das três leituras:

- abaixo de `ATTACK_RANGE_MM` (600 mm): avança com `ATTACK_SPEED` (70%);
- abaixo de `PUSH_RANGE_MM` (150 mm): potência máxima (100, 100) para empurrar;
- caso contrário, não assume o controle e deixa os outros comportamentos agirem.

Os valores são iniciais e ainda serão calibrados na arena.

### Primeira sessão

Foram realizados em 17/10/2026 testes unitários da função `ataque`, com o framework Unity, no projeto `embarcado/test_app`. O teste consistiu em montar entradas falsas de sensores, chamar `strategy_step()` e verificar o comando dos motores e o estado escolhido. Não há hardware envolvido: o firmware de testes roda no emulador QEMU do ESP32.

Para rodar:

```bash
cd embarcado/test_app
idf.py build qemu
```

Foram testados:

- Oponente no alcance
    - Frontal a 100 mm (colado): empurra com (100, 100), estado `ST_ATAQUE`
    - Frontal a 400 mm: avança com (`ATTACK_SPEED`, `ATTACK_SPEED`), estado `ST_ATAQUE`
- Limite do alcance
    - Frontal exatamente em `ATTACK_RANGE_MM`: o ATAQUE não assume
- Leituras que não devem ser tratadas como oponente
    - Sem alvo (`DISTANCE_SENSOR_NO_TARGET`): não assume
    - Leitura inválida (`valid = false`), com alvo a 100 mm: não assume
    - Leitura velha (201 ms antes de `now_ms`; o limite é 200 ms), com alvo a 100 mm: não assume
    - Sem dados de distância (`distance = NULL`): não assume

Nos casos com leitura inválida ou velha, o alvo fica a 100 mm de propósito: assim o teste só passa se o filtro da leitura funcionar. Nos casos em que o ATAQUE não assume, o teste verifica apenas que o estado não é `ST_ATAQUE`, porque outros comportamentos (como a BUSCA, que sempre assume) podem passar a responder quando forem implementados.

Entre os resultados:

- Os 8 testes do `test_app` passaram (`8 Tests 0 Failures 0 Ignored`), incluindo o teste do esqueleto da estratégia.
- Os testes rodaram com o ESP-IDF 6.0.0 (imagem Docker `espressif/idf:v6.0`); o projeto fixa a versão 6.0.2 no `dependencies.lock`.

Pendências:

- Teste "borda dianteira + oponente na frente → a FUGA vence": aguarda a implementação da FUGA.
- Calibração de `ATTACK_RANGE_MM`, `PUSH_RANGE_MM` e `ATTACK_SPEED` na arena, incluindo o que o sensor frontal enxerga fora do tablado.

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 18/10/2026 | Criação do documento | [Matheus Barros do Nascimento](https://gitlab.com/ninjahaiyai), [Pedro Cabeceira](https://gitlab.com/Kbceira_03) | |

### Segunda sessão

Em 28/10/2026, com a troca para 5 sensores de distância, o ATAQUE passou a considerar S1, S2 e S3 como frontais e a usar a menor leitura entre eles. Foram adicionados:

- Alvo só no S2 (frente-esquerda) a 400 mm: avança com (`ATTACK_SPEED`, `ATTACK_SPEED`), estado `ST_ATAQUE`
- Alvo só no S3 (frente-direita) a 400 mm: idem
- S1 a 400 mm e S3 a 100 mm: vale a menor, empurra com (100, 100)

Rodando no host (`sh embarcado/test_app/host/run_strategy_tests.sh <caminho da Unity>`), a suíte da estratégia terminou com `46 Tests 0 Failures 0 Ignored`.

### Terceira sessão

Em 13/11/2026, o teste "Frontal exatamente em `ATTACK_RANGE_MM`" voltou a falhar. Com o simulador, o alcance do ATAQUE passou de 600 mm para `DISTANCE_DETECT_MM` (1800 mm), o mesmo alcance que a BUSCA usa nos sensores laterais, mas o teste guardava uma cópia própria do valor antigo.

- `DISTANCE_DETECT_MM`, `PUSH_RANGE_MM` e `ATTACK_SPEED` passaram de `strategy.c` para `strategy.h`, como as constantes da FUGA, e os testes usam os mesmos valores do código.
- O teste do limite do alcance usa `DISTANCE_DETECT_MM`.

Rodando no host, a suíte terminou com `59 Tests 0 Failures 0 Ignored`.

Pendência: com 1800 mm, o sensor frontal alcança além do tablado (2,20 m); calibrar na arena o que ele enxerga fora dele.
