#include <SDL2/SDL.h>

void draw_grid(SDL_Renderer *r, int width, int height) {
    SDL_SetRenderDrawColor(r, 0, 40, 80, 255);
    for (int x = 0; x < width; x += 40)  // Changed from 20 to 40
        SDL_RenderDrawLine(r, x, 0, x, height);
    for (int y = 0; y < height; y += 40)  // Changed from 20 to 40
        SDL_RenderDrawLine(r, 0, y, width, y);
}
