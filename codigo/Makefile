# compilador
CC = gcc

# diretórios
SRC_DIR = src
INC_DIR = include
OBJ_DIR = build

# executável
TARGET = fnd

# flags de compilação
CFLAGS = -Wall -Wextra -g -I$(INC_DIR) -MMD -MP

# arquivos fonte
SOURCES = $(wildcard $(SRC_DIR)/*.c)

# arquivos obejto
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

# arquivos de dependência
DEPS = $(OBJECTS:.o=.d)

# regra principal
all: $(TARGET)

# linkedição
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

# compilação
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# inclusão das dependências
-include $(DEPS)

# limpeza
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# recompilação
rebuild: clean all

.PHONY: all clean rebuild