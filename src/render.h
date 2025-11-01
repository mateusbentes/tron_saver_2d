#ifndef RENDER_H
#define RENDER_H

#include <SDL2/SDL.h>
#include "bike.h"

void draw_trail(SDL_Renderer *r, Uint8 *trail, int width, int height, Bike *bikes, int count);
void draw_bike(SDL_Renderer *r, Bike *b);

#endif
