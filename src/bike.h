#ifndef BIKE_H
#define BIKE_H

#include <SDL2/SDL.h>

typedef struct {
    float x, y;
    int dir;      // 0=cima,1=direita,2=baixo,3=esquerda
    SDL_Color color;
    Uint8 id;     // ID único para trilha
} Bike;

int trail_index(int x, int y, int width);
void move_bike(Bike *b, Uint8 *trail, int width, int height, int *collision);
int find_path(Bike *b, Uint8 *trail, int width, int height);

#endif
