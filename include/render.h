#ifndef RENDER_H
#define RENDER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CELL_WIDTH 30.0f
#define CELL_BORDER 5.0f
#define MARGIN 10.0f
#define HEADER 100.0f

#define TEXTS_LEN 8
#define FONT_SIZE 24
#define FONT_PATH "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"

typedef struct SDL_Renderer SDL_Renderer;
typedef struct TTF_TextEngine TTF_TextEngine;
typedef struct TTF_Text TTF_Text;
typedef struct TTF_Font TTF_Font;
typedef struct game_t game_t;

typedef struct {
    SDL_Renderer *renderer;
    TTF_Font *font;
    TTF_Text *number_texts[9];
} game_renderer;

void generate_texts(TTF_TextEngine *text_engine, TTF_Text **texts, TTF_Font* font);

void draw_screen(SDL_Renderer *renderer, TTF_Text **texts, game_t *game, uint8_t *selected_cell);

#endif // RENDER_H
