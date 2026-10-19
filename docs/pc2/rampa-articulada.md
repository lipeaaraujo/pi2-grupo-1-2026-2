# Mecanismo da rampa articulada

## Visão geral

A rampa fica erguida sobre o robô na largada e gira 180° para a frente até o chão quando a luta começa. Assim o robô cabe no limite de 20 x 20 cm na largada (188 mm de comprimento com a rampa erguida) e ainda luta com uma rampa de 103 mm à frente.

O conjunto móvel é a rampa de alumínio, duas hastes em L e a metade móvel de duas dobradiças. Ele gira em torno de um eixo comum às duas dobradiças, que ficam presas no topo da capa, a 133 mm do piso. Uma haste fica perto de cada lateral, e o meio da frente fica livre para o sensor.

## Posições da rampa

As duas imagens são vistas isométricas da MONTAGEM FINAL no SolidWorks, com a frente do robô à esquerda.

![Rampa no chão (aberta, Angle1 = 180°)](imagens_pc2/rampa_no_chao.png){: .center}

/// caption
**Figura 1** — Visualização da rampa aberta no chão.
///

/// caption
Fonte: print tirado por Samuel. CAD elaborado por Daniel.
///

**Rampa no chão (posição de luta):** a ponta fica 1 mm acima do piso, com as hastes em pé ligando a aba da rampa às dobradiças no topo da capa.

![Rampa erguida (dobrada, Angle1 = 0°)](imagens_pc2/rampa_erguida.png){: .center}

/// caption
**Figura 2** — Visualização da rampa erguida.
///

/// caption
Fonte: print tirado por Samuel. CAD elaborado por Daniel.
///

**Rampa erguida (posição de largada):** o conjunto girou 180° sobre o eixo das dobradiças e fica acima da capa, sem passar da frente do chassi.

## Funcionamento

A posição é controlada no SolidWorks por um único mate de ângulo (Angle1) entre a rampa e o fundo do chassi: 180° deixa a rampa no chão e 0° deixa a rampa erguida.

1. **Largada (erguida, 0°):** a rampa fica em pé sobre a capa, com a ponta para cima e para trás, a 265 mm de altura.
2. **Abertura:** solto o travamento, o conjunto gira 180° para a frente em torno do eixo das dobradiças.
3. **Luta (no chão, 180°):** a ponta fica 1 mm acima do piso, para não riscar a madeira, e a aba da rampa encosta nas abas traseiras das laterais, que recebem o empurrão frontal.

Erguida, o centro de massa fica atrás do eixo, então a rampa não cai sozinha para a frente. A abertura precisa de mola de torção nas dobradiças ou de um servo, e a posição erguida precisa de um batente.

A verificação de interferência no SolidWorks não achou colisão de nenhuma peça nas duas posições.

## Haste em L

Cada haste é uma barra chata de alumínio 3/4" x 1/8" dobrada a 90°, com a perna parafusada na dobradiça e o pé parafusado na aba da rampa. São 2 peças, conforme o desenho HASTE L.DXF.

| Item | Medida |
| --- | --- |
| Material | Barra chata de alumínio 3/4" x 1/8" (19,05 x 3,175 mm), de preferência 6061-T6 |
| Altura externa da perna | 63,4 mm |
| Comprimento externo do pé | 17,75 mm |
| Dobra | 90°, raio interno 3,175 mm |
| Comprimento de corte | 75,63 mm (dobra a 14,99 mm da ponta do pé, K = 0,44) |
| Furos da perna | 2 x Ø3,2 mm (M3), a 52,5 mm do pé, a 4,525 mm da borda e 10 mm entre centros |
| Furos do pé | 2 x Ø4,2 mm (M4), lado a lado a 12 mm da perna, a 4,8 mm da borda e 9,45 mm entre centros |
| Fixação na rampa | 2 x M4 x 12 inox, arruela e porca parlock (DIN 985) |

Com 45 N em cada haste, a tensão de flexão fica em uns 89 MPa. Isso dá coeficiente de segurança 2,7 em 6061-T6 e 1,6 em 6063. Se a barra for 6063, vale passar para 3/16".

## Dobradiça

São 2 dobradiças de 30 mm, coaxiais, com o eixo 0,75 mm à frente das laterais e 3 mm acima do topo da capa. No modelo, cada uma tem duas peças: a aba fixa (Dobradiça.SLDPRT), deitada no topo da capa, e a aba móvel (Dobradiça - aba móvel.SLDPRT), em pé e parafusada na haste.

| Item | Aba fixa | Aba móvel |
| --- | --- | --- |
| Comprimento (ao longo do eixo) | 30 mm | 30 mm |
| Largura da aba, a partir do eixo | 24 mm | 19 mm |
| Espessura da aba | 1 mm | 1 mm |
| Nós do pino | 2 x 10 mm, Ø5 mm | 1 x 9 mm, Ø5 mm |
| Furos | não modelados | 2 x Ø3,2 mm, a 12 mm do eixo e 10 mm entre centros |
| Fixação | M3 x 10 inox na capa | M3 x 10 inox na haste, arruela e parlock M3 |

Como peça comercial, a mais próxima é a [mini dobradiça inox 28 x 30 mm](https://www.abrolhosnautica.com.br/mini-dobradica-em-aco-inox-28x30mm-porta-janelas-tampas). Antes de furar a haste, é preciso medir a furação da dobradiça comprada e ajustar os furos de Ø3,2 mm se ela for diferente.

## Regras

Com a rampa erguida, o robô tem 188 mm de comprimento e 200,9 mm de largura sem contar as rodas, que têm permissão para passar.

| Regra | Situação |
| --- | --- |
| 20 x 20 cm na largada (só as rodas podem passar) | Comprimento ok; largura 0,9 mm acima por causa das laterais |
| Máximo de 3 kg | Cerca de 2,55 kg estimados, com motores e bateria por valores típicos |
| Rampa não pode riscar o piso | Ponta a 1 mm do piso |
| Peças não podem se separar | Rampa presa pelas dobradiças e hastes |
| Rampa protegida até o juiz liberar | Falta proteção: erguida, a ponta afiada fica exposta no alto |

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 19/10/2026 | Elaboração  | [Samuel Campos](https://gitlab.com/samuelcamposrocha5) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |
