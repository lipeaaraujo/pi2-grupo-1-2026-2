# Documento de Dimensionamento Energético e Elétrico: Robô Sumô 3kg

Este relatório consolida as especificações elétricas, o dimensionamento de energia e as análises de viabilidade para a montagem de um robô de sumô autônomo da categoria 3kg, operando com motores RS550 [sob limitação de 50% da potência](./1subsistema_energia.md#21-explicação-de-50-da-potência).

## 1\. Lista de Componentes Consolidada

**Sistema de Tração e Potência**

* **Motores:** 2x RS550 12V (350 RPM, 19 Nm, 0,218 Ω de resistência interna).  
* **Driver de Motor:** 2x Módulo Ponte H BTS7960 43A.  
* **Bateria Principal:** 1x Bateria LiPo 2S 7.4V 2200mAh 35C.  
* **Proteção:** 1x Disjuntor Automotivo Rearmável 50A e 1x Chave Geral de Bateria 100A.

**Sistema Lógico e Controle**

* **Processamento:** 1x Processador ESP32-S3.  
* **Sensores:** 3x Sensores de Distância a Laser VL53L1X.  
* **Expansão:** 1x Multiplexador TCA9548A I2C.  
* **Bateria Secundária:** 1x Bateria LiPo 2S 7.4V 800mAh (ou 1000mAh).  
* **Regulação e Isolamento:** Módulo Step-Down LM2596 e Isolador Optoacoplador 4 Canais PC817.

**Transmissão Mecânica**

* **Rodas e Pneus:** 4x Rodas HUB V2 (eixo 4mm) com Pneus 60mm RoboCore.  
* **Relação:** 2x Engrenagens Simples Asa 25 e Corrente Comando Honda Pop 110i (Norma Asa 25-1).

## 2. Memória de Cálculo e Fórmulas Aplicadas

A viabilidade do sistema depende da aplicação de um limite de 50% via hardware/PWM na alimentação dos motores para evitar a queima dos drivers BTS7960 e a sobrecarga da bateria LiPo.

### **A. Tensão Efetiva e Corrente de Estol (Travamento)**

A tensão efetiva aplicada aos motores é reduzida à metade da tensão nominal do motor (12V), resultando em 6V, valor próximo à tensão nominal comercial da bateria LiPo 2S (7.4V). Com base na Lei de Ohm, determinamos a corrente de pico quando o robô trava contra o oponente.

$$V_{\text{efetiva}} = 12 \cdot 0.5 = 6 V$$

$$I_{\text{estol}} = V_{\text{efetiva}} / R_{\text{motor}} = 6 / 0.218 = 27.52 A (\text{por motor})$$

### **B. Capacidade de Descarga da Bateria de Potência**

Para garantir que a bateria não sofra danos térmicos, sua corrente máxima de descarga contínua deve ser superior à soma das correntes de estol dos dois motores (55.05 A).

$$I_{\text{max\_descarga}} = \text{Capacidade} \cdot \text{Taxa}_C$$

$$I_{\text{max\_descarga}} = 2.2\  Ah \cdot 35 = 77\ A$$

A capacidade de 77A supera com segurança o pico exigido de \~55A.

### **C. Potência Elétrica Máxima de Tração**

A potência máxima consumida no instante de empurrão máximo é o produto da tensão efetiva pela corrente total do sistema.

$$P_{\text{max}} = V_{\text{efetiva}} \cdot I_{\text{total}} = 6 \cdot 55.05 = 330.3\ W$$

### **D. Cálculo de Autonomia (Tempo de Operação)**

O tempo de uso é calculado dividindo a capacidade da bateria pela corrente média consumida no cenário avaliado.

$$t = C / I_{\text{media}}$$

* **Autonomia de Tração (Combate Intenso a 30A médios):** $2.2 Ah / 30 A = 0.073 h$ (4,4 minutos contínuos).  
* **Autonomia de Tração (Busca no Dojô a 5A médios):** $2.2 Ah / 5 A = 0.44 h$ (26,4 minutos contínuos).  
* **Autonomia da Lógica (Consumo de 0.4A):** $0.8 Ah / 0.4 A = 2.0 h$ (120 minutos contínuos).

## 3. Tabela de Parâmetros Elétricos Consolidados

| Parâmetro Operacional | Circuito de Potência (Tração) | Circuito Lógico (Controle) |
| :---- | :---- | :---- |
| Tensão Nominal (Bateria) | 7.4V (LiPo 2S) | 7.4V (LiPo 2S) |
| Tensão de Operação (Máxima) | 6.0V (Limitado a 50%) | 5.0V (Via regulador Step-Down) |
| Corrente Média Estimada | 5.0A a 10.0A | 0.35A a 0.45A |
| Corrente de Pico (Travamento) | \~55.0A (Total) | $<$ 0.5A |
| Potência Máxima Exigida | \~330.3W | \~2.5W |
| Limite de Segurança do Driver | 86.0A (Soma dos 2 BTS7960) | N/A |
| Limite de Segurança da Proteção | 50.0A (Disjuntor) | 3.0A (Fusível) |
/// caption | <
Tabela 3 — Parâmetros Elétricos Consolidados
///
/// caption
Fonte: Elaborado pelos autores(2026).
///

## Histórico de versão

| Versão | Data | Descrição | Autor | Revisor | 
| --- | --- | --- | --- | --- |
|1.0| 24/09/2026 | Elaboração do documento |  Angelo Gabriel | Laís Soares |
|1.1| 25/09/2026 | Correções de formatação |  Laís Soares |  |