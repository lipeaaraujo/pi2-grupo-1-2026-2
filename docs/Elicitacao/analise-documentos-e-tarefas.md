# Análise de Documentos e Tarefas

## Metodologia usada

### Análise Documental
Foi usada na leitura do regulamento oficial e do fluxograma do projeto para extrair as regras e restrições obrigatórias. Foi por meio dela que se identificou os limites  do robô, como o peso máximo de 3 kg, o tamanho de 20 × 20 cm, o tempo de espera de 5 segundos (*start delay*), a sinalização por LEDs e as proibições de comunicação sem fio ou componentes que danifiquem a arena.

### Análise de Tarefas
Foi usada mapeando passo a passo a sequência de ações que o robô precisa executar do início ao fim de uma partida. Ao detalhar esse fluxo operacional (*ligar → aguardar 5 s → buscar oponente → atacar ou desviar da borda*),foi possivel ter uma ideia da estrutura da Máquina de Estados do software e os requisitos de tempo de resposta em tempo real.

### Brainstorm Solo

Foi o meu processo de observação das fotos do ambiente e antecipação de problemas práticos de engenharia. Essa reflexão me permitiu presumir os requisitos que não constavam diretamente no papel, como a necessidade de lidar com as imperfeições e grelhas do piso do tablado, a variação da luz solar nos sensores ópticos e a prevenção da lista preta no chão.

## Requisitos Elicitados

**Legenda das Tabelas 1 e 2:**

- ADTRFx: Requisitos funcionais elicitados pela Análise de Documento e Tarefas.
- ADTRNFx: Requisitos não funcionais elicitados pela Análise de Documento e Tarefas.

### Requisitos Funcionais (RF)

| Código | Nome | Descrição |
| :--- | :--- | :--- |
| **ADTRF01** | **Rotina do Temporizador de Partida (Start Delay)** | O robô deve integrar um temporizador de precisão no código que, ao receber o comando de início (botão físico/chave de partida), mantenha o robô absolutamente estático durante o intervalo estrito de 5 ± 0,2 segundos. |
| **ADTRF02** | **Rotina do Temporizador de Partida (Start Delay)** | Qualquer ativação de motor antes de 5 ± 0,2 segundos deve ser travada via firmware. |
| **ADTRF03** | **Sinalização do Estado do Combate** | O sistema deve controlar uma saída visual acionando um LED indicador vermelho visível durante a contagem regressiva de 5 s e alternar para um LED verde visível assim que o combate for efetivamente liberado. |
| **ADTRF04** | **Navegação 100% Autônoma** | O software deve tomar todas as decisões de navegação, busca, ataque e esquiva de forma independente. |
| **ADTRF05** | **Navegação 100% Autônoma** | O sistema não pode depender ou aceitar qualquer tipo de comunicação sem fio (Wi-Fi, Bluetooth, RF) ou por cabo durante a disputa. |
| **ADTRF06** | **Máquina de Estados e Tratamento de Exceções** | O código deve possuir uma máquina de estados bem definida (Ex: *Início*, *Espera*, *Busca*, *Ataque*, *Recuo da Borda/Parede*). |
| **ADTRF07** | **Máquina de Estados e Tratamento de Exceções** | O código deve conter rotinas de tratamento de falhas para evitar comportamentos indefinidos diante de leituras de sensores corrompidas ou ruídos. |
| **ADTRF08** | **Segurança contra Autoinicialização** | Caso ocorra queda de tensão, reinicialização acidental do microcontrolador ou restauração de energia, o robô deve entrar obrigatoriamente em estado de bloqueio e não poderá acionar os motores até que seja dado um novo comando manual de ativação. |
| **ADTRF09** | **Sistemas de Expansão Mecânica** | Caso a equipe adote mecanismos que se desdobram ou expandem para aumentar o campo de ataque após a largada, eles devem ser acionados mecanicamente ou eletricamente apenas após os 5 s iniciais e não podem se soltar da estrutura principal. |
| **ADTRF10** | **Detecção da Fita Preta e Prevenção de Colisão em Paredes** | O robô deve ler o contraste do piso para reconhecer os limites do quadrado, que seria de cor preta, que acarretaria em derrota. |
| **ADTRF11** | **Desligamento Geral de Emergência** | A arquitetura elétrica deve contar com um *kill switch* (chave mecânica de segurança) de acionamento direto, desprovido de dependência de software, posicionado de forma visível e acessível no exterior do chassi para corte total da energia. |
| **ADTRF12** | **Contagem Regressiva de Precisão** | O programa deve implementar uma rotina de *delay* ou temporizador acurado via *timers* do microcontrolador que conte exatamente 5 ± 0,2 segundos após o acionamento do botão de partida. |
| **ADTRF13** | **Bloqueio Físico durante a Espera** | Durante a contagem de 5 s, o código deve manter as saídas dos motores (PWM e pinos de direção) desativadas para impedir qualquer deslocamento prematuro que cause penalidade. |
| **ADTRF14** | **Troca de Sinais Visuais** | O software deve chavear o pino de saída do LED indicador para vermelho alto (`HIGH`) no início dos 5 s e alternar para verde alto (`HIGH`) e vermelho baixo (`LOW`) imediatamente ao término da contagem. |
| **ADTRF15** | **Estruturação em Máquina de Estados** | O código deve ser estruturado utilizando uma máquina de estados finitos (*Finite State Machine*) com os seguintes estados principais bem definidos:<br>• `ESTADO_START_DELAY`: Executa a rotina de espera de 5 s.<br>• `ESTADO_BUSCA`: Controla a movimentação de varredura no círculo para localizar o oponente via sensores.<br>• `ESTADO_ATAQUE`: Aplica aceleração máxima aos motores na direção detectada do adversário.<br>• `ESTADO_EVITAR_PAREDE`: Sobrescreve a ordem de ataque e executa uma manobra evasiva (recuo e rotação) ao detectar a fita preta do círculo ou proximidade da parede do anfiteatro. |
| **ADTRF16** | **Tratamento de Exceções e Filtragem** | O código deve implementar algoritmos de filtragem de sinal (como média móvel ou *debounce*) para leituras de sensores, evitando falsos positivos causados pelas imperfeições do piso ou ruídos de iluminação do anfiteatro. |
| **ADTRF17** | **Trava de Segurança pós-Reset** | O programa deve inicializar o microcontrolador em um estado de bloqueio padrão (`ESTADO_STANDBY`) de modo que uma reinicialização não desejada (devido a quedas de tensão) exija novo acionamento do botão para reiniciar. |
| **ADTRF18** | **Controle de Trajetória e Correção** | O software deve incluir uma rotina de controle nos motores (como um controlador PID simples) para corrigir desvios no alinhamento e garantir movimentação retilínea, evitando colisões contra as paredes laterais da arena. |
| **ADTRF19** | **Acionamento de Atuadores Opcionais** | Caso sejam utilizados sistemas de sucção por bomba de vácuo, o código deve prever o acionamento sincronizado desses atuadores junto com o estado de combate ou de ataque. |
/// caption | <
Tabela 1 — Requisitos funcionais
---

### Requisitos Não Funcionais (RNF)

| Código | Nome | Descrição |
| :--- | :--- | :--- |
| **ADTRNF01** | **Massa Total Limite** | A massa total do robô, incluindo baterias, estruturas, fluidos e componentes, não pode exceder 3 kg antes da partida. |
| **ADTRNF02** | **Tolerância de Desprendimento de Peças** | A integridade construtiva deve garantir que, durante colisões e empurrões bruscos, a soma do peso de componentes involuntariamente soltos na arena não ultrapasse 10 g para evitar penalização instantânea. |
| **ADTRNF03** | **Eliminação de Pontos de Falha Soltos (Sem Protoboard)** | É terminantemente proibida a utilização de matrizes de contato (*protoboards*), fiações expostas sem amarração ou conexões puramente de encaixe sem trava. |
| **ADTRNF04** | **Robustez das Conexões** | Todos os condutores de energia e sinal devem ser soldados, devidamente isolados com termorretrátil, conectorizados por meio de conectores padrão industrial (como XT60, JST, bornes parafusados) ou embarcados em Placas de Circuito Impresso (PCB) fixadas rigidamente ao chassi. |
| **ADTRNF05** | **Autonomia da Fonte de Alimentação** | O dimensionamento das baterias deve assegurar a operação contínua do robô por no mínimo 5 minutos operando sob carga máxima (com motores e atuadores em travamento nominal). |
| **ADTRNF06** | **Rigidez e Tolerância a Impactos** | A estrutura (chassi e proteções) deve absorver impactos severos contra o oponente sem sofrer deformações permanentes que alterem o alinhamento das rodas, travem a altura livre do solo ou inviabilizem a entrada no envelope de 20 × 20 cm. |
| **ADTRNF07** | **Alinhamento e Precisão de Trajetória** | A montagem mecânica dos eixos de tração deve ser alinhada com tolerância precisa para evitar desvios involuntários em linha reta que levem o robô diretamente às paredes da arena. |
| **ADTRNF08** | **Superfície do Local de Combate** | O projeto das rodas e materiais da banda de rodagem deve levar em conta o piso real da "piscina" do anfiteatro (concreto pintado, irregular, com canaletas e grelhas de escoamento visíveis), garantindo atrito suficiente sem prender em imperfeições do solo. |
| **ADTRNF09** | **Não Agressividade ao Ambiente** | Nenhuma peça, lâmina, garra ou componente do robô pode causar perfurações, riscos profundos ou danos à pintura e estrutura do anfiteatro. |
| **ADTRNF10** | **Vedação de Dispositivos e Armas Proibidas** | É estritamente vedado o uso de substâncias químicas, pós, sprays, chamas, armas de impacto (martelos, tambores rotativos) ou emissores de luz focada (como LEDs IR potentes) que visem inutilizar a eletrônica do oponente. |
| **ADTRNF11** | **Engenharia Concorrente (Fluxograma)** | O desenvolvimento deve obrigatoriamente seguir a metodologia em 3 fases descrita no fluxograma, garantindo que o congelamento do CAD ocorra em conjunto pelos líderes de Integração, Análise Estrutural, Dinâmica e Fabricação. |
| **ADTRNF12** | **Documentação Técnica Obrigatória** | A equipe deve fornecer a documentação contendo o código-fonte sob controle de versão, os diagramas funcionais do circuito elétrico e relatórios de testes práticos comprovando a leitura correta do sensor de borda, o *start delay* de 5 s e o comportamento seguro do sistema. |
| **ADTRNF13** | **Tempo de Resposta em Real-Time** | O loop principal do firmware deve rodar com taxa de atualização suficiente para ler os sensores de borda e atuar nos motores em milissegundos, evitando que o robô ultrapasse a linha do limite ou colida contra a parede. |
| **ADTRNF14** | **Arquitetura Não Bloqueante** | A lógica de leitura de sensores e alteração dos estados do robô não deve utilizar funções de *delay* travantes durante o combate, permitindo interrupções imediatas ao detectar a borda da arena. |
| **ADTRNF15** | **Controle de Versão (Git)** | O código-fonte deve ser gerenciado por meio de controle de versão em repositório (ex: GitHub/GitLab), com *commits* organizados que permitam rastrear a evolução das estratégias de combate. |
| **ADTRNF16** | **Documentação das Instruções de Compilação** | A equipe precisa fornecer um manual passo a passo indicando as bibliotecas, compiladores, versões da IDE e procedimentos necessários para gravar o código no microcontrolador. |
| **ADTRNF17** | **Validação de Testes Automatizados/Embarcados** | Devem ser entregues evidências e registros do código comprovando os testes de temporização de 5 s, comportamento diante de leituras inválidas de sensores e rotinas de prevenção de colisões. |
| **ADTRNF18** | **Envelope Dimensional de Largada** | A estrutura física do robô deve ser projetada para que, no momento do *setup* inicial, ele caiba completamente dentro de uma caixa ou gabarito de 20 × 20 cm (largura e comprimento), sem restrição de limite máximo para a altura. |
| **ADTRNF19** | **Proteção Físico-Mecânica para Inspeção** | O chassi deve ser dotado de proteções sacáveis cobrindo rampas afiadas, quinas e pontas que só poderão ser removidas pelos operadores na arena após a permissão formal do juiz. |
| **ADTRNF20** | **Proteções contra Sobrecorrente e Sobreaquecimento** | O circuito de potência deve conter fusíveis dimensionados para o pico de corrente travada dos motores e ter isolamento térmico/mecânico na célula das baterias contra impactos diretos ou curtos-circuitos. |
| **ADTRNF21** | **Acionamento de Módulos de Força Normal** | O robô pode acionar sistemas de otimização de aderência ao piso, como turbinas para efeito solo (vácuo) ou conjuntos magnéticos de neodímio, desde que operem integrados à alimentação elétrica do robô. |

---

## Bibliografia

Documentos disponibilizados pelos professores, que estão no google drive;https://drive.google.com/drive/folders/1rPVBklZ1cf7aNFVxhtYRXkNeKfQeWwCU


---

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 27/08/2026 | Realização inicial dos Requisitos | [André João](https://gitlab.com/andrezinhojoao3) | [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) |
| 0.2 | 01/09/2026 | Ajustes, e adição do método usado | [André João](https://gitlab.com/andrezinhojoao3) | [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) |
| 0.3 | 02/09/2026 | Normalização das tabelas, dos códigos e das unidades de medida | [Felipe Amorim](https://gitlab.com/lipeaaraujo) |  |
| 0.4 | 02/09/2026 | Correções nos requisitos e na estrutura | [Maria Barbosa](https://gitlab.com/m4dud01) |  |
