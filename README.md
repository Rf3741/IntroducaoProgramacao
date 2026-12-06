# Introducao a Programacao
Repositorio de exercicios, aulas e projetos desenvolvidos em linguagem C durante a disciplina de Introducao a Programacao.
## Conteudo
- `Aulas_Praticas/`: exercicios realizados nas aulas praticas.
- `Aulas_Teoricas/`: exemplos apresentados nas aulas teoricas.
- `Trabalho_Pratico/`: jogo Potion Sort desenvolvido como trabalho pratico.
- `TreinosSolo/`: exercicios e pequenos jogos criados para pratica individual.
- `JogoDosBloquinhos/`: jogo de quebra-blocos para o terminal.
- `TP_arte/`: arte e recursos visuais utilizados no trabalho pratico.
- `prova2prog/`: questoes da segunda prova.
## Projetos em destaque
### Potion Sort
Jogo de ordenar liquidos em garrafas por meio do terminal.
Recursos:
- tres niveis de dificuldade;
- movimentacao de liquidos entre garrafas;
- geracao aleatoria das partidas;
- salvamento e carregamento de jogos;
- ranking dos melhores resultados;
- bot que tenta resolver a partida por busca recursiva;
- interface em caracteres Unicode e arte em Braille.
Arquivos principais:
```text
Trabalho_Pratico/
├── tp.c
├── jogo.c
├── arquivos.c
├── tela.c
├── bot.c
└── grafico.c
```
### Jogo dos Bloquinhos
Versao de quebra-blocos executada no terminal, com leitura de teclas em modo bruto e renderizacao da tela por matrizes.
## Requisitos
- sistema Linux ou ambiente compatível com terminal POSIX;
- `gcc`;
- terminal capaz de exibir caracteres Unicode/Braille;
- terminal configurado para UTF-8.
No Ubuntu/Debian, instale o compilador com:
```bash
sudo apt update
sudo apt install build-essential
```
## Como executar
### Compilar um exercicio isolado
Entre na pasta do arquivo e execute:
```bash
cd Aulas_Praticas/Aula03-08-09-26
gcc CalculoIdade.c -o CalculoIdade -lm
./CalculoIdade
```
Use `-lm` para programas que utilizam a biblioteca matematica, como calculos com `sqrt`, `pow`, `sin` ou `cos`.
### Fibonacci
```bash
gcc TreinosSolo/fibonacci.c -o fibonacci
./fibonacci
```
### Jogo dos Bloquinhos
```bash
gcc JogoDosBloquinhos/main.c -o jogo-dos-bloquinhos
./jogo-dos-bloquinhos
```
No Jogo dos Bloquinhos:
- `A`: move a barra para a esquerda;
- `D`: move a barra para a direita;
- `P`: sai do jogo.
### Potion Sort
Execute dentro da pasta `Trabalho_Pratico` para que arquivos de partidas e ranking sejam criados no diretorio correto:
```bash
cd Trabalho_Pratico
gcc tp.c jogo.c arquivos.c tela.c bot.c -o tp
./tp
```
No menu do Potion Sort:
- `N`: novo jogo;
- `C`: carregar jogo salvo;
- `R`: visualizar ranking;
- `S`: salvar partida;
- `A`: instrucoes;
- `X`: sair.
Durante uma partida, digite as duas garrafas no formato `origem destino`. Use `0` para voltar ao menu ou `-1` para pedir ao bot que resolva a partida.
## Arquivos gerados
O Potion Sort pode gerar arquivos locais durante o uso:
- `*.potion`: partidas salvas;
- `ranking.rnk`: ranking binario dos melhores resultados.
Esses arquivos sao criados no diretorio em que o executavel for iniciado.
## Observacao
Este repositorio foi criado para fins de estudo. Alguns exercicios sao independentes e podem exigir parametros, entrada pelo terminal ou bibliotecas adicionais conforme o conteudo tratado em cada aula.
