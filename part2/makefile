CC := gcc
NASM := nasm
SRC := src
BIN := bin
TARGET := matrix
CFLAGS := -std=gnu11 -O0 -g -Wall -Wextra
ASFLAGS := -f elf64 -g -F dwarf
ARGS ?= 2 3 4 1 10
DEBUG ?= 0

C_SRC := $(wildcard $(SRC)/*.c)
ASM_SRC := $(wildcard $(SRC)/*.asm)
C_OBJ := $(patsubst $(SRC)/%.c,$(BIN)/%.o,$(C_SRC))
ASM_OBJ := $(patsubst $(SRC)/%.asm,$(BIN)/%.o,$(ASM_SRC))
PROGRAM := $(BIN)/$(TARGET)

.PHONY: all run clean

all: $(PROGRAM)

$(PROGRAM): $(C_OBJ) $(ASM_OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

$(BIN)/%.o: $(SRC)/%.c | $(BIN)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BIN)/%.o: $(SRC)/%.asm | $(BIN)
	$(NASM) $(ASFLAGS) $< -o $@

$(BIN):
	mkdir -p $@

run: $(PROGRAM)
ifeq ($(DEBUG),1)
	gdb -nx -q -ex 'break multiply' -ex run --args ./$(PROGRAM) $(ARGS)
else
	./$(PROGRAM) $(ARGS)
endif

clean:
	rm -f $(C_OBJ) $(ASM_OBJ) $(C_OBJ:.o=.d) $(PROGRAM)

-include $(C_OBJ:.o=.d)
