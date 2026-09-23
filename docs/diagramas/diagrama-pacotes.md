# Diagrama de Pacotes

## Introdução

O diagrama de pacotes é um diagrama estrutural da UML utilizado para representar a organização de um sistema em agrupamentos lógicos e as dependências existentes entre eles. Cada pacote reúne elementos relacionados por uma responsabilidade comum, oferecendo uma visão de alto nível da arquitetura sem detalhar a implementação interna de cada módulo.

No contexto do robô de sumô, o diagrama apresenta a organização lógica do software embarcado e evidencia como as funções de inicialização, controle, percepção, decisão, atuação, segurança e acesso ao hardware estão separadas. As setas tracejadas representam dependências: o pacote localizado na origem da seta utiliza recursos disponibilizados pelo pacote apontado.

Essa organização favorece a modularidade do projeto, reduz o acoplamento entre responsabilidades distintas e facilita a implementação, os testes e a manutenção do software.

## Objetivo

O objetivo do diagrama é definir uma visão arquitetural inicial do software embarcado do robô. A separação em pacotes permite que cada subsistema evolua de forma mais independente e estabelece limites claros entre a lógica de alto nível e os detalhes específicos do hardware.

Além de orientar a futura organização do código-fonte, o modelo busca facilitar a distribuição das atividades de desenvolvimento, a localização das responsabilidades e a identificação dos impactos causados por alterações em um módulo.

## Metodologia

A modelagem foi organizada a partir das principais responsabilidades identificadas para o funcionamento do robô. Primeiramente, o ciclo de operação foi dividido em percepção do ambiente, tomada de decisão e atuação. Em seguida, foram acrescentadas as responsabilidades transversais necessárias para coordenar e sustentar esse ciclo, como temporização, segurança, configuração e acesso ao hardware.

As etapas adotadas foram:

1. identificação das responsabilidades principais do software embarcado;
2. agrupamento de responsabilidades relacionadas em pacotes coesos;
3. decomposição dos pacotes em elementos internos representativos;
4. definição das dependências necessárias para o fluxo de execução; e
5. separação entre regras de comportamento, infraestrutura de hardware e testes.

O resultado foi representado conforme a notação de pacotes da UML. Como o software ainda está em definição, o diagrama deve ser entendido como uma proposta arquitetural inicial, sujeita a refinamentos durante a implementação e a validação dos componentes eletrônicos.

## Diagrama


![Diagrama de pacotes do software do robô de sumô](../assets/diagrama-pacotes.jpeg){: .center}
/// caption | <
**Figura 1** — Diagrama de pacotes do software do robô de sumô.
///
/// caption
Fonte: elaborado pelos autores.
///


## Descrição dos pacotes

Para facilitar a leitura, os pacotes podem ser compreendidos em cinco grupos: coordenação (`main` e `core`), domínio do robô (`sensors`, `strategy` e `actuators`), proteção (`safety`), infraestrutura (`drivers`, `hal` e `config`) e qualidade (`tests`).

| Pacote | Elementos principais | Responsabilidade |
| --- | --- | --- |
| `main` | Ponto de entrada | Inicializar o sistema e coordenar a execução dos demais módulos. |
| `core` | `state_machine`, `timing` | Manter a máquina de estados e controlar a temporização geral do robô. |
| `sensors` | `edge_sensor`, `opponent_sensor` | Obter e tratar as leituras usadas para detectar a borda do dojô e o oponente. |
| `strategy` | `search`, `attack`, `avoid_edge` | Decidir o comportamento do robô conforme seu estado e os dados recebidos dos sensores. |
| `actuators` | `motors`, `leds` | Converter decisões do sistema em comandos para motores e indicadores luminosos. |
| `safety` | `watchdog`, `arming` | Supervisionar o funcionamento do robô e controlar seu acionamento seguro. |
| `drivers` | `gpio`, `pwm`, `adc`, `timer` | Disponibilizar interfaces de baixo nível para os periféricos do microcontrolador. |
| `hal` | Camada de abstração de hardware | Isolar os detalhes da plataforma física e oferecer uma interface uniforme aos módulos de software. |
| `config` | Configurações do sistema | Centralizar parâmetros de funcionamento e definições usadas pelos demais pacotes. |
| `tests` | Testes do software | Reunir os testes responsáveis por verificar isoladamente os comportamentos e as integrações do sistema. |
/// caption | <
**Tabela 1** — Descrição dos pacotes
///
/// caption
Fonte: elaborado pelos autores
///

## Relações entre os pacotes

### Coordenação do sistema

O fluxo principal parte de `main`, responsável pela inicialização e pelo acionamento da aplicação. Esse pacote depende de `core`, que concentra a coordenação temporal e a máquina de estados do robô. A partir do estado atual, `core` organiza a interação entre percepção, estratégia, atuação e mecanismos de segurança.

### Percepção, decisão e atuação

Os dados coletados por `sensors` são utilizados por `strategy` para selecionar ações como procurar o adversário, atacar ou evitar a borda. As decisões são encaminhadas a `actuators`, enquanto `safety` acompanha a operação para impedir ou interromper ações inseguras.

Essa separação acompanha o ciclo fundamental do robô: perceber o ambiente, decidir o comportamento mais adequado e executar a ação. Assim, uma mudança em uma estratégia de combate pode ser realizada sem exigir alterações diretas na leitura dos sensores ou no controle elétrico dos motores.

### Infraestrutura e segurança

Os módulos que interagem com os componentes eletrônicos utilizam `drivers`, que reúne recursos como GPIO, PWM, conversão analógico-digital e temporizadores. A camada `hal` abstrai particularidades do hardware e reduz a propagação de detalhes do microcontrolador para os pacotes de mais alto nível. O pacote `config`, por sua vez, concentra parâmetros e definições compartilhadas pelo sistema.

O pacote `safety` possui responsabilidade transversal. Seus elementos `watchdog` e `arming` supervisionam a execução e condicionam o acionamento seguro do robô, complementando o controle funcional realizado pelos demais pacotes.

### Testes

O pacote `tests` permanece separado da aplicação principal. Essa decisão evita que código destinado à verificação seja incorporado ao software embarcado de produção e permite testar isoladamente os pacotes, bem como suas integrações.

## Análise crítica das decisões

A arquitetura proposta busca equilibrar simplicidade e separação de responsabilidades. O pacote `core` oferece um ponto central de coordenação, o que facilita o entendimento do fluxo de execução, mas exige atenção durante a implementação para que ele não passe a concentrar regras pertencentes a sensores, estratégias ou atuadores.

A separação entre `strategy` e `drivers` é especialmente importante: as decisões de combate devem depender do significado das informações e ações, e não dos detalhes elétricos utilizados para produzi-las. Da mesma forma, `hal` e `drivers` formam uma fronteira arquitetural que pode reduzir o impacto de uma futura troca de microcontrolador ou periférico.

Os pacotes `safety` e `config` tratam de interesses utilizados em diferentes partes do sistema. Por esse motivo, suas dependências devem ser controladas para evitar acoplamento excessivo. O pacote `tests`, embora apareça isolado no diagrama, deverá exercer dependências sobre os módulos testados quando os casos de teste forem definidos.

O diagrama representa a arquitetura pretendida, e não necessariamente a estrutura final do código. Durante o desenvolvimento, as dependências deverão ser revisadas para confirmar que seguem uma direção clara e que não foram criados ciclos desnecessários entre pacotes.

## Conclusão

O diagrama de pacotes fornece uma visão sistêmica da organização planejada para o software do robô de sumô. A divisão entre coordenação, sensores, estratégia, atuadores, segurança e infraestrutura explicita as responsabilidades de cada parte e estabelece uma base para a implementação modular.

A modelagem também evidencia o caminho percorrido pelas informações: os sensores representam o ambiente, a estratégia escolhe o comportamento, os atuadores executam a decisão e os mecanismos de segurança supervisionam todo o processo. Com a evolução do projeto, este artefato deverá ser atualizado para permanecer consistente com o código-fonte e com as decisões de hardware efetivamente adotadas.

## Bibliografia

> OBJECT MANAGEMENT GROUP. *OMG Unified Modeling Language (OMG UML), Version 2.5.1*. 2017. Disponível em: <https://www.omg.org/spec/UML/2.5.1/>. Acesso em:  set. 2026.

> IBM. *Package diagrams*. Disponível em: <https://www.ibm.com/docs/en/dma?topic=diagrams-packages>. Acesso em: 31 set. 2026.


## Histórico de versões

|Versão | Data  | Descrição | Autor | Revisor |
| --- | --- | --- | --- | --- |
| 1.0 |02/09/2026 | Criação da documentação do diagrama de pacotes | [Igor Justino](https://gitlab.com/IgorJustino) | [Davi Pierre](https://github.com/DaviPierre) |
| 1.1 |02/09/2026 | Ampliação da metodologia, análise arquitetural, conclusão e referências | [Igor Justino](https://gitlab.com/IgorJustino) | [Davi Pierre](https://github.com/DaviPierre) |
| 1.2| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares | [Davi Pierre](https://github.com/DaviPierre) |
