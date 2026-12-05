/*
Introdução a Programação - Trabalho Prático: Potion Sort
Rafael Andrade Câmara, 26.2.4022
*/

// regras do jogo: garrafas, sorteio, jogada e vitoria

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "potion.h"

// quantas garrafas cada nivel tem (facil: 5, medio: 7, dificil: 9)
// sao as cores do nivel + 2 garrafas vazias pra dar espaco de jogar
int numGarrafas(int fase){
    return fase * 2 + 3;
}

// quantas cores cada nivel tem (facil: 3, medio: 5, dificil: 7)
int numCores(int fase){
    return fase * 2 + 1;
}

// aloca as garrafas do tamanho da fase (o enunciado pede alocacao dinamica)
// primeiro um vetor de ponteiros (um por garrafa), depois cada garrafa com 4 espacos
// no final da pra usar igual matriz: garrafas[garrafa][posicao]
void alocaGarrafas(Jogo *jogo){
    int qGarrafas = numGarrafas(jogo->fase);

    jogo->garrafas = malloc(qGarrafas * sizeof(int *));
    for (int i = 0; i < qGarrafas; i++){
        jogo->garrafas[i] = malloc(4 * sizeof(int));
    }
}

// libera na ordem contraria: primeiro cada garrafa e depois o vetor de ponteiros
// (se liberasse o vetor primeiro perdia o endereco das garrafas)
void liberaJogo(Jogo *jogo){
    if (jogo->temJogo == 1){ // so libera se tiver alguma coisa alocada
        for (int i = 0; i < numGarrafas(jogo->fase); i++){
            free(jogo->garrafas[i]);
        }
        free(jogo->garrafas);
        jogo->temJogo = 0;
    }
}

// sorteia as cores: enche as primeiras garrafas com cores aleatorias, cada cor aparecendo 4 vezes
// as 2 ultimas garrafas ficam vazias
void gerarGarrafas(int fase, int **garrafas){

    //srand(time(NULL)); // passei pro main, aqui repetia o jogo se gerasse 2 vezes no mesmo segundo
    int aleatorio = rand();

    int qGarrafas = numGarrafas(fase);
    int qCores = numCores(fase);

    // comeca com todas as garrafas vazias
    for (int i = 0; i < qGarrafas; i++){
        for (int j = 0; j < 4; j++){
            garrafas[i][j] = 0;
        }
    }

    // j = garrafa, i = posicao dentro dela
    for (int j = 0; j < qCores; j++){
        for (int i = 0; i < 4; i++){
            int corValida = 0;
            do {
                int cor = ((aleatorio) % qCores + 1); // o % da de 0 ate qCores-1, o +1 passa pra 1 ate qCores (1-3 na fase 1)
                int corAtual = 0; // quantas vezes essa cor ja apareceu

                // conta a cor em todas as garrafas
                for (int k = 0; k < qGarrafas; k++){
                    for (int l = 0; l < 4; l++){
                        if (garrafas[k][l] == cor){
                            corAtual++;
                        }
                    }
                }
                // se ainda nao tem 4 dessa cor ela entra, senao sorteia outra
                if (corAtual < 4) {
                    aleatorio = rand();
                    garrafas[j][i] = cor;
                    corValida = 1;
                } else {
                    aleatorio = rand();
                }

            } while (corValida == 0);
            // pega o numero aleatorio, descobre uma possivel cor pra ele (de 1 ate o numero de cores)
            // e verifica se aquela cor ja nao chegou no limite de 4
        }
    }

    // print de teste das garrafas, comentei pra nao aparecer antes do jogo
    //system("clear");
    //for (int i = 0; i < qGarrafas; i++){
    //    for (int j = 0; j < 4; j++){
    //        printf("%d\n", garrafas[i][j]);
    //    }
    //    printf("\n");
    //}

    //for (int i = 0; i < qGarrafas; i++){
    //    for (int p = 0; p < 3; p++){ // repete a passada 3 vezes
    //        for (int j = 0; j < 3; j++){ // até 2, por causa do j+1
    //            if (garrafas[i][j] == 0 && garrafas[i][j+1] != 0){
    //                garrafas[i][j] = garrafas[i][j+1];
    //                garrafas[i][j+1] = 0;
    //            }
    //        }
    //    }
    //}

    //for (int i = 0; i < qGarrafas; i++){
    //    for (int j = 0; j < 4; j++){
    //        printf("%d\n", garrafas[i][j]);
    //    }
    //    printf("\n");
    //}
}

// devolve a posicao do ultimo liquido da garrafa (0 a 3), ou -1 se estiver vazia
// como o liquido fica de baixo pra cima, o ultimo diferente de 0 e o topo
int topo(int garrafa[4]){
    int t = -1;
    for (int i = 0; i < 4; i++){
        if (garrafa[i] != 0){
            t = i;
        }
    }
    return t;
}

// le a jogada e faz o movimento
// retorna 1 se a jogada foi feita, 0 se foi invalida, -1 se o jogador digitou 0 (voltar ao menu)
// e -2 se digitou -1 (bot resolve sozinho)
int jogada(int **garrafas, int fase){

    int escolha1 = 0, escolha2 = 0;
    int qGarrafas = numGarrafas(fase);
    int invalida = 0;

    // le as duas garrafas na mesma linha igual o pdf (ex: 1 4), so o 0 volta pro menu
    do {
        printf("Digite a movimentação dos frascos (Digite 0 para voltar ao menu)\n");
        printf("(ou digite -1 para o bot resolver sozinho)\n");
        printf("Digite os frascos de origem e o destino: ");
        // se digitar letra o scanf nao muda a variavel, entao o -99 cai no invalido
        // (era -1, mas o -1 agora e o bot)
        escolha1 = -99;
        escolha2 = -99;
        scanf("%d", &escolha1);
        if (escolha1 == 0) {
            limpar_buffer();
            return -1;
        }
        if (escolha1 == -1) {
            limpar_buffer();
            return -2;
        }
        scanf("%d", &escolha2);
        limpar_buffer(); // tira o resto da linha (letra, enter...)
        // invalida se alguma garrafa nao existe ou se escolheu a mesma duas vezes
        invalida = (escolha1 < 1 || escolha1 > qGarrafas || escolha2 < 1 || escolha2 > qGarrafas || escolha2 == escolha1);
        if (invalida) {
            printf("Escolha Invalida! Escolha duas garrafas diferentes de 1 a %d!\n", qGarrafas);
        }
    } while (invalida);

    // jeito antigo, uma pergunta pra cada garrafa
    //do {
    //    printf("qual garrafa deseja virar? (0 para voltar ao menu)\n");
    //    escolha1 = -1; // se digitar letra o scanf nao muda e cai no invalido
    //    scanf("%d", &escolha1);
    //    if (escolha1 == 0) return -1;
    //    invalida = (escolha1 < 1 || escolha1 > qGarrafas);
    //    if (invalida) {
    //        printf("Escolha Invalida! Escolha outra garrafa!\n");
    //        limpar_buffer(); // tira a letra do buffer, senao fica em loop
    //    }
    //} while (invalida);
    //
    //do {
    //    printf("deseja virar a garrafa %d em qual garrafa? (0 para voltar ao menu)\n", escolha1);
    //    escolha2 = -1;
    //    scanf("%d", &escolha2);
    //    limpar_buffer();
    //    if (escolha2 == 0) return -1;
    //    invalida = (escolha2 < 1 || escolha2 > qGarrafas || escolha2 == escolha1);
    //    if (invalida) {
    //        printf("Escolha Invalida! Escolha outra garrafa!\n");
    //    }
    //} while (invalida);

    // o jogador digita de 1 em diante, mas o vetor comeca no 0
    escolha1--;
    escolha2--;
    int t1 = topo(garrafas[escolha1]);
    int t2 = topo(garrafas[escolha2]);

    // as 3 regras: a origem tem que ter liquido, o destino nao pode estar cheio
    // e se o destino tiver liquido, a cor do topo tem que ser igual
    if (t1 == -1){
        printf("Essa garrafa esta vazia\n");
        return 0;
    } else if (t2 == 3){
        printf("Essa garrafa esta cheia\n");
        return 0;
    } else if (t2 != -1 && garrafas[escolha2][t2] != garrafas[escolha1][t1]){
        printf("As cores nao combinam\n");
        return 0;
    }

    // move uma unidade: entra na posicao acima do topo do destino e sai do topo da origem
    garrafas[escolha2][t2 + 1] = garrafas[escolha1][t1];
    garrafas[escolha1][t1] = 0;
    return 1;
}

// ganhou se toda garrafa ta vazia ou cheia com 4 iguais; retorna 1 se ganhou
// compara cada posicao com o fundo ([0]): se alguma for diferente, a garrafa ta misturada ou pela metade
// (a garrafa vazia passa, porque e tudo 0 igual o fundo)
int verificaVitoria(int **garrafas, int fase){
    for (int i = 0; i < numGarrafas(fase); i++){
        for (int j = 0; j < 4; j++){
            if (garrafas[i][j] != garrafas[i][0]){
                return 0;
            }
        }
    }
    return 1;
}
