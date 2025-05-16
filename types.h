// types.h
#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>

typedef struct node {
    int coordinateX, coordinateY;
    int hydrogenCount;
    bool isPrime;
    struct node *up, *down, *left, *right;
    struct node *backtrack, *backtrack2;
} Node;

typedef struct tableNode {
    Node *node;
    struct tableNode *next, *prev;
} TableNode;

typedef struct chainNode {
    Node *savedNode;
    struct chainNode *next, *prev;
} ChainNode;

typedef struct masterChainNode {
    int length;
    ChainNode *chainHead, *chainTail;
    struct masterChainNode *next, *prev;
} MasterChainNode;

typedef struct camera {
    int cameraX, cameraY;
    int cameraWidth, cameraHeight;
} Camera;

extern Node *root;
extern Node *cursor;
extern Node *logicMap[1001][1001];
extern int mapMinX, mapMaxX;
extern int mapMinY, mapMaxY;
extern int normalizedBoundariesX, normalizedBoundariesY;
extern TableNode *coordinate_table_head[];
extern TableNode *coordinate_table_tail[];
extern MasterChainNode *chain_table_head[];
extern MasterChainNode *chain_table_tail[];

#endif