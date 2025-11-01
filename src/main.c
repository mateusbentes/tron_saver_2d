#include <SDL2/SDL.h>
#include <stdlib.h>
#include <time.h>
#include "bike.h"
#include "render.h"
#include "grid.h"

#define BIKE_COUNT 4

void reset_game(SDL_DisplayMode dm, Uint8 *trail, Bike *bikes, int *scores) {
    // Clear the trail
    memset(trail, 0, dm.w * dm.h * sizeof(Uint8));

    // Reset bikes
    srand(time(NULL));
    for (int i = 0; i < BIKE_COUNT; i++) {
        bikes[i].x = rand() % dm.w;
        bikes[i].y = rand() % dm.h;
        bikes[i].dir = rand() % 4;
        bikes[i].color.r = rand() % 256;
        bikes[i].color.g = rand() % 256;
        bikes[i].color.b = rand() % 256;
        bikes[i].id = i + 1;
    }

    // Ensure the green motorcycle's ID is set correctly
    bikes[1].color.r = 0;
    bikes[1].color.g = 255;
    bikes[1].color.b = 0;
    bikes[1].id = 2;

    // Reset scores
    for (int i = 0; i < BIKE_COUNT; i++) {
        scores[i] = 0;
    }
}

int main(void) {
    SDL_Init(SDL_INIT_VIDEO);

    // Get the display mode to set the window size to the screen resolution
    SDL_DisplayMode dm;
    if (SDL_GetDesktopDisplayMode(0, &dm) != 0) {
        SDL_Log("SDL_GetDesktopDisplayMode failed: %s", SDL_GetError());
        return 1;
    }

    // Create a full-screen window
    SDL_Window *window = SDL_CreateWindow("Tron Saver 2D", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, dm.w, dm.h, SDL_WINDOW_FULLSCREEN_DESKTOP);
    if (!window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    Uint8 *trail = calloc(dm.w * dm.h, sizeof(Uint8));
    Bike bikes[BIKE_COUNT];
    int scores[BIKE_COUNT] = {0};
    int crash_count = 0;

    // Initialize bikes
    reset_game(dm, trail, bikes, scores);

    int running = 1;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            } else if (event.type == SDL_KEYDOWN) {
                // Exit on any key press
                running = 0;
            }
        }

        // Move bikes faster
        for (int i = 0; i < BIKE_COUNT; i++) {
            for (int j = 0; j < 2; j++) {  // Move twice as fast
                int collision = 0;
                move_bike(&bikes[i], trail, dm.w, dm.h, &collision);
                if (collision) {
                    crash_count++;
                    // Update scores
                    for (int k = 0; k < BIKE_COUNT; k++) {
                        if (k != i) {
                            scores[k]++;
                        }
                    }
                    break;
                }
            }
        }

        // Reset game if three other motorcycles have crashed
        if (crash_count >= 3) {
            // Clear the screen to black for 1 second
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            SDL_RenderPresent(renderer);
            SDL_Delay(1000);  // Wait for 1 second

            reset_game(dm, trail, bikes, scores);
            crash_count = 0;
        }

        // Draw
        draw_trail(renderer, trail, dm.w, dm.h, bikes, BIKE_COUNT);
        for (int i = 0; i < BIKE_COUNT; i++) {
            draw_bike(renderer, &bikes[i]);
        }
        draw_grid(renderer, dm.w, dm.h);

        // Draw scores
        for (int i = 0; i < BIKE_COUNT; i++) {
            SDL_Color c = bikes[i].color;
            SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, 255);
            SDL_Rect rect = {10 + i * 100, 10, 80, 20};
            SDL_RenderFillRect(renderer, &rect);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderDrawRect(renderer, &rect);
            // Draw score text (simplified)
            // In a real application, you would use SDL_ttf for text rendering
            // For simplicity, we'll just draw a rectangle to represent the score
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }

    free(trail);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
