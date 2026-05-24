#include <assert.h>
#include <stdio.h>
#include "map.h"

int main(void) {
    // Teste da criação e das dimensões do mapa
    Map *m = map_create(12, 12);
    assert(m != NULL);
    assert(map_rows(m) == 12);
    assert(map_cols(m) == 12);
    printf("Mapa criado com tamanhos corretos\n");

    // Teste do estado inicial
    assert(map_get(m, 0, 0) == OPEN);
    assert(map_get(m, 11, 11) == OPEN);
    printf("Mapa inicializado corretamente\n");
    map_print(m, stdout); // Mostra o desenho no terminal
    printf("\n");

    // Teste de modificação -  Adicionando caracteres personalizados
    for (int i = 0; i < 12; i++) {
        if (i == 0 || i == 11) {
            for (int j = 0; j < 12; j++) {
                map_set(m, j, i, WALL);
            }
        }
        else {
            map_set(m, 0, i, WALL);
            map_set(m, 11, i, WALL);
        }
    }

    map_set(m, 2, 3, M);
    map_set(m, 2, 4, A);
    map_set(m, 2, 5, P);
    map_set(m, 2, 6, A);

    map_set(m, 2, 8, C);

    map_set(m, 4, 8, CHERRY);

    map_set(m, 5, 4, RIGHT_SOLDIER);
    map_set(m, 5, 7, PLATE);
    map_set(m, 5, 8, PLATE);
    map_set(m, 5, 9, PLATE);

    map_set(m, 6, 2, PLATE);
    map_set(m, 6, 3, PLATE);

    map_set(m, 10, 8, LEFT_SKELETON);

    map_set(m, 10, 2, SPIKE);
    map_set(m, 10, 3, SPIKE);
    map_set(m, 10, 4, SPIKE);
    map_set(m, 10, 5, SPIKE);

    printf("Mapa modificado corretamente\n");

    // Teste - Ciclo escrita/leitura
    const char *nome_arquivo = "map_test_temp.txt";
    FILE *out = fopen(nome_arquivo, "w");
    assert(out != NULL);

    fprintf(out, "%d %d\n", map_rows(m), map_cols(m));
    map_print(m, out); // Salva o desenho no arquivo
    map_print(m, stdout); // Mostra o desenho no terminal
    printf("\n");

    fclose(out);

    Map *m_load = map_load(nome_arquivo);
    assert(m_load != NULL);
    assert(map_rows(m_load) == 12);
    assert(map_cols(m_load) == 12);
    assert(map_get(m_load, 4, 8) == CHERRY);
    assert(map_get(m_load, 3, 3) == OPEN);
    assert(map_get(m_load, 0, 0) == WALL);
    printf("Mapa salvo e carregado corretamente\n");

    // Teste do Free
    map_free(m);
    map_free(m_load);

    printf("\nTodos os testes passaram\n");
    return 0;
}
