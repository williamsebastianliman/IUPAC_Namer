// render.h
#ifndef RENDER_H
#define RENDER_H

#include "types.h"

#define CELL_WIDTH 7
#define CELL_HEIGHT 5
#define HORIZONTAL_GAP 6
#define VERTICAL_GAP 3

void drawCell(Node *node,int x,int y,int gap,Camera *cam);
void renderCamera(Camera *cam);

#endif