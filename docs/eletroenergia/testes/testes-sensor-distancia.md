## Testes das funções

### Primeira sessão

Foram realizados em 09/08/2026 testes com as funções do driver e da abstração. O teste consistiu em compilar o programa, executa-lo com um sensor de distância conectado e apurar os logs para calibrar os parâmetros de *macro timing* e *inter measurement period*, atributos que o driver pede, mas que são ocultos na abstração. Os resultados apresentaram uma calibragem suficiente e ainda revelaram alguns detalhes de implementação que foram posteriormente inclusos no código, como o status.

Foram testados:

- Leitura de distância no modo curto 
    - Objetos próximos
    - Objetos dentro do escopo
    - Objetos além do escopo
- Leitura de distância no modo médio
    - Objetos próximos
    - Objetos dentro do escopo
    - Objetos além do escopo
- Leituar de distância no modo longo
    - Objetos próximos
    - Objetos dentro do escopo
    - Objetos além do escopo

Logo abaixo é possível visualizar trechos do teste:

![Imagem do sensor com a régua](../../assets/sensor-prototipo.jpeg){: .center}

/// caption
**Figura 1** — Setup de testes de distância.
///

/// caption
Fonte: Maria Barbosa e Raphael Mendes.
///

<iframe 
  width="560" 
  height="315" 
  src="https://www.youtube.com/embed/Fw9Tx78Fzpg?" 
  title="YouTube video player" 
  frameborder="0" 
  allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" 
  allowfullscreen>
</iframe>

Este vídeo mostra os resultados do sensor em mm com delay proposital para conseguirmos visualizar melhor as distâncias e os cálculos.


Entre os resultados:

- Modo curto: vai até 1.3m com dificuldade, ficando no 1.25m.
- Modo médio: foi até 1.8m. Nos contentamos com isso, não tentamos calibrar além disso.
- Modo longo: foi mais do que 2.2m, o que já é bom o suficiente por nós (maior do que a arena). Não testamos além, porque não havia espaço.
- Todos os modos têm dificuldade de capturar dados abaixo de 4cm, como documentado no datasheet.
- A partir de 1.3m, os modos médio e longo retornam status 4, o que é válido em certas condições, mas menos milimetricamente preciso.

Todos os resultados foram incorporados a implementação da abstração. 

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 18/10/2026 | estrutura + conteudo  | [Maria Barbosa](https://gitlab.com/m4dud01) e [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva) | [Felipe Amorim](https://gitlab.com/lipeaaraujo)  | 
| 0.2 | 19/10/2026 | Correção de Vídeo e imagens  | [Rodrigo Orlandi](https://gitlab.com/orlandirodrigo) | [Maria Barbosa](https://gitlab.com/m4dud01) e [Raphael Mendes](https://gitlab.com/raphaelmendesdasilva)   | 