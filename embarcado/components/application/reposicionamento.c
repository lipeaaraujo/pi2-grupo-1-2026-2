#include "reposicionamento.h"
#include <stddef.h>

/*
  Um passo da lógica de reposicionamento.
  Os índices dos sensores de distância vêm do contrato da estratégia:
  0 = esquerda, 1 = frente e 2 = direita.
 */
bool reposicionamento_atualizar(reposicionamento_t *estado,
    const events_boundary_data_t *borda,
    const events_distance_data_t *distancia, uint32_t agora_ms,
    int *motor_esquerdo, int *motor_direito)
{
    // Sem ponteiros para receber os comandos, a função não pode mover o robô.
    if (!motor_esquerdo || !motor_direito) {
        // Também neutraliza uma saída parcialmente válida.
        if (motor_esquerdo) *motor_esquerdo = 0;
        if (motor_direito) *motor_direito = 0;
        return true;
    }

    // Começa cada ciclo parado; só aplica giro depois de validar as leituras.
    *motor_esquerdo = 0;
    *motor_direito = 0;

    // Sem memória de estado não há como contar amostras nem limitar o giro.
    if (!estado) return true;

    /*
      Falta de dados não é o mesmo que caminho livre. Exigir as duas estruturas
      antes de tentar acessar horários ou vetores de leituras.
     */
    bool seguro = borda && distancia;
    if (seguro) {
        // Descarta leituras antigas usando subtração sem sinal, segura no rollover. 
        seguro = agora_ms - borda->timestamp_ms <= REPOSICIONAMENTO_IDADE_MS
            && agora_ms - distancia->timestamp_ms <= REPOSICIONAMENTO_IDADE_MS;

        // Uma borda inválida ou detectada torna a movimentação insegura. 
        for (int indice = 0; indice < EVENTS_BOUNDARY_SENSOR_COUNT; ++indice)
            seguro = seguro && borda->valid[indice] && !borda->on_boundary[indice];

        // O reposicionamento só usa posição se todos os ToF estiverem válidos.
        for (int indice = 0; indice < EVENTS_DISTANCE_SENSOR_COUNT; ++indice)
            seguro = seguro && distancia->valid[indice];
    }
    if (!seguro) {
        // Apaga confirmações e timers para não retomar usando histórico inválido.
        *estado = (reposicionamento_t){0};
        // true com os comandos zerados: assume o controle e mantém o robô parado. 
        return true;
    }

    // Copia as três distâncias para nomes que indicam a posição dos ToF. 
    uint16_t esquerda = distancia->distance_mm[0];
    uint16_t frente = distancia->distance_mm[1];
    uint16_t direita = distancia->distance_mm[2];

    /*
     * Se o alvo já está na frente ou deixou de estar perto dos dois lados,
     * encerra a manobra e libera a estratégia seguinte.
     * Aqui "próximo" é um limite de distância confirmado; o código NÃO calcula
     * velocidade de aproximação comparando distâncias ao longo do tempo.
     */
    if (frente <= REPOSICIONAMENTO_PERTO_MM ||
        (esquerda > REPOSICIONAMENTO_LIBERAR_MM &&
         direita > REPOSICIONAMENTO_LIBERAR_MM)) {
        // Zera lado, timer e filtro para começar limpo na próxima ocorrência.
        *estado = (reposicionamento_t){0};
        // false libera o próximo comportamento da máquina de estratégias.
        return false;
    }

    // Depois de um timeout, não começar outro giro sem antes liberar o bloqueio.
    if (estado->bloqueado) return true;

    // Evita um giro contínuo caso o sensor continue apontando o mesmo lado. 
    if (estado->lado && agora_ms - estado->inicio_ms >= REPOSICIONAMENTO_MAXIMO_MS) {
        // Interrompe o comando de giro. As saídas já estão zeradas. 
        estado->lado = 0;
        estado->bloqueado = true;
        // Continua sendo responsável pelo passo, mas não envia rotação. 
        return true;
    }

    // Identifica para qual lado virar apenas se ainda não estiver girando. 
    if (!estado->lado) {
        // Zero significa que nenhum sensor lateral confirmou proximidade ainda. 
        int candidato = 0;

        // Se ambos estiverem perto, escolhe o lado com menor distância. 
        if (esquerda <= REPOSICIONAMENTO_PERTO_MM && esquerda <= direita)
            candidato = -1;
        else if (direita <= REPOSICIONAMENTO_PERTO_MM)
            candidato = 1;

        /*
         * A fila de distância pode devolver a mesma leitura em vários ciclos.
         * Só contar a amostra se o sensor publicou um timestamp diferente.
         */
        if (!estado->possui_amostra ||
            distancia->timestamp_ms != estado->ultima_amostra_ms) {
            // Guarda a amostra atual para não contá-la novamente.
            estado->possui_amostra = true;
            estado->ultima_amostra_ms = distancia->timestamp_ms;

            // Incrementa amostras iguais consecutivas; lado diferente reinicia.
            estado->confirmacoes = candidato && candidato == estado->candidato
                ? estado->confirmacoes + 1 : (candidato ? 1U : 0U);

            // Salva o lado desta leitura para comparar com a próxima.
            estado->candidato = candidato;
        }

        // Uma leitura isolada não inicia giro: aguarda uma segunda amostra.
        if (estado->confirmacoes < 2) {
            /* Se há candidato, assume o passo parado enquanto confirma; senão,
             * permite que outro comportamento cuide do alvo.
             */
            return candidato != 0;
        }

        // Duas amostras confirmaram: ativa o giro e inicia o cronômetro.
        estado->lado = candidato;
        estado->inicio_ms = agora_ms;
    }

    /*
     * Aplica velocidades opostas para girar no lugar: lado -1 aponta à esquerda;
     * lado +1 aponta à direita. A potência vem do parâmetro do cabeçalho.
     */
    *motor_esquerdo = estado->lado * REPOSICIONAMENTO_POTENCIA;
    *motor_direito = -*motor_esquerdo;

    // true indica que o reposicionamento forneceu o comando deste ciclo.
    return true;
}
