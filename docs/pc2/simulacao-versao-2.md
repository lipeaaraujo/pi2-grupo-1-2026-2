# Simulação estrutural: análises adicionais e mudanças

23 de outubro de 2026 · Samuel

## Resumo

Depois da primeira simulação, o modelo foi corrigido e a carga passou a ser justificada pela transmissão. Com isso, a estrutura em **alumínio 1060-H14** aguenta os três impactos considerados, sempre com 90 N de carga de projeto:

| Impacto (90 N) | Tensão máxima | Onde | CS mínimo (Sy \= 90 MPa) | Deslocamento máximo |
| :---- | :---- | :---- | :---- | :---- |
| Frontal, no fio da rampa | 31,8 MPa | Rampa, na dobra perto do pé das hastes | **2,8** | 0,38 mm |
| Lateral | 16,1 MPa | Chassi, perto dos furos dos eixos | **5,6** | 0,16 mm |
| Traseiro | 47,2 MPa | Chassi, na borda dos furos dos eixos | **1,9** | 0,73 mm |

Na primeira simulação, a rampa chegava a 257 MPa e descia 9 mm porque não tinha piso. Apoiar a ponta da rampa no chão foi a mudança que mais pesou. A malha de 3 mm está convergida para deslocamentos e para as tensões da rampa e das chapas. Os picos nas hastes e nas dobradiças ainda sobem a cada refino, porque ficam nas bordas de colagem.

As diferenças em relação ao caso inicial e a justificativa dos 90 N vêm logo abaixo.

## Diferenças em relação ao caso inicial

### No modelo

| Item | Caso inicial | Agora |
| :---- | :---- | :---- |
| Ponta da rampa | Livre, sem piso: a rampa trabalhava em balanço | **Apoiada no chão**: deslocamento vertical \= 0, horizontal livre |
| Carga | 150 N no fio (fator 5× adotado, sem cálculo) | **90 N**, calculados pela transmissão e pela aderência (próxima seção) |
| Material | 6061-T6 (Sy 276 MPa) | **1060-H14** (Sy 90 MPa, Su 100 MPa, E 69 GPa), o mesmo do CAD |
| Casos de impacto | Só frontal | **Frontal, lateral e traseiro** |
| Dobras da rampa e das hastes | Cantos vivos | **Arredondadas**: rampa R2,25 e hastes R4,76 na linha média |
| Contatos | Face/Edge e Edge/Edge (37) | **Só Face/Edge** (28), sem os avisos de contatos sobrepostos |
| Espessura das hastes | 3,175 mm | **3 mm**, a mesma do desenho de fabricação |

### No resultado (mesma carga de 150 N)

Para comparar os dois modelos de igual para igual, os valores novos foram escalados de 90 N para 150 N, o que vale porque a análise é linear.

| Resultado (150 N no fio) | Caso inicial | Modelo novo | Mudança |
| :---- | :---- | :---- | :---- |
| Rampa | 257 MPa | \~53 MPa | −79% |
| Hastes L | 93,8 MPa | \~28 MPa | −70% |
| Dobradiças | 38,6 MPa | \~4 MPa | −90% |
| Chapas | 17,6 MPa | \~4,7 MPa | −73% |
| Fio da rampa | 9,0 mm para baixo | 0 (apoiado) |  |
| Deformação máxima | 10,5 mm | \~0,63 mm | −94% |
| CS mínimo em 1060-H14 | 0,35 (escoaria) | \~1,7 |  |

O caso inicial, com o material real (1060-H14), escoaria. A diferença vem principalmente do piso: sem ele, a rampa trabalhava como uma viga em balanço e o fio descia 9 mm.

<img src="imagens_pc2/antes_22_tensao_150N.png" width="600" alt="Caso inicial: tensão com 150 N, sem piso">

&nbsp;

<img src="imagens_pc2/22_tensao_90N.png" width="600" alt="Modelo novo: tensão com 90 N, rampa apoiada">

&nbsp;

## Justificativa da carga de 90 N

No caso inicial, os 150 N vinham de um fator 5× adotado sobre uma estimativa de 30 N, sem cálculo. Agora a carga sai da transmissão do robô e da aderência das rodas.

| Etapa | Conta | Resultado |
| :---- | :---- | :---- |
| Redução da caixa | 1.650 rpm/V (RS550 típico) ÷ 67,2 rpm/V (medido na roda no teste) | ≈ 24,5:1 |
| Torque na roda | 0,37 N·m (stall do RS550 a 11 V) × 24,5 × 0,8 (rendimento) | ≈ 7,3 N·m por motor |
| Força que o motor daria no chão | 7,3 N·m ÷ 0,0224 m (raio da roda) | ≈ 325 N por lado |
| Força que o chão deixa passar | μ·m·g \= 1,5 × 3 kg × 9,81 m/s² | **≈ 44 N** |
| Carga de projeto | 2 (fator dinâmico do choque) × 44 N | **≈ 90 N** |

**Por que a aderência manda, e não o motor:** o motor conseguiria empurrar cerca de 325 N por lado com a roda travada, mas as rodas patinam muito antes, em cerca de 44 N. O adversário da mesma categoria também não empurra mais do que a aderência dele. Por isso a força que chega à rampa fica limitada a cerca de 44 N.

**Por que o fator 2:** a carga de 44 N é a de um empurrão contínuo. Numa batida há um pico rápido acima disso, e o fator 2 cobre esse choque. A mesma carga de 90 N foi usada nos três impactos.

Hipóteses a confirmar: robô de 3 kg (limite da categoria), μ \= 1,5 (borracha boa) e motor RS550 com cerca de 1.650 rpm/V. Como a carga é proporcional a μ·m, um robô mais leve ou uma roda com menos aderência reduzem a carga na mesma proporção.

## Modelo

<img src="imagens_pc2/01_geometria.png" width="600" alt="Geometria com as dobras arredondadas">

&nbsp;

| Item | Valor |
| :---- | :---- |
| Corpos | 9 cascas: chassi, lateral esquerda e direita, capa, rampa, 2 hastes L, 2 dobradiças |
| Espessuras | Chassi, laterais, capa e hastes 3,0 mm; rampa 1,5 mm; dobradiças 1,0 mm |
| Material | Alumínio 1060-H14: E \= 69 GPa, ν \= 0,33, ρ \= 2705 kg/m³, Sy \= 90 MPa, Su \= 100 MPa |
| Contatos | 28 colados (Bonded), só Face/Edge |
| Malha | Elementos de 3 mm, 19.527 nós |
| Análise | Estática linear, 3 load steps |

### Apoios

- Fixed Support nas 12 bordas dos furos dos eixos no chassi  
- Ponta da rampa apoiada no chão (deslocamento vertical \= 0\)  
- Gravidade e 15 N de peso de componentes em cada parede lateral, em todos os casos

<img src="imagens_pc2/04_apoio.png" width="600" alt="Apoio nos furos dos eixos">

&nbsp;

## Impacto frontal na rampa (90 N)

O adversário empurra o fio da rampa na horizontal, de fora para dentro.

<img src="imagens_pc2/05_forca_fio.png" width="600" alt="Força no fio da rampa">

&nbsp;

| Resultado | 44 N (aderência) | 90 N (projeto) |
| :---- | :---- | :---- |
| Rampa | 15,6 MPa | 31,8 MPa |
| Hastes L | 8,3 MPa | 17,0 MPa |
| Dobradiças | 1,2 MPa | 2,4 MPa |
| Chapas | 1,4 MPa | 2,8 MPa |
| Deslocamento máximo | 0,19 mm | 0,38 mm |
| CS mínimo | 5,8 | 2,8 |

**Conferência das reações:** com 90 N, os eixos seguram 89,9 N na horizontal e o chão segura 50,5 N na vertical na ponta da rampa.

### Rampa

O máximo é 31,8 MPa, na dobra arredondada, perto do pé das hastes.

<img src="imagens_pc2/26_tensao_rampa_90N.png" width="600" alt="Tensão na rampa com 90 N">

&nbsp;

Vista de lado: a ponta fica apoiada no chão e a rampa só flexiona um pouco (deformação exagerada na animação).

<img src="imagens_pc2/frontal_05_deformacao_rampa_lateral_90N.gif" width="560" alt="Rampa vista de lado, apoiada no chão">

&nbsp;

### Hastes L

O máximo é 17,0 MPa, no pé da haste direita, onde ela encosta na rampa.

<img src="imagens_pc2/23_tensao_hastes_90N.png" width="600" alt="Tensão nas hastes com 90 N">

&nbsp;

<img src="imagens_pc2/frontal_04_tensao_hastes_90N.gif" width="560" alt="Animação da tensão nas hastes">

&nbsp;

### Dobradiças e chapas

As dobradiças chegam a 2,4 MPa e as chapas a 2,8 MPa, bem abaixo do resto. O CS mínimo de 2,8 fica no mesmo ponto do pico da rampa.

## Convergência de malha

O impacto frontal de 90 N foi rodado com elementos de 6, 4, 3 e 2 mm. Em todas as malhas, a reação horizontal fechou em 90 N.

| Elemento | Nós | Rampa | Hastes L | Dobradiças | Chapas | Deslocamento máx. | CS mín. |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| 6 mm | 5.675 | 26,6 MPa | 14,1 MPa | 1,2 MPa | 2,1 MPa | 0,373 mm | 3,38 |
| 4 mm | 11.529 | 30,6 MPa | 16,6 MPa | 2,3 MPa | 2,7 MPa | 0,387 mm | 2,94 |
| 3 mm (relatório) | 19.527 | 31,8 MPa | 17,0 MPa | 2,4 MPa | 2,8 MPa | 0,380 mm | 2,83 |
| 2 mm | 42.140 | 33,3 MPa | 23,9 MPa | 3,8 MPa | 2,7 MPa | 0,390 mm | 2,70 |
| Variação 3 → 2 mm |  | \+4,8% | \+41% | \+58% | −3% | \+2,7% |  |

<img src="imagens_pc2/30_convergencia_tensao_v2.png" width="600" alt="Convergência das tensões">

&nbsp;

<img src="imagens_pc2/31_convergencia_deslocamento_v2.png" width="600" alt="Convergência do deslocamento">

&nbsp;

**Como ler:**

- **Convergidos:** o deslocamento e as tensões da rampa e das chapas variam menos de 5% de 3 para 2 mm, então os valores da malha de 3 mm valem. Na primeira simulação, o pico da rampa ainda subia 12%.  
- **Não convergidos:** os picos das hastes e das dobradiças, que ficam nas bordas dos contatos colados. Ali a tensão teórica tende ao infinito, então esses picos não devem ser usados como tensão de projeto. Mesmo no pior valor (23,9 MPa), o CS das hastes é cerca de 3,8.

## Impactos lateral e traseiro (90 N)

Nos dois casos, a carga do fio da rampa foi desligada e os apoios ficaram os mesmos.

| Caso | Onde a carga entra | Área |
| :---- | :---- | :---- |
| Lateral | Face externa da lateral esquerda, empurrando para dentro | 5.223 mm² |
| Traseiro | Face traseira do chassi, empurrando para frente | 6.393 mm² |

A carga foi distribuída na face inteira, como o lábio da rampa adversária encostando na parede. Um choque concentrado num canto daria mais tensão local.

| Resultado | Lateral | Traseiro |
| :---- | :---- | :---- |
| Tensão máxima | 16,1 MPa (chassi) | 47,2 MPa (chassi) |
| Rampa | 3,7 MPa | 0,3 MPa |
| Hastes L | 1,2 MPa | 0,1 MPa |
| Dobradiças | 0,4 MPa | 0,1 MPa |
| Deslocamento máximo | 0,16 mm (lateral esquerda) | 0,73 mm (chassi) |
| CS mínimo | 5,6 | 1,9 |
| Reação nos eixos | 89,0 N | 90,0 N |

### Impacto lateral

A lateral e o chassi dividem bem a força, e a rampa quase não sente.

<img src="imagens_pc2/impacto_tensao_lateral_90N.png" width="600" alt="Tensão no impacto lateral">

&nbsp;

<img src="imagens_pc2/impacto_tensao_lateral_90N.gif" width="560" alt="Animação da tensão no impacto lateral">

&nbsp;

### Impacto traseiro

O chassi inteiro é empurrado contra os eixos. O pico de 47,2 MPa fica na borda dos furos dos eixos, que no modelo estão engastados. Esse ponto é uma singularidade do apoio: na peça real, o eixo e o rolamento espalham a carga, então a tensão ali é menor. Mesmo assim, os furos dos eixos são o ponto que mais trabalha numa batida por trás.

<img src="imagens_pc2/impacto_tensao_traseiro_90N.png" width="600" alt="Tensão no impacto traseiro">

&nbsp;

<img src="imagens_pc2/impacto_tensao_traseiro_90N.gif" width="560" alt="Animação da tensão no impacto traseiro">

&nbsp;

## Combinação de casos (superposição)

Como a análise é linear, um impacto inclinado (por exemplo, frente e lado ao mesmo tempo) pode ser estimado somando os casos. Somar os máximos de cada peça dá um limite superior, porque os picos ficam em pontos diferentes:

| Combinação | Soma dos máximos | CS mínimo (limite inferior) |
| :---- | :---- | :---- |
| Frontal \+ lateral | Rampa 31,8 \+ 3,7 \= 35,5 MPa | ≥ 2,5 |
| Traseiro \+ lateral | Chassi 47,2 \+ 16,1 \= 63,3 MPa | ≥ 1,4 |

Mesmo no pior caso combinado, a tensão estimada fica abaixo do escoamento do 1060-H14.

## Arquivos do Ansys

Os projetos ficam em Downloads\\simulação casca. Nenhum foi sobrescrito.

| Projeto | Conteúdo |
| :---- | :---- |
| Simulacao estrutura casca.wbpj | Caso inicial (original) |
| Simulacao estrutura v2.wbpj | Impacto frontal com as mudanças |
| Convergencia de malha v2.wbpj | Convergência de malha da v2 |
| Impacto lateral e traseiro v2.wbpj | Impactos lateral e traseiro |
| Estrutura casca arredondada midsurface.scdocx | Geometria em casca com as dobras arredondadas |

## Conclusões

1. **A estrutura em 1060-H14 aguenta os três impactos de projeto.** O CS mínimo é 2,8 na frente, 5,6 na lateral e 1,9 atrás.  
2. **O ponto mais carregado é o furo do eixo, numa batida por trás.** O valor está inflado pela singularidade do engaste, mas é ali que vale caprichar no ajuste do eixo e do rolamento.  
3. **Hastes de 3 mm em 1060-H14 servem.** Elas chegam a 17 MPa no caso frontal (CS \~5).  
4. **A carga de 90 N está justificada pela aderência.** O motor sozinho daria bem mais, mas as rodas patinam antes.

## Pontos em aberto

- [ ] Confirmar a massa do robô e o μ das rodas, que definem a carga  
- [ ] Modelar o eixo e o rolamento nos furos (em vez do engaste) para tirar a singularidade do impacto traseiro  
- [ ] Avaliar um choque concentrado num canto, que dá mais tensão local que a carga distribuída  
- [ ] O Workbench marca um erro genérico no fim da solução, mas o solver termina sem erros (0 erros no solve.out) e as reações batem com as cargas. Vale dar um Solve manual para limpar o aviso.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 23/10/2026 | Elaboração  | [Samuel Campos](https://gitlab.com/samuelcamposrocha5) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |