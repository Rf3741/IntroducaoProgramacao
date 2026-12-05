/*
Introdução a Programação - Trabalho Prático: Potion Sort
Rafael Andrade Câmara, 26.2.4022
*/

// arquivo principal: main, menu e o laco da partida
// compilar: gcc tp.c jogo.c arquivos.c tela.c bot.c -o tp

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "potion.h"
#include "tela.h"

void limpar_buffer() { // evita o ctrl D de quebrar segundo o claude
   int ch;
   while ((ch = getchar()) != '\n' && ch != EOF);
   if (ch == EOF) {
       clearerr(stdin);
   }
}

char paraMaiuscula(char letra){ // transfor todas as entradas em MAIUSCULA
    if (letra >= 'a' && letra <= 'z'){
        letra = letra - 32;
    }
    return letra;
}

void esperarEnter(){ // espera o ENTER do usuario
    printf("\nAperte ENTER para continuar...");
    limpar_buffer();
}

int jogar(Jogo *jogo){ // funcao principal do jogo, com o laço que so termina se o usuario sair ou ganhar
    int jogando = 0; 
    //int movimentos = 0; 
    char resposta = 'N';

    system("clear");
    do {
        printInterface(jogo->fase, jogo->garrafas);
        printf("Movimentos realizados: %d\n\n", jogo->movimentos);

        // a jogada devolve um codigo: 1 = moveu, 0 = invalida, -1 = digitou 0, -2 = digitou -1
        int resultado = jogada(jogo->garrafas, jogo->fase);
        if (resultado == 1) {
            jogo->movimentos++;
            if (verificaVitoria(jogo->garrafas, jogo->fase)) {
                printInterface(jogo->fase, jogo->garrafas);
                printVitoria();
                printf("Parabéns! Você ajudou o Alquimista! Você fez %d movimentos\n", jogo->movimentos);
                // o registraRanking devolve a posicao que ficou, ou 0 se ficou fora do top 10
                int posicao = registraRanking(jogo);
                if (posicao > 0) {
                    printf("Voce ficou em %d lugar no ranking!\n", posicao);
                } else {
                    printf("Nao foi dessa vez que voce entrou no ranking.\n");
                }
                liberaJogo(jogo); // acabou a partida, devolve a memoria das garrafas
                esperarEnter();
                jogando = 1;
            }
        } else if (resultado == 0) {
            esperarEnter(); // a tela limpa a cada jogada, entao espera pra pessoa ler o erro
        } else if (resultado == -2) {
            // jogador digitou -1: o bot resolve (se ele achar solucao a partida acaba)
            if (botResolver(jogo) == 1) {
                liberaJogo(jogo);
                esperarEnter();
                jogando = 1;
            }
        } else if (resultado == -1) {
            // jogador digitou 0 confirma antes de voltar ao menu e deixa o jogo na "memoria"
            printf("Deseja voltar ao menu principal (S/N): ");
            scanf(" %c", &resposta);
            limpar_buffer();
            if (paraMaiuscula(resposta) == 'S') {
                jogando = 1;
            }
        }
    } while (jogando == 0);
    return 0;
}

// pede nome e nivel, monta as garrafas e comeca a partida
void novoJogo(Jogo *jogo){
    int fase = 0;

    liberaJogo(jogo); // se ja tinha jogo, joga fora

    system("clear");
    printTopoNovoJogo();

    //printf("Digite seu nome: ");
    //scanf("%50s", jogo->nome);
    //limpar_buffer();
    // o %50s le no maximo 50 letras (o vetor tem 51 por causa do '\0') e para no espaco
    do {
        printf("Digite seu nome: ");
        jogo->nome[0] = '\0'; // se o scanf falhar (ctrl+d) o nome fica vazio e pergunta de novo
        scanf("%50s", jogo->nome);
        limpar_buffer();
    } while (jogo->nome[0] == '\0');

    // repete ate digitar 1, 2 ou 3
    do {
        printf("Escolha o nivel:\n1: nivel facil\n2: nivel medio\n3: nivel dificil\n");
        fase = 0; // se digitar letra o scanf nao muda a variavel, entao o 0 cai no invalido
        scanf("%d", &fase);
        limpar_buffer();
        if (fase < 1 || fase > 3) {
            printf("Nivel invalido!\n");
        }
    } while (fase < 1 || fase > 3);

    jogo->fase = fase;
    jogo->movimentos = 0;
    alocaGarrafas(jogo);
    jogo->temJogo = 1;
    gerarGarrafas(jogo->fase, jogo->garrafas);
    jogar(jogo);
}

// se tiver jogo em andamento pergunta se quer salvar antes de sair
void sair(Jogo *jogo){
    char resposta = 'N';

    if (jogo->temJogo == 1) {
        printf("Deseja salvar o jogo antes de sair? (S/N): ");
        scanf(" %c", &resposta);
        limpar_buffer();
        if (paraMaiuscula(resposta) == 'S') {
            salvarJogo(jogo);
            esperarEnter();
        }
    }
    liberaJogo(jogo); // libera a memoria antes de fechar

    system("clear");
    printTchau();
}

int main() {

    //Ranking jogador;

    Jogo jogo;
    jogo.temJogo = 0; // comeca sem partida, assim o liberaJogo nao tenta dar free em nada

    // semente do rand: com a hora atual, cada execucao sorteia garrafas diferentes
    srand(time(NULL));

    // trocado pela alocacao dinamica
    //int garrafas [10][4] = {0};
    //
    //for (int i = 0; i < 10; i++){
    //    for (int j = 0; j < 4; j++){
    //        garrafas[i][j] = -1;
    //    }
    //}

    //int jogando = 0;

    int VerifMenu = 0;
    char opcao;

    // mostra o menu e faz a opcao escolhida, ate escolher sair
    do {
        opcao = menu(); // antes era chamado so uma vez, ai o jogo fechava depois da primeira opcao
        switch (opcao){
        case 'N': // novo jogo
            novoJogo(&jogo);
            break;
        case 'C': // carregar
            // so comeca a jogar se o arquivo abriu direito
            if (carregarJogo(&jogo) == 1) {
                jogar(&jogo);
            } else {
                esperarEnter();
            }
            break;
        case 'R': // ranking
            verRanking();
            esperarEnter();
            break;
        case 'S': // salvar
            salvarJogo(&jogo);
            esperarEnter();
            break;
        case 'A': // instrucoes
            instrucoes();
            esperarEnter();
            break;
        case 'X': // sair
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
