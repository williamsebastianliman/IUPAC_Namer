// model.h
#ifndef MODEL_H
#define MODEL_H

#include "types.h"

void loadModel(void);
void computeBoundaries(void);
Node* insertModel(Node *at, int direction, int hydrogenCount);

#endif