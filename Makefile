# Makefile constroi o projeto de teste do mapa, compilando os arquivos com flag -Wall. C
# Compila também os módulos do draw_map, para desenhar o mapa no final do teste.

CC = gcc
CFLAGS = -Wall

BUILD_DIR = build

all: $(BUILD_DIR)/test_map $(BUILD_DIR)/draw_map

# Parte do Teste

$(BUILD_DIR)/test_map: $(BUILD_DIR)/test_map.o $(BUILD_DIR)/map.o
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/test_map $(BUILD_DIR)/test_map.o $(BUILD_DIR)/map.o

$(BUILD_DIR)/test_map.o: test_map.c map.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c test_map.c -o $(BUILD_DIR)/test_map.o

# Parte do Desenho

$(BUILD_DIR)/draw_map: $(BUILD_DIR)/draw_map.o $(BUILD_DIR)/map.o $(BUILD_DIR)/rpng.o
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/draw_map $(BUILD_DIR)/draw_map.o $(BUILD_DIR)/map.o $(BUILD_DIR)/rpng.o

$(BUILD_DIR)/draw_map.o: draw_map/draw_map.c map.h draw_map/rpng.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c draw_map/draw_map.c -o $(BUILD_DIR)/draw_map.o

$(BUILD_DIR)/rpng.o: draw_map/rpng.c draw_map/rpng.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c draw_map/rpng.c -o $(BUILD_DIR)/rpng.o

# Módulo do mapa

$(BUILD_DIR)/map.o: map.c map.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c map.c -o $(BUILD_DIR)/map.o

clean:
	rm -rf $(BUILD_DIR)
