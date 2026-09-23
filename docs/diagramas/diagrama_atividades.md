# Diagrama de Atividades

## Introdução

Este documento apresenta o diagrama de atividades responsável por mapear o fluxo lógico do software embarcado do robô de sumô. Assim, o intuito principal é detalhar a máquina de estados do autômato, com a progressão exata desde a inicialização dos sistemas físicos até as rotinas de ataque e evasão. Dessa forma, a equipe multidisciplinar consegue visualizar com clareza as etapas de decisão executadas pelo microcontrolador central em frações de segundo. Portanto, este artefato atua como um guia estrutural para a fase de programação e integração do firmware.

## Metodologia

A elaboração deste modelo visual ocorreu em duas etapas de refinamento. Inicialmente, um integrante da equipe propôs um fluxo conceitual básico para validar a lógica primária de combate e movimentação em arena. Posteriormente, a equipe revisou e expandiu esse modelo inicial de forma a abranger a totalidade dos requisitos funcionais (RF) e não funcionais (RNF) elicitados durante as fases anteriores do projeto. 

Para a modelagem da versão definitiva, adotou-se a elaboração de fluxograma por meio da tecnologia renderizada através do software Draw.io. Desse modo, o diagrama final representa as restrições de segurança estipuladas no regulamento e as estratégias de sobrevivência estabelecidas pelo grupo.

## Legenda

Para facilitar a interpretação visual do diagrama completo e a categorização das ações do robô, aplicou-se o seguinte padrão:

![Legenda do Diagrama](../assets/legendaDiagramaAtividade.drawio.png){: .center}
/// caption | <
**Figura 1** — Legenda do diagrama
///
/// caption
Fonte: Autores
///

## Diagramas

Nesta seção, encontram-se as duas iterações do projeto de lógica de controle. A primeira imagem ilustra a proposta conceitual inicial de movimentação. Por sua vez, a segunda figura exibe a arquitetura final e exaustiva, que contempla o tratamento de falhas e o cumprimento estrito das regras da competição.

### Fluxo Básico Inicial

![Fluxo Básico de Combate](../assets/diagrama_atividade1.jpeg){: .center}
/// caption | <
**Figura 2** — Fluxo Básico de Combate (Versão Inicial)
///
/// caption
Fonte: Autores
///

### Diagrama Completo e Rastreável

![Diagrama Completo de Atividades - Versão Final](../assets/diagrama_completo_atividades.drawio.png){: .center}
/// caption | <
**Figura 3** — Diagrama Completo e Rastreável de Atividades
///
/// caption
Fonte: Autores
///

## Requisitos Elicitados Atendidos

Para garantir a transparência e a rastreabilidade do ciclo de desenvolvimento, a tabela a seguir correlaciona as ações estruturais mapeadas no diagrama final com os requisitos previamente estabelecidos e priorizados pela equipe técnica. Por conseguinte, é possível comprovar que a programação planejada para o microcontrolador satisfaz integralmente as restrições impostas pelo regulamento e as necessidades operacionais do chassi.

| Código | Descrição do Requisito Atendido no Diagrama | Ação no Fluxograma |
| :---: | :--- | :--- |
| **RF01** | O robô deve utilizar sensores ópticos para detectar a linha branca do dojô. | Leitura dos Sensores de Borda. |
| **RF02** | O controlador de tração deve aplicar frenagem ativa no exato instante de detecção da linha branca. | Frenagem Ativa Imediata. |
| **RF04** | O software embarcado deve interpretar a leitura do sensor para inverter a rotação imediatamente. | Inverter Rotação Motores. |
| **RF15** | O robô deve avançar em direção ao inimigo quando ele for identificado. | Ataque: PWM 100% Frente. |
| **RF19** | O software deve paralisar o sistema com um temporizador por exatos 5 ± 0,2 segundos. | Inicia Timer de Segurança. |
| **RF20** | O robô deve iniciar a contagem de tempo apenas após ativação por botão manual. | Condição: Botão Start Acionado? |
| **RF30** | O sistema deve acionar um LED vermelho contínuo durante os 5 segundos de espera inicial. | Ligar LED Vermelho. |
| **RF32** | O software deve desligar o LED vermelho e acionar um LED verde após o delay. | Desligar LED Verm., Ligar Verde. |
| **RF41** | A arquitetura deve contar com chave de segurança (*kill switch*) para corte total da energia. | Condição: Kill Switch Acionado? |
| **RF47** | O circuito deve interromper a corrente dos motores ao acionamento da chave geral. | Corte Físico de Potência. |
| **RF52** | O circuito deve aferir a tensão da bateria e acionar alertas visuais para níveis críticos. | Condição: Tensão Inicial OK? |
| **RF65** | Qualquer ativação de motor antes de 5 ± 0,2 segundos deve ser travada via firmware. | Travar Motores via Firmware. |
| **RNF03** | O software deve manter pelo menos 20% da memória RAM disponível durante a execução. | Validar Memória RAM Disp. |
/// caption | <
**Tabela 1** — Requisitos atendidos pelo diagrama de atividades
///
/// caption
Fonte: Autores
///

## Conclusão

A consolidação dessa arquitetura lógica vai muito além de uma simples organização visual para o código. Na prática, o diagrama de atividades projetado funciona como uma ponte entre o ambiente físico e imprevisível da arena e a lógica exata do microcontrolador. Sendo assim, o modelo consegue capturar variáveis caóticas, como derrapagens do chassi, reflexos inesperados de luz ou quedas de tensão, e transformá-las em reações calculadas de defesa e ataque. Dessa forma, a estrutura garante que o robô não dependa apenas de força bruta para a ofensiva, mas que possua resiliência autônoma para contornar falhas de hardware e manter a estabilidade operacional sob as condições extremas do combate.


## Bibliografia

> IBM. **UML activity diagrams**. Disponível em: https://www.ibm.com/docs/en/rsas/7.5.0?topic=diagrams-activity. Acesso em: 23 set. 2026.

> VISUAL PARADIGM. **How to Draw an Activity Diagram in UML?** Disponível em: https://www.visual-paradigm.com/tutorials/how-to-draw-activity-diagram-in-uml/. Acesso em: 23 set. 2026.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| :---: | :---: | :--- | :--- | :--- |
| 0.1 | 12/09/2026 | Criação do documento base, estruturação do texto e adição do fluxo básico inicial. | Larissa Stéfane | Nathan Abreu  |
| 1.0 | 12/09/2026 | Adição do diagrama final rastreável, refinamento da metodologia, adequação da linguagem técnica e inserção das tabelas de requisitos. | Larissa Stéfane / Nathan Abreu | Lais Soares |
| 1.1| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares | [Davi Pierre](https://github.com/DaviPierre) |
| 1.2| 23/09/2026 | Adição de Bibliografia | Nathan Abreu | [Davi Pierre](https://github.com/DaviPierre) |