# Análise de Documentos

**Projeto:** Projeto Integrador 2 (PI2)

**Metodologia:** Análise de Documentos

## Introdução

Este documento apresenta a análise e especificação de requisitos para o desenvolvimento de um robô sumô autônomo da categoria 3kg, concebido como parte das atividades da disciplina de Projeto Integrador 2 (PI2). Sendo assim, o objetivo central do projeto é projetar e integrar um sistema robótico capaz de localizar, atacar e empurrar um oponente para fora de um dojô elevado e delimitado por bordas brancas enquanto opera de forma 100% autônoma. Com base nisso, abaixo é apresentado o conjunto de requisitos elicitados por meio da técnica de análise de documentos.

## Técnica de Análise de Documentos

Uma das metodologias adotadas foi a análise de documentos, presente neste documento. Essa técnica consiste na investigação e na extração de dados a partir de materiais escritos, como manuais oficiais, artigos acadêmicos e regulamentos de torneios. Dessa forma, o processo baseia-se na leitura crítica das fontes para embasar as escolhas técnicas do projeto de forma segura.

Para a construção deste artefato, foi delimitada uma amostra de dez arquivos focados em robótica autônoma e competições de sumô. Logo após essa seleção, ocorreu a revisão de cada texto. Com isso, tornou-se possível mapear as restrições físicas, as lógicas de programação e os componentes eletrônicos necessários. Portanto, o uso dessa metodologia garantiu um embasamento teórico sólido para a definição de todos os requisitos listados a seguir.

## Documentos Analisados (Rastreabilidade)

Para a elicitação dos requisitos abaixo, foram analisados 10 documentos de referência sobre robótica móvel, regras de competição e arquitetura de sistemas autônomos:

1. **[DOC 01]** Regras da Disciplina de PI2 - Sumô de Robôs
2. **[DOC 02]** [Regras Oficiais RoboCore - Sumô de Robôs](https://copapinhao.com.br/regras/RegrasSumo.pdf).
3. **[DOC 03]** [TKS Software: Robótica Autônoma – Sumô de Robôs](https://www.tkssoftware.com/roboticaaplicada/projetos.htm).
4. **[DOC 04]** [Curto Circuito: Como montar um robô de sumô (Equipe Troia)](https://curtocircuito.com.br/blog/robotica/tutorial-robo-de-sumo).
5. **[DOC 05]** [UTFPR: Desenvolvimento de um Robô Mini Sumô (TCC Arthur Gallina)](https://repositorio.utfpr.edu.br/jspui/bitstream/1/24641/1/PB_COENC_2019_2_01.pdf).
6. **[DOC 06]** [Eletrogate: Como Montar e Programar um Robô Lutador](https://blog.eletrogate.com/como-montar-e-programar-um-robo-lutador-de-sumo/).
7. **[DOC 07]** [UsinaInfo: Robô Sumo Zumo Robot Arduino](https://www.usinainfo.com.br/blog/robo-sumo-zumo-robot-arduino-projeto-para-batalhas/).
8. **[DOC 08]** [IFSC: Manual do Robô Sumô](https://docente.ifsc.edu.br/gianpaulo.medeiros/MaterialDidatico/Manuten%C3%A7%C3%A3o%20e%20Projetos/RObo%20de%20sumo/manual%20do%20robo.pdf).
9. **[DOC 09]** [Universal Robots: Robôs autônomos na Indústria 4.0](https://www.universal-robots.com/br/blog/robos-autonomos-o-que-sao-e-seu-uso-na-industria-40/).
10. **[DOC 10]** [JSumo: Sumo Robot Tactics and Design](https://jsumo.com/blogs/jsumo-blog).

## Requisitos Funcionais (RF)

A Tabela 1, apresentada abaixo, descreve os 23 requisitos de cunho funcional elaborados para o comportamento direto do robô em arena. Logo, a ênfase primordial recai sobre a integração lógica e os comandos diretos de hardware.

| Código | Descrição | Área | Justificativa Técnica | Rastreabilidade |
| :--- | :--- | :--- | :--- | :--- |
| **ADRF01** | O robô deve iniciar a contagem de tempo apenas após a ativação por um botão de largada manual. | Hardware/Eletrônica | Interrupção física para o microcontrolador iniciar o combate de forma segura. | [DOC 01](#) / [DOC 02](#) |
| **ADRF02** | O software deve paralisar o sistema em "estado de espera" por exatos 5 ± 0,2 segundos antes de qualquer movimento. | Software | Temporizador no código (Delay/Millis) obrigatório por regra para desocupação da arena. | [DOC 01](#) / [DOC 04](#) |
| **ADRF03** | O sistema eletrônico deve acionar um LED vermelho contínuo durante os 5 segundos de espera inicial. | Hardware/Eletrônica | Sinalização visual via porta digital para atestar a inatividade temporária do autômato. | [DOC 01](#) |
| **ADRF04** | O software deve desligar o LED vermelho e acionar um LED verde imediatamente após o término do delay de 5s. | Software | Rotina de código que comuta os pinos de sinalização visual para apontar o início do combate. | [DOC 01](#) |
| **ADRF05** | O robô deve utilizar sensores ópticos (ex: TCRT5000) para detectar a linha branca do dojô. | Hardware/Eletrônica | Componente de hardware direcionado para o piso, de modo a operar por nível de refletância de luz. | [DOC 06](#) / [DOC 07](#) |
| **ADRF06** | O software embarcado deve interpretar a leitura do sensor de linha para inverter a rotação dos motores imediatamente. | Software | Lógica condicional acionada por nível lógico invertido para evadir a borda e evitar suicídio tático. | [DOC 05](#) / [DOC 08](#) |
| **ADRF07** | O sistema de controle (Ponte H) deve inverter a polaridade da corrente entregue aos motores (frente/ré). | Hardware/Eletrônica | Uso de CI dedicado (ex: L298N ou A4950) para assegurar a mobilidade bidirecional instantânea. | [DOC 04](#) / [DOC 08](#) |
| **ADRF08** | O robô deve possuir sensores (Ultrassônico HC-SR04 ou Óptico JS40F) para medir a distância e rastrear o oponente. | Hardware/Eletrônica | Hardware de percepção espacial essencial para conduzir a lógica de ataque autônomo. | [DOC 03](#) / [DOC 06](#) |
| **ADRF09** | O código deve abrigar uma máquina de estados com divisões claras entre "Busca", "Ataque" e "Borda". | Software | Arquitetura de código elaborada para priorizar a detecção da borda em detrimento do ataque irrestrito. | [DOC 01](#) / [DOC 05](#) |
| **ADRF10** | O software deve implementar o controle PWM (Pulse Width Modulation) para variar a velocidade dos motores nas curvas. | Software | Envio de pulsos matemáticos para adequar o torque do motor de acordo com o cenário da luta. | [DOC 04](#) / [DOC 06](#) |
| **ADRF11** | O microcontrolador deve converter os tempos de resposta do sensor ultrassônico em centímetros. | Software | Equação interna no código para traduzir o tempo de propagação do eco em dados dimensionais precisos. | [DOC 06](#) |
| **ADRF12** | O sistema deve possuir filtro via software (debounce ou média móvel) contra falsos positivos nos sensores. | Software | Mecanismo de bloqueio a anomalias de leitura oriundas de poeira ou de reflexos do ambiente. | [DOC 01](#) / [DOC 05](#) |
| **ADRF13** | O circuito de potência deve interromper instantaneamente a corrente dos motores ao acionamento da chave geral. | Hardware/Eletrônica | Corte mecânico de energia isolado na bateria para situações de emergência absolutas. | [DOC 01](#) |
| **ADRF14** | A programação deve travar a máquina de estados após um reset de queda de energia momentânea. | Software | Estrutura de software para impedir arranques acidentais em caso de falha de conexão da bateria. | [DOC 01](#) |
| **ADRF15** | O circuito elétrico deve dispor de um módulo Step-Up (ex: XL6009) para elevar a tensão enviada aos motores, se necessário. | Hardware/Eletrônica | Intervenção de hardware para fornecer sobretensão tática aos motores no pico do impacto frontal. | [DOC 05](#) |
| **ADRF16** | O robô deve acionar o módulo de aumento de aderência (bomba de vácuo, se houver) apenas via software após o tempo de espera. | Software | Sinal enviado via pino digital a um relé de acionamento para deflagrar a sucção exclusivamente após os 5s. | [DOC 01](#) |
| **ADRF17** | O software embarcado deve ter uma rotina de busca cega (ex: giro constante) em caso de falha de detecção no sensor central. | Software | Comportamento rotineiro de navegação para conservar o robô ativo em combate caso perca a linha de visão. | [DOC 06](#) |
| **ADRF18** | Os atuadores devem receber potência simultânea com torque suficiente para empurrar 3kg continuamente. | Estrutura / Hardware | Dimensionamento eletromecânico das caixas de redução focado em máxima transferência de força propulsora. | [DOC 07](#) / [DOC 08](#) |
| **ADRF19** | O sistema deve permitir a calibração prévia dos limiares de luz dos sensores de refletância no próprio código ou em botões auxiliares. | Software/Eletrônica | Ação necessária para adaptar o sistema ao nível específico de reflexo da iluminação do ambiente do torneio. | [DOC 05](#) / [DOC 08](#) |
| **ADRF20** | A lógica de controle deve registrar a última posição conhecida do oponente em variáveis de estado. | Software | Estratégia de software para otimizar o sentido de giro e reencontrar o alvo com velocidade superior após fugas. | [DOC 10](#) |
| **ADRF21** | O circuito deve aferir a tensão da bateria e acionar alertas visuais caso a carga atinja níveis críticos. | Hardware/Eletrônica | Funcionalidade para diagnóstico rápido e proteção contra descargas profundas prejudiciais às células de LiPo. | [DOC 06](#) |
| **ADRF22** | O software embarcado deve gravar registros operacionais básicos (ex: interrupções acionadas) em memória EEPROM. | Software | Recurso prático para análise forense pós-luta de eventuais falhas de sensor ou travamentos de rotina. | [DOC 05](#) |
| **ADRF23** | O painel de controle físico deve separar nitidamente o botão de *start* de um botão de *reset* global. | Hardware | Prevenção de equívocos do operador, com o intuito de evitar infrações de reinicialização indevida na arena. | [DOC 01](#) |

## Requisitos Não Funcionais (RNF)

A Tabela 2, disposta a seguir, detalha os 18 requisitos não funcionais. Dessa maneira, as especificações abaixo estabelecem as restrições físicas, os padrões de qualidade elétrica e os limites arquitetônicos inerentes ao projeto e às regras.

| Código | Descrição | Área | Justificativa Técnica | Rastreabilidade |
| :--- | :--- | :--- | :--- | :--- |
| **ADRNF01** | O robô não pode receber comunicação externa sem fio (RF, Bluetooth, Wi-Fi) durante a execução integral do round. | Hardware/Eletrônica | Restrição severa de autonomia isolada; portanto, todos os receptores devem sofrer inativação física imediata. | [DOC 01](#) / [DOC 02](#) |
| **ADRNF02** | O projeto elétrico proíbe a utilização de matrizes de contato (Protoboards) ou fiação completamente solta. | Hardware/Eletrônica | Norma de robustez estrutural. As conexões necessitam de acoplamento em placas de circuito impresso ou soldas puras. | [DOC 01](#) / [DOC 04](#) |
| **ADRNF03** | O cabeamento deve utilizar terminais de padrão industrial (como modelos XT60, JST ou bornes parafusados). | Hardware/Eletrônica | Salvaguarda para manter o fluxo de corrente contínuo sem desconexões causadas pelo forte choque mecânico. | [DOC 01](#) |
| **ADRNF04** | A arquitetura computacional requer um microcontrolador com frequência de *clock* superior a 16MHz (ex: STM32 Bluepill). | Hardware/Eletrônica | Velocidade demandada para processar as interrupções do sensor de borda sem atrasos comprometedores. | [DOC 04](#) / [DOC 05](#) |
| **ADRNF05** | O código-fonte deverá constar em repositório de versionamento online (Git/GitHub), acompanhado de diagramas em blocos. | Software | Organização sistêmica, registro histórico de iterações e prova técnica de autoria do modelo algorítmico construído. | [DOC 01](#) |
| **ADRNF06** | O sistema elétrico principal precisa abrigar fusíveis de segurança ou Poly-switches localizados entre a bateria e a Ponte H. | Hardware/Eletrônica | Proteção de hardware estruturada para impedir a queima catastrófica da placa por excesso de corrente em travamentos. | [DOC 01](#) / [DOC 02](#) |
| **ADRNF07** | O projeto vetou completamente o uso de emissores infravermelhos focados em ofuscar os fotossensores do oponente. | Hardware/Eletrônica | Regulação direta para garantir uma competição ética e livre de saturação óptica maliciosa. | [DOC 01](#) |
| **ADRNF08** | A bateria deve garantir uma autonomia contínua mínima estipulada em 5 minutos sob exigência extrema de carga. | Energia | Dimensionamento seguro da capacidade nominal (mAh) aliada à correta taxa de descarga teórica (C) da célula de energia. | [DOC 01](#) |
| **ADRNF09** | As baterias (especialmente químicas voláteis) devem receber envoltório com isolamento térmico adequado no interior do chassi. | Energia / Estrutura | Bloqueio de superaquecimento induzido pelas trocas térmicas excessivas oriundas do acionamento dos potentes motores. | [DOC 01](#) / [DOC 07](#) |
| **ADRNF10** | O peso total e verificado do robô no instante primordial da partida deve limitar-se a ≤ 3,0 kg (3000g). | Estrutura | Limite imutável da categoria Mega Sumô, restrição base que impõe a triagem dos materiais da carcaça do veículo. | [DOC 01](#) / [DOC 02](#) |
| **ADRNF11** | O escopo volumétrico inicial do robô deve respeitar estritamente o confinamento em um polígono de base quadrada de 20x20 cm. | Estrutura | Regra geométrica de origem que molda a organização tridimensional da mecânica e da eletrônica abrigada. | [DOC 01](#) / [DOC 02](#) |
| **ADRNF12** | O sistema estrutural acoplado não pode perder peças cujo somatório de massas atinja volume superior a 10 gramas por impacto. | Estrutura | Determinação focada em evitar a fragmentação do robô na arena, e que torna imprescindível a trava química de parafusos. | [DOC 01](#) / [DOC 02](#) |
| **ADRNF13** | O tempo de inicialização total de subsistemas (boot) do microcontrolador deve ocorrer em período inferior a 1 segundo. | Software | Métrica rigorosa para garantir a prontidão de sistema antes da largada física realizada pelo condutor. | [DOC 05](#) |
| **ADRNF14** | O projeto eletrônico necessita incorporar capacitores de desacoplamento ou optoacopladores para blindar os microcontroladores. | Hardware/Eletrônica | Medida de mitigação contra ruídos de interferência eletromagnética (EMI) irradiados pelos motores com alta carga. | [DOC 04](#) / [DOC 06](#) |
| **ADRNF15** | O chassi robótico deve conferir acesso livre aos componentes elétricos centrais de forma descomplicada e expressa. | Estrutura | Demanda arquitetônica voltada à viabilização de manutenções de urgência no "pitstop" entre os curtos intervalos de rounds. | [DOC 08](#) |
| **ADRNF16** | O código-fonte precisa adotar arquitetura de programação modular, com nítida separação lógica de diretórios. | Software | Separação sistemática de arquivos orientados aos atuadores mecânicos da abstração lógica, facilitando modificações de última hora. | [DOC 05](#) |
| **ADRNF17** | O posicionamento físico das massas mais densas precisa abaixar o centro de gravidade do chassi ao limite absoluto. | Estrutura | Fator mecânico essencial para otimizar o vetor de estabilidade e reverter riscos iminentes de capotamento por alavanca do rival. | [DOC 04](#) / [DOC 10](#) |
| **ADRNF18** | O material que reveste as rodas propulsoras deve incorporar compostos de elevadíssimo coeficiente de atrito. | Estrutura/Mecânica | Adoção imposta de polímeros macios, como silicone puro, para tracionar força vetorial contra o peso integral do oponente sem perdas. | [DOC 04](#) / [DOC 08](#) |

## Observações do Projeto

Vale ressaltar que os requisitos elencados possuem interdependência técnica direta. Dessa forma, uma falha na lógica de software compromete a integridade do hardware de imediato. Com isso, os testes práticos na arena assumem caráter obrigatório antes da competição oficial. Logo, a validação isolada de cada subsistema garante a conformidade com as restrições mecânicas e eletrônicas impostas pelo torneio.

## Conclusão

Por fim, a análise documental proporcionou uma visão sistêmica sobre as necessidades do robô sumô autônomo. Assim, o escopo delimitado pelas duas matrizes de requisitos satisfaz integralmente as exigências operacionais, elétricas e algorítmicas do desafio robótico atual. Com base nesse panorama normativo sólido, torna-se plenamente viável iniciar o desenvolvimento físico do dispositivo de forma objetiva, mitigando retrabalhos em estágios avançados do calendário letivo.

---

## Referências Bibliográficas

*   **[DOC 01]** UNIVERSIDADE DE BRASÍLIA. Regras da Disciplina de PI2 - Sumô de Robôs. Documento interno da disciplina. Acesso em: 27 ago. 2026.
*   **[DOC 02]** ROBOCORE. Regras Oficiais RoboCore - Sumô de Robôs. 2023. Disponível em: <https://copapinhao.com.br/regras/RegrasSumo.pdf>. Acesso em: 27 ago. 2026.
*   **[DOC 03]** TKS SOFTWARE. Robótica Autônoma – Sumô de Robôs. Disponível em: <https://www.tkssoftware.com/roboticaaplicada/projetos.htm>. Acesso em: 28 ago. 2026.
*   **[DOC 04]** CURTO CIRCUITO. Como montar um robô de sumô (Equipe Troia). Disponível em: <https://curtocircuito.com.br/blog/robotica/tutorial-robo-de-sumo>. Acesso em: 28 ago. 2026.
*   **[DOC 05]** GALLINA, Arthur. Desenvolvimento de um Robô Mini Sumô Autônomo Destinado a Competições de Robótica. UTFPR, Pato Branco, 2019. Disponível em: <https://repositorio.utfpr.edu.br/jspui/bitstream/1/24641/1/PB_COENC_2019_2_01.pdf>. Acesso em: 28 ago. 2026.
*   **[DOC 06]** ELETROGATE. Como Montar e Programar um Robô Lutador de Sumô. 2022. Disponível em: <https://blog.eletrogate.com/como-montar-e-programar-um-robo-lutador-de-sumo/>. Acesso em: 31 ago. 2026.
*   **[DOC 07]** USINAINFO. Robô Sumo Zumo Robot Arduino Projeto para Batalhas. Disponível em: <https://www.usinainfo.com.br/blog/robo-sumo-zumo-robot-arduino-projeto-para-batalhas/>. Acesso em: 31 ago. 2026.
*   **[DOC 08]** MEDEIROS, Gianpaulo. Manual do Robô Sumô. IFSC, Lages, 2016. Disponível em: <https://docente.ifsc.edu.br/gianpaulo.medeiros/MaterialDidatico/Manuten%C3%A7%C3%A3o%20e%20Projetos/RObo%20de%20sumo/manual%20do%20robo.pdf>. Acesso em: 31 ago. 2026.
*   **[DOC 09]** UNIVERSAL ROBOTS. Robôs autônomos: o que são e seu uso na Indústria 4.0. Disponível em: <https://www.universal-robots.com/br/blog/robos-autonomos-o-que-sao-e-seu-uso-na-industria-40/>. Acesso em: 31 ago. 2026.
*   **[DOC 10]** JSUMO. Sumo Robot Tactics and Rules. Disponível em: <https://jsumo.com/blogs/jsumo-blog>. Acesso em: 31 ago. 2026.


## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 30/08/2026 | Criação do documento  | [Larissa Stéfane](https://gitlab.com/LarissaStefane) | [Davi Pierre](https://github.com/DaviPierre)  |
| 0.2 | 01/09/2026 | Trocando ids das tabelas  | [Felipe Amorim](https://gitlab.com/lipeaaraujo), [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) | [Davi Pierre](https://github.com/DaviPierre) |
