NASM := nasm
ASFLAGS := -f elf64 -g -F dwarf

.PHONY: all run clean

all: symmetry

symmetry: symmetry.o
	$(LD) -z noexecstack $< -o $@

symmetry.o: symmetry.asm
	$(NASM) $(ASFLAGS) $< -o $@

run: symmetry
	./symmetry

clean:
	rm -f symmetry symmetry.o
