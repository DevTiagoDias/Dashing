PROJECT_NAME = jogo
CC           = gcc
SRC_DIR      = src
INC_DIR      = src
BUILD_DIR    = build
RAYLIB_DIR   = libs/raylib/src

# Mapa padrao e argumentos de execucao (deixe RUN_ARGS vazio se o mapa for fixo no codigo)
MAPA         = mapas/mapa1.txt
RUN_ARGS    ?=

# Cartoes para o nome do zip: make zip CARTAO1=00609121 CARTAO2=000XXXXX
CARTAO1     ?= 00000000
CARTAO2     ?= 00000000
ZIP          = TF_$(CARTAO1)_$(CARTAO2).zip

# Flags do enunciado (Secao 2): -std=c11 -Wall -Wextra
CFLAGS  = -std=c11 -Wall -Wextra -g -MMD -MP -I$(INC_DIR)
LDFLAGS =

# Usa a Raylib local apenas se ela existir (nos laboratorios vem do sistema)
ifneq ($(wildcard $(RAYLIB_DIR)/raylib.h),)
CFLAGS  += -I$(RAYLIB_DIR)
LDFLAGS += -L$(RAYLIB_DIR)
endif

# Fontes em src/ e em subpastas (ex.: src/player/player.c)
SRCS = $(wildcard $(SRC_DIR)/*.c) $(wildcard $(SRC_DIR)/*/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
DEPS = $(OBJS:.o=.d)

ifeq ($(OS),Windows_NT)
	TARGET  = $(PROJECT_NAME).exe
	LDLIBS  = -lraylib -lopengl32 -lgdi32 -lwinmm
	RM      = del /Q /F
	RMDIR   = rmdir /S /Q
	RUN_CMD = $(TARGET)
else
	TARGET  = $(PROJECT_NAME)
	RM      = rm -f
	RMDIR   = rm -rf
	RUN_CMD = ./$(TARGET)
	ifeq ($(shell uname -s),Darwin)
		# macOS (Homebrew), como no enunciado
		CFLAGS += $(shell pkg-config --cflags raylib)
		LDLIBS  = $(shell pkg-config --libs raylib)
	else
		# Linux e WSL: lista completa de bibliotecas exigida no enunciado
		LDLIBS  = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
	endif
endif

.PHONY: all run check zip clean

all: $(TARGET)

# Linkagem final
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS) $(LDLIBS)

# Compilacao de cada .c para .o dentro de build/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
ifeq ($(OS),Windows_NT)
	@if not exist "$(dir $@)" mkdir "$(dir $@)"
else
	@mkdir -p $(dir $@)
endif
	$(CC) $(CFLAGS) -c $< -o $@

# Compila (se houver alteracoes) e roda o jogo
run: all
	$(RUN_CMD) $(RUN_ARGS)

# Verificacao de entrega (R12): compila do zero, tratando qualquer aviso como erro
check:
	$(CC) -std=c11 -Wall -Wextra -Werror -I$(INC_DIR) -o $(BUILD_DIR)_check $(SRCS) $(LDFLAGS) $(LDLIBS)
	@$(RM) $(BUILD_DIR)_check
	@echo "OK: compilacao sem avisos."

# Empacota a entrega no formato exigido (Secao 10): Linux/WSL
zip: clean
	zip -r $(ZIP) $(SRC_DIR) mapas README.md relatorio.pdf apresentacao.pdf -x '*.o' '*.d'
	@echo "Gerado: $(ZIP)"

# Limpa build/ e o executavel
clean:
ifeq ($(OS),Windows_NT)
	@if exist "$(BUILD_DIR)" $(RMDIR) "$(BUILD_DIR)"
	@if exist "$(TARGET)" $(RM) "$(TARGET)"
else
	$(RMDIR) $(BUILD_DIR) $(TARGET)
endif

# Dependencias dos .h geradas automaticamente
-include $(DEPS)