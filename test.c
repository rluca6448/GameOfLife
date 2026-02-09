#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include "gameOfLife.h"

#define ROWS 50
#define COLS 60
#define CELL_SIZE 15
#define BTN_ROW_START (ROWS - 12)
#define BTN_ROW_END (ROWS - 4)
#define BTN_COL_LEFT_START (COLS - 48)
#define BTN_COL_LEFT_END (COLS - 40)
#define BTN_COL_MID_START (COLS - 32)
#define BTN_COL_MID_END (COLS - 24)
#define BTN_COL_RIGHT_START (COLS - 16)
#define BTN_COL_RIGHT_END (COLS - 8)
#define SPEED_COL_START (COLS - 58)
#define SPEED_COL_END (COLS - 52)

void handle_click(int x, int y);
void draw_world(SDL_Renderer *r);
void draw_play_pause(SDL_Renderer *r);
void draw_clear(SDL_Renderer *r);
void draw_speed_buttons(SDL_Renderer *r);
void clear_world(void);
void draw_next(SDL_Renderer *r);

int **world;

int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    world = malloc(ROWS * sizeof(int *));
    for (int i = 0; i < ROWS; i++)
    {
        world[i] = calloc(COLS, sizeof(int));
    }

    SDL_Window *window = SDL_CreateWindow(
        "Game of Life",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        COLS * CELL_SIZE,
        ROWS * CELL_SIZE,
        0);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int running = 1;

    SDL_Event e;

    Uint32 last_tick = SDL_GetTicks();

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_QUIT:
                running = 0;
                break;
            case SDL_MOUSEBUTTONDOWN:
                handle_click(e.button.x, e.button.y);
                break;
            case SDL_KEYDOWN:
                if (e.key.keysym.sym == SDLK_SPACE)
                    isPaused = !isPaused;

                if (e.key.keysym.sym == SDLK_c)
                {
                    clear_world();
                }
                break;
            }
        }

        if (!isPaused)
        {
            Uint32 now = SDL_GetTicks();
            if (now - last_tick >= (Uint32)speed)
            {
                updateBoard(world, ROWS - 15, COLS);
                if (printToConsole)
                {
                    printArray(world, ROWS - 15, COLS);
                }
                draw_world(renderer);
                last_tick = now;
            }
        }
        else
        {
            draw_world(renderer);
        }
    }

    freeArr(world, ROWS);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void draw_world(SDL_Renderer *r)
{
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (world[i][j])
            {
                SDL_Rect cell = {
                    j * CELL_SIZE,
                    i * CELL_SIZE,
                    CELL_SIZE,
                    CELL_SIZE};
                SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
                SDL_RenderFillRect(r, &cell);
            }
            if (i == ROWS - 15)
            {
                SDL_Rect cell = {
                    j * CELL_SIZE,
                    i * CELL_SIZE,
                    CELL_SIZE,
                    CELL_SIZE};
                SDL_SetRenderDrawColor(r, 255, 0, 0, 255);
                SDL_RenderFillRect(r, &cell);
            }

            if (i > BTN_ROW_START && i < BTN_ROW_END &&
                ((j > BTN_COL_RIGHT_START && j < BTN_COL_RIGHT_END) ||
                 (j > BTN_COL_MID_START && j < BTN_COL_MID_END) ||
                 (j > BTN_COL_LEFT_START && j < BTN_COL_LEFT_END)))
            {
                SDL_Rect cell = {
                    j * CELL_SIZE,
                    i * CELL_SIZE,
                    CELL_SIZE,
                    CELL_SIZE};
                SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
                SDL_RenderFillRect(r, &cell);
            }
        }
    }

    draw_play_pause(r);
    draw_clear(r);
    draw_next(r);
    draw_speed_buttons(r);

    SDL_RenderPresent(r);
}

void draw_play_pause(SDL_Renderer *r)
{
    const int x0 = (BTN_COL_LEFT_START + 1) * CELL_SIZE;
    const int y0 = (BTN_ROW_START + 1) * CELL_SIZE;
    const int w = (BTN_COL_LEFT_END - BTN_COL_LEFT_START - 1) * CELL_SIZE;
    const int h = (BTN_ROW_END - BTN_ROW_START - 1) * CELL_SIZE;
    const int pad = CELL_SIZE / 3;

    if (w <= 2 * pad || h <= 2 * pad)
        return;

    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);

    if (isPaused)
    {
        const int ax = x0 + pad;
        const int ay = y0 + pad;
        const int by = y0 + h - pad;
        const int cx = x0 + w - pad;
        const int cy = y0 + h / 2;

        for (int x = ax; x <= cx; x++)
        {
            double t = (double)(x - ax) / (double)(cx - ax);
            int y_top = (int)(ay + t * (cy - ay));
            int y_bottom = (int)(by + t * (cy - by));
            SDL_RenderDrawLine(r, x, y_top, x, y_bottom);
        }
    }
    else
    {
        const int bar_w = w / 4;
        SDL_Rect left = {x0 + pad, y0 + pad, bar_w, h - 2 * pad};
        SDL_Rect right = {x0 + w - pad - bar_w, y0 + pad, bar_w, h - 2 * pad};
        SDL_RenderFillRect(r, &left);
        SDL_RenderFillRect(r, &right);
    }
}

void draw_clear(SDL_Renderer *r)
{
    const int x0 = (BTN_COL_MID_START + 1) * CELL_SIZE;
    const int y0 = (BTN_ROW_START + 1) * CELL_SIZE;
    const int w = (BTN_COL_MID_END - BTN_COL_MID_START - 1) * CELL_SIZE;
    const int h = (BTN_ROW_END - BTN_ROW_START - 1) * CELL_SIZE;
    const int pad = CELL_SIZE / 3;

    if (w <= 2 * pad || h <= 2 * pad)
        return;

    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderDrawLine(r, x0 + pad, y0 + pad, x0 + w - pad, y0 + h - pad);
    SDL_RenderDrawLine(r, x0 + pad, y0 + h - pad, x0 + w - pad, y0 + pad);
}

void draw_next(SDL_Renderer *r)
{
    const int x0 = (BTN_COL_RIGHT_START + 1) * CELL_SIZE;
    const int y0 = (BTN_ROW_START + 1) * CELL_SIZE;
    const int w = (BTN_COL_RIGHT_END - BTN_COL_RIGHT_START - 1) * CELL_SIZE;
    const int h = (BTN_ROW_END - BTN_ROW_START - 1) * CELL_SIZE;
    const int pad = CELL_SIZE / 3;

    if (w <= 2 * pad || h <= 2 * pad)
        return;

    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);

    const int bar_w = w / 6;
    SDL_Rect bar = {x0 + w - pad - bar_w, y0 + pad, bar_w, h - 2 * pad};
    SDL_RenderFillRect(r, &bar);

    const int ax = x0 + pad;
    const int ay = y0 + pad;
    const int by = y0 + h - pad;
    const int cx = x0 + w - pad - bar_w - pad / 2;
    const int cy = y0 + h / 2;

    for (int x = ax; x <= cx; x++)
    {
        double t = (double)(x - ax) / (double)(cx - ax);
        int y_top = (int)(ay + t * (cy - ay));
        int y_bottom = (int)(by + t * (cy - by));
        SDL_RenderDrawLine(r, x, y_top, x, y_bottom);
    }
}

void draw_speed_buttons(SDL_Renderer *r)
{
    const int x0 = (SPEED_COL_START + 1) * CELL_SIZE;
    const int y0 = (BTN_ROW_START + 1) * CELL_SIZE;
    const int w = (SPEED_COL_END - SPEED_COL_START - 1) * CELL_SIZE;
    const int h = (BTN_ROW_END - BTN_ROW_START - 1) * CELL_SIZE;
    const int gap = CELL_SIZE / 3;
    const int pad = CELL_SIZE / 4;
    const int half_h = (h - gap) / 2;

    if (w <= 2 * pad || half_h <= 2 * pad)
        return;

    SDL_Rect fast = {x0, y0, w, half_h};
    SDL_Rect slow = {x0, y0 + half_h + gap, w, half_h};

    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderFillRect(r, &fast);
    SDL_RenderFillRect(r, &slow);

    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);

    const int fx0 = x0 + pad;
    const int fx1 = x0 + w - pad;
    const int fmid = x0 + w / 2;
    const int fy0 = y0 + pad;
    const int fy1 = y0 + half_h - pad;

    SDL_RenderDrawLine(r, fx0, fy1, fx1, fy1);
    SDL_RenderDrawLine(r, fx0, fy1, fmid, fy0);
    SDL_RenderDrawLine(r, fx1, fy1, fmid, fy0);

    const int sx0 = x0 + pad;
    const int sx1 = x0 + w - pad;
    const int smid = x0 + w / 2;
    const int sy0 = y0 + half_h + gap + pad;
    const int sy1 = y0 + h - pad;

    SDL_RenderDrawLine(r, sx0, sy0, sx1, sy0);
    SDL_RenderDrawLine(r, sx0, sy0, smid, sy1);
    SDL_RenderDrawLine(r, sx1, sy0, smid, sy1);
}

void clear_world(void)
{
    for (int i = 0; i < ROWS; i++)
    {
        memset(world[i], 0, COLS * sizeof(int));
    }
}

void handle_click(int x, int y)
{
    int col = x / CELL_SIZE;
    int row = y / CELL_SIZE;

    const int speed_x0 = (SPEED_COL_START + 1) * CELL_SIZE;
    const int speed_y0 = (BTN_ROW_START + 1) * CELL_SIZE;
    const int speed_w = (SPEED_COL_END - SPEED_COL_START - 1) * CELL_SIZE;
    const int speed_h = (BTN_ROW_END - BTN_ROW_START - 1) * CELL_SIZE;
    const int speed_gap = CELL_SIZE / 3;
    const int speed_half_h = (speed_h - speed_gap) / 2;

    if (row >= 0 && row < ROWS - 15 && col >= 0 && col < COLS && isPaused)
    {
        world[row][col] = !world[row][col];
        if (printToConsole)
        {
            printArray(world, ROWS - 15, COLS);
        }
    }
    else if (row > BTN_ROW_START && row < BTN_ROW_END &&
             col > BTN_COL_LEFT_START && col < BTN_COL_LEFT_END)
    {
        isPaused = !isPaused;
    }
    else if (row > BTN_ROW_START && row < BTN_ROW_END &&
             col > BTN_COL_MID_START && col < BTN_COL_MID_END)
    {
        clear_world();
    }
    else if (row > BTN_ROW_START && row < BTN_ROW_END &&
             col > BTN_COL_RIGHT_START && col < BTN_COL_RIGHT_END)
    {
        if (isPaused)
        {
            updateBoard(world, ROWS - 15, COLS);
        }
    }
    else if (x >= speed_x0 && x < speed_x0 + speed_w &&
             y >= speed_y0 && y < speed_y0 + speed_half_h)
    {
        speed = speed/2 == 0 ? 1 : speed/2;
        printf("Increased speed: %i\n", speed);
    }
    else if (x >= speed_x0 && x < speed_x0 + speed_w &&
             y >= speed_y0 + speed_half_h + speed_gap && y < speed_y0 + speed_h)
    {
        speed *= 2;
        printf("Decreased speed: %i\n", speed);
    }
}
