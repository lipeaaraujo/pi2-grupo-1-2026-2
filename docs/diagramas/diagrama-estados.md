# Diagrama de Máquina de Estados

## Introdução

O Diagrama de Máquina de Estados é uma técnica de modelagem comportamental que representa os diferentes estados em que um sistema pode estar e as transições entre esses estados em resposta a eventos (internos ou externos). Diferente do fluxo de dados, ele foca no **comportamento dinâmico e temporal** do sistema.

Para o robô de sumô, este diagrama mapeia a lógica de controle principal, detalhando como o robô reage às regras da competição (como o tempo de espera) e aos estímulos dos sensores durante o combate.

## Metodologia

**Motivo da escolha:** O diagrama de estados foi escolhido por ilustrar de forma clara e direta a lógica reativa do robô, facilitando a programação do microcontrolador (ex: implementação via *switch-case* ou RTOS) e prevenindo comportamentos imprevistos.

**Objetivo:** Organizar visualmente a máquina de estados finitos (FSM) do robô, definindo gatilhos exatos para mudanças de comportamento.

**Passos realizados:**

*   Mapeamento do estado inicial de segurança (espera obrigatória).
*   Definição do superestado de "Combate" e seus subestados operacionais (Busca, Ataque, Recuo).
*   Mapeamento de exceções e falhas (Queda de energia, Sistema travado).
*   Estabelecimento das transições baseadas em leituras de sensores e eventos do sistema.

## Diagrama

O diagrama abaixo representa a máquina de estados finitos que governa a lógica de movimentação e segurança do robô de sumô.

![Diagrama de Máquina de Estados](../assets/diagramaEstados.png){: .center}
/// caption | <
**Figura 1** — Diagrama de Máquina de Estados.
///
/// caption
Fonte: elaborado pelos autores.
///

## Requisitos Elicitados Atendidos

Os estados e transições modelados no diagrama derivam diretamente dos requisitos priorizados (Must e Should) na etapa de elicitação. A tabela a seguir estabelece a rastreabilidade entre o comportamento visualizado no diagrama e os requisitos funcionais (RF) e não funcionais (RNF) do projeto.


| Estado / Transição | Descrição do Comportamento | Rastreabilidade |
| :--- | :--- | :--- |
| **Largada Manual** | O robô permanece inativo até o acionamento via botão de largada manual. | RF20 |
| **Estado de Espera / Ligar LED Vermelho** | O sistema paralisa as ações motoras por exatos 5 segundos, acionando um LED vermelho contínuo. | RF19, RF30 |
| **Preparação / Ligar LED Verde** | Concluído o tempo de espera, o robô apaga o LED vermelho, acende o LED verde e aciona a movimenta-se  para trás para descer a rampa. | RF21, RF26, RF32, |
| **Busca** | Estado padrão de locomoção dentro do modo de combate para rastrear e localizar o inimigo. | RF10, RF12, RF14, RF33 |
| **Busca em Polígono** | Estado em que o robô realiza um avanço para uma nova área de busca | RF58, RF59 |
| **Ataque** | Ocorre ao encontrar o oponente. O robô avança em direção ao inimigo. | RF15, RF24, RF33 |
| **Fuga** | Reação de emergência ao detectar a linha branca ou perceber que está sendo empurrado. Aciona frenagem ativa e evasão. | RF01, RF02, RF04, RF07, RF17, RF23, RF33, RNF22 |
| **Recuo** | Reposicionamento tático acionado durante o ataque caso o robô identifique o oponente e a linha da borda na mesma direção. | RF18, RF28, RF33 |
/// caption | <
**Tabela 1** — rastreabilidade dos estados e transições
///
/// caption
Fonte: elaborado pelos autores a partir do diagrama e da priorização MoSCoW.
///

## Bibliografia

> LUCIDCHART. **O que é um fluxograma? Símbolos, tipos e modelos prontos**. Disponível em: [https://www.lucidchart.com/pages/pt/o-que-e-um-fluxograma](https://www.lucidchart.com/pages/pt/o-que-e-um-fluxograma).

> uml-diagrams. **State Machine Diagrams**. Disponível em: [State Machine Diagrams](https://www-uml--diagrams-org.translate.goog/state-machine-diagrams.html?_x_tr_sl=en&_x_tr_tl=pt&_x_tr_hl=pt&_x_tr_pto=tc)

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- | --- | 
| 1.0 | ?? | Criação do documento | Pedro | [DaviPierre](https://github.com/DaviPierre)|
| 1.1 | 07/09/2026 | Hotfix do diagrama de estados e atualização do documento de acordo e criação da tabela de versões | [DaviPierre](https://github.com/DaviPierre) | Laís Soares|  
| 1.2 | 11/09/2026 | Adição de um novo estado baseado nos requisitos RF58 e RF59 | [DaviPierre](https://github.com/DaviPierre) | Lais Soares |  
| 1.3| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares| [Davi Pierre](https://github.com/DaviPierre) |
| 1.4 | 23/09/2026 | Criação da Bibliografia | [Davi Pierre](https://github.com/DaviPierre) | Laís Soares|
