/*
Introdução a Programação - Aula 13
Rafael Andrade Câmara, 02/12/2026, 26.2.4022
*/

#include <stdio.h>

#define MAX_PONTOS 5

// estrutura que representa um ponto no plano cartesiano
typedef struct {
    char id;
    float x;
    float y;
} Ponto;

// limpa o "Enter" que sobra no buffer antes de ler um char
void limpar_buffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// le os n pontos digitados pelo usuario
void ler_pontos(Ponto pontos[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("Ponto %d\n", i + 1);
        printf("Digite o identificador, a coord. x e coord. y:");
        limpar_buffer();
        scanf("%c %f %f", &pontos[i].id, &pontos[i].x, &pontos[i].y);
    }
}

// grava os pontos no arquivo; retorna 1 se deu certo e 0 se falhou
int salvar_pontos(char nome_arquivo[], Ponto pontos[], int n) {
    FILE *arquivo;
    int i;

    arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        return 0;
    }

    fprintf(arquivo, "%d\n", n);
    for (i = 0; i < n; i++) {
        fprintf(arquivo, "%c %.1f %.1f\n", pontos[i].id, pontos[i].x, pontos[i].y);
    }

    fclose(arquivo);
    return 1;
}

int main () {
    // declaracao de variaveis
    Ponto pontos[MAX_PONTOS];
    int n;
    char nome_arquivo[100];

    // entrada de dados
    printf("Digite o número de pontos:");
    scanf("%d", &n);

    ler_pontos(pontos, n);

    printf("Digite o nome do arquivo para salvamento:");
    scanf("%99s", nome_arquivo);

    // processamento
    if (salvar_pontos(nome_arquivo, pontos, n) == 0) {
        printf("Erro ao criar o arquivo %s\n", nome_arquivo);
        return 1;
    }

    return 0;
}
