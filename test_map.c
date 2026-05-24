#include <assert.h>
#include <stdio.h>
#include "map.h"

int main(void) {
    // Teste da criação e das dimensões do mapa
    Map *m = map_create(5, 5);
    assert(m != NULL);
    assert(map_rows(m) == 5);
    assert(map_cols(m) == 5);
    printf("Mapa criado com tamanhos corretos\n");

    // Teste do estado inicial
    assert(map_get(m, 0, 0) == OPEN);
    assert(map_get(m, 4, 4) == OPEN);
    printf("Mapa inicializado corretamente\n");

    // Teste de modificação -  Adicionando caracteres personalizados
    map_set(m, 1, 1, WALL);
    map_set(m, 2, 2, B);
    map_set(m, 3, 4, M);

    assert(map_get(m, 1, 1) == WALL);
    assert(map_get(m, 2, 2) == B);
    assert(map_get(m, 3, 4) == M);
    printf("Mapa modificado corretamente\n");

    // Teste - Ciclo escrita/leitura
    const char *nome_arquivo = "map_test_temp.txt";
    FILE *out = fopen(nome_arquivo, "w");
    assert(out != NULL);

    fprintf(out, "%d %d\n", map_rows(m), map_cols(m));
    map_print(m, out); // Salva o desenho no arquivo

    fclose(out);

    Map *m_load = map_load(nome_arquivo);
    assert(m_load != NULL);
    assert(map_rows(m_load) == 5);
    assert(map_cols(m_load) == 5);
    assert(map_get(m_load, 1, 1) == WALL);
    assert(map_get(m_load, 2, 2) == B);
    assert(map_get(m_load, 3, 4) == M);
    printf("Mapa salvo e carregado corretamente\n");

    // Teste do Free
    map_free(m);
    map_free(m_load);

    printf("\nTodos os testes passaram\n");
    return 0;
}
