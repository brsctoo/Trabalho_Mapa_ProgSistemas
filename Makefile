# Makefile constroi o projeto de teste do mapa, compilando os arquivos com flag -Wall. C
# Compila também os módulos do draw_map, para desenhar o mapa no final do teste.

CC = gcc

CFLAGS = -Wall

BUILD_DIR = build

all: $(BUILD_DIR)/test_map

$(BUILD_DIR)/test_map: $(BUILD_DIR)/test_map.o $(BUILD_DIR)/map.o
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/test_map $(BUILD_DIR)/test_map.o $(BUILD_DIR)/map.o

$(BUILD_DIR)/test_map.o: test_map.c map.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c test_map.c -o $(BUILD_DIR)/test_map.o

$(BUILD_DIR)/map.o: map.c map.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c map.c -o $(BUILD_DIR)/map.o

clean:
	rm -rf $(BUILD_DIR)
