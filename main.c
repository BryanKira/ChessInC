#include <stdio.h>
#include <string.h>

#define TAMANHO_TABULEIRO 8

// Função para inicializar o tabuleiro
void inicializarTabuleiro(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    // Peças brancas
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        tabuleiro[1][i] = 'P';  // Peões brancos
        tabuleiro[0][i] = (i == 0 || i == 7) ? 'T' :   // Torres
                          (i == 1 || i == 6) ? 'C' :   // Cavalos
                          (i == 2 || i == 5) ? 'B' :   // Bispos
                          (i == 3) ? 'D' : 'R';        // Dama e Rei
    }

    // Peças pretas
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        tabuleiro[6][i] = 'p';  // Peões pretos
        tabuleiro[7][i] = (i == 0 || i == 7) ? 't' :   // Torres
                          (i == 1 || i == 6) ? 'c' :   // Cavalos
                          (i == 2 || i == 5) ? 'b' :   // Bispos
                          (i == 3) ? 'd' : 'r';        // Dama e Rei
    }

    // Espaços vazios
    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = ' ';
        }
    }
}

// Função para imprimir o tabuleiro
void imprimirTabuleiro(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("\n   a  b  c  d  e  f  g  h\n");
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%d  ", TAMANHO_TABULEIRO - i);  // Imprime as linhas numeradas
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf("%c  ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

// Função para converter coordenadas de posição de jogo para índices do array
int coordenadaParaIndice(char coordenada) {
    return coordenada - 'a';  // Converte 'a' para 0, 'b' para 1, etc.
}

// Função para mover uma peça
int moverPeca(char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
              char origemCol, int origemLinha, 
              char destinoCol, int destinoLinha) {
    // Converte as colunas (letras) para índices de array
    int origemColIndex = coordenadaParaIndice(origemCol);
    int destinoColIndex = coordenadaParaIndice(destinoCol);

    // Verifica se a origem e destino são válidos
    if (tabuleiro[origemLinha][origemColIndex] == ' ' || origemLinha < 0 || origemLinha >= 8 || destinoLinha < 0 || destinoLinha >= 8) {
        printf("Movimento inválido!\n");
        return 0;
    }

    // Realiza o movimento
    tabuleiro[destinoLinha][destinoColIndex] = tabuleiro[origemLinha][origemColIndex];
    tabuleiro[origemLinha][origemColIndex] = ' '; // Limpa a posição original
    return 1;
}

// Função principal para jogar
int main() {
    char tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    char origemCol, destinoCol;
    int origemLinha, destinoLinha;
    char jogador = 'W'; // Começa com as peças brancas

    inicializarTabuleiro(tabuleiro);

    while (1) {
        imprimirTabuleiro(tabuleiro);
        printf("Jogador %c, insira seu movimento (exemplo: e2 e4): ", jogador);
        scanf(" %c%d %c%d", &origemCol, &origemLinha, &destinoCol, &destinoLinha);

        origemLinha = TAMANHO_TABULEIRO - origemLinha;  // Ajuste para o índice do array
        destinoLinha = TAMANHO_TABULEIRO - destinoLinha;

        if (moverPeca(tabuleiro, origemCol, origemLinha, destinoCol, destinoLinha)) {
            // Alterna o jogador
            jogador = (jogador == 'W') ? 'B' : 'W';
        }
    }

    return 0;
}
