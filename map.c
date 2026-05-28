#include "map.h"
#include <string.h>

Map *map_create(int rows, int cols) {
    /*
     * Cria um mapa vazio com o tamanho fornecido:
     * - Retorna um ponteiro para o mapa. -> Endereço de memória onde a estrutura Map está alocada;
     * - Retorna NULL se as dimensões forem inválidas ou se ocorrer um erro de alocação.
    */

    if (rows <= 0 || cols <= 0) return NULL;

    Map *m; // Declara um ponteiro para Map.
    m = malloc(sizeof(Map)); // A variável m é um endereço de memória do tamanho Map bytes.
    if (!m) return NULL; // Retorna NULL se a alocação falhar.

    // *m pega o valor armazenado no endereço de memória apontado por m.
    (*m).rows = rows;
    (*m).cols = cols;

    (*m).grid = malloc(rows * sizeof(char *));
    if (!(*m).grid) {
        // Se a alocação falhar, libera o mapa e retorna NULL.
        free(m);
        return NULL;
    }

    for(int i = 0; i < rows; i++) {
        (*m).grid[i] = malloc(cols * sizeof(char)); // A variável (*m).grid[i] é um endereço do tamanho cols * sizeof(char) bytes.
        memset((*m).grid[i], OPEN, cols); // Preenche a linha i com ('.').
    }
    return m;
}

int map_rows(const Map *m) {
    /* Retorna o número de linhas do mapa. Retorna 0 se m for NULL. */

    if (!m) return 0;
    return (*m).rows;
}

int map_cols(const Map *m) {
  /* Retorna o número de colunas do mapa. Retorna 0 se m for NULL. */

    if (!m) return 0;
    return (*m).cols;
}

char map_get(const Map *m, int r, int c) {
    /* Retorna o caractere na posição (r,c) e '\0' se for fora dos limites */

    if (!m || r < 0 || r >= (*m).rows || c < 0 || c >= (*m).cols) {
        return '\0';
    }

    return (*m).grid[r][c];
}

void map_set(Map *m, int r, int c, char c_novo) {
    /* Define o caractere na posição (r, c). Não faz nada se fora dos limites. */

    if (!m || r < 0 || r >= (*m).rows || c < 0 || c >= (*m).cols) {
        printf("Erro");
        return;
    }

    (*m).grid[r][c] = c_novo;
}

void map_print(const Map *m, FILE *out) {
    /* Printa o mapa. Não faz nada se não tiver mapa ou se não tiver onde mostrar o mapa */

    if (!m || !out) return;

    for (int i = 0; i < (*m).rows; i++) {
        for (int j = 0; j < (*m).cols; j++) {
          fprintf(out, "%c", (*m).grid[i][j]);
        }
        fprintf(out, "\n");
    }
}

void map_free(Map *m) {
    /* Libera todos os recursos do mapa */

    if (!m) return;

    for (int i = 0; i < (*m).rows; i++) {
        free((*m).grid[i]);
    }

    free((*m).grid);
    free(m);
}

Map *map_load(const char *filename) {
    /* Carrega um mapa de um arquivo de texto. Retorna NULL se ocorrer um erro. */

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo: %s\n", filename);
        return NULL;
    }

    int rows, cols;
    fscanf(file, "%d %d\n", &rows, &cols);

    Map *m = map_create(rows, cols);
    if (!m) {
        fclose(file);
        return NULL;
    }

    // Lê o mapa do arquivo e preenche *m. Retorna NULL se o formato do arquivo for inválido.
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            char character;

            // fscanf retorna o número de itens lidos com sucesso.
            if (fscanf(file, " %c", &character) != 1) {
                map_free(m);
                fclose(file);
                return NULL;
            }
            map_set(m, i, j, character);
        }
    }

    fclose(file);
    return m;
}
