---
title: Cálculos de Energia - Robô de Sumô (Arquitetura de Bateria Dupla)
---

Este documento detalha os cálculos de energia para o dimensionamento das baterias do robô de sumô, considerando a nova arquitetura profissional com circuitos de potência e lógica totalmente isolados.

## 1. Especificações dos Componentes {#especificacoes}

| **Componente**         | **Quantidade** | **Circuito** | **Tensão Operacional**    | **Corrente Média** | **Corrente de Pico / Máxima** |
| ---------------------- |:--------------:| ------------ | ------------------------- | ------------------ | ----------------------------- |
| Motor de Tração TB12A  | 2x             | Potência     | 12V                       | ~5 A               | 20 A (estol)                  |
| Ponte H BTS7960        | 2x             | Pot/Lógica   | 12V (Pot) / 3,3V-5V (Lóg) | ~25 mA (Lógica)    | 43 A (Suportado)              |
| Sensor Laser VL53L1X   | 3x             | Lógica       | 3V a 5V                   | 35 mA              | \-                            |
| Processador ESP32-S3   | 1x             | Lógica       | 3,0V a 3,6V               | ~240 mA            | \-                            |
| Multiplexador TCA9548A | 1x             | Lógica       | 1,65V a 5,5V              | ~1 mA              | \-                            |
| Optoacoplador PC817    | 8x             | Lógica       | 3V a 5V                   | ~10 mA             | \-                            |
/// caption | <
**Tabela 1** — Especificacoes dos componentes
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

## 2. Fórmulas Utilizadas {#formulas}

- **Corrente Total (A ou mA):** Σ (Corrente de cada componente x Quantidade)
- **Potência (W):** Tensão (V) x Corrente (A)
- **Autonomia / Tempo de Uso (h):** Capacidade da Bateria (Ah) / Corrente Total (A)
- **Capacidade de Descarga (A):** Capacidade da Bateria (Ah) x Taxa de Descarga (C-Rating)

## 3. Cálculos Passo a Passo: Circuito de Potência (Tração)

Este circuito utiliza a Bateria LiPo 3S (11,1V) - 2200mAh (2,2 Ah) - 35C.

- **Corrente Média:** (2 motores x 5 A) = 10 A
- **Corrente de Pico (Estol):** (2 motores x 20 A) = 40 A
- **Potência Média:** 11,1 V x 10 A = 111 W
- **Potência de Pico Máxima:** 11,1 V x 40 A = 444 W
- **Capacidade de Descarga da Bateria (Segurança do C-Rating):** 2,2 Ah x 35C = 77 Amperes contínuos. (Suporta o pico de 40A sem risco).
- **Tempo de Uso / Autonomia Média:** 2,2 Ah / 10 A = 0,22 horas. Conversão: 0,22 h x 60 = ~13,2 minutos de combate contínuo.

## 4. Cálculos Passo a Passo: Circuito Lógico Isolado

Este circuito utiliza a Bateria LiPo 2S (7,4V) - 800mAh (0,8 Ah) a 1000mAh (1,0 Ah).

- **Corrente Lógica Total Estimada:** ESP32 (240 mA) + Sensores (3 x 35 mA) + Pontes H (2 x 25 mA) + Mux (1 mA) + Optoacoplador (10 mA) = 240 + 105 + 50 + 1 + 10 = 406 mA (~0,4 A).
- **Potência Lógica:** 7,4 V x 0,4 A = ~2,96 W (arredondado a 3W).
- **Tempo de Uso (Bateria de 800mAh):** 0,8 Ah / 0,4 A = 2 horas contínuas.
- **Tempo de Uso (Bateria de 1000mAh):** 1,0 Ah / 0,4 A = 2,5 horas contínuas.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 24/09/2026 | Porte do docx para md | [Laís Cecília](https://gitlab.com/laisczt) | |
