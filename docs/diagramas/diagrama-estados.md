> ⚠️ **Documento temporário. Passível de mudanças no decorrer da decisão de componentes e decisões do projeto**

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

<center>

![Diagrama de Máquina de Estados](../assets/diagramaEstados.png)

Figura 1: Diagrama de Máquina de Estados. Fonte: elaborado pelos autores.

</center>
