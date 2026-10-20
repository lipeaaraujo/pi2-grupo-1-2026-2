# Sistema de transmissão

## Visão geral

Cada lado do robô tem um motor RS550 de 12 V com caixa de redução planetária, que gira uma roda diretamente e a outra roda do mesmo lado por uma corrente ASA 25. As engrenagens da corrente têm 16 dentes nos dois eixos, então a relação da corrente é 1:1 e as duas rodas de cada lado giram na mesma velocidade. O motor tem velocidade nominal de 19000 RPM, e com a redução da caixa planetária fica com 350 RPM.

O robô tem tração nas 4 rodas e vira por diferença de velocidade entre os lados (skid steer). Os motores ficam cruzados: o do lado esquerdo aciona a roda traseira esquerda, e o do lado direito aciona a roda dianteira direita.

## Conjunto montado

A vista mostra só a transmissão, sem chassi e capa, na posição real da montagem completa: os dois motores no centro e uma corrente em cada lado ligando as engrenagens das rodas dianteira e traseira.

![Sistema de Transmissão](imagens_pc2/transmissao_isometrica.png){: .center}

/// caption
**Figura 1** — Vista isométrica do sistema de transmissão do robô.
///

/// caption
Fonte: print tirado por Samuel. CAD elaborado por Daniel.
///

## Vista explodida

As peças de cada eixo foram afastadas ao longo do eixo, na ordem de montagem, e cada corrente foi erguida acima das suas duas engrenagens.

![Sistema de Transmissão Explodido](imagens_pc2/transmissao_vista_explodida.png){: .center}

/// caption
**Figura 2** — Vista isométrica explodida do sistema de transmissão do robô.
///

/// caption
Fonte: print tirado por Samuel. CAD elaborado por Daniel.
///

Na roda motora, a ordem de dentro para fora é: motor RS550, flange, caixa planetária, rolamento 698ZZ, bucha, eixo de saída, engrenagem de 16 dentes e roda. Na roda movida: porca travante M8, espaçador pequeno, arruela, rolamento 688ZZ, engrenagem de 16 dentes, espaçador da roda, roda, segundo rolamento 688ZZ, arruela e parafuso M8 x 55 como eixo.

## Componentes

As medidas foram lidas do modelo no SolidWorks (caixa envolvente de cada peça). As quantidades são para o robô inteiro.

| Componente | Qtd | Medidas no modelo |
| --- | --- | --- |
| Motor RS550 12 V | 2 | Ø35,8 mm, 76,7 mm de comprimento com o eixo |
| Caixa de redução planetária | 2 | Ø39,8 mm, 60,8 mm de comprimento |
| Eixo de saída da caixa | 2 | Ø13,6 mm, 28 mm |
| Rolamento 698ZZ (saída da caixa) | 2 | 8 x 19 x 6 mm |
| Engrenagem motora ASA 25, 16 dentes | 2 | Ø35,7 mm externo, dentes com 2,8 mm |
| Engrenagem movida ASA 25, 16 dentes | 2 | Ø35,7 mm externo, dentes com 2,8 mm |
| Corrente ASA 25 | 2 | 46 elos, 292,1 mm |
| Roda motora | 2 | Ø44,8 x 30 mm |
| Roda movida | 2 | Ø45,4 x 30,9 mm |
| Rolamento 688ZZ (roda movida) | 4 | 8 x 16 x 5 mm |
| Parafuso M8 x 1 x 55 (eixo da roda movida) | 2 | 60,5 mm com a cabeça |
| Porca travante M8 x 1 com nylon | 2 | 8,2 mm de altura |
| Espaçador da roda | 2 | Ø10,5 x 25,8 mm |
| Espaçador pequeno | 2 | Ø10 x 5,7 mm |
| Arruela | 4 | Ø14 x 1,8 mm |

A relação de redução da caixa planetária não está no modelo e precisa ser confirmada pela ficha do fornecedor.

## Corrente ASA 25

Com 46 elos e duas engrenagens de 16 dentes, a corrente fecha exatamente com 95,25 mm entre os eixos, o que bate com o modelo.

| Item | Valor |
| --- | --- |
| Passo | 6,35 mm (1/4") |
| Elos | 46 (23 internos e 23 externos) |
| Comprimento | 292,1 mm |
| Diâmetro primitivo da engrenagem de 16 dentes | 32,55 mm |
| Dentes engrenados em cada engrenagem | 8 (180°) |
| Distância entre centros teórica | 95,25 mm |
| Distância no modelo, lado direito | 95,25 mm |
| Distância no modelo, lado esquerdo | 94,94 mm |
| Largura da corrente | 7,9 mm nas placas externas, 3,18 mm entre as placas internas |

Para engrenagens iguais, o número de elos vem de:

$$
L = \frac{2C}{p} + Z = \frac{2 \cdot 95{,}25}{6{,}35} + 16 = 46 \text{ elos}
$$

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 19/10/2026 | Elaboração  | [Samuel Campos](https://gitlab.com/samuelcamposrocha5) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |