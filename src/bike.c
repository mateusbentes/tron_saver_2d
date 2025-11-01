#include "bike.h"
#include <stdlib.h>

int trail_index(int x, int y, int width) {
    return y * width + x;
}

int find_path(Bike *b, Uint8 *trail, int width, int height) {
    // Player-style pathfinding algorithm: try to move towards the nearest trail of other bikes
    int x = (int)b->x;
    int y = (int)b->y;
    int max_dist = 0;
    int best_dir = -1;

    // Check all four possible directions
    for (int dir = 0; dir < 4; dir++) {
        int nx = x;
        int ny = y;

        // Calculate next position
        switch (dir) {
            case 0: ny -= 1; break;
            case 1: nx += 1; break;
            case 2: ny += 1; break;
            case 3: nx -= 1; break;
        }

        // Check if the next position is valid
        if (nx < 0 || ny < 0 || nx >= width || ny >= height || trail[trail_index(nx, ny, width)] != 0) {
            continue;
        }

        // Calculate distance to the nearest trail of other bikes
        int dist = 0;
        while (nx >= 0 && ny >= 0 && nx < width && ny < height && trail[trail_index(nx, ny, width)] == 0) {
            dist++;
            switch (dir) {
                case 0: ny -= 1; break;
                case 1: nx += 1; break;
                case 2: ny += 1; break;
                case 3: nx -= 1; break;
            }
        }

        // Update best direction if this one is better
        if (dist > max_dist) {
            max_dist = dist;
            best_dir = dir;
        }
    }

    // If no valid direction found, try to move away from the nearest trail
    if (best_dir == -1) {
        int min_dist = width * height;
        for (int dir = 0; dir < 4; dir++) {
            int nx = x;
            int ny = y;

            // Calculate next position
            switch (dir) {
                case 0: ny -= 1; break;
                case 1: nx += 1; break;
                case 2: ny += 1; break;
                case 3: nx -= 1; break;
            }

            // Check if the next position is valid
            if (nx < 0 || ny < 0 || nx >= width || ny >= height || trail[trail_index(nx, ny, width)] != 0) {
                continue;
            }

            // Calculate distance to the nearest trail
            int dist = 0;
            while (nx >= 0 && ny >= 0 && nx < width && ny < height && trail[trail_index(nx, ny, width)] == 0) {
                dist++;
                switch (dir) {
                    case 0: ny -= 1; break;
                    case 1: nx += 1; break;
                    case 2: ny += 1; break;
                    case 3: nx -= 1; break;
                }
            }

            // Update best direction if this one is better
            if (dist < min_dist) {
                min_dist = dist;
                best_dir = dir;
            }
        }
    }

    return best_dir;
}

void move_bike(Bike *b, Uint8 *trail, int width, int height, int *collision) {
    int x = (int)b->x;
    int y = (int)b->y;

    // marcar trilha com ID da cor (1..4)
    if (x >= 0 && x < width && y >= 0 && y < height)
        trail[trail_index(x, y, width)] = b->id;

    // Find the best path
    int best_dir = find_path(b, trail, width, height);
    if (best_dir != -1) {
        b->dir = best_dir;
    }

    // mover
    switch (b->dir) {
        case 0: b->y -= 1; break;
        case 1: b->x += 1; break;
        case 2: b->y += 1; break;
        case 3: b->x -= 1; break;
    }

    int nx = (int)b->x;
    int ny = (int)b->y;

    // colisão com bordas
    if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
        *collision = 1;
        return;
    }

    // colisão com trilha existente
    if (trail[trail_index(nx, ny, width)] != 0) {
        *collision = 1;
        return;
    }

    // chance de virar aleatoriamente
    if (rand() % 100 < 2) {
        int turn = (rand() % 2) ? 1 : -1;
        b->dir = (b->dir + turn + 4) % 4;
    }
}
