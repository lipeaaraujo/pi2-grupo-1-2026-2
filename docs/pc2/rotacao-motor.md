# Teste de rotação do motor

## Resumo

A rotação medida sobe em linha reta com a tensão, cerca de 67 rpm por volt, e chega a **714 rpm a 11 V**, com 2,10 A de corrente. O ajuste linear explica 99,96% dos pontos (R² = 0,9996), então o motor se comporta como esperado para um motor CC sem carga.

O teste foi feito entre as áreas de Estruturas e Eletroenergia, no motor RS550 com caixa de redução planetária. Este documento traz só os valores que interessam à estrutura e à transmissão.

## Como foi o teste

A tensão no motor foi subindo de 0,5 em 0,5 V, de 1 V até 11 V, e em cada degrau foram anotadas a rotação e a corrente. O limite de 11 V é o máximo que a bateria do robô suporta. A rotação foi lida na engrenagem da corrente, com o sensor de borda, que detecta a diferença de cor de uma marca girando. Como a engrenagem fica no eixo da roda e a transmissão é 1:1, a rotação medida é a rotação da roda.

- **Motor:** RS550 com caixa de redução planetária
- **Faixa:** 1 a 11 V, 21 pontos
- **Condição:** roda girando livre, sem carga

<iframe 
  width="560" 
  height="315" 
  src="https://youtube.com/embed/TnHbJM4eclk" 
  title="YouTube video player" 
  frameborder="0" 
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" 
  allowfullscreen>
</iframe>

## Resultados

![Rotação pela tensão](imagens_pc2/rotacao_tensao.png){: .center}

/// caption
**Figura 1** — Registros de testes de rotação pela tensão para cada medida.
///

/// caption
Fonte: Samuel Rocha.
///

A reta ajustada é rpm = 67,2 × V − 25, com R² = 0,9996: o motor só começa a girar acima de cerca de 0,4 V.

![Corrente pela tensão](imagens_pc2/corrente_tensao.png){: .center}

/// caption
**Figura 2** — Registros da corrente de rotação pela a tensão para cada medida.
///

/// caption
Fonte: Samuel Rocha.
///


A corrente também cresce quase linear, de 0,98 A a 2,10 A, porque o atrito interno do motor e da caixa aumenta com a rotação.

### Dados medidos

| Tensão (V) | Rotação (rpm) | Corrente (A) | Potência elétrica (W) |
| --- | --- | --- | --- |
| 1,0 | 36 | 0,98 | 0,98 |
| 1,5 | 76 | 1,03 | 1,55 |
| 2,0 | 103 | 1,09 | 2,18 |
| 2,5 | 142 | 1,14 | 2,85 |
| 3,0 | 181 | 1,21 | 3,63 |
| 3,5 | 217 | 1,27 | 4,45 |
| 4,0 | 245 | 1,33 | 5,32 |
| 4,5 | 283 | 1,38 | 6,21 |
| 5,0 | 312 | 1,47 | 7,35 |
| 5,5 | 349 | 1,54 | 8,47 |
| 6,0 | 384 | 1,59 | 9,54 |
| 6,5 | 410 | 1,65 | 10,73 |
| 7,0 | 440 | 1,68 | 11,76 |
| 7,5 | 473 | 1,70 | 12,75 |
| 8,0 | 507 | 1,75 | 14,00 |
| 8,5 | 551 | 1,81 | 15,39 |
| 9,0 | 584 | 1,89 | 17,01 |
| 9,5 | 614 | 1,94 | 18,43 |
| 10,0 | 645 | 1,98 | 19,80 |
| 10,5 | 681 | 2,06 | 21,63 |
| 11,0 | 714 | 2,10 | 23,10 |

A potência elétrica é tensão × corrente.

## O que isso significa para Estrutura

Como a corrente da transmissão é 1:1 (engrenagens de 16 dentes nos dois eixos), as duas rodas de cada lado giram na rotação medida. Com a roda de 44,8 mm, isso dá a velocidade sem carga do robô:

| Tensão | Rotação | Velocidade na roda (sem carga) | Potência elétrica |
| --- | --- | --- | --- |
| 5 V | 312 rpm | 0,73 m/s | 7,4 W |
| 11 V (máximo da bateria) | 714 rpm | 1,68 m/s | 23,1 W |
| 12 V (extrapolado) | ~782 rpm | ~1,83 m/s | — |

- **Rotação por volt:** cerca de 67 rpm/V na roda. Um RS550 sozinho gira na ordem de 1.600 rpm/V, então 714 rpm a 11 V indicam uma redução de cerca de 24:1 na caixa planetária. É uma estimativa pelo motor típico, que vale confirmar com a ficha da caixa.
- **Corrente sem carga:** 2,1 A a 11 V é só o atrito interno. Empurrando o adversário, a corrente sobe muito, e o valor de stall (rotação zero) é o que define a força máxima nas rodas e nas peças da transmissão.
- **Próximo teste útil para estruturas:** medir a corrente com a roda travada (stall), por poucos segundos. Com ela e a redução, dá para calcular o torque e o empurrão máximo, substituindo o fator de impacto adotado na simulação.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 19/10/2026 | Elaboração  | [Samuel Campos](https://gitlab.com/samuelcamposrocha5) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |