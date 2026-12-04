/*
Introdução a Programação - Aula 12
Rafael Andrade Câmara, 12/11/2026, 26.2.4022
*/

#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define RESET         "\033[0m"
#define VERMELHO      "\033[31m"
#define VERDE         "\033[32m"
#define AMARELO       "\033[33m"
#define AZUL          "\033[34m"
#define ROXO          "\033[35m"
#define CIANO         "\033[36m"
#define LARANJA       "\033[38;5;208m"
#define ROSA          "\033[95m"

int menu(){
    system("clear");
    char opcao = 0;

    printf("=====================================\n");
    printf("POTION SORT - EM C\n");
    printf("=====================================\n");
    printf("N - Novo jogo\n");
    printf("C - Carregar jogo salvo\n");
    printf("R - Visualizar ranking\n");
    printf("S - Salvar\n");
    printf("A - Instruções\n");
    printf("X - Sair\n");
    printf("Escolha uma opção : \n");

    scanf("%c", &opcao);
    if(opcao == '1') menu();

    return opcao;
}

int numGarrafas(int fase){          // facil: 5, medio: 7, dificil: 9
    return fase * 2 + 3;
}

int numCores(int fase){             // facil: 3, medio: 5, dificil: 7
    return fase * 2 + 1;
}

void gerarGarrafas(int fase, int garrafas[][4]){    

    srand(time(NULL));
    int aleatorio = rand();

    int qGarrafas = numGarrafas(fase);
    int qCores = numCores(fase);

    // comeca com todas as garrafas vazias
    for (int i = 0; i < qGarrafas; i++){
        for (int j = 0; j < 4; j++){
            garrafas[i][j] = 0;
        }
    }

    for (int j = 0; j < qCores; j++){
        for (int i = 0; i < 4; i++){
            int corValida = 0;
            do {
                int cor = ((aleatorio) % qCores + 1); // 1-3 na fase 1
                int corAtual = 0;
                
                for (int k = 0; k < qGarrafas; k++){
                    for (int l = 0; l < 4; l++){
                        if (garrafas[k][l] == cor){
                            corAtual++;
                        }
                    }
                }
                if (corAtual < 4) {
                    aleatorio = rand();
                    garrafas[j][i] = cor;
                    corValida = 1;
                } else {
                    aleatorio = rand();
                }
                
            } while (corValida == 0);
            // pega o ultimo digito do numero aleatorio descobre uma possivel cor para ele de 1 aou numero de fase - 1
            // e verifica se ja nao existe o limita daquela cor
        }
    }

    system("clear");
    for (int i = 0; i < qGarrafas; i++){
        for (int j = 0; j < 4; j++){
            printf("%d\n", garrafas[i][j]);
        }
        printf("\n");
    }

    //for (int i = 0; i < qGarrafas; i++){
    //    for (int p = 0; p < 3; p++){           // repete a passada 3 vezes
    //        for (int j = 0; j < 3; j++){       // até 2, por causa do j+1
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

int printInterface(int fase, int garrafas[][4]){
    for (int j = 3; j >= 0; j--){
        for (int i = 0; i < numGarrafas(fase); i++){
            int corGarrafa = garrafas[i][j];
            switch (corGarrafa){
                case 1:
                    printf(VERMELHO "   |[%d]|" RESET, garrafas[i][j]);
                    break;
                case 2:
                    printf(VERDE "   |[%d]|" RESET, garrafas[i][j]);
                    break;
                case 3:
                    printf(AMARELO "   |[%d]|" RESET, garrafas[i][j]);
                    break;
                case 4:
                    printf(AZUL "   |[%d]|" RESET, garrafas[i][j]);
                    break;
                case 5:
                    printf(ROXO "   |[%d]|" RESET, garrafas[i][j]);
                    break;
                case 6:
                    printf(CIANO "   |[%d]|" RESET, garrafas[i][j]);
                    break;
                case 7:
                    printf(LARANJA "   |[%d]|" RESET, garrafas[i][j]);
                    break;
                case 8:
                    printf(ROSA "   |[%d]|" RESET, garrafas[i][j]);
                    break;
                default:
                    printf("   |[%d]|", garrafas[i][j]);
                    break;
}
        }
        printf("\n");
    }
}

int topo(int garrafa[4]){            // -1 se estiver vazia
    int t = -1;
    for (int i = 0; i < 4; i++){
        if (garrafa[i] != 0){
            t = i;
        }
    }
    return t;
}

// retorna 1 se a jogada foi feita, 0 se foi invalida e -1 se o jogador digitou 0 (voltar ao menu)
int jogada(int garrafas[][4], int fase){

    int escolha1 = 0, escolha2 = 0;
    int qGarrafas = numGarrafas(fase);
    int invalida = 0;

    do {
        printf("qual garrafa deseja virar? (0 para voltar ao menu)\n");
        scanf("%d", &escolha1);
        if (escolha1 == 0) return -1;
        invalida = (escolha1 < 1 || escolha1 > qGarrafas);
        if (invalida) {
            printf("Escolha Invalida! Escolha outra garrafa!\n");
        }
    } while (invalida);
    
    do {
        printf("deseja virar a garrafa %d em qual garrafa? (0 para voltar ao menu)\n", escolha1);
        scanf("%d", &escolha2);
        if (escolha2 == 0) return -1;
        invalida = (escolha2 < 1 || escolha2 > qGarrafas || escolha2 == escolha1);
        if (invalida) {
            printf("Escolha Invalida! Escolha outra garrafa!\n");
        }
    } while (invalida);
    
    escolha1--;
    escolha2--;
    int t1 = topo(garrafas[escolha1]);
    int t2 = topo(garrafas[escolha2]);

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

    // move uma unidade: entra na posicao acima do topo do destino
    garrafas[escolha2][t2 + 1] = garrafas[escolha1][t1];
    garrafas[escolha1][t1] = 0;
    return 1;
}

int jogar(int fase, int garrafas[][4]){
    int jogando = 0;
    int movimentos = 0;

    do {
        printInterface(fase, garrafas);
        int resultado = jogada(garrafas, fase);
        if (resultado == 1) {
            movimentos++;
        } else if (resultado == -1) {
            jogando = 1;        // jogador digitou 0: volta ao menu
        }
    } while (jogando == 0);
}

typedef struct {
    char nome[51];
    int nivel;
    int movimentos;
} Ranking;

int main() {

    Ranking jogador;

    int garrafas [10][4] = {0}; 

    for (int i = 0; i < 10; i++){
        for (int j = 0; j < 4; j++){
            garrafas[i][j] = -1;
        }
    }

    int fase = 1;
    int jogando = 0;

    int VerifMenu = 0;
    char opcao;
    opcao = menu();

    do {
        switch (opcao){
        case 'N':
        case 'n':
            gerarGarrafas(fase, garrafas);
            jogar(fase, garrafas);
            VerifMenu = '1';
            break;
        case 'C':
        case 'c':
            //carregarJogo();
            VerifMenu = '1';
            break;
        case 'R':
        case 'r':
            //verRanking();
            VerifMenu = '1';
            break;
        case 'S':
        case 's':
            //salvarJogo();
            VerifMenu = '1';
            break;
        case 'A':
        case 'a':
            //instrucoes();
            VerifMenu = '1';
            break;
        case 'X':
        case 'x':
            //sair();
            VerifMenu = '1';
            break;
        default:
            opcao = menu();
        }
    } while (VerifMenu != '1');

    return 0;
}
