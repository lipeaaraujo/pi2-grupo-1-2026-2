# Análise Operacional e Energética da Bateria em Combate

Este documento consolida a análise operacional e energética da bateria principal do robô de sumô (categoria 3 kg) frente ao regulamento de 3 rounds de até 2 minutos por batalha, servindo como referência para o Ponto de Controle 3 (PC3) e para a estratégia de operação em arena.

## 1. Demanda Energética do Novo Regulamento

A alteração das regras da competição estabelece confrontos compostos por **3 rounds de até 2 minutos cada**, totalizando um teto máximo de **6 minutos** de disputa efetiva por batalha. Considerando a participação em um mínimo de 6 batalhas ao longo do torneio, o tempo acumulado de atividade em arena pode alcançar **36 minutos** no cenário mais extremo.

Operando com a bateria **LiPo 3S 2200 mAh 30C** (tensão nominal de 11,1 V, resistência interna medida de 30,0 mΩ e capacidade útil recomendada de 80% = 1760 mAh para evitar degradação química), a autonomia contínua do pack sem recarga intermediária é de aproximadamente:

- **7,8 minutos** em regime misto (corrente média de 13,5 A);
- **3,9 minutos** sob empurrão severo contínuo (27,0 A).

Conclui-se que uma única carga sustenta plenamente 1 batalha completa, exigindo gestão ativa de recarga ou revezamento entre confrontos.

## 2. Balanço Energético Pós-Batalha (1 Batalha = 3 Rounds)

Partindo de um pack carregado a 100% (12,60 V em repouso, 4,20 V por célula) com limitação máxima de 50% de PWM nos motores RS550 (pico de estol total de 50,90 A), o estado da bateria ao término dos 3 rounds varia conforme a dinâmica do confronto:

| Parâmetro Pós-Luta | Melhor Cenário (1,25 min) | Cenário Esperado (4,0 min) | Pior Cenário (6,0 min travados) |
| --- | --- | --- | --- |
| Dinâmica do Confronto | Vitórias rápidas (~25 s/round) | Manobras e choques (~1m20s/round) | Empurrão frontal até o estouro do tempo |
| Corrente Média Estimada | 10,0 A | 13,5 A | 19,5 A |
| Carga Consumida (mAh) | 208 mAh | 900 mAh | 1950 mAh |
| Carga Restante (SoC) | 90,5% (1992 mAh) | 59,1% (1300 mAh) | 11,4% (250 mAh) |
| Tensão em Repouso (O.C.) | 12,34 V (4,11 V/célula) | 11,73 V (3,91 V/célula) | 10,58 V (3,53 V/célula) |
| Tensão Mínima sob Pico (3º R.) | 11,68 V | 10,68 V | 9,05 V (Afundamento crítico) |
| Tempo de Recarga a 2C (4,4 A) | 3,1 min | 13,3 min | 28,9 min |

/// caption | <
**Tabela 1** — Estado elétrico, descarga acumulada e tempo de reposição após 1 batalha completa.
///

## 3. Cenários de Recarga Rápida nos Intervalos de Box

Considerando a taxa máxima segura de recarga rápida tolerada pela linha LiPo 30C de **2C** ($I_{\text{carga}} = 2{,}2\ \text{Ah} \times 2 = 4{,}4\ \text{A}$) e uma eficiência efetiva de retenção química e balanceamento de $\eta = 92\%$ na fase de tensão constante (CV):

$$Q_{\text{ideal}}\ (\text{mAh}) = 4400\ \text{mA} \times \left(\frac{t_{\min}}{60}\right) \qquad \Big| \qquad Q_{\text{real}}\ (\text{mAh}) = Q_{\text{ideal}} \times 0{,}92$$

| Intervalo na Tomada | Carga Teórica ($Q_{\text{ideal}}$) | Carga Efetiva ($Q_{\text{real}}$) | % Reposta do Pack | Combate Misto Recuperado (13,5 A) | Empurrão Severo Recuperado (27,0 A) |
| --- | --- | --- | --- | --- | --- |
| 5 minutos | 367 mAh | 337 mAh | 15,3% | + 1,5 min | + 0,7 min (42 s) |
| 10 minutos | 733 mAh | 675 mAh | 30,7% | + 3,0 min | + 1,5 min |
| 15 minutos | 1100 mAh | 1012 mAh | 46,0% | + 4,5 min | + 2,2 min |
| 20 minutos | 1467 mAh | 1349 mAh | 61,3% | + 6,0 min | + 3,0 min |

/// caption | <
**Tabela 2** — Capacidade recuperada e autonomia adicional ganha por intervalo de carga a 2C (4,4 A).
///

**Diagnóstico de Intervalos:** Intervalos de 5 a 10 minutos são insuficientes para repor uma batalha equilibrada (900 mAh), especialmente descontando cerca de 2 minutos de manuseio no box. A partir de **15 minutos líquidos na tomada** (1012 mAh injetados), repõe-se integralmente o gasto do cenário esperado, enquanto **20 minutos** garantem carga plena mesmo após disputas prolongadas.

## 4. Limite Mínimo Seguro para Entrada em Arena

Para disputar 3 rounds mantendo torque competitivo e preservando a integridade eletroquímica das células (evitando descarga abaixo do piso crítico de 20% = 440 mAh ou 3,30 V/célula sob carga), o patamar mínimo recomendado antes da luta é dado pela soma do consumo médio esperado (900 mAh) com a reserva de segurança (440 mAh), totalizando **1340 mAh (~60% de carga)**.

| Tensão em Repouso (Pack) | Tensão por Célula | Carga Estimada | Protocolo de Decisão no Box |
| --- | --- | --- | --- |
| 12,20 V – 12,60 V | 4,07 V – 4,20 V | 85% – 100% | **Ideal:** Torque máximo e autonomia garantida até para o pior cenário. |
| 11,60 V – 12,15 V | 3,87 V – 4,05 V | 60% – 80% | **Funcional e Seguro:** Suporta 1 batalha completa no cenário esperado sem risco. |
| 11,40 V – 11,55 V | 3,80 V – 3,85 V | 50% – 55% | **Piso Limite (Alerta):** Apenas em emergência; se travar por 6 min, atingirá corte. |
| Abaixo de 11,35 V | < 3,78 V | < 45% | **Proibido Entrar:** Risco severo de dano irreversível (inchaço) e queda brusca de força. |

/// caption | <
**Tabela 3** — Semáforo operacional de tensão mínima em circuito aberto antes do início de uma batalha.
///

## 5. Estratégias Operacionais e de Software Recomendadas

- **Pack Reserva Idêntico:** A aquisição de uma segunda bateria LiPo 3S 2200 mAh elimina a dependência de intervalos curtos, permitindo rodízio imediato no box com carga calma a 1C (2,2 A).
- **Gestão Térmica Pré-Carga:** Nunca iniciar carga rápida a 2C se o pack sair da arena acima de 40 °C; aguardar resfriamento ou iniciar a 1C nos primeiros minutos.
- **Otimização da Máquina de Estados (Firmware):** Reduzir o ciclo de trabalho (PWM) para **20%–25%** durante o estado de Busca (consumo de 2 A a 3 A) e liberar o teto de **50%** apenas na detecção frontal de Ataque.
- **Alarme Sonoro de Monitoramento:** Configurar o LiPo Buzzer conectado ao extensor JST-XH para disparar em **3,40 V/célula** (10,20 V totais sob carga).

**Síntese Operacional:** A bateria atual atende plenamente aos confrontos de 3 rounds desde que inicie cada batalha com tensão mínima de **11,55 V** e disponha de ao menos **15 minutos** de recarga a 2C nos intervalos, ou opere em regime de alternância com um segundo pack reserva.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- | --- |
| 1.0 | 16/11/2026 | Elaboração da análise operacional e energética da bateria em combate (`bateria_combate.pdf`) | Angelo Gabriel de Andrade dos Santos | |
| 1.1 | 22/11/2026 | Conversão e publicação em Markdown no repositório | [DiegoCarlito](https://gitlab.com/DiegoCarlito) | |
