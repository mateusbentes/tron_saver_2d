#include "render.h"

void draw_trail(SDL_Renderer *r, Uint8 *trail, int width, int height, Bike *bikes, int count) {
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);

    // desenhar trilhas coloridas conforme o ID do pixel
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Uint8 id = trail[y * width + x];
            if (id > 0 && id <= count) {
                SDL_Color c = bikes[id - 1].color;
                SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
                SDL_RenderDrawPoint(r, x, y);
            }
        }
    }

    // Draw light walls around the bikes
    for (int i = 0; i < count; i++) {
        Bike *b = &bikes[i];
        int x = (int)b->x;
        int y = (int)b->y;

        // Draw a light wall around the bike
        SDL_SetRenderDrawColor(r, b->color.r / 2, b->color.g / 2, b->color.b / 2, 255);
        for (int dx = -4; dx <= 4; dx++) {  // Changed from -2 to -4 and 2 to 4
            for (int dy = -4; dy <= 4; dy++) {  // Changed from -2 to -4 and 2 to 4
                if (abs(dx) == 4 || abs(dy) == 4) {  // Changed from 2 to 4
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < width && ny >= 0 && ny < height && trail[trail_index(nx, ny, width)] == 0) {
                        SDL_RenderDrawPoint(r, nx, ny);
                    }
                }
            }
        }
    }
}

void draw_bike(SDL_Renderer *r, Bike *b) {
    SDL_Rect rect = { (int)b->x - 4, (int)b->y - 4, 8, 8 };  // Changed from -2 to -4 and 4 to 8
    SDL_SetRenderDrawColor(r, b->color.r, b->color.g, b->color.b, 255);
    SDL_RenderFillRect(r, &rect);
}
