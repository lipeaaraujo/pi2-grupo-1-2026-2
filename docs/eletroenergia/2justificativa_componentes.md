# Relatório de Justificativa Técnica: Subsistema de Eletroenergia \- Robô Zangão

# 1\. Objetivo

Este documento detalha as justificativas técnicas para a seleção de componentes e a arquitetura do subsistema de eletroenergia do robô Zangão. O projeto prioriza a confiabilidade operacional, a eficiência térmica e a proteção da integridade lógica em um ambiente de alta demanda de corrente, operando sob uma estratégia de redução de tensão para 6.0V [(50% da tensão nominal padrão de 12V)](./1subsistema_energia.md#21-explicacao-de-50-da-potencia).

# 2\. Motores e Acionamento

A escolha do conjunto motriz e dos drivers de potência foi baseada no equilíbrio entre torque necessário e margem de segurança elétrica.

## 2.1 Motores RS-550

Embora os motores RS-550 sejam frequentemente utilizados em 12V, a operação em 6.0V foi validada através de cálculos cinemáticos. Mesmo com a redução de tensão, o motor fornece torque suficiente para superar o coeficiente de atrito estático máximo dos pneus. Essa configuração permite um controle mais refinado da velocidade e reduz o estresse mecânico na transmissão, mantendo a capacidade de tração necessária para manobras agressivas.

## 2.2 Driver Ponte H BTS7960

Para o acionamento, selecionou-se o módulo BTS7960. Com uma capacidade nominal de 43A de corrente contínua, o driver oferece uma folga térmica substancial para a operação. Considerando que a corrente de *stall* (travamento) reduzida a 6V é de aproximadamente 28.2A por eixo, o componente opera confortavelmente abaixo de seu limite máximo, minimizando o risco de falha por superaquecimento e dispensando sistemas complexos de refrigeração ativa.

| Componente | Parâmetro Crítico | Valor de Projeto (6V) | Capacidade do Componente |
| :---- | :---- | :---- | :---- |
| Motor RS-550 | Corrente de Stall | 28.2 A | N/A |
| Driver BTS7960 | Corrente Contínua | 28.2 A (Pico Stall) | 43 A |
/// caption | <
Tabela 1 — Componentes Motor e Driver
///
/// caption
Fonte: Elaborado pelos autores (2026).
///

# 3\. Fonte de Energia e Cabeamento

A arquitetura de alimentação foi simplificada para maximizar a densidade energética e reduzir perdas por conversão.

## 3.1 Bateria de 6V de Alta Descarga

A utilização direta de uma bateria de 6V elimina a necessidade de conversores *Buck* (passo para baixo) de alta potência, que seriam pesados e ineficientes para alimentar os motores principais. Esta escolha resulta em um sistema mais leve e com menor dissipação de calor interna.

## 3.2 Conectores XT60

Para a interface de energia, os conectores XT60 foram padronizados em todo o sistema. Eles garantem uma conexão mecânica segura e são dimensionados para suportar a soma das correntes de pico de todos os subsistemas sem apresentar queda de tensão significativa ou degradação por fusão dos contatos.

# 4\. Estabilidade e Proteção EMI

A comutação de motores de escova gera ruído eletromagnético e transientes de tensão que podem comprometer a estabilidade do sistema.

## 4.1 Filtro Passa-Baixa (Capacitores Cerâmicos 100nF)

Foram instalados três capacitores cerâmicos de 100nF diretamente em cada motor (um entre os terminais e um de cada terminal para a carcaça). Esta configuração cria um filtro passa-baixa eficaz para mitigar o ruído de alta frequência gerado pelas escovas, protegendo os sensores e a comunicação de dados de interferências eletromagnéticas (EMI).

## 4.2 Reserva de Energia (Capacitores Eletrolíticos 2200µF)

Cada ponte H é acompanhada por um capacitor eletrolítico de 2200µF, atuando como um reservatório local de energia. Estes componentes são vitais para absorver picos de demanda durante o arranque dos motores (*inrush current*), evitando quedas de tensão bruscas (*brownouts*) que poderiam resetar o microcontrolador.

# 5\. Isolamento e Proteção Lógica

Para garantir a sobrevivência da eletrônica de controle em cenários de falha crítica, implementou-se um sistema de isolamento em camadas.

## 5.1 Proteção Contra Sobrecorrente

Um disjuntor rearmável de 80A foi posicionado na saída principal da bateria. Este componente atua como um corte físico de segurança em caso de curto-circuito ou stall prolongado, prevenindo danos catastróficos à fiação e à bateria.

## 5.2 Regulação e Isolamento de Sinais

A alimentação do microcontrolador e dos sensores é fisicamente isolada da linha de potência:

* **Reguladores LM2596:** Utilizado para fornecer tensões estáveis de 5V e 3.3V, com filtragem independente.  
* **Optoacopladores:** Os sinais de controle (PWM) enviados às pontes H passam por optoacopladores, garantindo que picos de tensão no lado da potência não atinjam os pinos sensíveis do microcontrolador.

## Histórico de versão

| Versão | Data | Descrição | Autor | Revisor | 
| --- | --- | --- | --- | --- |
|1.0| 24/09/2026 | Elaboração do documento |  Ian Lima  | Laís Soares |