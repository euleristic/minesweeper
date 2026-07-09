#include <stdio.h>
#include <stdlib.h>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "game.h"
#include "render.h"

#define FRAME_DURATION (1000 * 1000 * 1000)
#define GRID_WIDTH 24
#define GRID_HEIGHT 20
#define MINE_COUNT 99

#define WINDOW_WIDTH (CELL_WIDTH * GRID_WIDTH + 2.0f * MARGIN)
#define WINDOW_HEIGHT (HEADER + CELL_WIDTH * GRID_HEIGHT + 2.0f * MARGIN)

#define TEXT_WIDTH 14
#define TEXT_HEIGHT 28

#define FRAME_TIME_NS (1000000000 / 60)

int main() {
    int exit_code = EXIT_SUCCESS;

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    TTF_TextEngine *text_engine = NULL;
    TTF_Font *font = NULL;
    TTF_Text *texts[TEXTS_LEN] = {0};

    SDL_Init(SDL_INIT_VIDEO);
    if (!SDL_CreateWindowAndRenderer("Minesweeper", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer)) {
        fprintf(stderr, "Could not create window and renderer: %s\n", SDL_GetError());
        exit_code = EXIT_FAILURE;
        goto Quit;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    TTF_Init();
    text_engine = TTF_CreateRendererTextEngine(renderer);
    if (!text_engine) {
        fprintf(stderr, "Could not create text engine: %s\n", SDL_GetError());
        exit_code = EXIT_FAILURE;
        goto Quit;
    }

    const char font_src[] = {
#       embed FONT_PATH
    };
    font = TTF_OpenFontIO(SDL_IOFromConstMem(font_src, sizeof(font_src)), true, FONT_SIZE);
    if (!font) {
        printf("Failed to open font: %s\n", SDL_GetError());
        goto Quit;
    }

    generate_texts(text_engine, texts, font);

    game_t game = game_init(GRID_WIDTH, GRID_HEIGHT, MINE_COUNT);

    while (1) {
        switch (game.state) {
            case GAME_STATE_RESET: case GAME_STATE_SWEEPING:
                {
                    uint8_t *selected_cell;
                    {
                        float mouse_x, mouse_y;
                        SDL_GetMouseState(&mouse_x, &mouse_y);
                        int translated_x = (int)(mouse_x - MARGIN);
                        int translated_y = (int)(mouse_y - HEADER - MARGIN);
                        if (
                            0 <= translated_x && translated_x < GRID_WIDTH * CELL_WIDTH &&
                            0 <= translated_y && translated_y < GRID_HEIGHT * CELL_WIDTH
                        ) {
                            selected_cell = game.grid +
                                (translated_x / (int)CELL_WIDTH) +
                                (translated_y / (int)CELL_WIDTH) * GRID_WIDTH;
                        }
                        else {
                            selected_cell = NULL;
                        }
                    }

                    SDL_Event e;
                    while (SDL_PollEvent(&e)) {
                        switch (e.type) {
                            case SDL_EVENT_QUIT:
                                goto Quit;
                            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                                handle_mouse_down(&game, e.button.button, selected_cell);
                                break;
                            case SDL_EVENT_MOUSE_BUTTON_UP:
                                handle_mouse_up(&game, e.button.button, selected_cell);
                                break;
                            default:
                                break;
                        }
                    }

                    draw_screen(renderer, texts, &game, selected_cell);
                }
                break;
            case GAME_STATE_WON: case GAME_STATE_LOST:
                {
                    SDL_Window *alert_window = NULL;
                    SDL_Renderer *alert_renderer = NULL;

                    if (!SDL_CreateWindowAndRenderer(
                        game.state == GAME_STATE_WON ? "You won!" : "You lost!",
                        400,
                        300,
                        0,
                        &alert_window,
                        &alert_renderer
                    )) {
                        fprintf(stderr, "Could not create alert window and renderer: %s\n", SDL_GetError());
                        exit_code = EXIT_FAILURE;
                        goto Quit;
                    }
                    bool done = false;
                    while (!done) {
                        SDL_Event e;
                        while (SDL_PollEvent(&e)) {
                            switch (e.type) {
                                case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                                    SDL_DestroyRenderer(alert_renderer);
                                    SDL_DestroyWindow(alert_window);
                                    if (e.window.windowID == SDL_GetWindowID(window)) {
                                        goto Quit;
                                    }
                                    game.state = GAME_STATE_RESET;
                                    game_reset(&game);
                                    done = true;
                                default:
                                    break;
                            }
                        }
                    }
                }
        }
    }

Quit:
    game_cleanup(&game);
    for (TTF_Text** text = texts; text < texts + TEXTS_LEN; ++text) {
        TTF_DestroyText(*text);
    }
    TTF_CloseFont(font);
    TTF_DestroyRendererTextEngine(text_engine);
    TTF_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return exit_code;
}
