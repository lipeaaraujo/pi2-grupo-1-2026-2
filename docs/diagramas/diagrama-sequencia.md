# Diagrama de sequência

## Introdução

O diagrama de sequência é um artefato da UML (Unified Modeling Language) usado para representar a interação entre elementos de um sistema ao longo do tempo. Em vez de mostrar a estrutura estática das classes ou módulos, ele descreve a ordem em que mensagens são trocadas: quem chama quem, em que momento e com qual tipo de comunicação. Essa visão temporal é útil para documentar fluxos de uso, protocolos entre componentes e o comportamento esperado em cenários como inicialização, busca, ataque e reação à borda no robô de sumô.

No eixo horizontal aparecem os participantes da interação; no eixo vertical, o tempo avança de cima para baixo. Cada participante possui uma linha de vida, sobre a qual se sobrepõem os períodos em que ele está efetivamente processando uma mensagem. As setas entre as linhas de vida indicam o envio e, quando necessário, o retorno das chamadas.

Os principais componentes do diagrama são:

- **Participantes (atores e objetos):** elementos que colaboram na interação, como um operador, o microcontrolador, sensores ou motores. Cada um é representado por um retângulo no topo do diagrama, com o nome (e, em alguns casos, o tipo) do participante.

- **Linha de vida (*lifeline*):** linha tracejada vertical que parte do participante e indica a sua existência durante o cenário. Enquanto a linha está presente, aquele elemento pode enviar ou receber mensagens.


![Linha-de-vida](../assets/diagrama-sequencia/linha-de-vida.png){: .center}

/// caption | <
**Figura 1** — Linha de vida de um participante. 
///
/// caption
Fonte: elaborado pelos autores.
///


- **Barra de ativação (*activation bar* / *focus of control*):** retângulo sobre a linha de vida que marca o intervalo em que o participante está ocupado executando uma operação, por exemplo processando a leitura de um sensor ou acionando os motores.

- **Mensagem síncrona:** seta contínua com ponta preenchida. O emissor espera a conclusão da operação no receptor antes de continuar. É o padrão de uma chamada de função ou de um comando cujo resultado precisa ser conhecido.


![Mensagem sincrona](../assets/diagrama-sequencia/mensagem-sincrona.png){: .center}

/// caption | <
**Figura 2** — Mensagem síncrona. 
///
/// caption
Fonte: elaborado pelos autores.
///


- **Mensagem assíncrona:** seta contínua com ponta aberta. O emissor não bloqueia aguardando a resposta, o que modela eventos, interrupções ou sinais disparados sem espera imediata.


![Mensagem assíncrona](../assets/diagrama-sequencia/mensagem-assincrona.png){: .center}

/// caption | <
**Figura 3** — Mensagem assíncrona.
///
/// caption
Fonte: elaborado pelos autores.
///


- **Mensagem de retorno:** seta tracejada, em geral da direita para a esquerda, que devolve o resultado de uma chamada síncrona (por exemplo, a distância medida pelo sensor).


![Mensagem retorno](../assets/diagrama-sequencia/mensagem-retorno.png){: .center}

/// caption | <
**Figura 4** — Mensagem de retorno.
///
/// caption
Fonte: elaborado pelos autores.
///


- **Fragmentos combinados:** regiões retangulares que agrupam trechos da sequência sob uma condição. Os operadores mais comuns são `alt` (caminhos alternativos, como “oponente detectado / não detectado”), `opt` (trecho opcional), `loop` (repetição) e `par` (trechos em paralelo).

<style>
  .fragmentos-grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 1rem;
    align-items: center;
    margin: 1rem 0;
  }
  .fragmentos-grid figure {
    margin: 0;
  }
  .fragmentos-grid img {
    display: block;
    width: 100%;
    height: auto;
  }
  .fragmentos-grid figcaption {
    text-align: center;
    font-size: 0.9rem;
    margin-top: 0.5rem;
  }
</style>
<div class="fragmentos-grid">
<figure>
<figcaption><b>Figura 5</b> — Fragmento combinado <em>loop</em>. </figcaption>
<img src="../../assets/diagrama-sequencia/loop.png" alt="Fragmento loop">
<figcaption>Fonte: elaborado pelos autores.</figcaption>
</figure>
<figure>
<figcaption><b>Figura 6</b> — Fragmento combinado <em>alt</em>. </figcaption>
<img src="../../assets/diagrama-sequencia/alternative.png" alt="Fragmento alternative">
<figcaption>Fonte: elaborado pelos autores.</figcaption>
</figure>
</div>

Em conjunto, esses elementos permitem ler o diagrama como um conjunto de passos sequenciais do funcionamento do sistema, onde cada mensagem e cada fragmento descreve um passo da colaboração entre as partes do sistema.

## Metodologia

**Motivo da escolha:** O diagrama de sequência foi escolhido por tornar explícita a ordem das interações entre os componentes do robô — microcontrolador, sensores, motores e rampa — o que facilita validar o fluxo de controle antes da implementação e reduzir ambiguidades na programação embarcada.

**Objetivo:** Registrar o comportamento temporal do sistema em um único artefato consolidado, definindo participantes, mensagens e condições de decisão.

**Passos realizados:**

* Definição dos participantes e do fluxo de informações a partir das regras da competição e dos requisitos já elicitados.
* Elaboração independente de duas versões do diagrama, cada uma produzida por um integrante, para explorar recortes e ênfases distintas do mesmo cenário.
* Comparação das versões individuais, identificando convergências, omissões e trechos conflitantes (participantes, tipo de mensagem e fragmentos `alt` e `loop`).
* Consolidação de um diagrama final em sessão conjunta, unindo o que cada versão cobria melhor e alinhando a nomenclatura e a ordem das interações.
* Revisão do artefato final para garantir que o fluxo permaneça coerente com a lógica de combate e com as restrições de autonomia e segurança.

## Diagramas
**Rascunho Guilherme**

![Rascunho Gui](../assets/diagrama-sequencia/rascunho_gui.png){: .center}

/// caption | <
**Figura 7** — Rascunho do diagrama de sequência elaborado por Guilherme Silva.
///
/// caption
Fonte: elaborado pelos autores.
///

**Rascunho Julio**

![Rascunho Julio](../assets/diagrama-sequencia/rascunho_ju.png){: .center}

/// caption | <
**Figura 8** — Rascunho do diagrama de sequência elaborado por Julio Roberto.
///
/// caption
Fonte: elaborado pelos autores.
///

**Versão Final**

![Sequencia Final](../assets/diagrama-sequencia/sequencia_final.png){: .center}

/// caption | <
**Figura 9** — Diagrama de sequência — versão final.
///
/// caption
Fonte: elaborado pelos autores.
///

OBS: Todos os diagramas foram realizados utilizando o canva

## Bibliografia

> LUCIDCHART. **Tutorial de diagrama de sequência.**. Disponível em: <https://lucid.co/pt/diagrama/uml/tutorial-de-diagrama-de-sequencias>. Acesso em: 23 set. 2026.

> IBM. **Explore o diagrama de sequência UML.**. Disponível em: <https://developer.ibm.com/articles/the-sequence-diagram/>. Acesso em: 23 set. 2026.

## Histórico de versão

| Versão | Data | Descrição | Autor | Revisor | 
| --- | --- | --- | --- | --- |
|1.0| 05/09/2026 | Documento inicial com introdução e metodologia | [Guilherme Silva](https://gitlab.com/GuiDutra21) [Julio Roberto](https://gitlab.com/JulioR2022)| [Davi Pierre](https://github.com/DaviPierre) |
|1.1| 12/09/2026 | Adiciona rascunhos e versão final | [Guilherme Silva](https://gitlab.com/GuiDutra21) [Julio Roberto](https://gitlab.com/JulioR2022)| [Davi Pierre](https://github.com/DaviPierre) |
|1.2| 13/09/2026 | Ajusta imagens e tags | [Guilherme Silva](https://gitlab.com/GuiDutra21) [Julio Roberto](https://gitlab.com/JulioR2022)| [Davi Pierre](https://github.com/DaviPierre) |
|1.3| 14/09/2026 | ajusta imagem final | [Guilherme Silva](https://gitlab.com/GuiDutra21) [Julio Roberto](https://gitlab.com/JulioR2022)| [Davi Pierre](https://github.com/DaviPierre) |
| 1.4| 14/09/2026 | Padronização de legendas de figuras e tabelas | Laís Soares | [Davi Pierre](https://github.com/DaviPierre) |
| 1.5| 23/09/2026 | Adiciona bibliografia | [Guilherme Silva](https://gitlab.com/GuiDutra21) | Laís Soares