---
title: Relatório técnico de Modelagem CAD (PC1)
---

> Para a versão atualizada do PC-2, veja [Relatório técnico de Modelagem CAD (PC-2)](./relatorio-cad-2.md)

**Dados do Projeto**

<table>
    <tr>
        <td> Projeto:</td>
        <td> Robô de Sumô - Projeto Integrador 2</td>
    </tr>
    <tr>
        <td> Autor:</td>
        <td> Katharyna Lisboa Dias</td>
    </tr>
    <tr>
        <td> Software CAD:</td>
        <td> <em>SolidWorks</em></td>
    </tr>
    <tr>
        <td> Data:</td>
        <td> 11/09/2026</td>
    </tr>
</table>

## 1. OBJETIVO
Este relatório apresenta o desenvolvimento e a evolução dos modelos CAD
referentes ao projeto do Robô de Sumô, desenvolvido no âmbito do Projeto Integrador 2. A modelagem tem como finalidade avaliar a geometria da estrutura, a disposição dos
componentes e a adequação do projeto aos requisitos iniciais da disciplina,
considerando aspectos relacionados à fabricação, estabilidade e desempenho em
combate.

## 2. ESPECIFICAÇÕES TÉCNICAS E PARÂMETROS

-  Unidade de medida: milímetros (mm)
-  Escala de modelagem: 1:1
-  Material especificado: alumínio comercial
-  Desenho técnico: [Desenho técnico - A1](https://drive.google.com/file/d/1sjRRlZqqUZcYJkBxPxZamNQLpAeCN1p0/view?usp=sharing)

## 3. DESENVOLVIMENTO DOS PROTÓTIPOS
O desenvolvimento da estrutura foi realizado em duas etapas de modelagem,
permitindo a evolução gradual da proposta inicial até uma configuração mais detalhada.

### 3.1. Protótipo 1: Modelo Conceitual

O primeiro protótipo foi desenvolvido com o objetivo de representar visualmente
a proposta inicial do robô e verificar sua adequação aos requisitos estabelecidos pela
disciplina. Nesta etapa, foram definidos a geometria geral da carcaça e o formato
básico da estrutura, servindo como referência para o desenvolvimento das etapas
seguintes.

![Vista frontal 1](../assets/cad/img10.jpg){: .center}
/// caption | <
**Figura 1** — Protótipo 1: Vista isométrica frontal
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

![Vista traseira 1](../assets/cad/img14.jpg){: .center}
/// caption | <
**Figura 2** — Protótipo 1: Vista isométrica traseira
///
/// caption
Fonte: Elaborado pelos autores (2026).
///


### 3.2. Protótipo 2: Modelo Dimensionado
A partir do modelo conceitual, foi desenvolvido o segundo protótipo,
incorporando as dimensões previstas para o projeto e ajustes na estrutura. Nesta
etapa, também foi definida a disposição dos principais componentes, incluindo motores,
rodas e elementos eletrônicos.

A modelagem permitiu visualizar a montagem interna e identificar limitações
relacionadas ao espaço disponível e à configuração da estrutura. Essas observações
serviram como base para definir as alterações que serão incorporadas ao próximo
protótipo.


![Vista frontal 2](../assets/cad/img18.jpg){: .center}
/// caption | <
**Figura 3** — Protótipo 2: Vista isométrica frontal
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

![Vista traseira 2](../assets/cad/img17.jpg){: .center}
/// caption | <
**Figura 4** — Protótipo 2: Vista isométrica traseira
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

![Vista frontal 2 limpa](../assets/cad/img21.jpg){: .center}
/// caption | <
**Figura 5** — Protótipo 2: Vista isométrica frontal, sem as laterais e a capa protetora de eletrônica.
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## 4. Reestruturação do CAD

O CAD será reestruturado após a obtenção das dimensões definitivas dos
componentes eletrônicos, motores, mancais, correntes, engrenagens e baterias. Essas
medidas são necessárias para que o modelo final represente corretamente as
dimensões e o posicionamento dos componentes reais.
Entretanto, algumas alterações estruturais já foram identificadas a partir da análise do
protótipo atual, dos componentes utilizados e do estudo de diferentes configurações
de chassis.

As principais alterações previstas são:
• Redução da altura total do robô, buscando diminuir a altura do centro de gravidade (CG);
• Reorganização e melhor aproveitamento do espaço interno;
• Reposicionamento dos componentes;
• Rlteração da geometria da região frontal;
• Revisão da geometria da rampa;
• Retirada de chanfros que não apresentam função estrutural ou funcional;
• Revisão da estrutura de sustentação dos motores e demais componentes
mecânicos.


A reestruturação do CAD tem como objetivo obter uma estrutura mais compacta, rígida
e funcional, mantendo espaço suficiente para a instalação, manutenção e operação
dos componentes.

## 5. Justificativa do formato da rampa

A rampa frontal foi projetada com o objetivo de facilitar o contato com a parte inferior
do robô adversário durante o confronto. A extremidade frontal deverá permanecer o
mais próxima possível do piso, de acordo com as limitações de fabricação e do
regulamento da competição. Essa configuração busca facilitar a entrada da rampa sob
o adversário e, consequentemente, possibilitar que o robô exerça uma força de
elevação durante o confronto. A utilização de uma rampa inclinada também permite
direcionar a força aplicada pelo robô para a região inferior do adversário, favorecendo
seu deslocamento.

A geometria da rampa será avaliada considerando principalmente:
• Proximidade com o piso;
• Capacidade de contato e entrada sob o adversário;
• Resistência estrutural;
• Facilidade de fabricação;
• Integração com o chassi;
• Massa da estrutura.

O ângulo da rampa será definido a partir de um compromisso entre esses fatores,
buscando uma geometria funcional sem aumentar desnecessariamente a altura e a
massa da estrutura.

## 6. Justificativa do formato do chassi

O formato do chassi foi definido considerando principalmente as características e
dimensões dos componentes que serão utilizados no robô, além dos requisitos de
resistência, distribuição de massa, manutenção e funcionamento.

Diferentemente de configurações convencionais de robôs de sumô, a região inferior do
nosso robô necessita de um espaço maior devido ao conjunto de transmissão
utilizado. O sistema será composto por motores de furadeira, mancais, correntes e engrenagens, além das baterias. Dessa forma, a altura da região inferior do chassi
precisa ser suficiente para acomodar esses componentes de maneira segura e permitir
seu funcionamento adequado.

Apesar dessa necessidade, será buscada uma redução da altura das demais regiões
do robô, principalmente para diminuir a altura do centro de gravidade.

### 6.1 Utilização de dois níveis

Foi adotada uma configuração com dois níveis no chassi.

O primeiro nível será destinado principalmente aos componentes mecânicos, como
motores, mancais, correntes, engrenagens e baterias.

O segundo nível será destinado principalmente aos componentes eletrônicos.

A utilização de dois níveis foi considerada por dois motivos principais:

1. Gerenciamento térmico: o afastamento entre os componentes mecânicos e eletrônicos proporciona uma melhor separação física entre regiões que podem apresentar maior geração de calor, especialmente os motores.

2. Acesso à eletrônica: a disposição dos componentes eletrônicos em um nível superior facilita o acesso para manutenção, inspeção, substituição e realização de ajustes durante o desenvolvimento do robô.


Essa configuração também permite organizar melhor os componentes e reduzir a
interferência entre os sistemas mecânico e eletrônico.

### 6.2 Material do chassi

O chassi será construído em alumínio devido à combinação de características
desejáveis para o projeto, como:
- Boa relação entre resistência e massa;
- Facilidade de obtenção;
- Facilidade de usinagem e fabricação;
- Resistência adequada às solicitações mecânicas esperadas durante o confronto;
- Possibilidade de utilização de diferentes espessuras de chapa ou perfis conforme a necessidade estrutural.

A massa do material também será considerada durante o dimensionamento do robô,
uma vez que o projeto deve atender à categoria de 3 kg. Entretanto, a massa final não será definida apenas pelo material do chassi, mas pelo conjunto completo do robô, incluindo motores, transmissão, baterias, eletrônica, rodas e elementos de fixação.

## 7. Critérios de projeto da estrutura

A configuração final do robô será definida considerando os seguintes critérios:

### 7.1 Centro de gravidade

Busca-se manter o centro de gravidade o mais baixo possível, reduzindo a tendência
de instabilidade durante os confrontos e favorecendo a distribuição da massa sobre as rodas motrizes.

### 7.2 Tração

A distribuição dos componentes e da massa será estudada de forma a manter uma
quantidade adequada de carga sobre as rodas motrizes, buscando evitar perda de
aderência durante a aceleração e o empurrão do adversário.

### 7.3 Dimensões compactas

O chassi será mantido o mais compacto possível, desde que seja capaz de acomodar
todos os componentes e permitir seu funcionamento e manutenção.

### 7.4 Rigidez estrutural

A estrutura deverá apresentar rigidez suficiente para suportar os esforços gerados
durante os impactos e empurrões, evitando deformações que possam comprometer o
funcionamento dos componentes.

### 7.5 Manutenção

O projeto deverá permitir acesso aos componentes que apresentem maior necessidade
de manutenção ou substituição, principalmente motores, transmissão, bateria e
componentes eletrônicos.

## 8. Comparação com outras configurações de chassi
Para definir a geometria final, serão consideradas diferentes configurações de chassi,
avaliando suas vantagens e limitações.


| Configuração | Vantagens | Desvantagens |
| ------------ | --------- | ------------ |
| Chassi de um único nível| Menor complexidade e menor quantidade de peças | Dificulta a organização dos componentes e o acesso à eletrônica|
|Chassi de dois níveis | Melhor organização, separação dos componentes e acesso à eletrônica | Pode aumentar a altura total e elevar o centro de gravidade|
| Chassi retangular  |Simples de fabricar, bom aproveitamento interno e facilidade de montagem| Necessita de uma solução específica para a região frontal|
|Chassi com frente em cunha/rampa | Facilita a interação com o adversário e permite direcionar a força para a região inferior| Pode aumentar a complexidade da fabricação |
|Chassi compacto com rampa frontal |Combina organização interna, compactação e função de ataque frontal | Exige maior cuidado no posicionamento dos componentes |

A escolha da configuração final será feita considerando o conjunto de requisitos do
robô, e não apenas uma característica isolada.

## 9. Diretrizes para a configuração final

A configuração final do robô buscará combinar:
- Baixo centro de gravidade;
- Boa distribuição de massa;
- Alta rigidez estrutural;
- Boa tração;
- Rampa frontal próxima ao piso;
- Estrutura compacta;
- Acesso facilitado aos componentes;
- Separação adequada entre sistemas mecânico e eletrônico;
- Massa total compatível com a categoria de 3 kg.

## 10. Tabela para Resumo Geral

| ITEM | DESCRIÇÃO  JUSTIFICATIVA |  CRITÉRIOS / OBJETIVOS |
| ---- | ------------------------ | ---------------------- |
|**1. Reestruturação do CAD** | O CAD será reestruturado após a obtenção das dimensões definitivas dos componentes eletrônicos, motores, mancais, correntes, engrenagens e baterias, garantindo que o modelo represente corretamente as dimensões e o posicionamento do componentes reais. |Reduzir a altura total; diminuir o centro de gravidade (CG); reorganizar o espaço interno; reposicionar os componentes; alterar   região frontal; revisar a rampa; retirar chanfros sem função estrutural ou funcional;revisar a sustentação dos motores e componentes mecânicos.|
|Objetivo da reestruturação |Obter uma estrutura mais compacta, rígida e funcional, mantendo espaço adequado para instalação, manutenção e operação dos componentes.|  Compactação; rigidez;  funcionalidade;  facilidade de manutenção. |
| **2. Formato da rampa** | A rampa frontal foi projetada para facilitar o contato com a parte inferior do robô adversário durante o confronto. A extremidade frontal deverá permanecer o mais próxima possível do piso, respeitando as limitações de fabricação e o regulamento da competição. |   Facilitar a entrada sob o adversário; possibilitar sua elevação; favorecer seu deslocamento; manter resistência estrutural. |
|Geometria da rampa| A rampa inclinada permite direcionar a força aplicada pelorobô para a região inferior do adversário. O ângulo serádefinido considerando o equilíbrio entre desempenho e características construtivas. |  Proximidade com o piso;  capacidade de entrada sob o adversário;  resistência;  facilidade de fabricação;  integração com o chassi;  baixa massa.
|**3. Formato do chassi**| O formato do chassi foi definido considerando as características e dimensões dos componentes, além dos requisitos de resistência, distribuição de massa, manutenção e funcionamento.| Acomodar todos os componentes; garantir resistência;  favorecer a distribuição de massa; facilitar a manutenção.  |
|Espaço para o sistema de transmissão |  A região inferior necessita de maior espaço devido ao conjunto de transmissão composto por motores de furadeira, mancais, correntes e engrenagens, além das baterias. Por isso, essa região terá altura suficiente para acomodar os componentes com segurança. | Acomodação dos componentes;  funcionamento adequado; segurança; resistência. |
|Redução da altura |Apesar da necessidade de espaço para o sistema mecânico, será buscada a redução da altura das demais regiões do robô. |  Reduzir a altura do centro de gravidade e melhorar a estabilidade.|
|**3.1 Dois níveis** |  Foi adotada uma configuração de dois níveis para organizar os componentes e facilitar a manutenção. |   Organização;  separação dos sistemas;  manutenção. |
| Primeiro nível | Destinado principalmente aos componentes mecânicos, como motores, mancais, correntes, engrenagens e baterias. | Concentrar os componentes demaior massa na região inferior e favorecer o baixo centro de gravidade. |
| Segundo nível | Destinado principalmente aos componentes eletrônicos. | Facilitar o acesso, a manutenção, a inspeção, a substituição e os ajustes. |
| Gerenciamento térmico|  A separação entre os níveis permite maior afastamento entre os componentes mecânicos e eletrônicos, especialmente em relação aos motores, que podem apresentar maior geração de calor. | Reduzir interferências entre os sistemas e melhorar a organização dos componentes. |
|**3.2 Material do chassi**| O chassi será construído em alumínio devido à combinação de resistência, massa, disponibilidade e facilidade de fabricação. | Boa relação resistência/massa;  facilidade de obtenção;  facilidade de usinagem; resistência adequada; possibilidade de utilização de diferentes espessuras e perfis. |

## 11. Referência Bibliográfica

- [1] FUJI SOFT INCORPORATED. 全日本ロボット相撲大会: All Japan Robot-Sumo
Tournament. [S. l.], 2026. Disponível em: https://www.fsi.co.jp/sumo/index.html. Acesso em: 18 set. 2026, 20:00.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 25/09/2026 | Porte do pdf para md | [Laís Cecília](https://gitlab.com/laisczt) | |
| 1.1 | 19/10/2026 | Renomeado e add link pra versão atualizada| [Laís Cecília](https://gitlab.com/laisczt) | |
| 1.2 | 19/10/2026 | Mudados pointers das imagens | [Rodrigo Orlandi](https://gitlab.com/orlandirodrigo) | |
