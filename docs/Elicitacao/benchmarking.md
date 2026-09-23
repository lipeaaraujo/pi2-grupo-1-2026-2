# Benchmarking

**Projeto:** Projeto Integrador 2 (PI2)

**Metodologia Principal:** Benchmarking (Análise de Projetos e Mercado)

**Foco de Requisitos:** Inovação, Estratégia, Desempenho e Materiais

---

## Introdução

Este documento apresenta a análise e especificação de requisitos para o desenvolvimento de um robô sumô autônomo da categoria 3kg, concebido como parte das atividades da disciplina de Projeto Integrador 2 (PI2). Sendo assim, o objetivo central do projeto é projetar e integrar um sistema robótico capaz de localizar, atacar e empurrar um oponente para fora de um dojô elevado e delimitado por bordas brancas enquanto opera de forma 100% autônoma. Com base nisso, abaixo é apresentado o conjunto de requisitos elicitados por meio da técnica de Benchmarking.

## Técnica de Benchmarking

Uma das metodologias adotadas foi a análise de documentos voltada ao Benchmarking, presente neste documento. Essa técnica consiste na investigação e na extração de dados a partir da observação de projetos concorrentes e sistemas de ponta já validados no mercado e na academia. Dessa forma, o processo baseia-se na leitura crítica de repositórios de código, manuais oficiais, artigos acadêmicos e tutoriais audiovisuais, com o intuito de absorver as melhores práticas e evitar erros estruturais.

Para a construção deste artefato, demilitou-se uma amostra de quinze arquivos e vídeos focados em robótica autônoma e competições de sumô. Logo após essa seleção, ocorreu a revisão sistemática de cada arquitetura de hardware e software. Com isso, tornou-se possível mapear restrições físicas, vantagens táticas e componentes eletrônicos essenciais. Portanto, o uso dessa metodologia garantiu um embasamento teórico e prático sólido para a definição de todos os requisitos listados a seguir.

## Série de Montagem DIY (Canal Eletrônica Nerd)

Além dos artigos e códigos, analisou-se uma série audiovisual de cinco vídeos tutoriais do canal *Eletrônica Nerd*. Nesse material, o autor constrói um robô sumô autônomo do zero, com o uso de materiais acessíveis, como acrílico, madeira e motores de vidro elétrico de automóveis. 


## Documentos Analisados (Rastreabilidade)

Para a elicitação dos requisitos abaixo, foram analisados 15 documentos e vídeos de referência sobre robótica móvel, regras de competição e arquitetura de sistemas:

1. **[BM 01]** [GitHub - Arduino-Sumo-Robot (Mohamed Ali Ahmed)](https://github.com/maahmed24712/Arduino-Sumo-Robot).
2. **[BM 02]** [GitHub - Robot-Sumo-RL (State-of-the-Art RL Training System)](https://github.com/sebastianbrzustowicz/Robot-Sumo-RL).
3. **[BM 03]** [JSumo - Plexus Mini Sumo Robot (Equipe 2K1)](https://blog.jsumo.com/plexus-mini-sumo-robot-2k1-team/).
4. **[BM 04]** [JSumo - InvisiblePower V1.1 (Equipe RobotikaJJG)](https://blog.jsumo.com/invisiblepower-minisumo-robot-v1-1-team-robotikajjg/).
5. **[BM 05]** [JSumo - Federal M.T. / Equipe Uai!rrior](https://blog.jsumo.com/federal-m-t-team-uairrior/).
6. **[BM 06]** [UFRJ - MinervaBots ganha competição no Japão com robô Zé Pequeno](https://ct.ufrj.br/minervabots-ganha-competicao-no-japao-na-categoria-sumo-mini/).
7. **[BM 07]** [Equipe ThundeRatz - Robô Autônomo Moai](https://thunderatz.org/projects/robots/moai).
8. **[BM 08]** [DT Engineering - Tethered Mini Sumo Robots](https://botshop.wordpress.com/category/robotics-competitions/mini-sumo/).
9. **[BM 09]** [Curto Circuito - Como montar um robô de sumô (Equipe Troia)](https://curtocircuito.com.br/blog/robotica/tutorial-robo-de-sumo).
10. **[BM 10]** Referencial de Combate: Sistemas de Recompensa (Baseado no Robot-Sumo-RL).
11. **[BM 11]** [Eletrônica Nerd - ROBÔ SUMÔ COM ARDUINO DIY - 100% AUTÔNOMO - PARTE 1](https://www.youtube.com/watch?v=0GRqMs_SGd0).
12. **[BM 12]** [Eletrônica Nerd - ROBÔ SUMÔ COM ARDUINO DIY - SUPORTE P/ MOTORES - PARTE 2](https://www.youtube.com/watch?v=NE_RpPpJysc).
13. **[BM 13]** [Eletrônica Nerd - ROBÔ SUMÔ COM ARDUINO DIY - DUAS RAMPAS ?! - PARTE 3](https://www.youtube.com/watch?v=0VrD0gw8mvY).
14. **[BM 14]** [Eletrônica Nerd - ROBÔ SUMÔ COM ARDUINO DIY - RODAS, EIXOS E PNEUS - PARTE 4](https://www.youtube.com/watch?v=02VQ9rn818o).
15. **[BM 15]** [Eletrônica Nerd - ROBÔ SUMÔ COM ARDUINO DIY - FINALIZAÇÃO ELETRÔNICA - PARTE 5](https://www.youtube.com/watch?v=EqqhTM0HcSw).

---

## Requisitos Funcionais (RF)

A Tabela 1, apresentada abaixo, descreve os 26 requisitos funcionais focados em estratégias de combate avançadas, inteligência computacional e lições retiradas de montagens práticas de sucesso.

| Código | Descrição | Área | Justificativa do Benchmarking | Rastreabilidade |
| :--- | :--- | :--- | :--- | :--- |
| **BMRF01** | O robô deve comutar entre rotinas de combate a partir da leitura de chaves seletoras antes do início da partida. | Software/Hardware | Tática aplicada na Equipe Troia para adaptar o ataque contra diferentes tipos de oponentes. | [BM 09](#) |
| **BMRF02** | O microcontrolador deve processar dados do sensor ToF (Time-of-Flight) para mensurar distâncias exatas em longos alcances. | Software | A tecnologia ToF supera falhas do ultrassom clássico, correção atestada no robô InvisiblePower. | [BM 04](#) / [BM 09](#) |
| **BMRF03** | O sistema precisa isolar a leitura de sensores de alta latência para evitar atrasos na execução do laço principal. | Software | Funções complexas geram atrasos críticos que comprometem a agilidade do chassi na arena. | [BM 04](#) |
| **BMRF04** | A lógica do robô deve ativar um protocolo de recuo ao identificar a borda e o oponente na mesma direção. | Software | Técnica elaborada para prevenir ataques suicidas na beira da arena (Edge Safety Logic). | [BM 02](#) |
| **BMRF05** | O controlador de tração deve aplicar frenagem ativa no exato instante de detecção da linha branca. | Hardware/Software | Interrupção imediata da inércia física para não ultrapassar a área de segurança do dojô. | [BM 02](#) / [BM 03](#) |
| **BMRF06** | O software embarcado deve interpretar dados de uma Unidade Inercial (IMU) para avaliar derrapagens. | Software | Ferramenta essencial para correção de rotas em tempo real após colisões laterais imprevistas. | [BM 02](#) |
| **BMRF07** | O sistema de controle deve calcular a velocidade relativa do alvo cruzado pelos sensores oblíquos. | Software | Lógica predatória para antecipar o vetor de movimento inimigo e desferir golpes angulados. | [BM 02](#) |
| **BMRF08** | A programação deve acionar um giro forçado em baixa velocidade ao confirmar contato físico sem visão frontal direta. | Software | Manobra desenhada para desequilibrar o oponente durante empurrões prolongados. | [BM 02](#) |
| **BMRF09** | O código precisa penalizar qualquer comportamento de "giro infinito" no mesmo eixo por meio de lógica condicional. | Software | Prevenção da estratégia de rotação cega; o robô deve progredir espacialmente pela arena. | [BM 02](#) |
| **BMRF10** | O robô deve possuir lógica de ataque bidirecional em espelho para aproveitar a presença de rampas em ambas as extremidades. | Software | Solução inspirada na montagem DIY que dispensa giros de 180 graus em casos de perseguição traseira. | [BM 13](#) |
| **BMRF11** | O sistema eletrônico deve utilizar controladores ESC para a operação de motores *Brushless*, caso ocorra a adoção desse formato. | Hardware/Software | Protocolo vital para manipular correntes massivas e potências extremas, como visto no Federal M.T. | [BM 05](#) |
| **BMRF12** | O robô deve acionar módulos transmissores de telemetria de maneira restrita aos treinos para ajuste de parâmetros. | Software/Hardware | Recurso prático de depuração sem a obrigatoriedade de conexões cabeadas frequentes na pista. | [BM 09](#) |
| **BMRF13** | A lógica autônoma deve executar manobras em arco em vez de paradas com giros de 90 graus secos. | Software | O movimento contínuo preserva a inércia e aumenta a potência da transferência de força no alvo. | [BM 02](#) |
| **BMRF14** | O sistema deve fundir a leitura espacial (Sensor Fusion) de múltiplos sensores cruzados para rastrear alvos velozes. | Software | Estratégia criada para suprimir buracos no campo de visão (pontos cegos clássicos). | [BM 04](#) / [BM 02](#) |
| **BMRF15** | A máquina de estados deve prever rotinas fáceis de calibrar na arena via Monitor Serial para teste de contraste de luz. | Software | Necessidade imposta pela falha prática de detecção reflexiva atestada durante as provas da montagem DIY. | [BM 15](#) |
| **BMRF16** | O microcontrolador deve disparar um padrão de busca em polígono (avanço e giro) após varreduras circulares infrutíferas. | Software | A tática do "Arduino-Sumo-Robot" comprova a eficácia de ciclos alternados de rastreio linear. | [BM 01](#) |
| **BMRF17** | O sistema acionará eletroímãs dinâmicos na base para elevar a força normal ao pressentir contato direto iminente. | Hardware/Software | Amplifica a aderência no instante do empurrão mecânico sem comprometer a velocidade final. | [BM 07](#) |
| **BMRF18** | A programação deve compensar a perda de tensão da bateria via multiplicação interna no valor base do PWM. | Software | Assegura que o autômato mantenha a mesma potência no último round em relação ao combate inicial. | [BM 05](#) |
| **BMRF19** | O software precisará modular a curva de aceleração de forma gradativa para anular o risco de "empinada" frontal. | Software | Problema crítico resolvido pela Equipe Troia, cujo excesso de torque subitâneo levantava o chassi do chão. | [BM 09](#) |
| **BMRF20** | O software embarcado deve reportar via Monitor Serial os valores exatos de resposta (Ping) durante a calibração de bancada. | Software | Auxílio imprescindível na adequação dos *delays* algorítmicos aos padrões espaciais do microchip. | [BM 01](#) |
| **BMRF21** | O circuito precisa identificar quedas abruptas de tensão para blindar sensores sensíveis contra panes lógicas temporárias. | Hardware/Software | Proteção necessária para elidir falsos "avistamentos" quando os motores drenam picos profundos de energia. | [BM 04](#) |
| **BMRF22** | O sistema ativará um protocolo cego de evasão ao computar avarias no sensor frontal durante a colisão. | Software | Resiliência de código vital para rounds nos quais ocorrem danos estruturais críticos na pá primária. | [BM 03](#) / [BM 04](#) |
| **BMRF23** | A arquitetura lógica exporá portas para conexão fácil de receptores de Rádio Controle (RC) para testes motores puros. | Software/Hardware | Permite transição rápida do modo Autônomo para operação RC durante avaliações dinâmicas de empuxo. | [BM 09](#) |
| **BMRF24** | O algoritmo base deve registrar as falhas de aderência dos pneus para alertar o operador ao término do round. | Software | Mecanismo de feedback para estipular a hora exata da limpeza superficial ou troca das rodas. | [BM 08](#) |
| **BMRF25** | A central lógica deve executar a transição de estado "Ocioso" para "Ataque Total" em fração inferior a 15 milissegundos. | Software | Reação relâmpago imperativa para domínio territorial precoce, conceito decalcado das redes neurais. | [BM 02](#) |
| **BMRF26** | Dois sensores ultrassônicos devem apresentar configuração paralela com ligeiro ângulo convergente para centralizar o alvo no ataque. | Hardware/Software | Posicionamento originário do modelo DIY para garantir precisão e evitar que o inimigo deslize pelas laterais. | [BM 15](#) |

---

## Requisitos Não Funcionais (RNF)

A Tabela 2, disposta na sequência, detalha os 19 requisitos não funcionais. Tais especificações estabelecem restrições de arquitetura, métodos construtivos inovadores e adaptações mecânicas atestadas no referencial bibliográfico.

| Código | Descrição | Área | Justificativa do Benchmarking | Rastreabilidade |
| :--- | :--- | :--- | :--- | :--- |
| **BMRNF01** | A placa eletrônica customizada (PCB) deve apresentar dimensões enxutas não superiores a 5x5 cm. | Hardware/Estrutura | Solução aplicada pelo robô Moai para maximizar o volume oco destinado aos massivos motores de redução. | [BM 07](#) |
| **BMRNF02** | O conjunto motriz deve empregar tração integral múltipla ou motores de elevadíssima taxa de redução de caixa (ex: 150:1). | Mecânica/Hardware | A tração dividida (como no modelo Plexus) eleva exponencialmente o controle dinâmico em lutas travadas. | [BM 03](#) |
| **BMRNF03** | A lâmina frontal de ataque exige confecção estrutural em peça única livre de vincos ou pontos de emenda. | Mecânica/Estrutura | O formato inteiriço anula zonas de quebra prematura ou pontos de solda fraca, preceito do Federal M.T. | [BM 05](#) |
| **BMRNF04** | A inclinação da rampa exige ajuste milimétrico para estabelecer contato total com a arena e evitar levantamento próprio. | Estrutura | Garante a inserção instantânea da pá sob o chassi rival para solapar a tração oponente por alavanca. | [BM 09](#) / [BM 13](#) |
| **BMRNF05** | O material das rodas deve incorporar fita isolante de alta fusão enrolada sob tensão constante para formar o pneu. | Mecânica | Técnica ensinada no tutorial em vídeo para fabricar pneus caseiros de altíssimo coeficiente de aderência. | [BM 14](#) |
| **BMRNF06** | O projeto elétrico requer suporte total à instalação de motores provenientes de máquinas de vidro elétrico automotivo. | Mecânica/Hardware | Alternativa robusta e acessível com eixos customizáveis, capaz de entregar torques absurdos em solo. | [BM 12](#) / [BM 14](#) |
| **BMRNF07** | O sistema eletrônico deve tolerar corrente contínua de travamento (Stall Current) por no mínimo 3 segundos sem sofrer avarias térmicas. | Hardware | Parâmetro absoluto, pois os embates travam frequentemente os dois veículos força-contra-força. | [BM 04](#) |
| **BMRNF08** | As baterias escolhidas precisam dispor de taxa de descarga constante em picos superiores a 30C teóricos. | Energia | Acumuladores básicos sofrem inchaço e degradação súbita ao alimentar atuadores agressivos em limite máximo. | [BM 04](#) / [BM 05](#) |
| **BMRNF09** | A arquitetura do código-fonte deve dissociar funções táticas puras das instruções de comando de pinagem (Hardware Abstraction). | Software | Viabiliza a futura transição de placas (ex: Arduino Uno para STM32) sem demanda de reescrita completa. | [BM 02](#) |
| **BMRNF10** | O chassi demanda furação precisa para incorporação de discos de neodímio em sua base voltada ao piso. | Estrutura/Física | Solução aplicada nos robôs Moai e Stonehenge para multiplicação insana da Força Normal em arenas metálicas. | [BM 07](#) |
| **BMRNF11** | O projeto dos suportes de sensores obriga o alojamento divergente para formar zonas de detecção em formato de cruz. | Estrutura | Elimina deficiências de "visão" decorrentes de instalações limitadas unicamente ao campo frontal estrito. | [BM 04](#) |
| **BMRNF12** | O layout elétrico separa milimetricamente as trilhas de alta amperagem das pistas lógicas sensíveis do microchip. | Hardware | Evita que a distorção magnética natural dos cabos grossos interfira na precisão do sinal de comando. | [BM 05](#) |
| **BMRNF13** | O centro de massa mecânico deve repousar exato sobre o eixo dianteiro das rodas tratoras primárias. | Mecânica/Física | O peso ancorado rente à rampa frustra investidas de capotamento conduzidas pela pá oponente. | [BM 09](#) |
| **BMRNF14** | A base estrutural do autômato comporta a montagem de duas rampas opostas (frente e verso) sem infringir a cota de 20x20 cm. | Estrutura | Engenhosidade extraída do projeto DIY para fornecer defesa e ataque traseiro equivalentes à frente. | [BM 13](#) |
| **BMRNF15** | A codificação exige práticas formais de redação técnica e documentação colaborativa em língua inglesa no repositório. | Software | Prática acadêmica consolidada que atrai revisores externos qualificados e inspira-se em equipes de ponta. | [BM 01](#) / [BM 02](#) |
| **BMRNF16** | O contorno estético global precisa abolir carenagens salientes ou recortes decorativos não alinhados à defesa. | Estrutura | Bloqueia falhas de design nas quais a rampa inimiga encontra "degraus" plásticos fáceis para erguer o robô. | [BM 07](#) |
| **BMRNF17** | O sistema de fornecimento lógico solicita a inclusão de componentes optoacopladores para blindar os processadores de anomalias elétricas. | Hardware/Eletrônica | Mecanismo passivo contra surtos de ruído eletromagnético severo irradiado pelos pólos do motor. | [BM 04](#) |
| **BMRNF18** | Os arquivos de modelagem tridimensional (CAD) devem figurar em plataformas de nuvem nativa e aberta. | Estrutura | Garante a continuidade do projeto em levas futuras de engenheiros, preceito basilar da MinervaBots. | [BM 06](#) |
| **BMRNF19** | A carcaça de fixação motora suporta recortes manuais a partir de placas de madeira de 10mm (MDF ou Compensado). | Estrutura | Solução construtiva validada na série de tutoriais em vídeo para acelerar prototipagens de baixíssimo custo. | [BM 12](#) |

---

## Observações do Projeto

Vale ressaltar que os requisitos elencados possuem interdependência técnica direta. Dessa forma, uma falha na lógica de software compromete a integridade do hardware de imediato. Com isso, os testes práticos na arena assumem caráter obrigatório antes da competição oficial. Logo, a validação isolada de cada subsistema garante a conformidade com as restrições mecânicas e eletrônicas impostas pelo torneio e validadas por este Benchmarking.

## Conclusão

Por fim, a análise documental proporcionou uma visão sistêmica sobre as necessidades do robô sumô autônomo. O grupo conseguiu mapear requisitos inexplorados anteriormente, como o uso de rampas duplas, motores de vidro elétrico adaptados e fitas de alta fusão em vez de rodas importadas caras. Dessa forma, as especificações aqui elencadas complementam o escopo basal do autômato de forma engenhosa. 

---

## Referências Bibliográficas

*   **[BM 01]** AHMED, Mohamed Ali. Arduino-Sumo-Robot. GitHub, 2026. Disponível em: <https://github.com/maahmed24712/Arduino-Sumo-Robot>. Acesso em: 27 ago. 2026.
*   **[BM 02]** BRZUSTOWICZ, Sebastian. Robot-Sumo-RL: Reinforcement Learning for sumo robots. GitHub, 2026. Disponível em: <https://github.com/sebastianbrzustowicz/Robot-Sumo-RL>. Acesso em: 27 ago. 2026.
*   **[BM 03]** JSUMO. Plexus Mini Sumo Robot – 2K1 team. 2020. Disponível em: <https://blog.jsumo.com/plexus-mini-sumo-robot-2k1-team/>. Acesso em: 28 ago. 2026.
*   **[BM 04]** JSUMO. InvisiblePower V1.1 // Team – RobotikaJJG. Disponível em: <https://blog.jsumo.com/invisiblepower-minisumo-robot-v1-1-team-robotikajjg/>. Acesso em: 28 ago. 2026.
*   **[BM 05]** JSUMO. Federal M.T. | Team Uai!rrior. Disponível em: <https://blog.jsumo.com/federal-m-t-team-uairrior/>. Acesso em: 28 ago. 2026.
*   **[BM 06]** UFRJ. MinervaBots ganha competição no Japão na categoria Sumô Mini. CT UFRJ, 2024. Disponível em: <https://ct.ufrj.br/minervabots-ganha-competicao-no-japao-na-categoria-sumo-mini/>. Acesso em: 31 ago. 2026.
*   **[BM 07]** THUNDERATZ. Moai - Robô Sumô 3kg Autônomo. Equipe de Robótica da USP. Disponível em: <https://thunderatz.org/projects/robots/moai>. Acesso em: 31 ago. 2026.
*   **[BM 08]** DT ENGINEERING. Tethered Mini Sumo Robots. Botshop, 2008. Disponível em: <https://botshop.wordpress.com/category/robotics-competitions/mini-sumo/>. Acesso em: 31 ago. 2026.
*   **[BM 09]** CURTO CIRCUITO. Equipe Troia: Como montar um robô de sumô. 2025. Disponível em: <https://curtocircuito.com.br/blog/robotica/tutorial-robo-de-sumo>. Acesso em: 31 ago. 2026.
*   **[BM 10]** Referencial de Combate: Sistemas de Recompensa. Baseado no repositório Robot-Sumo-RL. Acesso em: 31 ago. 2026.
*   **[BM 11]** ELETRÔNICA NERD. ROBÔ SUMÔ COM ARDUINO DIY - 100% AUTÔNOMO - PARTE 1. YouTube. Disponível em: <https://www.youtube.com/watch?v=0GRqMs_SGd0>. Acesso em: 31 ago. 2026.
*   **[BM 12]** ELETRÔNICA NERD. ROBÔ SUMÔ COM ARDUINO DIY - SUPORTE P/ MOTORES - PARTE 2. YouTube. Disponível em: <https://www.youtube.com/watch?v=NE_RpPpJysc>. Acesso em: 31 ago. 2026.
*   **[BM 13]** ELETRÔNICA NERD. ROBÔ SUMÔ COM ARDUINO DIY - DUAS RAMPAS ?! - PARTE 3. YouTube. Disponível em: <https://www.youtube.com/watch?v=0VrD0gw8mvY>. Acesso em: 31 ago. 2026.
*   **[BM 14]** ELETRÔNICA NERD. ROBÔ SUMÔ COM ARDUINO DIY - RODAS, EIXOS E PNEUS - PARTE 4. YouTube. Disponível em: <https://www.youtube.com/watch?v=02VQ9rn818o>. Acesso em: 31 ago. 2026.
*   **[BM 15]** ELETRÔNICA NERD. ROBÔ SUMÔ COM ARDUINO DIY - FINALIZAÇÃO ELETRÔNICA - PARTE 5. YouTube. Disponível em: <https://www.youtube.com/watch?v=EqqhTM0HcSw>. Acesso em: 31 ago. 2026.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 30/08/2026 | Criação do documento  | [Larissa Stéfane](https://gitlab.com/LarissaStefane) | [Davi Pierre](https://github.com/DaviPierre) |
| 0.2 | 01/09/2026 | Trocando ids das tabelas  | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | [Davi Pierre](https://github.com/DaviPierre) |
