#include "camera.h"
#include "render.h"
#include "chain.h"
#include "util.h"
#include "config.h"
#include "model.h"
#include "map.h"
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

extern Node *cursor;

Camera* initCamera(int x,int y,int w,int h){
    Camera *c = (Camera*)malloc(sizeof *c);
    c->cameraX = x; c->cameraY = y;
    c->cameraWidth = w; c->cameraHeight = h;
    return c;
}

void focusCamera(Camera *cam){
    int nx = normalizeX(cursor->coordinateX);
    int ny = normalizeY(cursor->coordinateY);
    int cx = nx - cam->cameraWidth/2;
    int cy = ny - cam->cameraHeight/2;
    cam->cameraX = cx<0?0:cx;
    cam->cameraY = cy<0?0:cy;
}

void moveCamera(Camera *cam){
    while(1){
        renderCamera(cam);
        char k = getch();
        if(k=='w') cam->cameraY--;
        else if(k=='s') cam->cameraY++;
        else if(k=='a') cam->cameraX--;
        else if(k=='d') cam->cameraX++;
        else if(k=='i'){
            if(cursor->up) cursor = cursor->up;
            else if(insertModel(cursor,UP,1)) cursor = cursor->up;
        }
        else if(k=='k'){
            if(cursor->down) cursor = cursor->down;
            else if(insertModel(cursor,DOWN,1)) cursor = cursor->down;
        }
        else if(k=='j'){
            if(cursor->left) cursor = cursor->left;
            else if(insertModel(cursor,LEFT,1)) cursor = cursor->left;
        }
        else if(k=='l'){
            if(cursor->right) cursor = cursor->right;
            else if(insertModel(cursor,RIGHT,1)) cursor = cursor->right;
        }
        else if(k==' '){
            focusCamera(cam);
        }
        else if(k=='e'){
            getLongestChainAll();
        }
        if(strchr("ijkl",k)){
            initMap();
            computeBoundaries();
            loadModel();
        }
    }
}
