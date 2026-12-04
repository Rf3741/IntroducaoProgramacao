/*
Introdução a Programação - Trabalho Prático: Potion Sort
Rafael Andrade Câmara, 26.2.4022
*/

// parte grafica do jogo

#include <stdio.h>
#include <stdlib.h>
#include "tela.h"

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

    scanf(" %c", &opcao);       // o espaco antes do %c pula o enter que sobrou
    limpar_buffer();
    //if(opcao == '1') menu();  // agora o main repete o menu sozinho

    return converteMaiusculo(opcao);
}

void printMenu1(){
    system("clear");
    printf("⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿                                                                                                                                                                                                                                                                       ⣿⣿\n");
    printf("⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿\n");

}

int printInterface(int fase, int **garrafas){
    printf("\nPOTION SORT - NIVEL ");
    if (fase == 1) printf("FACIL\n");
    if (fase == 2) printf("MEDIO\n");
    if (fase == 3) printf("DIFICIL\n");

    // nome das garrafas em cima (o enunciado pede F1, F2...)
    for (int i = 0; i < numGarrafas(fase); i++){
        printf("    F%d  ", i + 1);
    }
    printf("\n");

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
        if (j == 3) printf("  <-- Topo");     // o enunciado pede pra deixar claro onde e o topo
        printf("\n");
    }
    return 0;
}

void instrucoes(){
    system("clear");
    printf("=====================================\n");
    printf("INSTRUCOES\n");
    printf("=====================================\n");
    printf("Um alquimista misturou suas pocoes! Cada numero e um tipo de liquido.\n");
    printf("Objetivo: deixar toda garrafa vazia ou cheia com 4 numeros iguais.\n\n");
    printf("- Escolha a garrafa de onde sai e a garrafa para onde vai.\n");
    printf("- Cada jogada move uma unidade, do topo de uma para o topo da outra.\n");
    printf("- So pode jogar em garrafa vazia ou com o mesmo numero no topo.\n");
    printf("- Garrafa cheia (4) nao recebe mais nada. 0 e espaco vazio.\n");
    printf("- Digite 0 durante o jogo para voltar ao menu.\n\n");
    printf("Facil: 3 cores e 5 garrafas, Medio: 5 e 7, Dificil: 7 e 9.\n");
    printf("Quem vence com menos movimentos entra no ranking (top 10).\n");
}

void verRanking(){
    Ranking lista[10];
    int qtd = lerRanking(lista);

    system("clear");
    printf("=====================================\n");
    printf("RANKING\n");
    printf("=====================================\n");
    if (qtd == 0) {
        printf("Ninguem venceu ainda!\n");
    }
    for (int i = 0; i < qtd; i++){
        printf("%d - %s | ", i + 1, lista[i].nome);
        if (lista[i].nivel == 1) printf("facil");
        if (lista[i].nivel == 2) printf("medio");
        if (lista[i].nivel == 3) printf("dificil");
        printf(" | %d movimentos\n", lista[i].movimentos);
    }
}
