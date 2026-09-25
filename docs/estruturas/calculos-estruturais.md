---
title: Dimensionamento do Chassi e da Rampa
---

## 1. INTRODUÇÃO
No projeto estrutural de um robô de sumô, o chassi e a rampa (cunha) cumprem três funções
primordiais: suportar as cargas de impacto frontal contra o oponente, transferir o esforço
trativo dos pneus/esteiras para o solo sem fletir excessivamente e manter o centro de
gravidade no local estratégico para evitar capotamento ou perda de aderência.

Para dimensionar a estrutura de forma consistente, dividimos os cálculos necessários em
etapas bem definidas.

### 1.1 Estimativa da Força de Impacto (Dinâmica de Colisão)
A maior solicitação que o robô experimenta ocorre na batida frontal contra outro robô em
velocidade máxima. Para calcular essa força, utiliza-se o teorema do impulso e quantidade
de movimento:

$$I = \Delta p \rightarrow F_{\text{méd}} \cdot \Delta t = m \cdot \Delta v $$

- **Massa** ($𝑚$): massa total do robô (definida pela categoria, por exemplo, 3 kg no Sumô
Auto/RC clássico).
- **Variação de velocidade** ($\Delta 𝑣$): caso o robô esteja a uma velocidade $v_1$ e o
oponente venha em sentido oposto a $v_2$, na pior hipótese (colisão frontal com
parada súbita ou rebote), $\Delta v = v_{1} + v_{2}$
- **Tempo de deformação** ($\Delta 𝑡$): tempo em que ocorre a desaceleração (geralmente na
ordem de 0,005 a 0,02 segundos, a depender da rigidez da ponta e do chassi).

A partir dessa força média estimada $𝐹_{\text{méd}}$ 
aplica-se um coeficiente dinâmico para obter a força
estática equivalente de projeto.

### 1.2 Dimensionamento da Rampa (Flexão e Tensão Admissível)

A lâmina frontal ou rampa funciona estruturalmente como uma viga engastada ou apoiada no
chassi sob ação dessa força frontal e de atrito.

O cálculo verifica se o material escolhido (como Aço 1045 temperado, Hardox ou Alumínio
7075) suporta o momento fletor sem deformar plasticamente:

$$\sigma _{\text{máx}} = \frac{M \cdot y}{I_{Z}} \leq \frac{S_{y}}{FS}$$

- $\sigma _{\text{máx}}$: tensão normal máxima atuante.
- $𝑀$: momento fletor na raiz da lâmina ($M = F_{\text{impacto}} \cdot L_{\text{braço}}$).
- $𝐼_{Z}$: momento de inércia da seção transversal da lâmina.
- $𝑦$: distância da linha neutra à fibra mais externa (para seção retangular, metade da
espessura).
- $𝑆_{y}$: limite de escoamento do material.
- $𝐹𝑆$: fator de segurança adotado (geralmente entre 1,5 e 2,0).


### 1.3 Rigidez e Flexão do Chassi (Flecha Máxima)

O assoalho do robô não pode fletir a ponto de raspar no dohyo (tatame) ou desalinharem os
eixos dos motores e mancais de tração.

Modela-se o assoalho ou longarina como uma viga com carregamento distribuído (peso das
baterias, ímãs e eletrônica) e apoios nos eixos das rodas, **calculando a deflexão máxima**
**(flecha** $\delta$**)**:


$$\delta_{\text{máx}} = \frac{k \cdot P \cdot L^{3}}{E \cdot I_{Z}} \leq \delta _{\text{admissível}}$$

- 𝐸: módulo de elasticidade do material (ex.: 𝑒𝑥. : $\approx$ 200 GPa para aço, $\approx$ 70 GPa para alumínio).
- $\delta_{\text{admissível}}$: normalmente limitado a frações de milímetro para não comprometer a altura livre do solo (ground clearance).

### 1.4 Localização do Centro de Gravidade (CG) e Equilíbrio

O chassi define a distribuição geométrica das massas. O cálculo das coordenadas do CG
($X_{cg}, Y_{cg}, Z_{cg}$) é feito por ponderação de cada subsistema:

$$ X_{cg} = \frac{\Sigma (m_{i} \cdot x_{i})}{\Sigma m_{i}},\quad Z_{cg} = \frac{\Sigma (m_{i} \cdot Z_{i})}{\Sigma m_{i}}$$

- $𝑍_{𝑐𝑔}$ **(altura) o mais baixo possível**: evita o tombamento quando empurrado para cima pela cunha adversária.
- $𝑋_{𝑐𝑔}$ **(longitudinal)**: levemente deslocado para a frente para manter a rampa pressionada contra o solo, mas com peso suficiente sobre os eixos motrizes para garantir tração máxima.

### 1.5 Cisalhamento e Arrancamento das Uniões (Parafusos ou Soldas)

As fixações da lâmina e dos mancais de motor ao chassi concentram tensão de cisalhamento:

$$\tau = \frac{F_{\text{impacto}}}{n \cdot A_{\text{parafuso}}} \leq \tau_{\text{adm}}$$

Onde $𝑛$ é o número de parafusos e $𝐴_{\text{parafuso}} é a área da seção resistente da rosca.

## 2 CÁLCULOS DE IMPACTO

Em um combate de sumô de 3 kg, o pior cenário estrutural ocorre no choque frontal direto,
onde ambos os robôs aceleram do início da rodada até a colisão no centro do *dohyo*.

### 2.1 Equação Governante

A colisão é modelada pelo princípio do Impulso e Quantidade de Movimento [[1]](#referencias):

$$\vec{I} = \int_{t1}^{t2} \vec{F}(t)\ d(t) = \Delta \vec{p} = m \cdot \overrightarrow{v_{2}} - m \cdot \overrightarrow{v_{1}}$$

Para fins de projeto estrutural em engenharia mecânica, adota-se a Força Média de Impacto ($𝐹_{méd}$) atuando em um intervalo infinitesimal de desaceleração $\Delta 𝑡$:

$$F_{\text{méd}} = \frac{m \cdot |\Delta v|}{\Delta t}$$

Onde:

- $𝑚 = 3𝑘𝑔$ (massa do nosso robô).
- $|\Delta v| = 𝑣_{\text{rel}} = 𝑣_{\text{nosso}} + 𝑣_{\text{oponente}}$ (no pior cenário de choque frontal inelástico com parada súbita).
- $\Delta 𝑡$ é a duração temporal do contato da colisão (tempo de deformação elástica dos materiais em contato).

Conforme a mecânica de impacto [[1]](#referencias), analisamos o choque frontal direto entre dois corpos de massa idêntica com velocidades opostas:

## 2.2 Dados de Entrada Adotados

- **Massa do nosso robô** ($𝑚$): 3,0 kg
- **Velocidade do nosso robô** ($𝒗_{1}$): 1,0 m/s
- **Velocidade do oponente** ($𝒗_{2}$): −1,0 m/s$ (pior cenário, colidindo frontalmente)
- **Variação de velocidade relativa** ($\Delta v$):

$$\Delta v = v_{1} - v_{2} = 1,0 - (-1,0) = 2,0 m/s$$

- **Tempo de colisão / desaceleração** ($\Delta 𝒕$): Para lâmina frontal metálica direta, adota-se $\Delta 𝑡$ = 0,01 s(10 ms).


## 2.3 Cálculo da Força Média de Impacto ($𝐹_{méd}$)

Pelo Teorema do Impulso e Quantidade de Movimento:

$$I = \Delta p \implies F_{\text{méd}} \cdot \Delta t = m \cdot \Delta v$$

Substituindo os valores numéricos:

$$F_{\text{méd}} = \frac{3,0 kg \cdot 2,0 m/s}{0,01 s} = \frac{6,0\ N \cdot s}{0,01s} = 600 N$$

Isso equivale a uma força média de desaceleração de aproximadamente **61 kgf** atuando na ponta frontal do robô.

## 2.4 Força Dinâmica de Pico de Projeto ($𝐹_{\text{pico}}$)

Em colisões mecânicas reais, a força não é constante: ela atinge um pico no instante de máxima deformação elástica (curva senoidal ou triangular do impulso).

Para considerarmos a sobrecarga de pico no dimensionamento estrutural elástico (sem
deformação plástica permanente), aplica-se um fator dinâmico típico de impacto $𝑘_{_text{din}} = 1,5 \text{𝑎} 2,0$:

$$F_{\text{pico}} = 2 \cdot F_{\text{méd}} = 2 \cdot 600 N = 1200 N$$

Portanto, a força de projeto para verificarmos a integridade da rampa e das fixações na ponta frontal é de **1.200 N** (ou $\approx$ 122 kgf).

## 3 DIMENSIONAMENTO E VERIFICAÇÃO À FLEXÃO DA RAMPA

Como a rampa possui dimensões nominais de 200 mm de largura por 200 mm
de comprimento e se desdobra (cai) no início do combate, precisamos determinar a
espessura de parede mínima necessária para que o impacto de 1.200 N obtido não
cause deformação plástica permanente.

### 3.1 Propriedades do Material de Referência (Alumínio 6063-T5)

- **Limite de escoamento **($S_{y}$): adotamos conservadoramente $𝑆_{y} = 130$ MPa ($130 N/mm^{2}$) para o alumínio comercial arquitetônico [[2]](#referencias).
- **Fator de segurança** ($FS$): adotamos $FS = 1,5$.
- **Tensão admissível de projeto** ($\sigma_{\text{adm}}$):

$$\sigma_{\text{adm}} = \frac{S_{y}}{FS} = \frac{130}{1,5} \approx 86,67 \text{MPa}$$

### 3.2 Geometria e Condições de Contorno da Rampa

- **Material**: Alumínio liga AA 6063-T5 ($S_{y} = 130 MPa,\ \sigma _{\text{adm}} = 86,67 \text{MPa} \text{com} FS = 1,5$) [[2]](#referencias).

- **Largura (b)**: 200 mm.
- **Espessura da chapa (t)**: 1,5 mm.
- **Apoios**: a linha de contato da lâmina no solo e os 2 pontos de fixação nos
braços de sustentação. O espaçamento entre os braços traseiros é de
aproximadamente $𝐿_{\text{apoio}} \approx$ 80 mm a 100 mm.

### 3.3 Efeito do Enrijecimento por Curvatura (Momento de Inércia Efetivo)

Uma chapa plana de 1,5 mm tem momento de inércia em relação ao plano:

$$I_{\text{plana}} = \frac{b \cdot t^{3}}{12} = \frac{200 \cdot (1,5)^{3}}{12} = 56,25\ mm^{4}$$

Ao conformar um arco cilíndrico com flecha geométrica ℎ ≈ 25 mm ao longo da
seção (como visto na curvatura manual), a rigidez contra flambagem frontal cresce
exponencialmente.

Pela teoria das estruturas de casca [[3]](#referencias), sob o impacto
frontal $F_{\text{pico}}$ = 1.200 N, a força se decompõe em:

- Uma componente normal ao solo (que comprime a ponta da rampa contra o
*dohyo*, melhorando a raspagem).
- Uma componente tangencial transmitida como **esforço normal de
compressão** diretamente para os dois braços de suporte.

### 3.4 Tensão de Compressão Direta na Chapa

A área transversal resistente da chapa sob compressão axial é:

$$A_{\text{chapa}} = b \cdot t = 200\ mm \cdot 1,5\ mm = 300\ mm^{2}$$

Mesmo que a totalidade da força de pico de $1.200\text{N}$ fosse transmitida como
compressão pura:

$$\sigma_{\text{comp}} = \frac{F_{\text{pico}}}{A_{\text{chapa}}} = \frac{1200\ N}{300\ mm^{2}} = 4,0\ Mpa$$

Como $\sigma_{\text{comp}} - 4,0 \text{MPa} \ll \sigma_{\text{adm}} = 86,67\ \text{MPa}$, a chapa de 1,5 mm resiste à
compressão direta com ampla margem de segurança.


### 3.5 O Ponto Crítico Real: Flexão Local Entre os Dois Braços

O esforço mais severo que essa rampa curva enfrentará ocorrerá quando a
cunha do oponente bater pontualmente no meio da lâmina, entre os dois braços de
alumínio.

Modela-se essa região central como uma viga bi apoiada nos dois braços (vão
livre ($L_{\text{vão}} \approx$ 90 mm):

$$M_{\text{local}} = \frac{F_{\text{pico} \cdot L_{\text{vão}}}{4} = \frac{1.200\ N \cdot 90\ mm}{4} = 27.000\ N \cdot mm$$

A curvatura da chapa confere uma altura de seção resistente útil de contato estimada de
pelo menos $h_{\text{curva}}\approx $ 15 mm. Para essa seção curva:

$$W_{\text{efetivo}} \approx \frac{t \cdot h_{\text{curva}}^{2}}{6} \cdot k_{\text{curvatura}} \approx 450\ mm^{3}$$

$$\sigma_{\text{local}} = \frac{M_{\text{local}}}{W_{\text{efetivo}}} = \frac{27.000 N \cdot mm}{450\ mm^{3}} = 60\ \text{MPa}$$

Como $60 \text{MPa} \leq \sigma _{\text{adm}} = 86,67 \text{MPa}$, a rampa de **1,5 mm curvada resiste ao impacto**, desde que apoiada pelos dois braços como no projeto de referência.

## 4 DIMENSIONAMENTO DAS LIGAÇÕES PARAFUSADAS

### 4.1 Propriedades Mecânicas do Fixador (Aço Classe 8.8)

Conforme a norma NBR ISO 898-1 e manuais de elementos de máquinas
[[4]](#referencias):

- **Limite de escoamento à tração** ($S_{y}$): 640 MPa.
- **Limite de escoamento ao cisalhamento puro** ($\tau_{y}$) pelo critério de energia de distorção de von Mises:

$$\tau_{y} = \frac{S_{y}}{\sqrt{3}} = \frac{369,3}{2,0} \approx 184,6 \text{MPa}$$

- **Tensão admissível de cisalhamento** ($\tau _{\text{adm}}$): com fator de segurança $𝐹𝑆$ = 2,0:

$$\tau_{\text{adm}} = \frac{\tau_{y}}{FS} = \frac{369,3}{2,0} \approx 184,6 \text{MPa}$$

### 4.2 Cálculo da Tensão de Cisalhamento nos Parafusos

Considerando uma fixação com **2 parafusos M3** (um em cada braço) ou **4 parafusos M3** (dois em cada braço, como na imagem de referência):


Para um parafuso **M3**, a área da seção resistente ao corte nominal ($d$ = 3 mm
no corpo liso) é:

$$A_{s} \approx \frac{\pi \cdot d^{2}}{4} = \frac{\pi \cdot 3^{2}}{4} \approx 7,07\ mm^{2}$$

#### 4.2.1 Cenário A: 2 parafusos M3 (1 por braço)

Cada parafuso absorve metade da força (600 N):

$$\tau = \frac{F_{\text{pico}}}{n \cdot A_{s}} = \frac{1.200\ N}{2 \cdot 7,07\ mm^{2}} \approx \frac{1.200}{14,14} \approx 84,87 \text{MPa}$$

Como 84,87 MPa < 184,6 MPa, resiste com folga.

#### 4.2.2 Cenário B: 4 parafusos M3 (2 por braço):

$$\tau = \frac{1.200\ N}{4 \cdot 7,07\ mm^{2}} \approx \frac{1.200}{28,28} \approx 42,43 \text{MPa}$$

A tensão fica ainda menor, garantindo extrema robustez contra corte por
cisalhamento puro.

### 4.3 Verificação ao Esmagamento da Chapa de Alumínio (Bearing Stress)

Em chapas finas (𝑡 = 1,5 mm), o modo de falha mais provável não é o parafuso
quebrar, mas sim o parafuso rasgar ou ovalizar o furo do alumínio (tensão de
esmagamento superficial $\sigma_{b}$).

A tensão de contato no furo é calculada por [[5]](#referencias):

$$\sigma_{b} = \frac{F_{\text{parafuso}}}{d \cdot t}$$

Para o caso com 4 parafusos M3 ($F_{\text{parafuso}}$ 
= 300 N):

- 𝑑 = 3 mm
- 𝑡 = 1,5 mm
- Área de contato projetada: $A_{b} = 3 \cdot 1,5 = 4,5\ mm^{2}$

$$ \sigma_{b} = \frac{300\ N}{4,5\ mm^{2}} \approx 66,67 \text{MPa}$$

Para o alumínio 6063-T5, o limite admissível ao esmagamento superficial é de
aproximadamente $\sigma_{b, \text{adm}} \approx 1,5 \cdot S_{y} = 1,5 \cdot 130 = 195 \text{MPa}$. Como 66,67 MPa < 195 MPa, a chapa de 1,5 mm **não sofrerá rasgamento nos furos**, desde que a distância do centro do furo até a borda da chapa seja de pelo menos 2 ⋅ $d$ (ou seja,
$\geq$ 6 mm da margem).


## 5 ANÁLISE COMPARATIVA DO FUNDO DO CHASSIS

### 5.1 Geometria de Referência e Carregamento

Para a categoria de 3 kg, o tamanho de base padrão de robôs de perfil
compacto é de aproximadamente **150 mm de largura (b) por 150 mm de
comprimento livre entre eixos/apoios (L)**.

**Comprimento livre (L)**: 150 mm = 0,15 m.
**Largura da chapa (b)**: 150 mm = 0,15 m.
**Carga vertical interna (P)**: peso somado da bateria, motores, eletrônica e uma
eventual sobrecarga normal concentrada no centro, totalizando conservadoramente
$P = 30\ N$ (equivalente aos 3 kgf totais aplicados no pior caso ao centro).

Adotamos para comparação duas espessuras comerciais habituais para
fundos:

- **Opção 1: Chapa de Aço SAE 1045 com espessura $t = 2,0\ mm$**.
- **Opção 2: Chapa de Alumínio AA 6061-T6 com espessura $t = 3,0mm$**

(adotamos 3,0 mm no alumínio para compensar o menor módulo de elasticidade
mantendo a rigidez).

### 5.2 Propriedades Mecânicas dos Materiais

De acordo com os manuais de ensaios e ciência dos materiais [[2]](#referencias):

- **Aço SAE 1045**:
    - Massa volumétrica ($\rho$): $\approx 7.850\ kg/m^{3}$ (7,85 g/cm^3^).
    - Módulo de elasticidade ($E$): 205 GPa = 205.000 MPa.
    - Limite de elasticidade ($𝑆_{y}$): $\approx$ 310 MPa (recozido/laminado a quente).

- **Alumínio AA 6061-T6**:

    - Massa volumétrica ($\rho$): $\approx 2.700\ kg/m^{3}$ (2,70 g/cm^3^).
    - Módulo de elasticidade ($E$): 69 GPa = 69.000 MPa.
    - Limite de elasticidade ($𝑆_{y}$): $\approx$ 276 MPa.

### 5.3 Cálculo da Massa da Chapa do Fundo (𝑚)

O volume da placa plana retangular é $V = b \cdot L \cdot t$:
**Aço SAE 1045 ($t = 2,0\ mm$):**

$$V_{\text{aço}} = 150 \cdot 150 \cdot 2,0 = 45.000\ mm^{3} = 45\ cm^{3}$$

$$m_{\text{aço}} = V_{\text{aço}} \cdot \rho_{\text{aço}} = 45\ cm^{3} \cdot 7,85\ g/cm^{3} \approx 353,25\ g$$


**Alumínio AA 6061-T6 ($t = 3,0\ mm$)**:

$$V_{\text{al}} = 150 \cdot 150 \cdot 3,0 = 67.500\ mm^{3} = 67,5\ cm^{3}$$
$$m_{\text{al}} = V_{\text{al}} \cdot \rho_{\text{al}} = 67,5\ cm^{3} \cdot 2,70\ g/cm^{3} \approx 182,25\ g$$


**Diferença de peso**: A chapa de alumínio com 3 mm é **171 g mais leve** do que a de
aço de 2 mm, o que liberta margem de massa para componentes de transmissão,
motores ou lastro estrategicamente posicionado à frente.

### 5.4 Cálculo da Rigidez e Deflexão Central (Flecha Máxima $\delta_{\text{máx}}$)

Modelando o fundo como uma placa bi apoiada nos eixos frontal e traseiro sob
carga central $P = 30 N$ [[5]](#referencias):

$$\delta_{\text{máx}} = \frac{P \cdot L^{3}}{48 \cdot E \cdot I_{Z}}$$

Sendo o momento de inércia da secção transversal da chapa dado por $I_{Z} = \frac{b \cdot t^{3}}{12}$:

**Para o Aço SAE 1045 ($t = 2,0\ mm)$**:

$$I_{Z, \text{aço}} = \frac{150 \cdot (2,0)^{3}}{12} = \frac{150 \cdot 8}{12} = 100\ mm^{4}$$

$$\delta_{\text{máx, aço}} = \frac{30\ N \cdot (150\ mm^{3})}{48 \cdot 205.000\ N/mm^{2} \cdot 100\ mm^{4}} = \frac{101.250.000}{984.000.000} \approx 0,103\ mm$$

Para o Alumínio AA 6061-T6 ($t = 3,0\ mm$):

$$I_{Z, \text{ak}} = \frac{150 \cdot (3,0)^{3}}{12} = \frac{150 \cdot 27}{12} = 337,5\ mm^{4}$$

$$\delta_{\text{máx, al}} = \frac{30\ N \cdot (150\ mm^{3})}{48 \cdot 69.000\ N/mm^{2} \cdot 337,5\ mm^{4}} = \frac{101.250.000}{1.117.800.000} \approx 0,091\ mm$$

#### 5.4.1 Conclusão e Recomendação estrutural

O **Alumínio com 3 mm de espessura é a melhor opção para o fundo do chassi**. Devido ao efeito cúbico da espessura no momento de inércia ($t^{3}$), uma chapa
de 3 mm de alumínio deforma menos que a de 2 mm de aço, sendo simultaneamente
cerca de **48% mais leve** e muito mais fácil de furar para a passagem de parafusos e fixação dos motores MD-RS550PH.

O uso de Aço 1045 no fundo só se justificaria se o robô competisse numa pista
estritamente ferromagnética e o objetivo fosse usar o próprio chassis de aço como
circuito fechado para ímanes de neodímio.

## 6 DISTRIBUIÇÃO DE CARGAS, CENTRO DE GRAVIDADE E ESFORÇO NA CORRENTE


### 6.1 Balanço Longitudinal de Cargas e Localização Ótima do *CG*

Em um veículo com tração 4x4 (4WD) [[1]](#referencias), a força máxima de
empurrão no dohyo é dada pela soma das forças normais sobre os pneus
multiplicadas pelo coeficiente de atrito estático ($\mu$):

$$F_{\text{tração, máx}} = \mu \cdot (N_{\text{diant}} + N_{\text{tras}}) = \mu \cdot m \cdot g$$

Sendo:

$$m = 3,0\ kg$$

$$g - 9,81\ m/s^{2} \rightarrow P = 29,43\ N \approx 30\ N$$

Se a distância entre os eixos dianteiro e traseiro for $L_{\text{eixos}}$= 100 mm (compatível
com os motores de 120 mm cruzados), a condição ideal para o *CG* longitudinal ($X_{cg}$, medido a partir do eixo traseiro) é:

$$X_{cg} \approx 0,55 \cdot L_{\text{eixos}} \text{ a } 0,60 \cdot L_{\text{eixos}} \rightarrow X_{cg} \approx 55 \text{ a } 60\ mm$$

**Por que deslocar ligeiramente para a frente?**

Garante que cerca de 55% do peso fique sobre o eixo dianteiro e ajude a
pressionar a ponta da rampa contra o solo, impedindo que a cunha do oponente entre
por baixo.

Mantém cerca de 45% do peso no eixo traseiro, de modo que os quatro pneus
de borracha/silicone operem próximos da sua capacidade de atrito ideal sem descolar
do piso.

### 6.2 Cálculo do Torque de Saída na Roda e Força Trativa
O motor MD-RS550PH tem torque de estol de $T_{\text{stall}} \approx 0,377 N \cdot m \text{ a } 12\ V$. Para atingirmos a velocidade calculada na Etapa 1 ($v \approx 1,0\ m/s$ com pneus típicos de diâmetro $D_{\text{roda}} = 50$ mm e utilizando uma caixa de redução planetária acoplada:

Rotação necessária na roda:

$$\omega_{\text{roda}} = \frac{v}{r_{\text{roda}}} = \frac{1,0\ m/s}{0,025\ m} = 40\ rad/s \approx 382\ rpm$$

Como a rotação nominal em eficiência máxima do RS-550 é de cerca de
18.000 rpm, a relação de redução da planetária (𝑖) necessária para essa faixa gira em torno de $i \approx$ 36: 1 𝑎 45: 1.
Considerando um redutor planetário padrão de $i =$ 36: 1 com rendimento
mecânico $\eta \approx$  75%:

**Torque disponível em regime na roda ($T_{\text{roda}}$)**:

$$T_{\text{roda}} \approx T_{\text{motor, ef}} \cdot i \cdot \eta \approx 0,042\ N \cdot m \cdot 36 \cdot 0,75 \approx 1,13\ N \cdot m$$

**Força trativa por motor:**

$$F_{\text{trativo}} = \frac{T_{\text{roda}}}{r_{\text{roda}}} = \frac{1,13\ N \cdot m}{0,025\ m} \approx 45,2 N$$

Para os dois motores juntos em empurrão contínuo: $F_{\text{total}} \approx$ 90,4 N ($\approx$ 9,2 kgf de empurrão contínuo, suficiente para arrastar qualquer oponente de 3 kg cujo atrito com o piso seja superado).

### 6.3 Dimensionamento da Transmissão por Corrente ASA 25 (16 Dentes)

Agora verificamos o esforço mecânico sobre a corrente e as engrenagens
[[4]](#referencias):

**Diâmetro primitivo ($D_{p}$) da engrenagem ASA 25 com 𝒁 = 𝟏𝟔 dentes:**

$$D_{p} = \frac{p}{sen(\frac{180º}{Z})} = \frac{6,35\ mm}{sen(11,25º)} \approx \frac{6,35}{0,1951} \approx 32,55\ mm$$

Raio primitivo: $r_{p} \approx$ 16,28 mm = 0,0163 m.

**Força de tração máxima na corrente ($F_{\text{corrente}}$):**

No pior cenário (o robô travado contra o adversário, com o motor fornecendo
torque pleno no estol regulado):

$$F_{\text{corrente}} = \frac{T_{eixo}}{r_{p}}$$

Mesmo em uma situação de pico com torque estático elevado de $T_{\text{pico}} \approx 3,5\ N \cdot m$:

$$F_{\text{corrente}} = \frac{3,5\ N \cdot m}{0,0163\ m} \approx 214,7 N \approx 22 \text{kgf}$$

**Carga de ruptura da corrente ASA 25:**

Segundo a norma ANSI B29.1[[9]](#referencias), a carga mínima de ruptura de tração de uma
corrente ASA 25 de aço é de aproximadamente **3.500 N** ($\approx$ 350 kgf).

**Fator de segurança da corrente (𝑭𝑺):**

$$FS = \frac{3.500\ N}{214,7\ N} \approx 16,3$$


A corrente ASA 25 com engrenagens de 16 dentes trabalhará com folga
extrema de segurança mecânica, tornando praticamente impossível a quebra dos elos
por esforço trativo puro.

## 7 VERIFICAÇÃO ESTRUTURAL DO EIXO M8 E DOS MANCAIS

### 7.1 Condições de Contorno e Carregamento no Eixo Secundário

No eixo que não é tracionado diretamente pelo motor, atuam duas solicitações
principais simultâneas:

**Força radial proveniente da corrente ASA 25 ($F_{\text{corrente}}$)**: calculada na Etapa
5 como $F_{\text{corrente}} \approx$ 215 N atuando na engrenagem.

**Reação normal do solo na roda ($N_{\text{roda}}$)**: fração do peso do robô somada ao esforço dinâmico, totalizando cerca de 15 N 𝑎 20 N.

**Carga lateral de impacto em curva ou colisão descentralizada**: adotamos
uma carga combinada estática máxima de flexão no eixo de $F_{\text{eixo}}$ = **300 N** (englobando tração da corrente e choque radial).

Considerando a distância entre o rolamento 688ZZ e o mancal KFL08 como
$L_{\text{mancais}} \approx$ 35 mm (0,035 m), com a roda ou engrenagem posicionada no ponto médio mais desfavorável ($a$ = 17,5 mm)

### 7.2 Momento Fletor e Tensão Normal Máxima no Eixo M8

O parafuso M8 possui diâmetro externo nominal $d$ = 8 mm e diâmetro do núcleo
da rosca $d_{r} \approx$ 6,65 mm (conforme norma ISO 68-1[[7]](#referencias)).
Modelando como uma viga bi apoiada sob carga concentrada central
[[5]](#referencias):

$$M_{\text{máx}} = \frac{F_{\text{eixo}} \cdot L_{\text{mancais}}}{4} = \frac{300\ N \cdot 35\ mm}{4} = 2.625\ N \cdot mm = 2,625\ N \cdot m$$

O módulo de resistência à flexão da seção circular na região roscada mais crítica é:

$$W_{f} = \frac{\pi \cdot d_{r}^{3}}{32} = \frac{\pi \cdot (6,65\ mm)^{3}}}{32} \approx \frac{\pi \cdot 294,08}{32} \approx 28,87\ mm^{3}$$

A tensão normal máxima de flexão atuante na fibra mais externa é:

$$\sigma_{\text{máx}} = \frac{M_{\text{máx}}}{W_{f}} = \frac{2.625\ N \cdot mm}{28,87\ mm^{3}} \approx 90,93\ \text{MPa}$$

Para um parafuso de aço classe 8.8 (limite de escoamento $S_{y}$= 640 MPa):

$$FS = \frac{S_{y}}{\delta_{\text{máx}}} = \frac{640\ \text{MPa}}{90,93\ \text{MPa}} \approx 7,04$$

O fator de segurança de $\approx$ 𝟕 confirma que o parafuso M8 não sofrerá empenamento,
mesmo sob forte tração da corrente ou choques radiais das rodas.

### 7.3 Verificação da Capacidade de Carga dos Mancais (688ZZ e KFL08)
Conforme os manuais de seleção de rolamentos [[4]](#referencias):

**Rolamento 688ZZ (Miniatura rígido de esferas):**

- Capacidade de carga estática (*C*~0~): $\approx$ 590 N(59 kgf).
- Capacidade de carga dinâmica (*C*): $\approx$ 1.250 N(125 kgf).
- Carga radial máxima aplicada no apoio: metade da carga de 300 N $\rightarrow R_{\text{mancal}} =$ 150 N.

Como $R_{\text{mancal}}$ = 150 N $\lt C_{0} =$ 590 N,  o rolamento trabalha com fator de segurança de 3,9 contra deformação permanente das esferas e pistas.

**Mancal KFL08 (Flangeado em liga de zinco com rolamento interno de esferas):**

- Capacidade de carga estática (*C*~0~): $\approx$ 780 a 850 N

Com carga de 150 N, opera em regime sem risco de falha mecânica prematura durante os combates de 3 minutos.

Para calcular a altura do centro do eixo, analisamos a geometria a partir do
plano do solo:

**Raio da roda (*R*)**:

Com um diâmetro de 50 mm, o raio é:

$$R = \frac{50\ mm}{2} = 25\ mm$$

**Altura do centro do eixo em relação ao solo ($h_{\text{solo}}$):**

Como a roda tangencia o solo, o centro do seu eixo fica localizado exatamente
à distância do seu raio em relação ao chão:

$$h_{\text{solo}} = 25\ mm$$$

**Altura do centro do eixo em relação à base do chassi ($h_{\text{chassi}}$):**

A face inferior do chassi ficará a 2 mm do chão (ground clearance):

$$h_{\text{chassi}} = h_{\text{solo}} - \text{ vão livre } = 25\ mm - 2\ mm = 23\ mm$$

Portanto, o centro do eixo deve ficar a **25 mm do solo** e a **23 mm acima da
face inferior externa do chassi.**

## Referências {#referencias}

- [1] BEER, Ferdinand P. et al. Mecânica vetorial para engenheiros: dinâmica. 11. ed. Porto Alegre: AMGH, 2019.
- [2] CALLISTER JR., William D.; RETHWISCH, David G. Ciência e engenharia de materiais: uma introdução. 9. ed. Rio de Janeiro: LTC, 2016.
- [3] YOUNG, Warren C.; BUDYNAS, Richard G. Roark’s formulas for stress and strain. 7. ed. New York: McGraw-Hill, 2002.
- [4] SHIGLEY, Joseph E.; MISCHKE, Charles R.; BUDYNAS, Richard G. Projeto de engenharia mecânica. 7. ed. Porto Alegre: Bookman, 2005.
- [5] HIBBELER, Russell C. Resistência dos materiais. 7. ed. São Paulo: Pearson Prentice Hall, 2010.
- [6] INTERNATIONAL ORGANIZATION FOR STANDARDIZATION. ISO 898-1: Mechanical properties of fasteners made of carbon steel and alloy steel – Part 1: Bolts, screws and studs with specified property classes. Geneva: ISO, 2013.
- [7] INTERNATIONAL ORGANIZATION FOR STANDARDIZATION. ISO 68-1: ISO general purpose screw threads – Basic profile – Part 1: Metric screw threads. Geneva: ISO, 1998.
- [8] AMERICAN SOCIETY OF MECHANICAL ENGINEERS. ASME B29.1: Precision power transmission roller chains, attachments, and sprockets. New York: ASME.


## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 25/09/2026 | Porte do pdf para md | [Laís Cecília](https://gitlab.com/laisczt) | |
| 1.1 | 25/09/2026 | Extração das citações para referências | [Laís Cecília](https://gitlab.com/laisczt) | |