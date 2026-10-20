# Simulação estrutural da estrutura (casca)

## Resumo

Com 150 N empurrando o fio da rampa, as hastes L chegam a 93,8 MPa (coeficiente de segurança ~2,9 em 6061-T6), as dobradiças a 38,6 MPa (~7,1) e as chapas a 17,6 MPa (~15). O pico geral de 257 MPa (coeficiente 1,07) e a descida de 9 mm do fio aparecem na rampa porque o modelo ainda não tem piso, então a rampa trabalha como uma viga em balanço. Só com o peso dos componentes, os furos dos eixos se movem menos de 0,002 mm.

| Caso | Hastes L | Dobradiças | Chapas | Rampa (pico) | Fio da rampa |
| :---- | :---- | :---- | :---- | :---- | :---- |
| Só pesos | < 0,9 MPa | < 0,9 MPa | < 0,9 MPa | 0,9 MPa | 0,03 mm para baixo |
| 30 N no fio (150 N ÷ 5) | ~19 MPa | ~8 MPa | ~3,5 MPa | ~51 MPa | ~1,8 mm para baixo |
| 150 N no fio | 93,8 MPa | 38,6 MPa | 17,6 MPa | 257 MPa | 9,0 mm para baixo |



&nbsp;

Coeficiente de segurança = 276 MPa / tensão equivalente máxima (escoamento do 6061-T6).

## Modelo

O projeto foi montado no Ansys Mechanical 2026 R1 (licença estudantil)

![Geometria em casca](imagens_pc2/imagens/01_geometria.png)

| Item | Valor |
| :---- | :---- |
| Corpos | 9 cascas: chassi, lateral esquerda e direita, capa, rampa, 2 hastes L, 2 dobradiças |
| Espessuras | Chassi, laterais e capa 3,0 mm; hastes 3,175 mm; rampa 1,5 mm; dobradiças 1,0 mm |
| Material | Alumínio 6061-T6: E = 68,9 GPa, ν = 0,33, ρ = 2700 kg/m³, Sy = 276 MPa, Su = 310 MPa |
| Contatos | 37 colados (Bonded), tolerância de 3 mm, Face/Edge e Edge/Edge ligados, Shell Thickness Effect = Yes |
| Malha | Elementos de 3 mm, 19.545 nós e 18.575 elementos (limite estudantil: 128 mil) |
| Análise | Estática linear, Large Deflection desligado, 2 load steps |

&nbsp;

Os contatos ligam todas as peças: rampa com laterais, pé da haste com rampa, haste com dobradiça, dobradiça com capa, capa com chassi e laterais com chassi.

![Malha de casca](imagens_pc2/imagens/02_malha.png)

![Contatos colados](imagens_pc2/imagens/03_contatos.png)

## Apoio e cargas

O apoio é um Fixed Support nas 12 bordas dos recortes dos eixos no chassi, porque é por ali que as rodas seguram o robô.

![Apoio nos furos dos eixos](imagens_pc2/imagens/04_apoio.png)

| Carga | Step 1 | Step 2 |
| :---- | :---- | :---- |
| Gravidade (Standard Earth Gravity, para baixo) | sim | sim |
| Peso parede esquerda (15 N para baixo) | sim | sim |
| Peso parede direita (15 N para baixo) | sim | sim |
| Empurrão no fio da rampa (horizontal, de fora para dentro) | 0 N | 150 N |

&nbsp;

Como a análise é linear, o caso de 30 N é o step 2 dividido por 5.

![Força no fio da rampa](imagens_pc2/imagens/05_forca_fio.png)

![Todas as cargas](imagens_pc2/imagens/06_cargas.png)

**Conferência pelas reações no apoio:** no step 1 o apoio segura 41,4 N na vertical (os dois pesos de 15 N mais o peso da estrutura). No step 2 segura 149,9 N na horizontal, dos 150 N aplicados, e 43,1 N na vertical.

## Resultados com os pesos (step 1)

A deformação máxima é de 0,04 mm, na rampa. A tensão máxima é de 0,9 MPa. Os furos dos eixos praticamente não se movem, então o peso não desalinha corrente nem engrenagens.

![Deformação total com os pesos](imagens_pc2/imagens/10_deformacao_pesos.png)

![Tensão equivalente com os pesos](imagens_pc2/imagens/11_tensao_pesos.png)

## Resultados com 150 N no fio (step 2)

### Deformação

A deformação máxima é de 10,5 mm, na rampa. O fio desce 8,9 a 9,0 mm, em vez de levantar, porque não há piso para segurar a ponta.

![Deformação total com 150 N](imagens_pc2/imagens/20_deformacao_150N.png)

![Deformação vertical da rampa com 150 N](imagens_pc2/imagens/21_vertical_rampa_150N.png)

### Tensão equivalente geral

O pico de 257 MPa fica na rampa, na linha da dobra entre a curva e a aba, perto do pé da haste direita.

![Tensão equivalente com 150 N](imagens_pc2/imagens/22_tensao_150N.png)

### Hastes L

O máximo é 93,8 MPa, no pé da haste esquerda, em volta dos furos M4 e na dobra do L. A perna vertical fica bem abaixo disso.

![Tensão nas hastes L com 150 N](imagens_pc2/imagens/23_tensao_hastes_150N.png)

### Dobradiças

O máximo é 38,6 MPa, na dobradiça esquerda.

![Tensão nas dobradiças com 150 N](imagens_pc2/imagens/24_tensao_dobradicas_150N.png)

### Chapas (chassi, laterais e capa)

O máximo é 17,6 MPa, na lateral esquerda, menos de 7% do escoamento. A maior parte das chapas fica perto de zero, então há sobra de material. A deformação máxima das chapas é de 0,007 mm.

![Tensão nas chapas com 150 N](imagens_pc2/imagens/25_tensao_chapas_150N.png)

![Deformação das chapas com 150 N](imagens_pc2/imagens/26_deformacao_chapas_150N.png)

### Coeficiente de segurança

O mínimo é 1,07, no mesmo ponto do pico da rampa.

![Coeficiente de segurança com 150 N](imagens_pc2/imagens/27_coef_seguranca_150N.png)

## Convergência de malha

Os deslocamentos convergiram, mas os picos de tensão não. Entre as malhas de 3 mm e de 2 mm, o fio da rampa muda só 2,1%. Já os picos de tensão continuam subindo, porque ficam em pontos singulares: bordas de contato colado e cantos.

Rodei o mesmo caso de 150 N com elementos de 6, 4, 3 e 2 mm, numa cópia do projeto ("Convergencia de malha.wbpj", em Downloadssimulação casca). A rodada de 1,5 mm (73 mil nós) não chegou a resolver em lote, então a malha mais fina avaliada é a de 2 mm. Em todas, a reação horizontal no apoio fechou em 150 N.

| Elemento | Nós | Pico na rampa | Hastes L | Dobradiças | Chapas | Fio da rampa | Deformação total |
| :---- | :---- | :---- | :---- | :---- | :---- | :---- | :---- |
| 6 mm | 5.644 | 199,8 MPa | 75,6 MPa | 21,0 MPa | 9,4 MPa | −8,57 mm | 10,01 mm |
| 4 mm | 11.509 | 231,2 MPa | 102,8 MPa | 47,3 MPa | 14,7 MPa | −9,08 mm | 10,62 mm |
| 3 mm (relatório) | 19.548 | 257,2 MPa | 93,8 MPa | 38,7 MPa | 17,6 MPa | −9,00 mm | 10,53 mm |
| 2 mm | 42.152 | 288,2 MPa | 100,1 MPa | 61,1 MPa | 25,8 MPa | −9,19 mm | 10,76 mm |
| Variação 3 → 2 mm |  | +12% | +7% | +58% | +46% | +2,1% | +2,2% |

&nbsp;

![Convergência das tensões](imagens_pc2/imagens/30_convergencia_tensao.png)

![Convergência do deslocamento do fio](imagens_pc2/imagens/31_convergencia_fio.png)

- **Deslocamentos:** convergidos. O fio da rampa e a deformação total variam cerca de 2% de 3 para 2 mm, então os valores da malha de 3 mm valem.  
- **Hastes L:** o máximo oscila entre 94 e 103 MPa desde a malha de 4 mm, uma faixa de ±5%. O coeficiente de segurança fica entre 2,7 e 2,9 em 6061-T6.  
- **Pico da rampa, dobradiças e chapas:** sobem a cada refino. São concentrações nas bordas dos contatos colados (o pé da haste sobre a aba e a aba encostada nas laterais), onde a tensão teórica tende ao infinito. Esses picos não devem ser usados como tensão de projeto. Para avaliá-los, é preciso ler a tensão a uma distância da borda, ou modelar a ligação real (parafusos) com refino local.

## Conclusões

1. **Rampa:** o pico de 257 MPa (coeficiente 1,07) e a descida de 9 mm vêm da falta de piso no modelo. O próximo passo é apoiar a ponta da rampa com um Displacement de vertical = 0 e horizontal livre (ou um apoio Compression Only) e rodar de novo. Também vale conferir se o pico é um ponto isolado numa aresta de contato, o que seria concentração numérica.  
2. **Hastes L:** o coeficiente ~2,9 confirma a conta à mão (~2,7 em 6061-T6). Em 6063-T5 (Sy ~145 MPa) ele cairia para ~1,5. Então a barra de 1/8" serve se for 6061-T6; se for 6063, é melhor usar 3/16".  
3. **Chapas:** 17,6 MPa no pior caso (coeficiente ~15) e furos dos eixos se movendo menos de 0,002 mm. O peso não desalinha corrente nem engrenagens, e há sobra de material para aliviar peso.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 19/10/2026 | Elaboração  | [Samuel Campos](https://gitlab.com/samuelcamposrocha5) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo), [Laís Soares](https://gitlab.com/Laisczt)  |