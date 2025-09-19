#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PALAVRAS 10
#define MAX_TAMANHO 100

// Estrutura para representar uma palavra no tabuleiro
typedef struct {
    int x, y; // Posição inicial
    int direcao; // Direção da palavra (0: horizontal, 1: vertical, 2: diagonal)
    char palavra[MAX_TAMANHO]; // Palavra
} Palavra;

// Função para gerar uma letra aleatória
char gerarLetraAleatoria() {
    return 'A' + rand() % 26;
}

// Função para criar o tabuleiro
void criarTabuleiro(char tabuleiro[][MAX_TAMANHO], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            tabuleiro[i][j] = gerarLetraAleatoria();
        }
    }
}

// Função para inserir uma palavra no tabuleiro
int inserirPalavra(char tabuleiro[][MAX_TAMANHO], int n, Palavra palavra) {
    int x = palavra.x;
    int y = palavra.y;
    int direcao = palavra.direcao;
    char *palavraStr = palavra.palavra;

    if (direcao == 0) { // Horizontal
        if (y + strlen(palavraStr) > n) return 0;
        for (int i = 0; i < strlen(palavraStr); i++) {
            tabuleiro[x][y + i] = palavraStr[i];
        }
    } else if (direcao == 1) { // Vertical
        if (x + strlen(palavraStr) > n) return 0;
        for (int i = 0; i < strlen(palavraStr); i++) {
            tabuleiro[x + i][y] = palavraStr[i];
        }
    } else if (direcao == 2) { // Diagonal
        if (x + strlen(palavraStr) > n || y + strlen(palavraStr) > n) return 0;
        for (int i = 0; i < strlen(palavraStr); i++) {
            tabuleiro[x + i][y + i] = palavraStr[i];
        }
    }

    return 1;
}

// Função para buscar uma palavra no tabuleiro
int buscarPalavra(char tabuleiro[][MAX_TAMANHO], int n, char *palavra) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // Verificar horizontal
            if (j + strlen(palavra) <= n) {
                int achou = 1;
                for (int k = 0; k < strlen(palavra); k++) {
                    if (tabuleiro[i][j + k] != palavra[k]) {
                        achou = 0;
                        break;
                    }
                }
                if (achou) {
                    printf("Palavra encontrada na posição (%d, %d) na direção horizontal\n", i, j);
                    // Destacar a palavra no tabuleiro
                    for (int k = 0; k < strlen(palavra); k++) {
                        tabuleiro[i][j + k] = '*';
                    }
                    return 1;
                }
            }

            // Verificar vertical
            if (i + strlen(palavra) <= n) {
                int achou = 1;
                for (int k = 0; k < strlen(palavra); k++) {
                    if (tabuleiro[i + k][j] != palavra[k]) {
                        achou = 0;
                        break;
                    }
                }
                if (achou) {
                    printf("Palavra encontrada na posição (%d, %d) na direção vertical\n", i, j);
                    // Destacar a palavra no tabuleiro
                    for (int k = 0; k < strlen(palavra); k++) {
                        tabuleiro[i + k][j] = '*';
                    }
                    return 1;
                }
            }

            // Verificar diagonal
            if (i + strlen(palavra) <= n && j + strlen(palavra) <= n) {
                int achou = 1;
                for (int k = 0; k < strlen(palavra); k++) {
                    if (tabuleiro[i + k][j + k] != palavra[k]) {
                        achou = 0;
                        break;
                    }
                }