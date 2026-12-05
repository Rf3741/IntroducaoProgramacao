/*
Introdução a Programação - Trabalho Prático: Potion Sort
Rafael Andrade Câmara, 26.2.4022
*/

// salvar, carregar e ranking (tudo que mexe com arquivo)

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "potion.h"
#include "tela.h"

// salva o jogo atual num arquivo de texto que o jogador escolhe o nome
void salvarJogo(Jogo *jogo){
    char nomeArquivo[100]; // o nome pode ter ate 90 letras, sobra espaco pro ".potion" e o '\0'

    system("clear");
    printTopoSalvar();

    if (jogo->temJogo == 0){
        printf("Nao tem jogo em andamento para salvar!\n");
        return;
    }

    printf("Digite o nome do arquivo (sem extensao): ");
    //scanf("%90s", nomeArquivo);
    //limpar_buffer();
    // o scanf devolve quantas coisas conseguiu ler; com ctrl+d nao le nada e o nomeArquivo fica com lixo
    // ai o strcat ia juntar o ".potion" no lixo, por isso confere antes
    if (scanf("%90s", nomeArquivo) != 1){
        limpar_buffer();
        printf("\nNome invalido!\n");
        return;
    }
    limpar_buffer();
    //strcat(nomeArquivo, ".txt");
    strcat(nomeArquivo, ".potion"); // o strcat cola o ".potion" no final, o jogador nao precisa digitar a extensao

    // "w" cria o arquivo (ou apaga o que tinha e escreve de novo)
    FILE *arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL){
        printf("Erro ao criar o arquivo!\n");
        return;
    }

    fprintf(arquivo, "%s\n", jogo->nome); // linha 1: nome
    if (jogo->fase == 1) fprintf(arquivo, "F\n"); // linha 2: nivel (F, M ou D)
    if (jogo->fase == 2) fprintf(arquivo, "M\n");
    if (jogo->fase == 3) fprintf(arquivo, "D\n");
    fprintf(arquivo, "%d\n", jogo->movimentos); // linha 3: movimentos

    // dai pra frente uma garrafa por linha, do fundo pro topo
    for (int i = 0; i < numGarrafas(jogo->fase); i++){
        fprintf(arquivo, "%d %d %d %d\n", jogo->garrafas[i][0], jogo->garrafas[i][1], jogo->garrafas[i][2], jogo->garrafas[i][3]);
    }

    fclose(arquivo);
    printf("Jogo salvo em %s\n", nomeArquivo);
}

// le um jogo salvo, na mesma ordem que o salvarJogo escreveu
// retorna 1 se carregou e 0 se deu erro
int carregarJogo(Jogo *jogo){
    char nomeArquivo[100];
    char letra;

    system("clear");
    printTopoCarregar();

    printf("Digite o nome do arquivo (sem extensao): ");
    //scanf("%90s", nomeArquivo);
    //limpar_buffer();
    // mesmo esquema do salvar: se nao leu nada (ctrl+d) nao continua
    if (scanf("%90s", nomeArquivo) != 1){
        limpar_buffer();
        printf("\nNome invalido!\n");
        return 0;
    }
    limpar_buffer();
    //strcat(nomeArquivo, ".txt");
    strcat(nomeArquivo, ".potion");

    // "r" so le; se o arquivo nao existe o fopen devolve NULL
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL){
        printf("Arquivo %s nao encontrado!\n", nomeArquivo);
        return 0;
    }

    liberaJogo(jogo); // se tinha um jogo aberto joga fora

    // linha 1: nome
    fscanf(arquivo, "%50s", jogo->nome);

    // linha 2: letra do nivel, vira o numero da fase
    fscanf(arquivo, " %c", &letra);
    letra = paraMaiuscula(letra);
    if (letra == 'F') jogo->fase = 1;
    else if (letra == 'M') jogo->fase = 2;
    else if (letra == 'D') jogo->fase = 3;
    else {
        printf("Arquivo com nivel errado!\n");
        fclose(arquivo);
        return 0;
    }

    // linha 3: movimentos
    fscanf(arquivo, "%d", &jogo->movimentos);

    // agora que sabe a fase, sabe quantas garrafas alocar
    alocaGarrafas(jogo);
    jogo->temJogo = 1;
    for (int i = 0; i < numGarrafas(jogo->fase); i++){
        for (int j = 0; j < 4; j++){
            // o fscanf devolve quantos numeros leu, se for diferente de 1 o arquivo acabou antes da hora
            if (fscanf(arquivo, "%d", &jogo->garrafas[i][j]) != 1){
                printf("Arquivo incompleto!\n");
                fclose(arquivo);
                liberaJogo(jogo);
                return 0;
            }
        }
    }

    fclose(arquivo);
    return 1;
}

// le o ranking.rnk e devolve quantos jogadores tem
int lerRanking(Ranking lista[]){
    // "rb" = ler em binario
    FILE *arquivo = fopen("ranking.rnk", "rb");
    if (arquivo == NULL){
        return 0; // ainda nao existe, ninguem ganhou
    }
    // o fread le ate 10 structs Ranking direto pro vetor e devolve quantas leu
    int qtd = fread(lista, sizeof(Ranking), 10, arquivo);
    fclose(arquivo);
    return qtd;
}

// poe o jogador no ranking, ordena e grava; retorna a posicao dele ou 0 se ficou fora do top 10
int registraRanking(Jogo *jogo){
    Ranking lista[11]; // 10 do arquivo + o novo
    int qtd = lerRanking(lista);

    // o novo entra no final
    strcpy(lista[qtd].nome, jogo->nome);
    lista[qtd].nivel = jogo->fase;
    lista[qtd].movimentos = jogo->movimentos;
    qtd++;

    // bubble sort: menos movimentos primeiro, se empatar o nivel mais dificil vem antes
    // a cada passada o "pior" vai sendo empurrado pro final da lista
    for (int i = 0; i < qtd - 1; i++){
        for (int j = 0; j < qtd - 1 - i; j++){
            if (lista[j].movimentos > lista[j+1].movimentos ||
               (lista[j].movimentos == lista[j+1].movimentos && lista[j].nivel < lista[j+1].nivel)){
                // troca os dois de lugar
                Ranking aux = lista[j];
                lista[j] = lista[j+1];
                lista[j+1] = aux;
            }
        }
    }

    // acha onde o novo ficou (de tras pra frente, porque no empate total ele fica depois do antigo)
    int posicao = 0;
    for (int i = qtd - 1; i >= 0 && posicao == 0; i--){
        if (strcmp(lista[i].nome, jogo->nome) == 0 && lista[i].nivel == jogo->fase && lista[i].movimentos == jogo->movimentos){
            posicao = i + 1; // +1 porque o vetor comeca no 0 e o ranking no 1
        }
    }

    if (qtd > 10) qtd = 10; // so guarda os 10 primeiros, o 11 e descartado
    if (posicao > 10) posicao = 0;

    // "wb" = escrever em binario, apaga o ranking velho e grava a lista nova inteira
    FILE *arquivo = fopen("ranking.rnk", "wb");
    if (arquivo != NULL){
        fwrite(lista, sizeof(Ranking), qtd, arquivo);
        fclose(arquivo);
    }
    return posicao;
}
