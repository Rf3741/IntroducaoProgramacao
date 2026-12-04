/*
Introdução a Programação - Trabalho Prático: Potion Sort
Rafael Andrade Câmara, 26.2.4022
*/

// compilar: gcc tp.c jogo.c arquivos.c tela.c bot.c -o tp

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "potion.h"
#include "tela.h"

// a do professor, tira o enter que sobra no buffer
void limpar_buffer() {
   int ch;
   while ((ch = getchar()) != '\n' && ch != EOF);
}

// o enunciado pede essa funcao pra deixar a opcao do menu maiuscula
char converteMaiusculo(char letra){
    if (letra >= 'a' && letra <= 'z'){
        letra = letra - 32;     // na tabela ascii a minuscula ta 32 depois da maiuscula
    }
    return letra;
}

void esperarEnter(){
    printf("\nAperte ENTER para continuar...");
    limpar_buffer();
}

int jogar(Jogo *jogo){
    int jogando = 0;
    //int movimentos = 0;   // agora os movimentos ficam na struct, pra poder salvar
    char resposta;

    system("clear");
    do {
        printInterface(jogo->fase, jogo->garrafas);
        printf("Movimentos realizados: %d\n\n", jogo->movimentos);
        int resultado = jogada(jogo->garrafas, jogo->fase);
        if (resultado == 1) {
            jogo->movimentos++;
            if (verificaVitoria(jogo->garrafas, jogo->fase)) {
                printInterface(jogo->fase, jogo->garrafas);
                printf("Parabéns! Você ajudou o Alquimista! Você fez %d movimentos\n", jogo->movimentos);
                int posicao = registraRanking(jogo);
                if (posicao > 0) {
                    printf("Voce ficou em %d lugar no ranking!\n", posicao);
                } else {
                    printf("Nao foi dessa vez que voce entrou no ranking.\n");
                }
                liberaJogo(jogo);       // acabou a partida
                esperarEnter();
                jogando = 1;
            }
        } else if (resultado == -2) {
            // jogador digitou -1: o bot resolve
            if (botResolver(jogo) == 1) {
                liberaJogo(jogo);       // acabou a partida
                esperarEnter();
                jogando = 1;
            }
        } else if (resultado == -1) {
            // jogador digitou 0: confirma antes de voltar ao menu
            printf("   Deseja voltar ao menu principal (S/N): ");
            scanf(" %c", &resposta);
            limpar_buffer();
            if (converteMaiusculo(resposta) == 'S') {
                jogando = 1;
            }
        }
    } while (jogando == 0);
    return 0;
}

void novoJogo(Jogo *jogo){
    int fase = 0;

    liberaJogo(jogo);       // se ja tinha jogo, joga fora

    printf("Digite seu nome: ");
    scanf("%50s", jogo->nome);
    limpar_buffer();

    do {
        printf("Escolha o nivel:\n1: nivel facil\n2: nivel medio\n3: nivel dificil\n");
        fase = 0;
        scanf("%d", &fase);
        limpar_buffer();
        if (fase < 1 || fase > 3) {
            printf("Nivel invalido!\n");
        }
    } while (fase < 1 || fase > 3);

    jogo->fase = fase;
    jogo->movimentos = 0;
    AlocaJogos(jogo);
    jogo->temJogo = 1;
    gerarGarrafas(jogo->fase, jogo->garrafas);
    jogar(jogo);
}

// se tiver jogo em andamento pergunta se quer salvar antes de sair
void sair(Jogo *jogo){
    char resposta;

    if (jogo->temJogo == 1) {
        printf("Deseja salvar o jogo antes de sair? (S/N): ");
        scanf(" %c", &resposta);
        limpar_buffer();
        if (converteMaiusculo(resposta) == 'S') {
            salvarJogo(jogo);
        }
    }
    liberaJogo(jogo);
}

int main() {

    //Ranking jogador;      // o ranking agora fica no arquivos.c

    Jogo jogo;
    jogo.temJogo = 0;

    srand(time(NULL));      // veio do gerarGarrafas, aqui so roda uma vez

    // trocado pela alocacao dinamica (AlocaJogos), o enunciado pede
    //int garrafas [10][4] = {0};
    //
    //for (int i = 0; i < 10; i++){
    //    for (int j = 0; j < 4; j++){
    //        garrafas[i][j] = -1;
    //    }
    //}

    //int fase = 1;         // agora o jogador escolhe no novoJogo
    //int jogando = 0;

    int VerifMenu = 0;
    char opcao;

    do {
        opcao = menu();         // antes era chamado so uma vez, ai o jogo fechava depois da primeira opcao
        switch (opcao){
        case NOVO_JOGO:
            novoJogo(&jogo);
            break;
        case CARREGAR:
            if (carregarJogo(&jogo) == 1) {
                jogar(&jogo);
            } else {
                esperarEnter();
            }
            break;
        case RANKING:
            verRanking();
            esperarEnter();
            break;
        case SALVAR:
            salvarJogo(&jogo);
            esperarEnter();
            break;
        case AJUDA:
            instrucoes();
            esperarEnter();
            break;
        case SAIR:
            sair(&jogo);
            VerifMenu = '1';
            break;
        default:
            printf("Opcao invalida!\n");
            esperarEnter();
        }
    } while (VerifMenu != '1');

    return 0;
}
