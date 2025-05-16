#include "render.h"
#include "map.h"
#include "model.h"
#include "util.h"
#include "config.h"
#include <windows.h>
#include <stdio.h>

extern Node *cursor;

static void gotoxy(int x, int y) {
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void drawCell(Node *n, int x, int y, int g, Camera *cam) {
    int normH = cam->cameraHeight * (CELL_HEIGHT  + VERTICAL_GAP);
    int normW = cam->cameraWidth  * (CELL_WIDTH   + HORIZONTAL_GAP);
    int ox    = x * (CELL_WIDTH   + HORIZONTAL_GAP);
    int oy    = y * (CELL_HEIGHT  + VERTICAL_GAP);

    const char *col = (n==cursor) 
        ? RED 
        : (n->isPrime ? YELLOW : RESET);
    printf("%s", col);

    for (int i = 0; i < CELL_HEIGHT; ++i) {
        for (int j = 0; j < CELL_WIDTH; ++j) {
            int sx = ox + j + g;
            int sy = oy + i + g;
            gotoxy(sx, sy);
            if ((i == 0 || i == CELL_HEIGHT-1) && (j == 0 || j == CELL_WIDTH-1))
                printf("+");
            else if (i == 0 || i == CELL_HEIGHT-1)
                printf("-");
            else if (j == 0 || j == CELL_WIDTH-1)
                printf("|");
            else
                printf(" ");
        }
    }

    int midX = ox + CELL_WIDTH/2;
    int midY = oy + CELL_HEIGHT/2;
    gotoxy(midX + g - 1, midY + g);
    printf("%s" RESET, countToCarbon(n->hydrogenCount));
    
    if (n->right && n->right != n->backtrack) {
        for (int bx = ox + CELL_WIDTH; bx <= ox + CELL_WIDTH + HORIZONTAL_GAP; ++bx) {
            int sx = bx + g;
            int sy = midY + g;
            if (sx >= 1 && sx <= normW && sy >= 1 && sy <= normH) {
                gotoxy(sx, sy);
                printf("-");
            }
        }
    }

    if (n->left && n->left != n->backtrack) {
        for (int bx = ox - 1; bx >= ox - HORIZONTAL_GAP; --bx) {
            int sx = bx + g;
            int sy = midY + g;
            if (sx >= 1 && sx <= normW && sy >= 1 && sy <= normH) {
                gotoxy(sx, sy);
                printf("-");
            }
        }
    }

    if (n->up && n->up != n->backtrack) {
        for (int by = oy - 1; by >= oy - VERTICAL_GAP; --by) {
            int sx = midX + g;
            int sy = by + g;
            if (sx >= 1 && sx <= normW && sy >= 1 && sy <= normH) {
                gotoxy(sx, sy);
                printf("|");
            }
        }
    }

    if (n->down && n->down != n->backtrack) {
        for (int by = oy + CELL_HEIGHT; by <= oy + CELL_HEIGHT + VERTICAL_GAP; ++by) {
            int sx = midX + g;
            int sy = by + g;
            if (sx >= 1 && sx <= normW && sy >= 1 && sy <= normH) {
                gotoxy(sx, sy);
                printf("|");
            }
        }
    }
}

void clearCamera(Camera *cam) {
    int h = cam->cameraHeight * (CELL_HEIGHT  + VERTICAL_GAP);
    int w = cam->cameraWidth  * (CELL_WIDTH   + HORIZONTAL_GAP);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            gotoxy(j + 1, i + 1);
            printf(" ");
        }
}

void renderCamera(Camera *cam) {
    int h = cam->cameraHeight * (CELL_HEIGHT  + VERTICAL_GAP);
    int w = cam->cameraWidth  * (CELL_WIDTH   + HORIZONTAL_GAP);

    for (int i = 0; i < h+2; ++i) {
        for (int j = 0; j < w+2; ++j) {
            if (i==0 || j==0 || i==h+1 || j==w+1) {
                gotoxy(j, i);
                printf("%c", 219);
            }
        }
    }

    clearCamera(cam);

    int minY = cam->cameraY;
    int minX = cam->cameraX;
    for (int i = minY; i < minY + cam->cameraHeight; ++i) {
        for (int j = minX; j < minX + cam->cameraWidth; ++j) {
            if (i >= 0 && i < MAP_ROW && j >= 0 && j < MAP_COL && logicMap[i][j]) {
                drawCell(logicMap[i][j], j - minX, i - minY, 1, cam);
            }
        }
    }
}

