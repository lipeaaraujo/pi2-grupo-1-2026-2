# Roteiro de Testes de Integração

## Introdução

Este documento descreve o roteiro de testes de integração do robô de sumô autônomo. Os testes visam validar o comportamento conjunto entre firmware, eletrônica de potência e sensores na arena real.

Cada caso de teste segue o padrão:

- **ID** — Identificador único.
- **Título** — Nome da rotina testada.
- **Objetivo** — O que se quer validar.
- **Pré-requisitos** — Condições necessárias antes de executar.
- **Passos** — Procedimento de execução.
- **Resultado esperado** — Comportamento correto observável.

---

## 1. Testes dos sensores

1. Sensor de distância
2. Sensor de borda
3. Ponte H

---

## 2. Testes iniciais (sem inimigo)

### TI-01: Inicialização e espera obrigatória

- **ID**: `TI-01`
- **Título**: Espera de 5 segundos após largada
- **Objetivo**: Confirmar que o robô, após ser inicializado, aguarda por exatos 5 segundos antes de iniciar o combate.
- **Pré-requisitos**:
  - Robô montado com bateria carregada.
  - Firmware gravado na ESP32.
  - Monitor serial aberto (`idf.py monitor`) para acompanhar os logs.
  - Botão de largada conectado e funcional.
- **Passos**:
  1. Ligar o robô e aguardar o log `STANDBY: aguardando botão de largada`.
  2. Confirmar que os motores estão parados e o robô não se move.
  3. Pressionar o botão de largada e iniciar um cronômetro externo.
  4. Verificar o log `ESPERA: 5s` imediatamente após o acionamento.
  5. Observar o robô durante os 5 segundos: não deve haver qualquer movimento.
  6. Ao atingir 5 segundos, verificar o log `LUTA` e o início do movimento autônomo.
- **Resultado esperado**:
  - Robô parado indefinidamente antes do botão.
  - Imobilidade total durante os 5 segundos de espera.
  - Início do movimento após os 5 segundos.
  - Logs na ordem: `STANDBY` → `ESPERA: 5s` → `LUTA`.

---

### TI-02: Movimentação em modo de busca

- **ID**: `TI-02`
- **Título**: Giro de varredura e busca em polígono
- **Objetivo**: Confirmar as duas fases do comportamento de busca — giro no lugar inicial seguido de navegação em padrão de polígono — quando não há oponente nem borda detectados.
- **Pré-requisitos**:
  - `TI-01` aprovado.
  - Arena limpa e desobstruída.
  - Robô posicionado próximo ao centro da arena.
- **Passos**:
  1. Iniciar o robô e aguardar os 5 segundos de espera.
  2. Iniciar cronômetro ao ver o log `LUTA`.
  3. Observar a **Fase 1 (giro de varredura)**: o robô deve girar sobre o próprio eixo de forma contínua por 2 segundos.
  4. Aos 2 segundos, observar a transição para a **Fase 2 (busca em polígono)**:
     - Avanço reto por ~400 ms.
     - Giro no eixo por ~250 ms.
     - Repetição do ciclo.
  5. Acompanhar pelo menos 4 ciclos completos do polígono.
- **Resultado esperado**:
  - Fase 1: giro estável no eixo durante exatamente 2 segundos.
  - Fase 2: alternância consistente e perceptível entre avanço reto e giro, deslocando o robô pela arena.
  - O robô não deve parar, andar em linha reta indefinidamente ou repetir sempre o mesmo trajeto.

---

### TI-03: Evasão de borda

- **ID**: `TI-03`
- **Título**: Detecção da linha branca e manobra evasiva
- **Objetivo**: Confirmar que ao tocar a linha branca da borda, o robô interrompe imediatamente o movimento atual e executa a manobra de evasão correta para cada posição do sensor acionado, retornando depois ao modo de busca.
- **Pré-requisitos**:
  - Dojô com linha branca claramente demarcada.
  - Sensores de borda calibrados.
  - Nenhum oponente ou obstáculo na arena.

- **Passos**:
  **Cenário A — Borda à frente:**
  1. Orientar o robô em direção à borda e iniciar o combate.
  2. Ao atingir a linha branca com o sensor dianteiro, observar a paragem imediata do avanço.
  3. Verificar que o robô executa um giro no eixo se afastando da borda, e retoma a busca.

  **Cenário B — Borda atrás:**
  1. Recuar manualmente o robô em direção à borda traseira ou aguardar o polígono levá-lo até lá.
  2. Ao acionar o sensor traseiro, verificar que o robô avança para longe da borda e retoma a busca.

  **Cenário C — Borda lateral esquerda:**
  1. Orientar o robô de modo que o sensor esquerdo toque a linha.
  2. Verificar giro para a direita (~90°) se afastando da borda, e retorno à busca.

  **Cenário D — Borda lateral direita:**
  1. Orientar o robô de modo que o sensor direito toque a linha.
  2. Verificar giro para a esquerda (~90°) se afastando da borda, e retorno à busca.

- **Resultado esperado**:
  - Reação imediata ao tocar a linha branca (sem atraso perceptível).
  - Em nenhuma hipótese o robô ultrapassa a borda ou cai da arena.
  - Após cada manobra evasiva, o robô retoma o giro de varredura da Fase 1.
  - A manobra não é interrompida nem reiniciada se o sensor sair da linha antes do tempo esgotado.

---

## 3. Testes (com inimigo)

1. Atacar
2. Reposicionar
3. Buscar e encontrar

---

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| :---: | :---: | :--- | :--- | :--- |
| 1.0 | 31/10/2026 | Criação do esboço inicial |[Felipe Amorim](https://gitlab.com/lipeaaraujo), [Julio Roberto](https://gitlab.com/JulioR2022) | |
| 1.1 | 31/10/2026 | Detalhamento dos testes iniciais sem inimigo | [Julio Roberto](https://gitlab.com/JulioR2022) | |