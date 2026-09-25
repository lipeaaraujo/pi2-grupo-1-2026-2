---
title: Dimensionamento das rodas
---

## 1. Fabricação do conjunto

A solução de locomoção do robô foi projetada para mitigar falhas comuns em componentes comerciais, como o descolamento de pneus e a fragilidade estrutural de cubos em polímeros de baixa resistência. O conjunto utiliza uma arquitetura híbrida de alto desempenho:

- **Núcleo de Poliacetal (POM) Usinado**: Diferente de cubos impressos em 3D (FDM), o uso de Poliacetal garante estabilidade dimensional superior, baixo coeficiente de dilatação térmica e alta resistência ao impacto, suportando as cargas radiais e de choque inerentes ao combate.
- **Intertravamento mecânico periférico**: O núcleo de POM possui dentes usinados em sua periferia, atuando como um sistema de intertravamento mecânico (trava-quedas). Esta geometria é fundamental para assegurar a aderência mecânica do revestimento, impedindo que o pneu patine em relação ao cubo ou se descole sob o torque de stall do motor de 19 N·m.
- **Silicone de Platina 30 Shore A**: O revestimento utiliza o Kit Mfm-platinum Sh30. A escolha desta dureza específica (30 Shore A) visa o equilíbrio entre durabilidade e conformidade elástica, permitindo a "micro-intertravagem" com as irregularidades da arena.
- **Benefícios Técnicos**:
    - Integridade Estrutural: Eliminação do risco de falhas por delaminação (comum em impressão 3D).
    - Transmissão de Torque: Garantia de que 100% do torque gerado pelo motor chegue à interface pneu-solo.
    - Customização Dimensional: Largura de 30 mm otimizada para estabilidade lateral.

## 2. Interdependência motor-roda e cinemática

O sistema motriz é composto por dois conjuntos motor RS 550DC 12V + caixa planetária de parafusadeira, selecionados no [dimensionamento do motor](./memorialmotor.md). Na saída da caixa, a rotação sem c arga é de 350 rpm e o torque de travamento é de 19 N$\cdot$m ([link](./memorialmotor.md#dados-do-motor)). 

Com a rotação sem carga de 350 rpm($\omega_{0} \approx 36$, rad/s), a roda de 50 mm e a transmissão por corrente ASA na relação 1:1 (coroas de 16 dentes), a velocidade máxima do robô é de 0,92 m/s. Esse valor fica dentro da janela de 0,8 a 1,15 m/s ([link](./memorialmotor.md#criterios-de-selecao)) e atende ao critério de parada na faixa branca com tempo de reação de até 160 ms ([link](./memorialmotor.md#criterio-de-parada)). Uma relação com overdrive de  (1,0 m/s) chegou a ser considerada, mas foi descartada: não é obtida com as coroas disponíveis e reduziria a margem de parada na borda.

| Parâmetro                              | Unidade | Valor Nominal |
| -------------------------------------- |:-------:|:-------------:|
| Rotação de Saída (Motor)               | RPM     | 350           |
| Velocidade Angular (⍵~0~)              | rad/s   | 36,65         |
| Diâmetro da Roda (D)                   | mm      | 50            |
| Torque de Travamento na saída da caixa | N·m     | 19,0          |
| Relação da corrente (coroas)           | ---     | 1:1 (16/16)   |
| Velocidade Linear máxima               | m/s     | 0,92          |
/// caption | <
**Tabela 1** — Especificações de Saída da Transmissão
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## 3. Otimização do Chassi e Estabilidade Dinâmica

A redução do diâmetro da roda de 60 mm para 50 mm gerou benefícios sistêmicos. O bra�o de alavanca menor aumenta em 20% a força que o motor consegue aplicar no piso ($F = \tau / r$). Como o conjunto já tem margem de torque de 38 a 61 vezes sobre o limite de aderência ([link](./memorialmotor.md#torque)), esse ganho não aumenta a força de empurrão, que é limitada pelo atrito ($\mu \cdot m \cdot g$); por outro lado, reduz a velocidade m�xima de 1,10 para 0,92 m/s, o que amplia a margem de parada na borda (Seção 1.7.1). Dinamicamente, esta mudança permitiu o rebaixamento do Centro de Gravidade (*CG*), fator crítico para prevenir tombamentos em acelerações bruscas e colisões frontais. No envelope regulamentar de 20 $\times$ 20 cm, a roda de 50 mm otimiza o volume interno, permitindo que a rampa de 15º seja mais agressiva enquanto libera espaço para a proteção da eletrônica e posicionamento da bateria.

## 4. Atrito e pressão no solo

A estratégia de aderência fundamenta-se na pressão real aplicada a elastômeros, conforme princípios de física avançada aplicados à robótica de sumô:

Diferente do atrito clássico de Coulomb (F = μ × N), em materiais flexíveis a área de contato é um fator de desempenho. A largura de 30 mm (120 mm totais) foi selecionada para garantir estabilidade lateral. Para evitar que a largura excessiva prejudicasse a aderência devido à 'imperfeição de contato' em superfícies rígidas (como madeira/MDF), o uso do Silicone 30 Shore A é essencial. Sua alta flexibilidade permite que a borracha se deforme sob o peso do robô, aumentando a área real de contato e permitindo a conformidade com as micro-irregularidades da arena, maximizando o coeficiente de atrito efetivo.


## 5. Memorial de cálculo

Dimensionamento baseado em massa total m = 3,0 kg e Força Normal N = 29,43 N.

1. **Cenário 1 - silicone platina, μ=1,8 (hipótese experimental/otimista, a confirmar por ensaio):**
    - F~tração~ = 1,8 × 29,43 = 52,97 N
    - Torque Total Requerido: 52,97 × 0,025 = 1,32 N·m
    - Torque por Motor na roda: 0,66 N·m; na saída da caixa: 0,66/0,95 $\approx$ 0,70 N $\cdot$ m
    - Margem de Segurança: 19 / 0,77 ~ 27x
2. **Cenário 2 - madeira/MDF, μ=1,3 (limite superior adotado no dimensionamento do motor):**
    - F~tração~ = 1,3 × 29,43 = 38,26 N
    - Torque Total Requerido: 38,26 × 0,025 = 0,96 N·m
    - Torque por Motor: 0,48 N·m; na saída da caixa: 0,50 N·m
    - Margem de Segurança: 19 / 0,50 ~ 38x
3. **Cenário 3 - μ=0,8 (limite inferior adotado no dimensionamento do motor):**
   - F~tração~ = 0,8 × 29,43 = 23,54 N
   - Torque total requerido na roda: $23,54 \times 0,025 = 0,59\ N \cdot m$
   - Torque por motor na roda: 0,29 N · m, na saída da caixa: 0,31 N · m
   - Margem de Segurança: 19 / 0,31 ~ 61x

## 6. Análise Comparativa e Mitigação de Riscos

| Solução                      | Vantagem Técnica                                                | Desvantagem Comercial                           |
| ---------------------------- | --------------------------------------------------------------- | ----------------------------------------------- |
| Customizada (POM + Silicone) | Torque total garantido por dentes mecânicos; atrito sob medida. | Tempo de usinagem e tempo de cura (24h+).       |
| RoboCore HUB V2 / 60mm       | Montagem instantânea; padrão de mercado.                        | Risco de descolamento; limita redução do CG.    |
| Kits JSumo                   | Alta rotação (500 RPM); leveza.                                 | Alto custo em USD; tempo de importação e taxas. |
/// caption | <
**Tabela 2** — Análise comparativa e Mitigação de Riscos
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 24/09/2026 | Porte do docx para md | [Laís Cecília](https://gitlab.com/laisczt) | |
| 1.1 | 24/09/2026 | Foto das rodas | [Laís Cecília](https://gitlab.com/laisczt) | |
| 1.2 | 25/09/2026 | Correções | [Laís Cecília](https://gitlab.com/laisczt) | |