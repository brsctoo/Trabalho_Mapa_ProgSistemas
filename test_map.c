#include <assert.h>
#include <stdio.h>
#include "map.h"

int main(void) {
    Map *m = map_create(5, 5);
    assert(m != NULL);
    printf("Mapa criado com tamanhos corretos\n");

    map_print(m, stdout);

    Map *m_load = map_load("map.txt");
    map_print(m_load, stdout);

    return 0;
}
