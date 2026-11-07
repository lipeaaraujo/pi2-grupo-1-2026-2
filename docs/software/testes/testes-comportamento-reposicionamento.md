## Testes do comportamento REPOSICIONA

O REPOSICIONA é o comportamento da estratégia (`embarcado/components/application/strategy.c`) que reage quando o robô está sendo empurrado de lado. Ele usa os dois sensores de distância laterais (esquerda e direita):

- lateral até `REPOSICIONA_EMPURRADO_MM` (50 mm, inclusive): gira no lugar para o lado do inimigo com `REPOSICIONA_GIRO_SPEED` (60%), contra o empurrão. Inimigo à esquerda: (-60, 60); à direita: (60, -60);
- os dois lados colados: gira para o mais próximo; empate gira à direita, como a BUSCA;
- caso contrário, não assume o controle.

Quando o giro coloca o inimigo na frente, o ATAQUE, que tem prioridade maior, assume e empurra. Acima de 50 mm, quem orienta pelo sensor lateral continua sendo a BUSCA. As constantes ficam em `strategy.h` para facilitar a calibração na arena.

A prioridade dos comportamentos é FUGA → ATAQUE → REPOSICIONA → BUSCA.

### Primeira sessão

Foram realizados em 07/11/2026 testes unitários da função `reposiciona`, com o framework Unity, em `embarcado/test_app/main/test_strategy.c`. O teste consistiu em montar entradas falsas de sensores, chamar `strategy_step()` e verificar o comando dos motores e o estado escolhido. Não há hardware envolvido.

Para rodar no host:

```bash
sh embarcado/test_app/host/run_strategy_tests.sh <caminho da Unity>
```

Foram testados:

- Robô empurrado de lado
    - Esquerda a 20 mm: gira para a esquerda (-60, 60), estado `ST_REPOSICIONA`
    - Direita a 20 mm: gira para a direita (60, -60), estado `ST_REPOSICIONA`
- Limite
    - Lateral exatamente em `REPOSICIONA_EMPURRADO_MM`: assume
    - Os dois lados a `REPOSICIONA_EMPURRADO_MM + 1`: não assume; a BUSCA assume
- Os dois lados colados
    - 20 mm e 40 mm: gira para o mais próximo (testado nos dois sentidos)
    - 30 mm nos dois lados: gira para a direita
- Fim do empurrão
    - Inimigo sai da lateral no passo seguinte: o REPOSICIONA solta
- Leituras que não devem ser tratadas como empurrão
    - Leitura inválida (`valid = false`), com alvo a 20 mm: não assume
    - Lado esquerdo inválido a 20 mm e direito válido a 40 mm: vale o direito
    - Leitura velha (201 ms antes de `now_ms`; o limite é 200 ms), com alvo a 20 mm: não assume
    - Sem dados de distância (`distance = NULL`): não assume
- Prioridade
    - Inimigo colado na lateral e outro alvo na frente a 100 mm: o ATAQUE vence
    - Inimigo colado na lateral com borda vista: a FUGA vence

Entre os resultados:

- Rodando no host com `gcc` 14 (imagem Docker `gcc:14`) e Unity v2.6.0, a suíte terminou com `56 Tests 0 Failures 0 Ignored` (estratégia e busca).
- Com a direção do giro invertida de propósito, os testes de direção do REPOSICIONA falharam, como esperado.

Pendências:

- Rodar o `test_app` completo no QEMU (`idf.py build qemu`); nesta sessão só rodou a suíte de host.
- Calibrar `REPOSICIONA_EMPURRADO_MM` e `REPOSICIONA_GIRO_SPEED` na arena, com o robô montado.

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 07/11/2026 | Criação do documento | [Matheus Barros do Nascimento](https://gitlab.com/ninjahaiyai) | |
