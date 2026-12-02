/*
Introdução a Programação - Aula 13
Rafael Andrade Câmara, 02/12/2026, 26.2.4022
*/

#include <stdio.h>
#include <math.h>

#define QTD_PONTOS 3

// estrutura que representa um ponto no plano cartesiano
typedef struct {
    char id;
    float x;
    float y;
} Ponto;

// calcula a distancia entre os pontos a e b
float calcular_distancia(Ponto a, Ponto b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// le os pontos do arquivo; retorna 1 se deu certo e 0 se falhou
int ler_arquivo(char nome_arquivo[], Ponto pontos[]) {
    FILE *arquivo;
    int n;
    int i;

    arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        return 0;
    }

    fscanf(arquivo, "%d", &n);
    for (i = 0; i < QTD_PONTOS; i++) {
        fscanf(arquivo, " %c %f %f", &pontos[i].id, &pontos[i].x, &pontos[i].y);
    }

    fclose(arquivo);
    return 1;
}

int main () {
    // declaracao de variaveis
    Ponto pontos[QTD_PONTOS];
    char nome_arquivo[100];
    float distancia;
    int i;

    // entrada de dados
    printf("Digite o nome do arquivo: ");
    scanf("%99s", nome_arquivo);

    if (ler_arquivo(nome_arquivo, pontos) == 0) {
        printf("Erro ao abrir o arquivo %s\n", nome_arquivo);
        return 1;
    }

    // processamento e exibicao do resultado
    printf("\n");
    for (i = 1; i < QTD_PONTOS; i++) {
        distancia = calcular_distancia(pontos[0], pontos[i]);
        printf("Distância entre %c e %c: %.2f\n", pontos[0].id, pontos[i].id, distancia);
    }

    return 0;
}
