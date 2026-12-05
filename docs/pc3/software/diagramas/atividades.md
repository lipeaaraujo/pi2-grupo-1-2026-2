# Diagrama de Atividades (PC3)

## Introdução

Este documento apresenta o diagrama de atividades do firmware do robô de sumô: do boot até o laço de controle da luta, com raias por task do FreeRTOS. Atualiza o diagrama do PC2 conforme `application.c`, `control_task.c`, `boundary_task.c` e `distance_task.c`.

## Metodologia

Foi usado um fluxograma com uma raia por task (`app_main`, `boundary_task`, `distance_task`, `control_task`), gerado a partir de Mermaid. As atividades seguem o código atual. As setas pontilhadas são os eventos trocados entre tasks. A lógica interna de `strategy_step` está detalhada no [Diagrama de Decisão](decisao.md) e os estados no [Diagrama de Estados](estados.md).

## Diagrama

![Diagrama de atividades do firmware](../../../assets/pc3/diagramas/atividades-luta.png){: .center}
/// caption | <
**Figura 1** — Diagrama de atividades do fluxo completo da luta.
///
/// caption
Fonte: elaborado pelos autores.
///

Notas: `boundary_task` lê os 4 sensores de borda a cada 10 ms. Os eventos são publicados por fila que sobrescreve. A telemetria e o painel Wi-Fi rodam no core 0, e a falha deles não impede a luta.

## Requisitos Elicitados Atendidos

| Código | Descrição do Requisito Atendido no Diagrama | Ação no Fluxograma | Situação frente ao PC2 |
| :---: | :--- | :--- | :--- |
| **RF01** | Sensores ópticos detectam a linha branca. | `boundary_task` lê os sensores de borda | Mantido |
| **RF02** | Frenagem ativa ao detectar a linha. | FUGA em `strategy_step` | Mantido |
| **RF04** | Inverter a rotação ao ler a borda. | FUGA em `strategy_step` | Mantido |
| **RF15** | Avançar contra o inimigo identificado. | ATAQUE em `strategy_step` | Mantido |
| **RF19** | Paralisar o sistema por 5 s. | Espera 5 s | Mantido |
| **RF20** | Iniciar a contagem após ativação manual. | Motores ligados pelo painel | **Alterado:** antes, botão de largada |
| **RF30** | LED vermelho contínuo na espera. | LED vermelho aceso | Mantido |
| **RF32** | Apagar o vermelho e acender o verde. | Apaga LED vermelho, acende verde | Mantido |
| **RF41** | Chave de segurança para corte total. | Motores desligados pelo painel e `motor_stop` | **Alterado:** corte por software; a chave física é hardware |
| **RF47** | Interromper a corrente dos motores. | `motor_stop` (watchdog e painel) | **Alterado:** corte por software |
| **RF65** | Motores travados antes de 5 s. | Motores parados até o fim da espera | Mantido |
| **RF52** | Aferir tensão da bateria. | Não representado: fora do fluxo da luta | Fora do escopo desta versão |
| **RNF03** | Memória RAM livre mínima. | Não representado | Fora do escopo desta versão |
/// caption | <
**Tabela 1** — Requisitos atendidos pelo diagrama de atividades
///
/// caption
Fonte: elaborado pelos autores.
///

## Bibliografia

> IBM. **UML activity diagrams**. Disponível em: https://www.ibm.com/docs/en/rsas/7.5.0?topic=diagrams-activity.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| :---: | :---: | :--- | :--- | :--- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
