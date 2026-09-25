---
title: Relatório técnico do conjunto roda-pneu
---

## 1. Fabricação do conjunto

A solução de locomoção do robô foi projetada para mitigar falhas comuns em componentes comerciais, como o descolamento de pneus e a fragilidade estrutural de cubos em polímeros de baixa resistência. O conjunto utiliza uma arquitetura híbrida de alto desempenho:

- Núcleo de Poliacetal (POM) Usinado: Diferente de cubos impressos em 3D (FDM), o uso de Poliacetal garante estabilidade dimensional superior, baixo coeficiente de dilatação térmica e alta resistência ao impacto, suportando as cargas radiais e de choque inerentes ao combate.
- Intertravamento mecânico periférico**:** O núcleo de POM possui dentes usinados em sua periferia, atuando como um sistema de intertravamento mecânico (trava-quedas). Esta geometria é fundamental para assegurar a aderência mecânica do revestimento, impedindo que o pneu patine em relação ao cubo ou se descole sob o torque de stall do motor de 19 N·m.
- Silicone de Platina 30 Shore A: O revestimento utiliza o Kit Mfm-platinum Sh30. A escolha desta dureza específica (30 Shore A) visa o equilíbrio entre durabilidade e conformidade elástica, permitindo a "micro-intertravagem" com as irregularidades da arena.
- Benefícios Técnicos:
    - Integridade Estrutural: Eliminação do risco de falhas por delaminação (comum em impressão 3D).
    - Transmissão de Torque: Garantia de que 100% do torque gerado pelo motor chegue à interface pneu-solo.
    - Customização Dimensional: Largura de 30 mm otimizada para estabilidade lateral.

## 2. Interdependência motor-roda e cinemática

O sistema motriz é composto por dois motores RS 550DC 12V de 19000 RPM, equipados com redução planetária própria. O torque nominal do motor é de 24 N/m.

![Rodas no CAD](../assets/rodas.jpg)
/// caption | <
**Figura 1** — Roda no CATIA
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

Com a rotação nominal de 350 RPM ( ~36,65 rad/s), a velocidade base em uma relação de 1:1 seria de 0,916 m/s. Para atingir a meta operacional de 1,0 m/s, a transmissão por corrente ASA 25 foi dimensionada com um overdrive de k ~ 1,09. Este multiplicador é obtido através de um par de engrenagens simples.

| Parâmetro                              | Unidade | Valor Nominal |
| -------------------------------------- |:-------:|:-------------:|
| Rotação de Saída (Motor)               | RPM     | 350           |
| Velocidade Angular (⍵)                 | rad/s   | 36,65         |
| Diâmetro da Roda (D)                   | mm      | 50            |
| Torque de Travamento (Stall)           | N·m     | 19,0          |
| Velocidade Linear (Base 1:1)           | m/s     | 0,92          |
| Velocidade Linear Operacional (k=1,09) | m/s     | 1,00          |
/// caption | <
**Tabela 1** — Especificações de Saída da Transmissão
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## 3. Otimização do Chassi e Estabilidade Dinâmica

A redução do diâmetro da roda de 60 mm para 50 mm gerou benefícios sistêmicos fundamentais: O braço de alavanca menor proporciona um ganho de 20% na força linear de empurrão (F = τ / r), traduzindo-se em uma capacidade de tração superior. Dinamicamente, esta mudança permitiu o rebaixamento do Centro de Gravidade (CG), fator crítico para prevenir tombamentos em acelerações bruscas e colisões frontais. No envelope regulamentar de 20x20 cm, a roda de 50 mm otimiza o volume interno, permitindo que a rampa de 15° seja mais agressiva enquanto libera espaço para a proteção da eletrônica e posicionamento da bateria.

## 4. Atrito e pressão no solo

A estratégia de aderência fundamenta-se na pressão real aplicada a elastômeros, conforme princípios de física avançada aplicados à robótica de sumô:

Diferente do atrito clássico de Coulomb (F = μ × N), em materiais flexíveis a área de contato é um enabler de performance. A largura de 30 mm (120 mm totais) foi selecionada para garantir estabilidade lateral. Para evitar que a largura excessiva prejudicasse o grip devido à 'imperfeição de contato' em superfícies rígidas (como madeira/MDF), o uso do Silicone 30 Shore A é essencial. Sua alta flexibilidade permite que a borracha se deforme sob o peso do robô, aumentando a pressão real de contato e permitindo a conformidade com as micro-irregularidades da arena, maximizando o coeficiente de atrito efetivo.

## 5. Memorial de cálculo

Dimensionamento baseado em massa total m = 3,0 kg e Força Normal N = 29,43 N.

1. **Cenário 1 - silicone platina, μ=1,8 (experimental/otimista):**
    - F~tração~ = 1,8 × 29,43 = 52,97 N
    - Torque Total Requerido: 52,97 × 0,025 = 1,32 N·m
    - Torque por Motor: 0,66 N·m
    - Margem de Segurança: 19 / 0,66 ~ 28,7x
2. **Cenário 2 - madeira/MDF, μ=1,3 (benchmark verificado):**
    - F~tração~ = 1,3 × 29,43 = 38,26 N
    - Torque Total Requerido: 38,26 × 0,025 = 0,96 N·m
    - Torque por Motor: 0,48 N·m
    - Margem de Segurança: 19 / 0,48 ~ 39,7x
3. **Cenário 3 - μ=0,8 (caso crítico/borda):**
   - F~tração~ = 0,8 × 29,43 = 23,54 N
   - Torque por Motor: 0,29 N·m
   - Margem de Segurança: 19 / 0,29 ~ 65x

## 6. Análise Comparativa e Mitigação de Riscos**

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