# Testes do reposicionamento

Os testes automatizados do reposicionamento estão em [`embarcado/test_app/main/test_strategy.c`](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/a493976/embarcado/test_app/main/test_strategy.c). Eles usam Unity e executam `strategy_step()` no QEMU para ESP32, com leituras de sensores fornecidas pelo próprio teste. A implementação exercitada está em [`embarcado/components/application/strategy.c`](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/a493976/embarcado/components/application/strategy.c).

## Comportamento verificado

Uma leitura lateral válida e com até 200 ms de idade aciona o reposicionamento quando indica distância menor que 500 mm. O robô gira para o lado mais próximo, com velocidades `(-50, 50)` para a esquerda ou `(50, -50)` para a direita. Em caso de empate, gira para a direita. Sem alvo lateral elegível, o comando é `(0, 0)` e o estado é `ST_PARADO`. Esses valores são iniciais e ainda precisam de calibração no robô.

| Teste em `test_strategy.c` | Cenário e resultado esperado |
| --- | --- |
| `test_skeleton_stays_stopped` | Sem alvo, motores parados e estado `ST_PARADO`. |
| `test_left_target_turns_left` | Alvo à esquerda a 300 mm: `(-50, 50)` e `ST_REPOSICIONA`. |
| `test_right_target_turns_right` | Alvo à direita a 300 mm: `(50, -50)` e `ST_REPOSICIONA`. |
| `test_two_targets_turns_to_nearest` | Alvos a 200 mm à esquerda e 400 mm à direita: giro à esquerda. |
| `test_two_targets_turns_right_when_right_is_nearer` | Alvos a 400 mm à esquerda e 200 mm à direita: giro à direita. |
| `test_equal_side_distances_turn_right` | Dois alvos a 300 mm: desempate com giro à direita. |
| `test_target_just_inside_range_triggers` | Alvo a 499 mm: reposicionamento acionado. |
| `test_targets_at_or_beyond_range_do_not_trigger` | Leituras a 500 mm e 600 mm: motores parados. |
| `test_invalid_or_old_side_reading_is_ignored` | Leitura lateral inválida ou com 201 ms de idade: motores parados. |
| `test_valid_side_wins_when_other_side_is_invalid` | Leitura esquerda inválida e alvo válido à direita: giro à direita. |
| `test_reading_at_max_age_is_accepted` | Leitura com exatamente 200 ms de idade: reposicionamento acionado. |
| `test_repositioning_stops_when_target_disappears` | Após um giro, o alvo desaparece: motores param e estado volta a `ST_PARADO`. |
| `test_absent_distance_data_does_not_reposition` | Sem pacote de leituras de distância: motores parados. |

## Como executar

Com o ESP-IDF 6.0 e o QEMU disponíveis:

```bash
cd embarcado/test_app
idf.py build qemu
```

Também é possível executar pela imagem Docker usada na validação. A partir da raiz do repositório:

```bash
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
  -v "$PWD":/work -w /work/embarcado/test_app \
  espressif/idf:v6.0 bash -lc 'idf.py build qemu'
```

O QEMU permanece aberto após os testes; encerre-o com `Ctrl+A`, depois `X`. A seção [Testes do firmware](https://gitlab.com/unb-esw/fga-pi2/semestre-2026-02/grupo-01/software/-/blob/a493976/embarcado/README.md#testes) contém as instruções gerais do projeto.

## Resultado registrado

Em 18/10/2026, na branch `feature/reposicionamento`, commit `a493976`, a execução no QEMU com ESP-IDF 6.0 terminou com **21 Tests 0 Failures 0 Ignored** e **OK**. Desse total, 13 testes são da estratégia (os cenários acima) e 8 são testes do motor, executados pelo mesmo `test_app`. O firmware principal também compilou com `idf.py build`.

O QEMU verifica a lógica com entradas controladas; direção física dos motores, ordem real dos sensores e os valores de distância e velocidade ainda precisam ser conferidos em bancada e na arena.
