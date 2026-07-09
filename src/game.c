#include "game.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "utils.h"

#define MOUSE_LEFT 1
#define MOUSE_RIGHT 3

game_t game_init(size_t width, size_t height, size_t mine_count) {
    game_t game = {
        .grid = (uint8_t*)malloc(width * height),
        .width = width,
        .height = height,
        .mine_count = mine_count,
        .held_buttons = 0
    };

    game_reset(&game);

    return game;
}

void game_reset(game_t *game) {
    memset(game->grid, HIDDEN_BIT, game->width * game->height);
    game->state = GAME_STATE_RESET;
    game->held_buttons = 0;
    game->flags_left = game->mine_count;
}

void game_cleanup(game_t *game) {
    free(game->grid);
}

bool game_won(game_t *game) {
    for (size_t i = 0; i < game->width * game->height; ++i) {
        if ((game->grid[i] & HIDDEN_BIT) && (game->grid[i] & VALUE_MASK) != MINE) {
            return false;
        }
    }
    return true;
}

void generate_grid(game_t *game, size_t selected_x, size_t selected_y) {
    srand(time(NULL));
    size_t *available_cells = (size_t*)malloc(sizeof(size_t) * game->width * game->height);
    if (!available_cells) {
        perror("Could not allocate available_cells");
        exit(EXIT_FAILURE);
    }

    size_t count = 0;
    for (size_t i = 0; i < game->width; ++i) {
        for (size_t j = 0; j < game->height; ++j) {
            if (
                (i + 1 != selected_x && i != selected_x && i != selected_x + 1) ||
                (j + 1 != selected_y && j != selected_y && j != selected_y + 1)
            ) {
                available_cells[count++] = j * game->width + i;
            }
        }
    }

    for (size_t i = 0; i < game->mine_count; ++i) {
        size_t index = rand() % (count - i);
        game->grid[available_cells[index]] |= MINE;
        for (size_t j = index; j < game->width * game->height - i - 1; ++j) {
            available_cells[j] = available_cells[j + 1];
        }
    }

    free(available_cells);

    for (int x = 0; x < (int)game->width; ++x) {
        for (int y = 0; y < (int)game->height; ++y) {
            if ((game->grid[y * game->width + x] & VALUE_MASK) != MINE) {
                uint8_t count = 0;
                for (int i = MAX(x - 1, 0); i <= MIN(x + 1, (int)game->width - 1); ++i) {
                    for (int j = MAX(y - 1, 0); j <= MIN(y + 1, (int)game->height - 1); ++j) {
                        if ((game->grid[j * game->width + i] & VALUE_MASK) == MINE) {
                            ++count;
                        }
                    }
                }
                game->grid[y * game->width + x] |= count;
            }
        }
    }
}

void reveal_chain(game_t *game, uint8_t *starting_cell) {
    size_t *queue = (size_t*)malloc(2 * sizeof(size_t) * game->width * game->height);
    queue[0] = (starting_cell - game->grid) % game->width;
    queue[1] = (starting_cell - game->grid) / game->width;
    size_t *pos = queue;
    size_t size = 1;

    while (size) {
        for (int i = MAX((int)(*pos) - 1, 0); i <= MIN((int)(*pos) + 1, (int)game->width - 1); ++i) {
            for (int j = MAX((int)(*(pos + 1)) - 1, 0); j <= MIN((int)(*(pos + 1)) + 1, (int)game->height - 1); ++j) {
                uint8_t *cell = game->grid + j * game->width + i;
                if (*cell & HIDDEN_BIT) {
                    if ((*cell & VALUE_MASK) == 0) {
                        *(pos + size * 2) = i;
                        *(pos + size * 2 + 1) = j;
                        ++size;
                    }
                    *cell &= ~HIDDEN_BIT;
                }
            }
        }
        --size;
        pos += 2;
    }
    free(queue);
}

void reveal_cell(game_t *game, uint8_t *cell) {
    *cell &= ~HIDDEN_BIT;
    if ((*cell & VALUE_MASK) == 0) {
        reveal_chain(game, cell);
    }
    if ((*cell & VALUE_MASK) == MINE) {
        game->state = GAME_STATE_LOST;
    }
    else if (game_won(game)) {
        game->state = GAME_STATE_WON;
    }
}

void reveal_surrounding(game_t *game, uint8_t *selected_cell) {
    uint8_t count = 0;
    int x = (selected_cell - game->grid) % game->width;
    int y = (selected_cell - game->grid) / game->width;
    for (int i = MAX(x - 1, 0); i <= MIN(x + 1, (int)game->width - 1); ++i) {
        for (int j = MAX(y - 1, 0); j <= MIN(y + 1, (int)game->height - 1); ++j) {
            uint8_t *cell = game->grid + j * game->width + i;
            if ((*cell & HIDDEN_BIT) && (*cell & FLAGGED_BIT)) {
                ++count;
            }
        }
    }
    if (count == (*selected_cell & VALUE_MASK)) {
        for (int i = MAX(x - 1, 0); i <= MIN(x + 1, (int)game->width - 1); ++i) {
            for (int j = MAX(y - 1, 0); j <= MIN(y + 1, (int)game->height - 1); ++j) {
                uint8_t *cell = game->grid + j * game->width + i;
                if ((*cell & HIDDEN_BIT) && !(*cell & FLAGGED_BIT)) {
                    reveal_cell(game, cell);
                }
            }
        }
    }
}

void handle_mouse_down(game_t *game, uint8_t button, uint8_t *selected_cell) {
    if (selected_cell) {
        if (button == MOUSE_LEFT) {
            game->held_buttons |= MOUSE_LEFT_HELD;
            if ((game->held_buttons & MOUSE_RIGHT_HELD) && !(*selected_cell & HIDDEN_BIT)) {
                reveal_surrounding(game, selected_cell);
            }
            if ((*selected_cell & HIDDEN_BIT) && !(*selected_cell & FLAGGED_BIT)) {
                size_t x = (selected_cell - game->grid) % game->width;
                size_t y = (selected_cell - game->grid) / game->width;
                if (game->state == GAME_STATE_RESET) {
                    generate_grid(game, x, y);
                    game->state = GAME_STATE_SWEEPING;
                }
                reveal_cell(game, selected_cell);
            }
        }
        else if (button == MOUSE_RIGHT) {
            game->held_buttons |= MOUSE_RIGHT_HELD;
            if ((game->held_buttons & MOUSE_LEFT_HELD) && !(*selected_cell & HIDDEN_BIT)) {
                reveal_surrounding(game, selected_cell);
            }
            if (*selected_cell & HIDDEN_BIT) {
                if (*selected_cell & FLAGGED_BIT) {
                    --game->flags_left;
                }
                else {
                    ++game->flags_left;
                }
                *selected_cell ^= FLAGGED_BIT;
            }
        }
    }
}

void handle_mouse_up(game_t *game, uint8_t button, uint8_t *selected_cell) {
    if (button == MOUSE_LEFT) {
        game->held_buttons &= ~MOUSE_LEFT_HELD;
    }
    if (button == MOUSE_RIGHT) {
        game->held_buttons &= ~MOUSE_RIGHT_HELD;
    }
    (void)selected_cell;
}
