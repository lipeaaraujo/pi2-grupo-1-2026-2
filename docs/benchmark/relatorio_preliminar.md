# Relatório preliminar — Benchmark de leitura GPIO em C e Rust

## Objetivo

Comparar o tempo de leitura digital de um sensor infravermelho conectado ao GPIO 4 de uma ESP32-S3, usando C (ESP-IDF) e Rust (ESP-IDF).

## Condições do ensaio

- Placa: ESP32-S3
- Sensor: infravermelho digital
- Alimentação do sensor: 3,3 V
- Pino de sinal: GPIO 4
- Superfície: preta
- Distância: 5 mm
- Leituras por execução: 10.000
- Execuções consideradas: 10 por linguagem
- C compilado com otimização de desempenho
- Rust compilado em modo `--release`
- Impressão serial realizada somente após cada conjunto de 10.000 leituras

## Verificação funcional do sensor

| Superfície | Saída digital | LEDs do módulo |
|---|---:|---|
| Preta | HIGH (1) | Um LED aceso |
| Branca | LOW (0) | Dois LEDs acesos |

## Resultados

| Linguagem | Tempo para 10.000 leituras | Média por leitura | Taxa aproximada | Variação nas 10 execuções |
|---|---:|---:|---:|---:|
| C | 2.501 µs | 0,2501 µs | 3,998 milhões de leituras/s | 0 µs |
| Rust | 2.251 µs | 0,2251 µs | 4,442 milhões de leituras/s | 0 µs |

## Análise preliminar

Nesta implementação, Rust realizou o conjunto de leituras aproximadamente 10% mais rápido que C. A diferença foi de 250 µs a cada 10.000 leituras, ou 0,025 µs por leitura.

Esse resultado não demonstra que Rust seja sempre mais rápido que C. O ensaio também compara as implementações das funções `sensor.is_high()` e `gpio_get_level()`, além das configurações de compilação e das bibliotecas utilizadas.

Uma execução anterior do Rust com `black_box()` dentro do laço apresentou 0,2626 µs por leitura, mas foi descartada porque adicionava uma operação inexistente no código C.

## Situação do benchmark

O teste de latência de leitura GPIO foi concluído. O tamanho dos arquivos-fonte (`main.rs`: 1.012 bytes; `main.c`: 1.002 bytes) foi observado, mas não representa o tamanho do firmware compilado. A comparação de Flash, RAM e binário ainda precisa ser realizada.

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 25/09/2026 | Adicionado ao pages, md criado por Marcos Castilhos | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo) | |