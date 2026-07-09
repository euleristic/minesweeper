SOURCES = main.c render.c game.c
OBJECTS = $(SOURCES:.c=.o)
HEADER_DEPS = $(SOURCES:.c=.d)

COMPILE_FLAGS = -O3 -std=c23 -I include -Wall -Wextra -Wpedantic -Werror
LINK_FLAGS = -O3

WIN_CC = x86_64-w64-mingw32-gcc
WIN_COMPILE_FLAGS = $(COMPILE_FLAGS) -I cross/include
WIN_LINK_FLAGS = $(LINK_FLAGS) -L cross/lib

.PHONY: minesweeper minesweeper.exe play clean

minesweeper: build/minesweeper

minesweeper.exe: build/minesweeper.exe

play: minesweeper
	build/minesweeper

build/minesweeper: $(addprefix build/, $(OBJECTS))
	clang $(LINK_FLAGS) $^ -lSDL3 -lSDL3_ttf -o $@

build/minesweeper.exe: $(addprefix build/win/, $(OBJECTS))
	$(WIN_CC) $(WIN_LINK_FLAGS) $^ -lSDL3 -lSDL3_ttf -o $@

-include $(addprefix build/, $(HEADER_DEPS))
-include $(addprefix build/win/, $(HEADER_DEPS))

build/%.o: src/%.c
	@mkdir -p build
	clang $(COMPILE_FLAGS) -MMD -MP -c $< -o $@

build/win/%.o: src/%.c
	@mkdir -p build/win
	$(WIN_CC) $(WIN_COMPILE_FLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build/*
