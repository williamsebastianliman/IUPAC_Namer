#include "model.h"
#include "map.h"
#include "config.h"
#include "util.h"
#include <stdlib.h>

Node *root = NULL;
Node *cursor = NULL;

static void boundaryDFS(Node *n,int dir){
    if(!n) return;
    if(n->coordinateX < mapMinX) mapMinX = n->coordinateX;
    if(n->coordinateX > mapMaxX) mapMaxX = n->coordinateX;
    if(n->coordinateY < mapMinY) mapMinY = n->coordinateY;
    if(n->coordinateY > mapMaxY) mapMaxY = n->coordinateY;
    if(dir!=DOWN) boundaryDFS(n->up, UP);
    if(dir!=UP) boundaryDFS(n->down, DOWN);
    if(dir!=RIGHT) boundaryDFS(n->left, LEFT);
    if(dir!=LEFT) boundaryDFS(n->right, RIGHT);
}

void computeBoundaries(){
    mapMinX = MAP_ROW+1000;
    mapMaxX = -MAP_ROW-1000;
    mapMinY = MAP_COL+1000;
    mapMaxY = -MAP_COL-1000;
    boundaryDFS(root, NONE);
    normalizedBoundariesX = mapMaxX - mapMinX;
    normalizedBoundariesY = mapMaxY - mapMinY;
}

static void loadDFS(Node *n,int dir){
    if(!n) return;
    int nx = normalizeX(n->coordinateX);
    int ny = normalizeY(n->coordinateY);
    logicMap[ny][nx] = n;
    if(dir!=DOWN) loadDFS(n->up, UP);
    if(dir!=UP) loadDFS(n->down, DOWN);
    if(dir!=RIGHT) loadDFS(n->left, LEFT);
    if(dir!=LEFT) loadDFS(n->right, RIGHT);
}

void loadModel(){
    initMap();
    computeBoundaries();
    loadDFS(root, NONE);
}

static Node* createNewNode(int h){
    Node* n = (Node*)malloc(sizeof *n);
    n->hydrogenCount = h;
    n->up = n->down = n->left = n->right = NULL;
    n->backtrack = n->backtrack2 = NULL;
    n->coordinateX = n->coordinateY = 0;
    n->isPrime = false;
    return n;
}

Node* insertModel(Node *at,int dir,int h){
    computeBoundaries();
    loadModel();
    Node* newN = createNewNode(h);
    if(!root){
        root = newN;
        cursor = root;
        insertCoordinate(0,0,root);
        return root;
    }
    int x = at->coordinateX, y = at->coordinateY;
    bool ok = false;
    switch(dir){
        case UP:
            if(!searchCoordinate(x,y+1)){
                newN->coordinateX = x;
                newN->coordinateY = y+1;
                at->up = newN;
                newN->down = at;
                ok = true;
            }
            break;
        case DOWN:
            if(!searchCoordinate(x,y-1)){
                newN->coordinateX = x;
                newN->coordinateY = y-1;
                at->down = newN;
                newN->up = at;
                ok = true;
            }
            break;
        case LEFT:
            if(!searchCoordinate(x-1,y)){
                newN->coordinateX = x-1;
                newN->coordinateY = y;
                at->left = newN;
                newN->right = at;
                ok = true;
            }
            break;
        case RIGHT:
            if(!searchCoordinate(x+1,y)){
                newN->coordinateX = x+1;
                newN->coordinateY = y;
                at->right = newN;
                newN->left = at;
                ok = true;
            }
            break;
    }
    if(ok){
        newN->hydrogenCount = 3;
        at->hydrogenCount--;
        newN->backtrack = at;
        insertCoordinate(newN->coordinateX,newN->coordinateY,newN);
        return newN;
    }
    free(newN);
    return NULL;
}
