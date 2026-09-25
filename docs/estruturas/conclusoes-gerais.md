# Conclusões gerais

A integração dos dimensionamentos leva a um conjunto de parâmetros único para o robô Zangão, resumido a seguir.

- **Propulsão ([Motor](./memorialmotor.md))**: dois conjuntos motor RS550 + caixa planetária de parafusadeira (350 rpm e 19 N·m na saída), com corrente ASA 25 na relação 1:1 (coroas de 16 dentes) e roda de 50 mm, resultando em velocidade máxima de 0,92 m/s. A margem de torque sobre o limite de aderência é de 38 a 61 vezes, de modo que o empurrão é limitado pelo atrito (23,5 a 38,3 N) e não pelo motor.

- **Parada na borda ([Motor](./memorialmotor.md))**: com a roda de 50 mm, o robô para dentro da faixa branca com tempo de reação de até 160 ms (μ = 0,8); recomenda-se limite de 100 ms e meta de 50 ms para o RNF22.

- **Rodas ([Rodas](./relatorio-roda-pneu.md))**: cubo de POM usinado com intertravamento periférico e revestimento de silicone 30 Shore A, com 30 mm de largura por roda. A roda menor rebaixa o CG e libera espaço interno, sem alterar a força de empurrão.

- **Estrutura ([Chassi e rampa](./calculos-estruturais.md))**: a rampa curvada de 1,5 mm atende ao impacto central com folga (45 MPa), mas o impacto na borda exige a curvatura nominal de 25 mm ou o afastamento dos braços para cerca de 120 mm; a flambagem da chapa plana (958 N) mostra que a curvatura é indispensável. O fundo em alumínio de 3 mm é a melhor opção (flecha de 0,09 mm e 182 g). As ligações usam 4 parafusos M3 classe 8.8.
- **Transmissão e eixos ([Chassi e rampa](./calculos-estruturais.md))**: com a corrente do motor limitada a cerca de 35 A, a força na corrente fica em 518 N (FS ≈ 6,8), o eixo M8 trabalha com FS ≈ 3,2 e os rolamentos 688ZZ com FS ≈ 2,0.
- **Proteção elétrica ([Motor](./memorialmotor.md#conclusao))**: a limitação de corrente é premissa tanto da integridade do módulo BTS7960 quanto do dimensionamento da corrente, dos eixos e dos mancais, pois o estol pleno (≈ 77 A) levaria esses componentes perto dos seus limites.

Permanecem como pendências: os ensaios da [Tabela 11 do motor](./memorialmotor.md#atencao) (atrito sobre a arena, rotação, correntes e distância de parada), a definição da distância entre eixos, a confirmação da liga da chapa da rampa e da classe dos parafusos, e a verificação experimental ou numérica da estabilidade da rampa curva.


## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 25/09/2026 | Porte do pdf para md | [Laís Cecília](https://gitlab.com/laisczt) | |