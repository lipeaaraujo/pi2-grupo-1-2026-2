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

### TS-01: Sensores de distância

- **ID**: `TS-01`
- **Título**: Leitura dos sensores de distância
- **Objetivo**: Confirmar que os 5 sensores de distância (frente, frente-esquerda, frente-direita, lateral esquerda e lateral direita) detectam a aproximação de obstáculos e reportam leituras válidas sem falhas de comunicação.
- **Pré-requisitos**:
  - Robô alimentado e firmware gravado.
  - Monitor serial aberto (`idf.py monitor`) para acompanhamento das leituras.
- **Passos**:
  1. Manter a área ao redor do robô livre de obstáculos.
  2. Posicionar o objeto de teste a ~15 cm e depois a ~40 cm na frente de cada um dos 5 sensores individualmente (Frente, Frente-Esquerda, Frente-Direita, Lateral Esquerda e Lateral Direita).
  3. Remover o objeto de testo do campo de visão de cada sensor.
  4. Observar a resposta no monitor serial.
- **Resultado esperado**:
  - Cada sensor indica detecção apenas quando o obstáculo está dentro do seu respectivo campo de visão.
  - Leituras consistentes com a distância real do objeto.
  - Nenhum aviso de falha de leitura I2C no console.
  - Com a área livre, nenhum sensor acusa falso positivo.

---

### TS-02: Sensores de borda

- **ID**: `TS-02`
- **Título**: Detecção da linha de borda
- **Objetivo**: Validar que os 4 sensores ópticos de borda (frente, trás, esquerda e direita) diferenciam corretamente a área preta da linha branca do dojô.
- **Pré-requisitos**:
  - Robô ligado.
  - Superfície de teste com contraste (área preta e fita/linha branca do dojô).
  - Sensores calibrados.
- **Passos**:
  1. Posicionar o robô com todos os 4 sensores sobre a área preta.
  2. Mover manualmente o robô para posicionar cada sensor individualmente sobre a linha branca (Frente, Traseiro, Esquerdo, Direito).
  3. Retornar o sensor para a área preta.
  4. Observar os LEDs indicadores nos módulos e/ou o status do firmware.
- **Resultado esperado**:
  - Sobre a superfície preta: nenhum sensor acusa borda (LEDs indicadores apagados).
  - Sobre a linha branca: apenas o sensor posicionado sobre a linha acusa detecção (LED indicador aceso).
  - Retorno imediato ao estado inativo ao sair da linha branca.

---

### TS-03: Motores e Ponte H

- **ID**: `TS-03`
- **Título**: Sentido de rotação e acionamento dos motores
- **Objetivo**: Confirmar que a ponte H aciona ambos os motores e que os comandos de avanço, recuo e rotação correspondem ao sentido físico correto das rodas (sem inversão de polaridade).
- **Pré-requisitos**:
  - Robô apoiado em bancada com as rodas suspensas (livres para girar).
  - Bateria de potência conectada à ponte H.
- **Passos**:
  1. Com as rodas suspensas, acionar comando de avanço em velocidade moderada.
  2. Observar o sentido de rotação das rodas esquerda e direita.
  3. Acionar comando de recuo e verificar a rotação reversa.
  4. Acionar comandos de giro sobre o eixo (horário e anti-horário).
  5. Acionar comando de parada.
- **Resultado esperado**:
  - Comando de avanço: ambas as rodas giram para frente.
  - Comando de recuo: ambas as rodas giram para trás.
  - Comando de giro: rodas giram em sentidos opostos correspondentes.
  - Comando de parada: rotação cessa imediatamente sem travamentos ou ruídos anormais.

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

<!--> Para acompanhar as transições de estado no monitor serial, habilitar o log de debug da task de controle (`esp_log_level_set("control", ESP_LOG_DEBUG)` em `logging_init`). O log `estado X -> Y` usa a numeração: `0` PARADO, `1` FUGA, `2` ATAQUE, `3` REPOSICIONA, `4` BUSCA.-->

### TC-01: Ataque

- **ID**: `TC-01`
- **Título**: Investida contra oponente à frente
- **Objetivo**: Confirmar que, ao detectar o oponente com qualquer um dos 3 sensores frontais (S1 frente, S2 frente-esquerda, S3 frente-direita) a menos de 600 mm, o robô avança contra ele, aumentando para potência máxima abaixo de 150 mm, e que a fuga de borda tem prioridade sobre o ataque.
- **Pré-requisitos**:
  - `TI-01`, `TI-02` e `TI-03` aprovados.
  - Oponente de teste (robô inerte ou bloco com dimensões/massa de um robô de sumô) posicionado na arena.
  - Log de debug da task `control` habilitado.
- **Passos**:
  **Cenário A - Oponente à frente, longe:**
  1. Posicionar o oponente a ~50 cm, alinhado com o sensor S1.
  2. Iniciar o combate e aguardar os 5 s de espera.
  3. Observar o log `estado ... -> 2` e o avanço do robô.

  **Cenário B - Oponente nas diagonais frontais:**
  1. Repetir o Cenário A com o oponente alinhado ao sensor S2 (frente-esquerda) e depois ao S3 (frente-direita).

  **Cenário C - Empurrão:**
  1. Deixar o robô avançar até ficar a menos de ~15 cm do oponente.
  2. Observar o aumento de potência e o empurrão até o oponente sair da arena.

  **Cenário D - Oponente fora do alcance:**
  1. Posicionar o oponente à frente a mais de ~70 cm.
  2. Iniciar o combate.

  **Cenário E - Oponente empurrando o robô contra a borda:**
  1. Posicionar o robô com o sensor de borda traseiro próximo à linha e o oponente à frente, a menos de 15 cm.
  2. Empurrar manualmente o oponente contra o robô até o sensor traseiro tocar a linha.
- **Resultado esperado**:
  - Cenários A e B: transição para ATAQUE (`2`) assim que o oponente entra a menos de 600 mm; avanço reto a ~70% de potência.
  - Cenário C: abaixo de 150 mm, avanço em potência máxima (100%) até empurrar o oponente para fora.
  - Cenário D: robô permanece em BUSCA (`4`) até o oponente entrar no alcance.
  - Cenário E: FUGA (`1`) assume imediatamente com avanço em potência máxima (fuga desesperada), mantido por ~200 ms após a linha sumir; o robô não sai da arena.
  - Ao perder o oponente (saída da arena ou fora do alcance), o robô volta à BUSCA.

---

### TC-02: Reposicionamento

- **ID**: `TC-02`
- **Título**: Orientação para oponente detectado nas laterais
- **Objetivo**: Confirmar que, ao detectar o oponente com um sensor lateral (S4 esquerda ou S5 direita) a menos de 600 mm, o robô gira no próprio eixo em direção a ele até alinhá-lo com os sensores frontais e então ataca.
- **Observação**: o comportamento `REPOSICIONA` está desativado no firmware atual. A orientação pelos sensores laterais é feita dentro da BUSCA, portanto o log permanece em `4` durante o giro.
- **Pré-requisitos**:
  - `TC-01` aprovado.
  - Oponente de teste disponível.
  - Log de debug da task `control` habilitado.
- **Passos**:
  **Cenário A - Oponente à esquerda:**
  1. Posicionar o oponente a ~40 cm, alinhado com o sensor S4 (esquerda).
  2. Iniciar o combate e aguardar os 5 s de espera.
  3. Observar o sentido do giro e o momento em que o robô passa a avançar.

  **Cenário B - Oponente à direita:**
  1. Repetir o Cenário A com o oponente alinhado ao sensor S5 (direita).

  **Cenário C - Oponente nas duas laterais:**
  1. Posicionar dois obstáculos, um a ~30 cm de S4 e outro a ~50 cm de S5.
  2. Iniciar o combate.

  **Cenário D - Oponente lateral durante o polígono:**
  1. Iniciar o combate com a arena livre e aguardar a Fase 2 da busca (polígono).
  2. Aproximar o oponente pela lateral a menos de 60 cm.
- **Resultado esperado**:
  - Cenário A: giro anti-horário (para a esquerda) a ~40% de potência.
  - Cenário B: giro horário (para a direita) a ~40% de potência.
  - Cenário C: giro em direção ao obstáculo mais próximo (esquerda).
  - Cenário D: o polígono é interrompido imediatamente e o robô gira em direção ao oponente.
  - Em todos os cenários: assim que o oponente entra no campo de um sensor frontal, transição para ATAQUE (`4 -> 2`) e avanço.

---

### TC-03: Buscar e encontrar

- **ID**: `TC-03`
- **Título**: Localização do oponente fora do alcance inicial e transição para ataque
- **Objetivo**: Validar o ciclo completo da luta -> busca, detecção, ataque e retorno à busca -> com o oponente posicionado onde nenhum sensor o detecta no início.
- **Pré-requisitos**:
  - `TC-01` e `TC-02` aprovados.
  - Oponente de teste disponível.
  - Log de debug da task `control` habilitado.
- **Passos**:
  **Cenário A - Oponente atrás do robô:**
  1. Posicionar o robô no centro da arena e o oponente atrás dele, a ~40 cm (fora do campo de todos os sensores).
  2. Iniciar o combate e cronometrar a partir do log `LUTA`.
  3. Observar o giro de varredura até a detecção do oponente.

  **Cenário B - Oponente distante:**
  1. Posicionar o robô próximo a uma borda e o oponente na borda oposta (a mais de 60 cm).
  2. Iniciar o combate e observar a passagem da varredura para o polígono até a detecção.

  **Cenário C - Oponente reposicionado durante a luta:**
  1. Com o robô atacando, retirar o oponente do campo de visão e recolocá-lo em outro ponto da arena.
  2. Repetir 3 vezes.
- **Resultado esperado**:
  - Cenário A: oponente encontrado ainda na Fase 1 (varredura, < 2 s) e atacado.
  - Cenário B: após 2 s sem detecção, o robô passa ao polígono, desloca-se pela arena e encontra o oponente; ao detectá-lo, gira/avança em sua direção.
  - Cenário C: ao perder o oponente, volta à BUSCA (`2 -> 4`) reiniciando a varredura; reencontra o oponente em todas as repetições.
  - Em nenhum cenário o robô sai da arena; ao tocar a linha durante a busca, executa a fuga (`TI-03`) e retoma a busca.

---

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| :---: | :---: | :--- | :--- | :--- |
| 1.0 | 31/10/2026 | Criação do esboço inicial |[Felipe Amorim](https://gitlab.com/lipeaaraujo), [Julio Roberto](https://gitlab.com/JulioR2022) | |
| 1.1 | 31/10/2026 | Detalhamento dos testes iniciais sem inimigo | [Julio Roberto](https://gitlab.com/JulioR2022) | |
| 1.2 | 31/10/2026 | Detalhamento dos testes dos sensores e ponte H | [Julio Roberto](https://gitlab.com/JulioR2022) | |
| 1.3 | 31/10/2026 | Detalhamento dos testes com inimigo | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
