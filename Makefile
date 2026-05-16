# Compilador e Flags
CC = gcc
CFLAGS = -Wall -O3 -I./include -fopenmp
LIBS = -lm -fopenmp

# Estrutura de Diretórios atualizada
SRC_DIR = src
OBJ_DIR = bin/obj
BIN_DIR = bin

# Busca todos os arquivos .c na pasta src/
SRCS = $(wildcard $(SRC_DIR)/*.c)

# Transforma a lista de .c em uma lista de .o na pasta obj/
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Nome do executável final
TARGET = $(BIN_DIR)/main

# Regra principal
all: directories $(TARGET)

# Cria as pastas se elas não existirem
directories:
	@mkdir -p $(OBJ_DIR)

# Regra para "linkar" os arquivos .o e gerar o executável final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Regra para compilar os arquivos .c em arquivos .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpeza
clean:
	rm -rf $(BIN_DIR)