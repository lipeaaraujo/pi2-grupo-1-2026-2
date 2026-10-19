# Posicionamento dos sensores do robô sumô (3 kg)

## 1. Sobre este documento

A ideia aqui é deixar registrado onde cada sensor vai ficar no robô e o porquê de cada escolha, para todo mundo da equipe estar na mesma página antes de mexer na PCB. No total são 5 sensores de distância: 3 na frente e 2 nas laterais, todos para encontrar o adversário.

## 2. Pontos que precisam ser vistos antes

**Tampa.** Pelo CAD, a PCB fica dentro da tampa, que é fechada e só tem uma janela no meio da frente. O S1 consegue enxergar por essa janela, mas os sensores dos cantos e os das laterais vão ficar atrás da chapa. Então vai ser preciso abrir uma janela na tampa na frente de cada um deles (ou alargar a janela da frente), senão o laser bate na tampa e o sensor começa a ler coisa errada.

**Alcance de 4 m.** Esse alcance só vale no modo longo e com pouca luz. Em ginásio iluminado, o próprio datasheet da ST mostra que o modo longo cai para menos de 1 m, enquanto o modo curto segura uns 1,3 m. Como o campo da categoria tem 154 cm de diâmetro (os 2,20 m que temos devem incluir a área em volta), o adversário nunca vai estar a mais de 1,5 m. Então o modo curto resolve, e ainda dá para ignorar no código as leituras acima de uns 1,4 m, para o robô não sair atacando juiz ou alguém da plateia.

## 3. Sensor de distância: VL53L1X

Para os sensores de distância vamos usar o VL53L1X, que é um sensor a laser do tipo ToF (tempo de voo). Escolhemos ele no lugar do ultrassônico porque responde mais rápido e o feixe é mais fechado, o que ajuda a saber onde o adversário está. Os dados principais estão abaixo.

| Parâmetro | Valor |
| :---- | :---- |
| Princípio | Tempo de voo (ToF), laser infravermelho de 940 nm, classe 1 |
| Alcance nominal | 4 a 400 cm |
| Campo de visão (FoV) | 27° (cone de ±13,5°) |
| Frequência de leitura | até 50 Hz |
| Interface | I²C, 3,3 a 5 V |
| Dimensões do módulo | 24,5 × 12,5 × 4 mm |

## 4. Robô e arena

A frente do robô é o lado da lâmina curva. A lâmina fica embaixo e os sensores da frente ficam acima dela, na altura da PCB, enxergando por cima. O limite da categoria é 20 × 20 cm e os sensores de distância vão presos na PCB de cima.

Sempre que o texto falar em esquerda ou direita, é do ponto de vista do robô olhando para a frente.

![Vista diagonal do robô](imagens_posi_sensores/image1.jpg){: .center}

/// caption
**Figura 1** — Vista diagonal do robô. A frente é o lado da lâmina.
///

/// caption
Fonte: elaborado por Matheus Sales. CAD por Katharina Rocha.
///

## 5. Posição de cada sensor

Nas figuras abaixo, cada sensor está marcado com um quadrado e o cone mostra a área que ele enxerga. Em vermelho estão os frontais e em azul os laterais.

![Posição e ângulo dos sensores vistos de cima](imagens_posi_sensores/image2.png){: .center}

/// caption
**Figura 2** — Posição e ângulo de cada sensor visto de cima. A imagem é a vista de baixo do CAD espelhada, para a esquerda do robô ficar à esquerda da figura.
///

/// caption
Fonte: elaborado por Matheus Sales. CAD por Katharina Rocha.
///

![Vista frontal do robô com os sensores](imagens_posi_sensores/image3.png){: .center}

/// caption
**Figura 3** — Vista da frente. Olhando o robô de frente, a esquerda dele aparece do lado direito da imagem.
///

/// caption
Fonte: elaborado por Matheus Sales. CAD por Katharina Rocha.
///

![Vista diagonal com a posição e orientação dos sensores](imagens_posi_sensores/image4.png){: .center}

/// caption
**Figura 4** — Vista diagonal com a posição dos sensores e o sentido para onde cada um aponta. O S4 está tracejado porque fica no lado esquerdo, que não aparece nesta vista.
///

/// caption
Fonte: elaborado por Matheus Sales. CAD por Katharina Rocha.
///

### 5.1 Sensores da frente (S1, S2 e S3)

O S1 fica no meio da borda da frente da PCB, apontando reto. O S2 vai no canto da frente do lado esquerdo e o S3 no canto direito, os dois virados para dentro, ou seja, cruzados. O ângulo exato desses dois ainda vai ser definido pela equipe.

E por que cruzados e não abertos para fora? Abrindo os sensores, o robô enxerga um ângulo maior, o que é bom para procurar o adversário, mas ruim para mirar nele. Cruzando, os três feixes se sobrepõem bem na frente do robô, que é justamente onde ele precisa acertar. Como os sensores laterais já cuidam da busca, faz sentido a frente ficar focada na mira.

Outra vantagem é que, dependendo de quais sensores estão vendo o adversário (só o esquerdo, o esquerdo e o central, só o central, o central e o direito, ou só o direito), dá para saber em qual de 5 regiões ele está e ir corrigindo a direção aos poucos enquanto o robô avança, em vez de só virar para um lado ou para o outro. Assim o robô tende a pegar o adversário de frente e não pela quina. E no meio, onde acontece o empurrão, sempre tem pelo menos dois sensores vendo o alvo.

Tem só um cuidado: depois do ponto em que os feixes se cruzam, o sensor da esquerda passa a enxergar o lado direito, e o da direita o lado esquerdo. Isso precisa ser tratado no código usando a distância lida.

### 5.2 Sensores laterais (S4 e S5)

O S4 fica na borda esquerda da PCB e o S5 na direita, os dois mais para a frente (no terço da frente) e apontando a 90°. Eles servem para quando o adversário aparece do lado ou tenta pegar o robô de lado. Com eles, o robô já sabe para qual lado girar, sem perder tempo virando para o lado errado.

Colocamos os dois mais para a frente porque, quando o robô gira, o adversário entra logo no campo dos sensores da frente. O espaço que fica entre os frontais e os laterais acaba sendo coberto pelo próprio giro do robô enquanto procura. Falta só confirmar no CAD se o feixe passa por cima das rodas.

## 6. Resumo

| Sensor | Tipo | Onde fica | Ângulo | Para que serve |
| :---- | :---- | :---- | :---- | :---- |
| S1 | VL53L1X | Centro da frente da PCB | 0° | Mira central e confirmação do ataque |
| S2 | VL53L1X | Canto da frente, lado esquerdo | Para dentro (a definir) | Mira (cruzado) |
| S3 | VL53L1X | Canto da frente, lado direito | Para dentro (a definir) | Mira (cruzado) |
| S4 | VL53L1X | Lateral esquerda, mais à frente | 90° | Ver o adversário de lado e decidir o giro |
| S5 | VL53L1X | Lateral direita, mais à frente | 90° | Ver o adversário de lado e decidir o giro |

## 7. Conclusão e Futura Aplicação

Como a solução atual requer furos extras a serem feitos no chassi, a equipe ainda está debatendo sobre a implementação dos sensores dentro do robô. A implementação dos sensores laterais, requisitos extras para a construção do robô, estão sendo considerados supérfluos dado o orçamento atual ter passado do planejado, por fatores como a queima da ponte H, necessidade de compra da bateria e custos adicionais do chassi.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 18/10/2026 | Elaboração | Matheus Sales | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |
| 0.2 | 18/10/2026 | Adição de parágrafo de conclusão quanto à implementação | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) |  |
| 1.0 | 18/10/2026 | Corrigir autores | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) |  |