// model.h
#ifndef MODEL_H
#define MODEL_H

#include "types.h"

void loadModel(void);
void computeBoundaries(void);
Node* insertModel(Node *at, int direction, int hydrogenCount);
Node* linkModel(Node* from, Node* at, int dir);
Node* createNewNode(int h);
void setBacktrack(Node *n, Node *parent);
void prepareLoadedModel(Node *root);
void deleteModel();

#endif
