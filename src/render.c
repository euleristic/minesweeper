#include "render.h"

#include "game.h"

#include <stdio.h>

#include "SDL3/SDL_render.h"
#include "SDL3_ttf/SDL_ttf.h"

#include "utils.h"

#define BACKGROUND_COLOR 0.8f, 0.8f, 0.8f, 1.0f

#define LIGHT_GREY 0.7f, 0.7f, 0.7f, 1.0f
#define MID_GREY 0.5f, 0.5f, 0.5f, 1.0f
#define DARK_GREY 0.3f, 0.3f, 0.3f, 1.0f
#define BLACK 0.0f, 0.0f, 0.0f, 1.0f
#define RED 1.0f, 0.0f, 0.0f, 1.0f

#define HIGHLIGHT 1.0f, 1.0f, 1.0f, 0.3f

#define NUMBER_COLOR 1.0f, 1.0f, 1.0f, 1.0f
#define TEXT_WIDTH 14
#define TEXT_HEIGHT 32

#define SQRT_2 1.4142f
#define OCTAGON_SIDE 8.0f
#define OCTAGON_CATHETUS (OCTAGON_SIDE / SQRT_2)
#define SPIKE_LENGTH 24.0f

#define FLAG_WIDTH 8
#define FLAG_HEIGHT 8
#define FLAGPOLE_OFFSET 2
#define FLAGPOLE_WIDTH 2
#define FLAGPOLE_HEIGHT 16
#define FLAGPOLE_BASE 10

#define CELL_BORDER_WIDTH 2.0f

void generate_texts(TTF_TextEngine *text_engine, TTF_Text **texts, TTF_Font* font) {
    for (char c = '1'; c <= '8'; ++c) {
        texts[c - '1'] = TTF_CreateText(text_engine, font, &c, 1);
    }
}

void draw_grid(SDL_Renderer *renderer, size_t grid_width, size_t grid_height) {
    const SDL_FRect rect = {
        MARGIN - CELL_BORDER_WIDTH / 2.0f,
        HEADER + MARGIN - CELL_BORDER_WIDTH / 2.0f,
        grid_width * CELL_WIDTH + CELL_BORDER_WIDTH,
        grid_height * CELL_WIDTH + CELL_BORDER_WIDTH
    };

    (void)SDL_SetRenderDrawColorFloat(renderer, DARK_GREY);

    (void)SDL_RenderFillRect(renderer, &rect);
}

void draw_hidden(SDL_Renderer *renderer, float x, float y) {
    const SDL_Vertex lower_triangle[3] = {
        {
            {x, y},
            {LIGHT_GREY},
            {0.0f, 0.0f}
        },
        {
            {x + CELL_WIDTH, y},
            {LIGHT_GREY},
            {0.0f, 0.0f}
        },
        {
            {x, y + CELL_WIDTH},
            {LIGHT_GREY},
            {0.0f, 0.0f}
        },
    };
    (void)SDL_RenderGeometry(renderer, NULL, lower_triangle, 3, NULL, 0);

    const SDL_Vertex upper_triangle[3] = {
        {
            {x + CELL_WIDTH, y + CELL_WIDTH},
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {x + CELL_WIDTH, y},
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {x, y + CELL_WIDTH},
            {DARK_GREY},
            {0.0f, 0.0f}
        },
    };

    (void)SDL_RenderGeometry(renderer, NULL, upper_triangle, 3, NULL, 0);

    const SDL_FRect rect = {
        x + CELL_BORDER,
        y + CELL_BORDER,
        CELL_WIDTH - CELL_BORDER * 2.0f,
        CELL_WIDTH - CELL_BORDER * 2.0f
    };

    (void)SDL_SetRenderDrawColorFloat(renderer, MID_GREY);

    (void)SDL_RenderFillRect(renderer, &rect);
}

void draw_mine(SDL_Renderer *renderer, float x, float y) {
    const SDL_Vertex octagon_vertices[] = {
        {
            {
                x + (CELL_WIDTH / 2.0f) - (OCTAGON_SIDE / 2.0f) - OCTAGON_CATHETUS,
                y + (CELL_WIDTH / 2.0f) - (OCTAGON_SIDE / 2.0f),
            },
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {
                x + (CELL_WIDTH / 2.0f) - (OCTAGON_SIDE / 2.0f),
                y + (CELL_WIDTH / 2.0f) - (OCTAGON_SIDE / 2.0f) - OCTAGON_CATHETUS,
            },
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {
                x + (CELL_WIDTH / 2.0f) + (OCTAGON_SIDE / 2.0f),
                y + (CELL_WIDTH / 2.0f) - (OCTAGON_SIDE / 2.0f) - OCTAGON_CATHETUS,
            },
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {
                x + (CELL_WIDTH / 2.0f) + (OCTAGON_SIDE / 2.0f) + OCTAGON_CATHETUS,
                y + (CELL_WIDTH / 2.0f) - (OCTAGON_SIDE / 2.0f),
            },
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {
                x + (CELL_WIDTH / 2.0f) + (OCTAGON_SIDE / 2.0f) + OCTAGON_CATHETUS,
                y + (CELL_WIDTH / 2.0f) + (OCTAGON_SIDE / 2.0f),
            },
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {
                x + (CELL_WIDTH / 2.0f) + (OCTAGON_SIDE / 2.0f),
                y + (CELL_WIDTH / 2.0f) + (OCTAGON_SIDE / 2.0f) + OCTAGON_CATHETUS,
            },
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {
                x + (CELL_WIDTH / 2.0f) - (OCTAGON_SIDE / 2.0f),
                y + (CELL_WIDTH / 2.0f) + (OCTAGON_SIDE / 2.0f) + OCTAGON_CATHETUS,
            },
            {DARK_GREY},
            {0.0f, 0.0f}
        },
        {
            {
                x + (CELL_WIDTH / 2.0f) - (OCTAGON_SIDE / 2.0f) - OCTAGON_CATHETUS,
                y + (CELL_WIDTH / 2.0f) + (OCTAGON_SIDE / 2.0f),
            },
            {DARK_GREY},
            {0.0f, 0.0f}
        },
    };

    const int octagon_indices[] = {0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 5, 0, 5, 6, 0, 6, 7};

    SDL_RenderGeometry(renderer, NULL, octagon_vertices, 8, octagon_indices, 3 * 6);

    (void)SDL_SetRenderDrawColorFloat(renderer, DARK_GREY);
}

void draw_flag(SDL_Renderer *renderer, float x, float y) {
    const SDL_FRect flagpole = {
        x + CELL_WIDTH / 2.0f + FLAGPOLE_OFFSET - FLAGPOLE_WIDTH / 2.0f,
        y + CELL_WIDTH / 2.0f - FLAGPOLE_HEIGHT / 2.0f,
        FLAGPOLE_WIDTH,
        FLAGPOLE_HEIGHT
    };

    (void)SDL_SetRenderDrawColorFloat(renderer, BLACK);
    (void)SDL_RenderFillRect(renderer, &flagpole);

    const SDL_FRect flagpole_base = {
        x + CELL_WIDTH / 2.0f + FLAGPOLE_OFFSET - FLAGPOLE_BASE / 2.0f,
        y + CELL_WIDTH / 2.0f + FLAGPOLE_HEIGHT / 2.0f - FLAGPOLE_WIDTH / 2.0f,
        FLAGPOLE_BASE,
        FLAGPOLE_WIDTH
    };

    (void)SDL_RenderFillRect(renderer, &flagpole_base);

    const SDL_Vertex flag[3] = {
        {
            {
                x + CELL_WIDTH / 2.0f + FLAGPOLE_OFFSET,
                y + CELL_WIDTH / 2.0f - FLAGPOLE_HEIGHT / 2.0f
            },
            {RED},
            {0.0f, 0.0f}
        },
        {
            {
                x + CELL_WIDTH / 2.0f + FLAGPOLE_OFFSET,
                y + CELL_WIDTH / 2.0f - FLAGPOLE_HEIGHT / 2.0f + FLAG_HEIGHT
            },
            {RED},
            {0.0f, 0.0f}
        },
        {
            {
                x + CELL_WIDTH / 2.0f + FLAGPOLE_OFFSET - FLAG_WIDTH,
                y + CELL_WIDTH / 2.0f - FLAGPOLE_HEIGHT / 2.0f + FLAG_HEIGHT
            },
            {RED},
            {0.0f, 0.0f}
        }
    };

    (void)SDL_RenderGeometry(renderer, NULL, flag, 3, NULL, 0);
}

void draw_number(SDL_Renderer *renderer, TTF_Text **texts, int number, float x, float y) {
    (void)SDL_SetRenderDrawColorFloat(renderer, NUMBER_COLOR);
    TTF_Text *text = texts[number - 1];

    (void)TTF_DrawRendererText(
        text,
        x + (TEXT_WIDTH) * 0.5f,
        y + (TEXT_HEIGHT - CELL_WIDTH) * 0.5f
    );
}

void highlight_cell(SDL_Renderer *renderer, float x, float y) {
    const SDL_FRect rect = { x, y, CELL_WIDTH, CELL_WIDTH };
    (void)SDL_SetRenderDrawColorFloat(renderer, HIGHLIGHT);

    (void)SDL_RenderFillRect(renderer, &rect);
}

void draw_cell(SDL_Renderer *renderer, TTF_Text **texts, uint8_t state, float x, float y) {
    const SDL_FRect rect = {
        x + CELL_BORDER_WIDTH / 2.0f,
        y + CELL_BORDER_WIDTH / 2.0f,
        CELL_WIDTH - CELL_BORDER_WIDTH,
        CELL_WIDTH - CELL_BORDER_WIDTH
    };

    (void)SDL_SetRenderDrawColorFloat(renderer, MID_GREY);
    (void)SDL_RenderFillRect(renderer, &rect);

    if (state & HIDDEN_BIT) {
        draw_hidden(renderer, x, y);
        if (state & FLAGGED_BIT) {
            draw_flag(renderer, x, y);
        }
    }
    else {
        uint8_t value = state & VALUE_MASK;
        if (1 <= value && value <= 8) {
            draw_number(renderer, texts, value, x, y);
        }
        else if (value == MINE) {
            draw_mine(renderer, x, y);
        }
    }
}

void draw_screen(SDL_Renderer *renderer, TTF_Text **texts, game_t *game, uint8_t *selected_cell) {
    SDL_SetRenderDrawColorFloat(renderer, BACKGROUND_COLOR);
    SDL_RenderClear(renderer);

    draw_grid(renderer, game->width, game->height);

    for (size_t i = 0; i < game->width; ++i) {
        for (size_t j = 0; j < game->height; ++j) {
            draw_cell(
                renderer,
                texts,
                game->grid[j * game->width + i],
                MARGIN + (float)(i) * CELL_WIDTH,
                HEADER + MARGIN + (float)(j) * CELL_WIDTH
            );
        }
    }

    if (selected_cell) {
        int x = (selected_cell - game->grid) % game->width;
        int y = (selected_cell - game->grid) / game->width;
        highlight_cell(
            renderer,
            MARGIN + (float)x * CELL_WIDTH,
            HEADER + MARGIN + (float)y * CELL_WIDTH
        );
        if (game->held_buttons == (MOUSE_LEFT_HELD | MOUSE_RIGHT_HELD)) {
            for (int i = MAX(x - 1, 0); i <= MIN(x + 1, (int)game->width - 1); ++i) {
                for (int j = MAX(y - 1, 0); j <= MIN(y + 1, (int)game->height - 1); ++j) {
                    if (i == x && j == y) {
                        continue;
                    }
                    uint8_t adj_cell = game->grid[j * game->width + i];
                    if ((adj_cell & HIDDEN_BIT) && !(adj_cell & FLAGGED_BIT)) {
                        highlight_cell(
                            renderer,
                            MARGIN + (float)i * CELL_WIDTH,
                            HEADER + MARGIN + (float)j * CELL_WIDTH
                        );
                    }
                }
            }
        }
    }

    SDL_RenderPresent(renderer);
}
