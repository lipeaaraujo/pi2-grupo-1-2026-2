# Termo de Abertura do Projeto (Project Charter)

## 1. Introdução
Este documento constitui o Termo de Abertura de Projeto (TAP) para o desenvolvimento de um robô autônomo de sumô, elaborado durante a disciplina Projeto Integrador 2 (PI2) da Faculdade de Ciências e Tecnologias em Engenharia (FCTE) da Universidade de Brasília (UnB). O objetivo deste TAP é autorizar e formalizar o início do projeto, estabelecendo suas diretrizes primárias, limites de atuação e a estrutura de governança da equipe.

## 2. Metodologia
A elaboração deste Termo de Abertura de Projeto foi orientada pelas diretrizes do *PMBOK® Guide - Oitava Edição*. O PMBOK 8 enfatiza fortemente o conceito de *tailoring* (adaptação), definido como o ajuste intencional da abordagem de gerenciamento, governança e processos para alinhá-los ao ambiente específico e aos objetivos do projeto. 

Para este projeto, o *tailoring* foi essencial para adaptar um modelo corporativo à realidade de um projeto de faculdade. As principais adaptações incluíram:
* **Patrocínio e Governança:** Como o projeto não possui um patrocinador (*sponsor*) financeiro tradicional, pois é financiado pelo próprio grupo de estudantes, o papel de aprovação e direção de governança foi adaptado para a banca de professores e orientadores, que avaliarão o progresso e a viabilidade do projeto nos Pontos de Controle da disciplina.
* **Justificativa de Negócio:** Haja vista que o projeto ocorre dentro de uma disciplina, as justificativas de negócio não envolvem métricas financeiras ou de retorno sobre investimento (ROI), mas sim visam o cumprimento dos objetivos estabelecidos no Plano de Ensino da Disciplina e nas Regras do Desafio de Sumô.
* **Estrutura de Equipe:** A organização e distribuição das funções da equipe não utilizam os formatos corporativos tradicionais, seguindo a estrutura e os papéis definidos no Plano de Ensino da disciplina (Coordenador Geral/Gestor de Projeto, Diretor de Qualidade/Gestor de Produto, Diretores/Líderes Técnicos e Desenvolvedores/Squads).

## 3. Identificação do Projeto e Equipe

### 3.1 Dados Gerais
* **Projeto:** Desenvolvimento de Robô Móvel Autônomo de Sumô
* **Nome da Equipe/Robô:** Zangão
* **Ciclo Letivo:** 02/2026
* **Contexto Acadêmico:** Disciplina de Projeto Integrador 2 (PI2), Faculdade de Ciências e Tecnologias em Engenharia (FCTE) - UnB.

### 3.2 Governança e Patrocínio (Corpo Docente)
A governança executiva e a avaliação técnica do projeto são exercidas pela banca examinadora, composta pelos professores orientadores da disciplina PI2. Como o financiamento do projeto é de responsabilidade exclusiva dos membros do grupo, o corpo docente atua no papel de aprovação institucional. Os professores responsáveis são:
* Prof. Alex Reis (Eng. de Energia)
* Prof. Evandro Leonardo Silva Teixeira (Eng. Automotiva)
* Prof. Rhander Viana (Eng. Automotiva)
* Prof. Ricardo Matos Chaim (Eng. de Software)
* Prof. Sandro Augusto Pavlik Haddad (Eng. Eletrônica)
* Prof. Rafael Castilho Faria Mendes (Eng. Aeroespacial)

### 3.3 Estrutura e Composição da Equipe
O projeto conta com uma equipe multidisciplinar composta por estudantes de diferentes engenharias. A organização segue uma estrutura matricial adaptada, dividida em um núcleo de gestão integrada e três esquadrões (*squads*) técnicos focados nos subsistemas primários do robô.

#### Núcleo de Gestão
Responsável pelo gerenciamento do cronograma, controle do escopo, alinhamento metodológico e garantia da qualidade das entregas.

<font size="3"><p style="text-align: center">**Tabela 1 - Núcleo da Gestão** </p></font>
| Nome | Papel | Curso |
| :--- | :--- | :--- |
| Rodrigo de Andrade Lima Orlandi | Gestor do Projeto (Coordenador) | Engenharia de Software |
| Laís Cecília Soares Paes | Gestora do Produto (Dir. de Qualidade) | Engenharia de Software |

#### Squad de Estrutura (Mecânica)
Responsável pelo projeto em CAD, fabricação do chassi, sistemas de tração, fixação e mecanismos de absorção de impacto/ataque.

<font size="3"><p style="text-align: center">**Tabela 2 - Squad de Estrutura** </p></font>
| Nome | Papel | Curso |
| :--- | :--- | :--- |
| Samuel Campos Rocha | Líder Técnico | Engenharia Aeroespacial |
| Daniel Ribeiro Gonçalves | Desenvolvedor | Engenharia Automotiva |
| Katharyna Lisboa Dias | Desenvolvedora | Engenharia Aeroespacial |
| Valentina Brigido Gibson | Desenvolvedora | Engenharia Aeroespacial |

#### Squad de Eletrônica e Energia
Responsável pelo dimensionamento e alocação do banco de baterias, sensores, circuitos de potência (PCBs) e integração física do cabeamento.

<font size="3"><p style="text-align: center">**Tabela 3 - Squad de Eletrônica e Energia** </p></font>
| Nome | Papel | Curso |
| :--- | :--- | :--- |
| Ian Lima | Líder Técnico | Engenharia Eletrônica |
| Matheus Antônio Ferreira Sales | Desenvolvedor | Engenharia Energia |
| Angelo Gabriel de Andrade dos Santos | Desenvolvedor | Engenharia Energia |

#### Squad de Software
Responsável pelo desenvolvimento do firmware, implementação da máquina de estados, tratamento de dados sensoriais e lógica autônoma de movimentação.

<font size="3"><p style="text-align: center">**Tabela 4 - Squad de Software** </p></font>
| Nome | Papel | Curso |
| :--- | :--- | :--- |
| Davi Gonçalves Akegawa Pierre | Líder Técnico | Engenharia de Software |
| Pedro Cabeceira de Freitas | Desenvolvedor | Engenharia de Software |
| Brunna Louise Martins Rocha | Desenvolvedora | Engenharia de Software |
| Larissa Stéfane Barboza Santos | Desenvolvedora | Engenharia de Software |
| Raphael Mendes da Silva | Desenvolvedor | Engenharia de Software |
| Maria Eduarda Barbosa Santos | Desenvolvedora | Engenharia de Software |
| André João Cordeiro Gomes | Desenvolvedor | Engenharia de Software |
| Mateus Barros de Nascimento | Desenvolvedor | Engenharia de Software |
| Diego Carlito Rodrigues de Souza | Desenvolvedor | Engenharia de Software |
| Marcos Antonio Teles de Castilhos | Desenvolvedor | Engenharia de Software |
| Nathan Benigno Ponce de Abreu | Desenvolvedor | Engenharia de Software |
| Guiherme Silva Dutra | Desenvolvedor | Engenharia de Software |
| Felipe Amorim de Araújo | Desenvolvedor | Engenharia de Software |
| Gabryel Nicolas | Desenvolvedor | Engenharia de Software |
| Julio Roberto | Desenvolvedor | Engenharia de Software |
| Igor Sousa Justino | Desenvolvedor | Engenharia de Software |

## 4. Propósito e Justificativa de Negócio

Esta seção detalha os motivos, os objetivos e o valor tecnológico atrelados à construção do robô sumô autônomo. Sendo assim, o propósito e as justificativas do projeto dividem-se em cinco subpartes fundamentais:

### 4.1. Propósito Geral do Projeto

O propósito central deste projeto consiste na concepção, na fabricação e na integração completa de um robô móvel terrestre 100% autônomo, projetado para a categoria de sumô de 3,0 kg. Com base nisso, o equipamento deve localizar, atacar e empurrar o oponente para fora de um tablado de madeira de 2,2 m × 2,2 m, delimitado por bordas brancas. Dessa forma, o sistema operará de maneira independente, sem qualquer intervenção humana ou comunicação externa após a sua ativação inicial na arena.

### 4.2. Motivação e Relevância Tecnológica

A justificativa principal para a execução desta iniciativa reside na oportunidade de aplicar conhecimentos práticos de engenharia na resolução de um problema complexo e palpável. Sendo assim, o desenvolvimento do robô atua como um vetor para a integração de subsistemas mecânicos, eletrônicos e lógicos. Com isso, a equipe multidisciplinar consolida conhecimentos práticos, fomenta a capacidade de criar soluções tecnológicas robustas sob pressão e desenvolve habilidades de resolução de falhas em tempo real.

### 4.3. Desafios Técnicos e Restrições Estratégicas

Como o escopo impõe desafios técnicos bem definidos, a equipe precisa garantir a integridade da estrutura para suportar colisões, confinar todos os componentes em um volume inicial restrito e manter a massa total dentro do limite da categoria. Além disso, o software embarcado exige confiabilidade para operar a máquina de estados e processar os dados sensoriais de forma ágil. A Tabela 3, abaixo, resume as principais restrições técnicas do projeto.

<font size="3"><p style="text-align: center">**Tabela 5 - Principais Restrições e Desafios do Projeto** </p></font>
| Restrição Técnica | Descrição Prática | Subsistema Afetado |
| :--- | :--- | :--- |
| **Limite de Massa** | O peso total do robô finalizado não pode exceder 3.000 gramas. | Mecânica / Eletrônica |
| **Geometria de Partida** | O chassi deve caber em um polígono de 20 × 20 cm antes da largada. | Mecânica |
| **Start Delay** | O robô deve aguardar 5 ± 0,2 segundos inerte antes de se mover. | Software |
| **Isolamento de Sinal** | O sistema não pode receber ou emitir sinais de comunicação externa (Wi-Fi, Bluetooth, etc) durante o round. | Eletrônica / Software |

### 4.4. Justificativa do Projeto (O Valor da Solução)

Neste contexto, o valor do projeto traduz-se na solução tecnológica entregue pela equipe de desenvolvimento. Sendo assim, a execução simula um ciclo completo de concepção de hardware e software, com progressão desde a idealização da arquitetura até a integração final de motores e sensores. Portanto, o retorno prático engloba a validação de alternativas de engenharia com limitações de espaço e energia, o que resulta na entrega de um protótipo funcional, seguro e bem documentado nos repositórios da equipe.

### 4.5. Critérios de Sucesso e Homologação

A avaliação do sucesso do projeto ocorrerá por meio da aprovação técnica do protótipo nas fases de testes de bancada. Adicionalmente, a conclusão satisfatória do trabalho exige a homologação física do robô na arena de combate. Logo, a máquina deve passar na pesagem oficial, respeitar o gabarito de dimensões iniciais, cumprir a temporização de segurança obrigatória e demonstrar o funcionamento esperado contra outros oponentes. 

### 4.6. Benefícios Acadêmicos e Profissionais

Como o projeto ocorre dentro do ambiente universitário, o retorno esperado não é financeiro, mas sim o aprendizado prático e o desenvolvimento profissional de cada integrante. Dessa forma, a divisão do grupo em núcleos técnicos procura simular o fluxo de trabalho real do mercado de engenharia. Com isso, a equipe pretende ganhar experiência na aplicação de teorias da sala de aula, bem como no aprimoramento de habilidades interpessoais, como a comunicação clara e a resolução de problemas em grupo.


## 5. Requisitos e Limites de Escopo

### 5.1 Descrição Geral do Produto (Product Scope Statement)
A solução de engenharia consiste no desenvolvimento de um robô móvel terrestre 100% autônomo, enquadrado na classe de sumô de 3,0 kg, projetado para localizar o adversário e empurrá-lo para fora do tablado de madeira de 2,2 m × 2,2 m (com bordas brancas de 0,2 m).  

Para que o robô seja construído e funcione plenamente em combate, o produto é dividido na integração dos seguintes subsistemas:

* **Estrutura Mecânica:** Envolve o projeto e a fabricação do chassi de sustentação, o dimensionamento e a escolha dos motores de tração, as rodas, a rampa frontal e os suportes internos para a fixação de todos os componentes e absorção de impactos.
* **Eletrônica e Energia:** Envolve o dimensionamento e a escolha das baterias adequadas para garantir a autonomia necessária, a seleção e o posicionamento dos sensores (sensores ópticos para detectar o oponente e sensores de presença para identificar a linha branca da arena), bem como os circuitos e placas de potência para alimentar os motores e a eletrônica com segurança.
* **Software Embarcado:** Envolve o desenvolvimento e a programação do código gravado no microcontrolador que permite o funcionamento 100% autônomo do robô, sendo responsável por ler os dados dos sensores, tomar decisões de estratégia (procurar, atacar ou recuar) e comandar a movimentação dos motores sem qualquer interferência externa.

### 5.2 Requisitos Obrigatórios
Para garantir a elegibilidade e a segurança na competição, o projeto deve atender aos seguintes requisitos eliminatórios estabelecidos pelo corpo docente e pelo regulamento da competição:

* **Massa Total:** A massa total do robô deve ser estritamente menor ou igual a 3,0 kg (3000 g), incluindo baterias, lastros e quaisquer mecanismos acoplados.
* **Geometria de Partida:** No momento da largada (posição inicial estática), a projeção geométrica do robô deve estar totalmente contida em um gabarito de 200 × 200 mm (20 × 20 cm). A dimensão de altura do robô é ilimitada.
* **Mecanismos de Expansão e Integridade Estrutural:** É autorizada a expansão dimensional do robô somente após o início do combate; todavia, é vedada a separação física do protótipo em múltiplas partes funcionais autônomas. Qualquer desprendimento involuntário de peças ou lastros cuja massa acumulada exceda 10 g acarretará penalização/desclassificação imediata.
* **Proteção de Quinas e Elementos Perfurantes:** Quaisquer quinas vivas, cantos afiados, pontas estruturais ou lâminas/rampas de ataque devem permanecer com proteções de segurança instaladas até a liberação expressa do juiz para a preparação da partida.
* **Rigidez e Alinhamento Estrutural:** O chassi e os eixos de tração devem garantir alinhamento para execução de trajetórias retilíneas sem desvios involuntários, com rigidez calculada para absorver colisões sem sofrer deformação plástica permanente que afete a altura livre do solo ou impeça o retorno ao volume inicial de 20 × 20 cm em setup.
* **Autonomia Total de Operação:** O robô deve operar em modo 100% autônomo, com processamento, fontes energéticas e circuitos embarcados. É terminantemente proibido qualquer uso de controle externo via cabo ou comunicação sem fio (RF, Bluetooth, Wi-Fi) após o disparo da partida.
* **Temporização Obrigatória (Start Delay):** Após o acionamento mecânico manual, o robô deve permanecer rigorosamente imóvel por 5 ± 0,2 segundos antes de iniciar qualquer deslocamento motriz. Qualquer movimentação precoce antes de completado este intervalo configurará penalidade imediata.
* **Sinalização Visual de Estado:** Inclusão mandatória de interface luminosa visível por LEDs, na qual um LED vermelho indica o estado de "espera" (contagem regressiva dos 5 segundos de Start Delay) e um LED verde indica que o combate e a movimentação foram formalmente autorizados.
* **Construção Elétrica e Fixação Mecânica:** Proibição irrestrita do emprego de matrizes de contato temporárias (protoboards), conexões provisórias ou fiações suspensas/soltas. É obrigatório o uso de cabos soldados, conectores mecânicos firmes (ex.: bornes parafusados, conectores XT60, JST) e circuitos montados em Placas de Circuito Impresso (PCBs/PCIs) dedicadas ou shields industriais fixados rigidamente.
* **Proteção, Seccionamento e Térmica:** A malha de potência deve conter fusíveis de proteção dimensionados para surtos e corrente de rotor bloqueado (*stall*), proteção/isolamento térmico dedicado para o invólucro das baterias e chave geral mecânica (*kill switch*) de fácil acesso externo para corte físico imediato de alimentação.
* **Autonomia Energética Contínua:** O sistema de armazenamento e distribuição de energia deve garantir autonomia de operação ininterrupta de no mínimo 5 minutos sob regime de carga máxima de trabalho de todos os atuadores e sistemas de bordo.
* **Arquitetura Lógica e Segurança Pós-Falha:** O firmware embarcado deve implementar uma máquina de estados finitos estruturada com tratamento de falhas. Caso ocorra queda de tensão transitória ou reinicialização elétrica do microcontrolador, o robô fica proibido de retomar movimentações sem que um novo comando manual de partida seja inserido.
* **Flexibilidade Regulatória de Percepção:** O regulamento oficial não torna obrigatória a utilização de sensores (como ópticos, ultrassônicos, LiDAR ou fim de curso), permitindo a adoção de estratégias autônomas baseadas em rotinas e trajetórias pré-programadas; contudo, a responsabilidade operacional por evitar a colisão antecipada contra as paredes/bordas é inteiramente da equipe.

A partir do entendimento do problema, das restrições eliminatórias e do ambiente de combate da arena, a equipe foi capaz de elicitar, analisar e priorizar um conjunto de requisitos funcionais e não funcionais, que está disponível em: [priorizacao.md](./Elicitacao/priorizacao.md).

### 5.3 Limites de Escopo do Projeto (In-Scope Deliverables)
Os limites de escopo e os produtos entregáveis exigidos neste projeto compreendem tanto o desenvolvimento dos subsistemas do produto físico quanto o cumprimento dos marcos avaliativos estabelecidos pelo corpo docente.

#### 5.3.1 Entregas Físicas e Hardware do Produto
* **Estrutura Mecânica:** Chassi usinado e componentes em manufatura aditiva 3D, sistemas de tração e transmissão motriz, além de mecanismos frontais de ataque, fixação e absorção de impacto estrutural.
* **Eletrônica e Energia:** Banco de baterias dimensionado com autonomia mínima, circuitos de conversão, proteção e sensoriamento implementados em Placas de Circuito Impresso (PCBs) dedicadas e cablagem com conectores fixos.
* **Software e Controle Embarcado:** Software autônomo baseado em máquina de estados finitos gravado em microcontrolador, responsável pela leitura de sensores, tomada de decisão em tempo real e acionamento dos motores.

#### 5.3.2 Entregáveis do Ponto de Controle 1 (PC1)
Entrega de relatório técnico e apresentação dos resultados referentes às Fases 1, 2 e 3 do ciclo de vida do projeto, contemplando:
* **Entendimento do Problema:** Contextualização da disputa de sumô, restrições da arena de madeira (2,2 m × 2,2 m).
* **Concepção da Arquitetura Básica da Solução:** Definição preliminar da integração multidisciplinar entre mecânica, eletrônica/energia e software.
* **Organização Gerencial do Projeto:**
  * Artefatos do Termo de Abertura do Projeto (Project Charter/TAP) e Estrutura Analítica do Projeto (EAP/WBS);
  * Cronograma executivo do semestre e planos de gerenciamento essenciais;
  * Alocação formal e individual de atividades e responsabilidades para cada membro da equipe;
  * Estruturação inicial do repositório oficial da equipe no GitLab.
* **Pré-Projeto da Solução (Documentação Técnica Preliminar):**
  * *Mecânica:* Desenhos técnicos mecânicos refinados contendo indicações de material, cotagem de suporte à fabricação estrutural, vistas ortográficas projetadas no 1º diedro e representação em perspectiva do objeto;
  * *Eletrônica e Energia:* Diagramas unifilares e/ou trifilares dos sistemas de alimentação (com indicação de proteção, seccionamento e bitola de condutores); diagramas esquemáticos eletrônicos completos com identificação dos componentes; detalhamento dos barramentos de alimentação (interface entre circuitos e fonte); e diagramas de lógica e protocolos de comunicação física/lógica entre subsistemas (microcontrolador-microcontrolador, microcontrolador-sensores e microcontrolador-atuadores);
  * *Software/Firmware:* Documentação inicial da lógica de programação contemplando diagramas de classes (se aplicável), diagramas de casos de uso e protocolos de comunicação entre os módulos de software.

#### 5.3.3 Entregáveis do Ponto de Controle 2 (PC2)
Entrega de relatório técnico descritivo e apresentação dos resultados da Fase 3 do ciclo de vida, contemplando:
* **Adequações e Evolução do Projeto:** Apresentação documentada das alterações de projeto que impactaram a especificação de componentes, modelos CAD, esquemáticos elétricos finais, protocolos e algoritmos dos subsistemas da solução.
* **Demonstração Prática de Funcionamento:** Comprovação funcional em bancada (ou protótipo preliminar) de todos os subsistemas operando de forma integrada (mecânica, eletrônica, alimentação e lógica de controle comunicando-se entre si).

#### 5.3.4 Entregáveis do Ponto de Controle 3 (PC3) e Encerramento
Apresentação dos resultados finais da Fase 4 do ciclo de vida perante a banca examinadora, englobando:
* **Testes de Integração e Homologação:** Registros dos testes de validação do protótipo final em relação a massa ($\le 3,0\text{ kg}$), dimensões de partida ($200 \times 200\text{ mm}$) e temporização ($5 \pm 0,2\text{ s}$).
* **Demonstração Completa da Solução:** Robô autônomo plenamente integrado realizando combate real e operacional sobre o tablado de madeira de 2,2 m × 2,2 m.
* **Documentação Técnica Consolidada:** Repositório do GitLab atualizado com relatórios técnicos finais, código-fonte versionado, modelos CAD finais e esquemáticos elétricos definitivos.
* **Banner de Apresentação:** Pôster técnico acadêmico sintetizando a arquitetura, metodologia e resultados de engenharia.
* **Vídeo Promocional:** Peça audiovisual publicitária/pitch demonstrando a solução e seu funcionamento operacional completo.

### 5.4 Limites e Exclusões Explícitas (Out of Scope / Proibições)
Estão excluídas do escopo técnico deste projeto as seguintes ações, funcionalidades e métodos, listadas de forma transparente para evitar desvios no desenvolvimento e desclassificações em arena:

#### 5.4.1 Proibições do Regulamento (Critérios de Desclassificação)
* **Armas Destrutivas:** Proibição absoluta de armas intencionalmente destrutivas ou cortantes, incluindo serras, brocas, martelos pesados, tambores rotativos ou qualquer componente perfurocortante exposto.
* **Agentes Químicos e Inflamáveis:** Proibição estrita de armazenamento, uso ou disparo de substâncias químicas, líquidos, gases comprimidos, lubrificantes, pós ou chamas de qualquer tipo.
* **Táticas de Sabotagem:** Proibição de estratégias desleais ou de sabotagem ativa, englobando interferência eletromagnética, *jammers* de radiofrequência, e emissores de luz focada (*flashes*, estrobos ou LEDs IR potentes) que visem cegar ou saturar a leitura óptica adversária.
* **Separação de Componentes:** Proibição de ativação de mecanismos que desprendam intencionalmente peças sobre o tablado ou o desprendimento acidental com massa superior a 10 g.
* **Comando Externo:** Proibição do uso de qualquer tipo de controle remoto ou recebimento de comandos externos durante toda a partida.

#### 5.4.2 Exclusões Definidas pela Equipe (Requisitos "Won't Have" do MoSCoW)
Conforme decisões da equipe, as seguintes demandas não serão abordadas ou desenvolvidas neste projeto:

* **Lógicas Múltiplas Situacionais:** Adoção de lógicas sofisticadas para assumir rotinas ou comportamentos diferentes dependendo da situação específica de combate ou chaves seletoras (RF25, RF34).
* **Efeito Solo por Vácuo:** Utilização e acionamento coordenado via software de módulos mecânicos de otimização de aderência, como bombas e turbinas para efeito solo por vácuo (RF31, RF50, RNF65).
* **Interface de Depuração RC:** Uso de interfaces ou portas de hardware para recepção de Rádio Controle (RC) para depuração estrita de tração no microcontrolador (RF43).
* **Rotinas Serial Avançadas:** Desenvolvimento de rotinas para calibração rápida de contraste de iluminação da arena e *ping* de atuadores através do Monitor Serial (RF40, RF64).
* **Drives Brushless Dedicados:** Dimensionamento de infraestrutura eletrônica utilizando controladores de velocidade modulares (ESC) específicos para motores *Brushless* (RF48).
* **Fusão Sensorial Inercial:** Coleta contínua e fusão de dados baseada em Unidade de Medida Inercial (IMU) para avaliar ou compensar derrapagens (RF55).
* **Ataque Espelhado e Atração Magnética:** Integração e dimensionamento de conjunto duplo para propiciar lógica de ataque bidirecional espelhado, bem como a instalação de ímãs e eletroímãs dinâmicos de neodímio na base visando elevar artificialmente a força normal do conjunto mecânico (RF60, RF62, RNF35).
* **Bloqueio Pós-Falha Crítica:** Estado obrigatório de bloqueio autônomo que proíba os motores após incidentes de reinicialização elétrica ou queda breve de tensão sem intervenção manual (RF67).

A lista detalhada de todos os requisitos funcionais e não funcionais excluídos do escopo está disponível em: [priorizacao.md](./Elicitacao/priorizacao.md).

## 6. Marcos Críticos do Cronograma (Milestones)

O gerenciamento de prazos, etapas de desenvolvimento e entregas deste projeto foi planejado e documentado em um cronograma completo. O planejamento engloba desde a fase atual de concepção (PC1) até o encerramento do projeto, estabelecendo datas críticas de integração, testes e entregas perante a banca.

Abaixo, destacam-se os principais marcos (*Milestones*) previstos para o andamento do projeto:

* **M1 — PC1 (18/09/2026):** Entrega dos requisitos, planejamento, arquitetura inicial, WBS e matriz de riscos.
* **M2 — Protótipos de Subsistemas (11/10/2026):** Desenvolvimento da mecânica, eletrônica, drivers, sensores e lógica de controle inicial.
* **M3 — PC2 (23/10/2026):** Apresentação dos subsistemas em funcionamento, integração preliminar e relatório técnico.
* **M4 — Integração Completa (15/11/2026):** Integração final entre mecânica, eletrônica e software, implementando a máquina de estados, estratégias de borda e de combate.
* **M5 — PC3 (27/11/2026):** Apresentação do protótipo finalizado, realização dos testes completos e entrega da documentação.
* **M6 — Release Final (04/12/2026):** Entrega oficial do código, arquivos CAD, esquemáticos, evidências de teste, relatório final, banner e vídeo demonstrativo.
* **M7 — Encerramento (14/12/2026):** Etapa de organização do repositório, inventário, backup e arquivamento do projeto.

**Cronograma Completo:**
O detalhamento semanal das atividades de mecânica, eletrônica, software e gestão, bem como as datas exatas de testes e prioridades de execução, encontram-se documentados no artefato de [Cronograma de Desenvolvimento](organizacao/Cronograma-de-Desenvolvimento.md) do projeto.

## 7. Orçamento Preliminar e Recursos

### 7.1 Fonte de Recursos
O financiamento do projeto de construção do robô Zangão é de responsabilidade exclusiva da equipe de desenvolvimento. Por se tratar de um projeto acadêmico sem fins lucrativos ou patrocínio corporativo externo, todos os custos associados à aquisição de componentes, materiais de manufatura e fretes serão rateados igualitariamente entre os integrantes do grupo.

### 7.2 Previsão de Gastos e Componentes
Para o desenvolvimento dos subsistemas mecânicos e eletrônicos, foi realizado um levantamento preliminar dos itens necessários. Abaixo está a tabela consolidada com a estimativa de custos para a aquisição das peças e componentes essenciais para a montagem do protótipo:

<font size="3"><p style="text-align: center">**Tabela 6 - Gastos Previstos** </p></font>
| Componente / Peça | Especificação | Valor Estimado (R$) |
| :--- | :--- | :--- |
| 2x Motor (+ 6 baterias) | Motor da Parafusadeira Furadeira The Black Tools TB12A 3/8 a Bateria | 132,80 |
| 4x Rodas de teste | Hub para Roda NEO eixo de 4mm - RoboCore | 68,00 |
| 4x Pneu de teste | NEO - Pneu 60mm - Rodas e Esteiras - RoboCore | 37,00 |
| Silicone para rodas finais | Silicone Platina (para moldagem) | 65,00 |
| 2x Kit Engrenagem | Engrenagem Simples Asa 25 Passo 1/4 16 Dentes (Kit 4 Peças) | 136,00 |
| Corrente de comando | Did 25h - Honda Pop 110i / Biz 110i Original | 75,90 |
| Emenda corrente | Emenda para corrente de comando 25h | 19,00 |
| Microcontrolador | ESP32-S3 Dual Core Wi-Fi Bluetooth 5 LE | 78,00 |
| 5x Sensor IR de borda | TCRT5000 ou similar | 35,00 |
| 3x Sensores ToF | Sensor de Distância a Laser VL53L1X 4 a 400cm - Usinainfo | 281,00 |
| Chassi Metálico | Materiais a adquirir do ferro velho / estrutura metálica | 100,00 |
| Placa frontal Metálica | Chapa metálica frontal | 40,00 |
| Peças eletrônicas misc. | Mux TCA9548A I2C, Placa Perfurada 10x10, Módulo Step-down, fiação e passivos | 115,05 |
| 2X Ponte H | Módulo Ponte H BTS7960 - DR. ELETRONICO | 85,00 |
| Custo Total Previsto | Soma exata dos itens | 1.267,75 |
| Custo por integrante (25 pessoas) | Rateio individual | ~ 50,71 |

## 8. Principais Riscos e Diretrizes de Contingência

O gerenciamento de riscos deste projeto foi estruturado com base nas diretrizes do PMBOK, contemplando as fases de Planejamento, Identificação, Análise (qualitativa) e Planejamento de Respostas. Para garantir uma cobertura abrangente, a equipe utilizou ferramentas de mapeamento como a Estrutura Analítica de Riscos (EAR) e o Diagrama de Ishikawa. 

Devido à complexidade multidisciplinar do robô Zangão, os riscos foram categorizados em áreas críticas, como Integração, Tolerância a Falhas, Precisão, Desempenho, Gestão de Pessoas, Prazos, Recursos e Fornecedores. 

Abaixo estão destacados os **principais riscos críticos** (avaliados com alta probabilidade de ocorrência e/ou alto impacto) e as diretrizes primárias de contingência adotadas pela equipe:

* **Risco de atrasos da equipe nas entregas (Probabilidade: Alta | Impacto: Alto):** O cronograma será monitorado rigorosamente. Caso sejam detectados atrasos antes do fim do prazo, haverá um plano de realocação imediata de responsáveis pelas atividades críticas.
* **Alta taxa de amostragem dos sensores sobrecarregando o processamento (Probabilidade: Alta | Impacto: Alto):** Para mitigar gargalos de desempenho no microcontrolador, a equipe de software utilizará a linguagem Rust, otimizando a capacidade de lidar com múltiplos processamentos.
* **Falha na comunicação e participação desigual (Probabilidade: Alta | Impacto: Médio):** A mitigação foca em alinhamentos frequentes e replanejamento ágil. Casos de evasão ou falta de comprometimento resultarão em reprovação dos envolvidos e redistribuição das tarefas.
* **Superaquecimento e queima de componentes (Probabilidade: Média | Impacto: Alto):** Para prevenir falhas elétricas, serão realizados cálculos prévios de dimensionamento. O plano de contingência envolve a compra e substituição imediata dos componentes afetados.
* **Mudanças repentinas prejudiciais aos prazos (Probabilidade: Média | Impacto: Alto):** A equipe aceitará o risco inerente e realizará replanejamentos de escopo e cronograma caso essas mudanças ocorram.
* **Incompatibilidade ou falha de integração entre subsistemas (Probabilidade: Baixa | Impacto: Alto):** A prevenção envolve a escolha antecipada e cuidadosa da compatibilidade entre os componentes físicos e o software, validada por meio de testes práticos contínuos.

**Documentação Completa de Riscos:**
A matriz qualitativa completa de Probabilidade e Impacto — contendo todos os riscos menores, planos de mitigação e planos de prevenção de todas as categorias do EAR — está documentada e detalhada de forma independente no artefato oficial de [Gerenciamento de Riscos](gerenciamento-de-riscos.md) do projeto.

## 9. Aprovação Formal

### 9.1 Compromisso da Equipe
Ao aprovarem este documento, os responsáveis pela liderança do projeto firmam o compromisso com os prazos, divisão de atividades e alocação dos recursos necessários para a execução:

<font size="3"><p style="text-align: center">**Tabela 7 - Aprovação do Termo de Abertura de Projeto** </p></font>
| Papel | Nome | Aceite | Data |
| :--- | :--- | :--- | :--- |
| **Gestor do Projeto** | Rodrigo de Andrade Lima Orlandi |  Documento aceito | 14/09/2026 |
| **Gestor do Produto** | Laís Cecília Soares Paes | Documento aceito | 14/09/2026 |
| **Líder Técnico (Estrutura)** | Samuel Campos Rocha | Documento aceito | 14/09/2026 |
| **Líder Técnico (Eletrônica/Energia)** | Ian Lima | Documento aceito | 14/09/2026 |
| **Líder Técnico (Software)** | Davi Gonçalves Akegawa Pierre | Documento aceito | 14/09/2026 |

### 9.2 Homologação da Governança (Corpo Docente)
A validação externa deste Termo de Abertura ocorre mediante a avaliação e aceite formal da banca examinadora de PI2 durante a entrega e apresentação do **Ponto de Controle 1 (PC1)**:

* **Status:** ( ) Aprovado  ( ) Aprovado com Ressalvas  ( ) Reprovado
* **Banca Examinadora:** Professores orientadores de Engenharia Automotiva, Eletrônica, Energia, Aeroespacial e Software.
* **Data de Homologação:** Data da realização do PC1.

## 10. Bibliografia

PROJECT MANAGEMENT INSTITUTE. **A Guide to the Project Management Body of Knowledge (PMBOK® Guide)**. 8. ed. Newtown Square, PA: Project Management Institute, 2025.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 07/09/2026 | Criação do documento Termo de Abertura de Projeto, contendo os tópicos introdução, metodologia, aprovação formal e bibliografia preenchidos, e placeholders para os demais tópicos. | Brunna Louise Martins Rocha | Pedro Cabeceira |
| 1.1 | 09/09/2026 | Adição da seção de Requisitos e Limites de Escopo. | Brunna Louise Martins Rocha | Pedro Cabeceira |
| 1.2 | 10/09/2026 | Adição da seção de Identificação do Projeto e Equipe. | Pedro Cabeceira | Larissa Stéfane |
| 1.3 | 11/09/2026 | Adição da seção de Propósito e Justificativa de Negócio | Larissa Stéfane| Pedro Cabeceira |
| 1.4 | 14/09/2026 | Adição das seções de Principais Riscos e Diretrizes de Contingência, Orçamento Preliminar e Recursos e Marcos Críticos do Cronograma (Milestones). | Pedro Cabeceira | Brunna Louise Martins Rocha |
| 1.5 | 14/09/2026 | Corrige sensores na Tabela de Gastos Previstos. | Brunna Louise Martins Rocha |  |
| 1.6 | 14/09/2026 | Revisão do TAP e aceite do documento. | Samuel Campos Rocha | Brunna Louise Martins Rocha |
| 1.7 | 14/09/2026 | Revisão do TAP e aceite do documento. | Ian Lima da Costa | Brunna Louise Martins Rocha |
| 1.8 | 14/09/2026 | Realiza alterações solicitadas pela liderança: componentes e preços atualizados na Tabela de Gastos Previstos e correções textuais. | Brunna Louise Martins Rocha |  |
| 1.9 | 14/09/2026 | Revisão do TAP e aceite do documento. | Laís Soares | Brunna Louise Martins Rocha |
| 2.0 | 14/09/2026 | Aprovação do documento | [Davi Pierre](www.github.com/DaviPierre) | |
| 2.0 | 14/09/2026 | Aprovação do documento | [Rodrigo Orlandi](www.github.com/OrlandiRodrigo) | |