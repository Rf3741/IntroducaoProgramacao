/*
Introdução a Programação - Trabalho Prático: Potion Sort
Rafael Andrade Câmara, 26.2.4022
*/

// bot que resolve o jogo sozinho (o jogador digita -1 na jogada)
// ideia geral: testa jogadas e, se um caminho nao der certo, volta e tenta outro (busca em profundidade)
// pra nao ficar andando em circulo, guarda os estados que ja viu numa tabela

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // usleep
#include "potion.h"
#include "tela.h"

// tabela dos estados que o bot ja visitou
typedef struct {
    unsigned long long *estados; // cada estado vira um numero grande (o codigo); 0 = espaco vazio
    int tamanho; // quantos espacos a tabela tem
    int usados; // quantos ja estao ocupados
} Visitados;

// transforma as garrafas num numero so (um "codigo" do estado)
// a ordem das garrafas nao importa, entao ordena antes pra estados iguais darem o mesmo codigo
unsigned long long codigoEstado(int **garrafas, int qGarrafas){
    int codigos[9]; // no maximo 9 garrafas (dificil)

    // cada garrafa vira um numero: 3 bits por espaco (cores de 0 a 7)
    // e tipo escrever a garrafa em base 8: cada posicao vira um "digito"
    for (int i = 0; i < qGarrafas; i++){
        codigos[i] = 0;
        for (int j = 0; j < 4; j++){
            codigos[i] = codigos[i] * 8 + garrafas[i][j];
        }
    }

    // ordena os codigos (insertion sort)
    for (int i = 1; i < qGarrafas; i++){
        int aux = codigos[i];
        int j = i - 1;
        while (j >= 0 && codigos[j] > aux){
            codigos[j + 1] = codigos[j];
            j--;
        }
        codigos[j + 1] = aux;
    }

    // mistura tudo num numero grande (hash FNV)
    // comeca de um numero fixo e, pra cada garrafa, mistura com ^ (xor) e multiplica por um primo
    unsigned long long h = 1469598103934665603ULL;
    for (int i = 0; i < qGarrafas; i++){
        h = h ^ codigos[i];
        h = h * 1099511628211ULL;
    }
    if (h == 0) h = 1; // o 0 marca espaco vazio na tabela
    return h;
}

// retorna 1 se o estado ja foi visitado; se nao foi, guarda ele e retorna 0
int jaVisitou(Visitados *v, unsigned long long h){
    if (v->usados > v->tamanho / 10 * 9){
        return 1; // tabela 90% cheia, para de explorar
    }

    // o resto da divisao diz em qual posicao o codigo deve ficar
    int pos = h % v->tamanho;
    while (v->estados[pos] != 0){
        if (v->estados[pos] == h) return 1;
        pos = (pos + 1) % v->tamanho; // posicao ocupada por outro, tenta a proxima
    }
    v->estados[pos] = h;
    v->usados++;
    return 0;
}

// 1 se a garrafa ta cheia com 4 iguais (ja resolvida, nao precisa mexer)
int garrafaPronta(int garrafa[4]){
    return garrafa[0] != 0 && garrafa[0] == garrafa[1] && garrafa[1] == garrafa[2] && garrafa[2] == garrafa[3];
}

// 1 se a garrafa so tem uma cor (mesmo nao estando cheia)
int garrafaUmaCor(int garrafa[4]){
    int t = topo(garrafa);
    for (int i = 0; i <= t; i++){
        if (garrafa[i] != garrafa[0]) return 0;
    }
    return 1;
}

// a busca: tenta todas as jogadas a partir daqui
// e recursiva: faz uma jogada e chama ela mesma pra continuar dali
// guarda o caminho em origens[] e destinos[] (prof = quantas jogadas ja fez)
// retorna quantas jogadas tem a solucao ou -1 se nao achou por esse caminho
int buscar(int **garrafas, int fase, int *origens, int *destinos, int prof, Visitados *v){
    int qGarrafas = numGarrafas(fase);

    if (verificaVitoria(garrafas, fase)) return prof; // achou, a solucao tem prof jogadas
    if (prof >= 2000) return -1; // caminho longo demais
    if (jaVisitou(v, codigoEstado(garrafas, qGarrafas))) return -1; // ja passou por aqui, nao adianta repetir

    // passada 0: so jogadas em cima da mesma cor; passada 1: jogadas pra garrafa vazia
    // assim ele tenta primeiro as jogadas que juntam cor, que costumam ser as melhores
    for (int passada = 0; passada < 2; passada++){
        for (int o = 0; o < qGarrafas; o++){ // o = garrafa de origem
            int t1 = topo(garrafas[o]);
            if (t1 == -1 || garrafaPronta(garrafas[o])) continue; // vazia ou pronta, nao tira nada dela

            for (int d = 0; d < qGarrafas; d++){ // d = garrafa de destino
                if (d == o) continue;
                int t2 = topo(garrafas[d]);

                if (t2 == 3) continue; // cheia
                if (passada == 0 && t2 == -1) continue; // vazia fica pra passada 1
                if (passada == 1 && t2 != -1) continue;
                if (t2 != -1 && garrafas[d][t2] != garrafas[o][t1]) continue; // cor diferente
                if (t2 == -1 && garrafaUmaCor(garrafas[o])) continue; // passar uma cor so pra vazia nao ajuda

                // faz a jogada
                garrafas[d][t2 + 1] = garrafas[o][t1];
                garrafas[o][t1] = 0;
                origens[prof] = o;
                destinos[prof] = d;

                int resultado = buscar(garrafas, fase, origens, destinos, prof + 1, v);
                if (resultado != -1) return resultado; // esse caminho deu certo, devolve ate o comeco

                // nao deu, desfaz e tenta a proxima jogada
                garrafas[o][t1] = garrafas[d][t2 + 1];
                garrafas[d][t2 + 1] = 0;
            }
        }
    }
    return -1;
}

// acha a solucao numa copia das garrafas; retorna quantas jogadas ou -1 se nao tem
int botAcharSolucao(int **garrafas, int fase, int *origens, int *destinos){
    int qGarrafas = numGarrafas(fase);

    // copia, pra busca nao baguncar o jogo de verdade
    int **copia = malloc(qGarrafas * sizeof(int *));
    for (int i = 0; i < qGarrafas; i++){
        copia[i] = malloc(4 * sizeof(int));
        for (int j = 0; j < 4; j++){
            copia[i][j] = garrafas[i][j];
        }
    }

    Visitados v;
    v.tamanho = 4000037; // cabe uns 4 milhoes de estados (~32 MB); numero primo espalha melhor na tabela
    v.usados = 0;
    v.estados = calloc(v.tamanho, sizeof(unsigned long long)); // calloc ja comeca tudo com 0 (vazio)

    int total = buscar(copia, fase, origens, destinos, 0, &v);

    // devolve a memoria da tabela e da copia
    free(v.estados);
    for (int i = 0; i < qGarrafas; i++){
        free(copia[i]);
    }
    free(copia);
    return total;
}

// resolve e mostra as jogadas na tela, uma a cada meio segundo
// retorna 1 se resolveu e 0 se nao tinha solucao
int botResolver(Jogo *jogo){
    // guarda o caminho da solucao: na jogada k ele tira de origens[k] e poe em destinos[k]
    int *origens = malloc(2000 * sizeof(int));
    int *destinos = malloc(2000 * sizeof(int));

    printf("O bot esta pensando...\n");
    int total = botAcharSolucao(jogo->garrafas, jogo->fase, origens, destinos);

    if (total == -1){
        printf("O bot nao achou solucao a partir daqui!\n");
        free(origens);
        free(destinos);
        return 0;
    }

    // agora faz as jogadas de verdade, uma por vez, redesenhando a tela
    for (int k = 0; k < total; k++){
        int o = origens[k];
        int d = destinos[k];
        int t1 = topo(jogo->garrafas[o]);
        int t2 = topo(jogo->garrafas[d]);

        // mesma jogada do jogo: a unidade entra uma posicao acima do topo do destino
        jogo->garrafas[d][t2 + 1] = jogo->garrafas[o][t1];
        jogo->garrafas[o][t1] = 0;
        jogo->movimentos++;

        system("clear");
        printInterface(jogo->fase, jogo->garrafas);
        printf("Movimentos realizados: %d\n\n", jogo->movimentos);
        printf("Bot: F%d -> F%d  (%d de %d)\n", o + 1, d + 1, k + 1, total);
        fflush(stdout); // forca aparecer na tela antes de esperar (senao o printf fica guardado)
        usleep(500000); // espera 0.5 segundo (o usleep conta em microssegundos)
    }

    printf("\nO bot resolveu! Foram %d jogadas dele.\n", total);
    printf("(vitoria do bot nao entra no ranking)\n");
    free(origens);
    free(destinos);
    return 1;
}
