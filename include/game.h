#ifndef GAME_H
#define GAME_H

#include <stddef.h>
#include <stdint.h>

#define MINE 0x09
#define VALUE_MASK 0x0f
#define HIDDEN_BIT 0x10
#define FLAGGED_BIT 0x20

#define MOUSE_LEFT_HELD 0x01
#define MOUSE_RIGHT_HELD 0x02

typedef enum : uint8_t {
    GAME_STATE_RESET,
    GAME_STATE_SWEEPING,
    GAME_STATE_WON,
    GAME_STATE_LOST
} game_state;

typedef struct game_t {
    uint8_t *grid;
    size_t width;
    size_t height;
    size_t mine_count;
    short flags_left;
    game_state state;
    uint8_t held_buttons;
} game_t;

game_t game_init(size_t width, size_t height, size_t mine_count);
void game_reset(game_t *game);
void game_cleanup(game_t *game);

size_t remaining_adj_mines(game_t* game, uint8_t *cell, size_t *index_buffer);
bool game_won(game_t *game);

void handle_mouse_down(game_t *game, uint8_t button, uint8_t *selected_cell);
void handle_mouse_up(game_t *game, uint8_t button, uint8_t *selected_cell);

#endif // GAME_H
