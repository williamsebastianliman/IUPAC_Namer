#ifndef CAMERA_H
#define CAMERA_H

#include "types.h"

Camera* initCamera(int x,int y,int w,int h);
void focusCamera(Camera *cam);
void moveCamera(Camera *cam);

#endif
