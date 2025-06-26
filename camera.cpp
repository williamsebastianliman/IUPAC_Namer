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
#include <string.h>
#include <stdio.h>

extern Node *cursor;

//Init Camera Have 4 Parameter:
//(X, Y): Top Left Position of The Camera
//Width: Width of The Camera (Horizontal Size)
//Height: Height  of The Camera (Vertical Size)
static void clearLine(int y) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(h, &info);

    COORD start = { 0, (SHORT)y };
    DWORD written;
    FillConsoleOutputCharacterA(h, ' ', info.dwSize.X, start, &written);
    FillConsoleOutputAttribute(h, info.wAttributes, info.dwSize.X, start, &written);
}
static void gotoxy(int x, int y) 
{
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

//Function: To Initialize New Camera
Camera* initCamera(int x,int y,int w,int h){
    Camera *c = (Camera*)malloc(sizeof *c);
    c->cameraX = x; c->cameraY = y;
    c->cameraWidth = w; c->cameraHeight = h;
    return c;
}

//Focus Camera Have 1 Parameter:
//Cam: Camera You Want to Initialize

//Function: Focus the Camera to Show Cursor Position
//In The Middle
void focusCamera(Camera *cam){
    int nx = normalizeX(cursor->coordinateX);
    int ny = normalizeY(cursor->coordinateY);
    int cx = nx - cam->cameraWidth/2;
    int cy = ny - cam->cameraHeight/2;
    cam->cameraX = cx<0?0:cx;
    cam->cameraY = cy<0?0:cy;
}

//Move Camera Have 1 Parameter:
//Cam: Camera You Want to Move Around

//Function: Move Camera Around and Carbon Placing Control
void moveCamera(Camera *cam)
{
	bool isWait = false;
    while(1)
	{
//		annotateModel(root);
		
        renderCamera(cam);
        char k = getch();
        if(k=='w') cam->cameraY--;
        else if(k=='s')
		{
        	cam->cameraY++;	
		}
        else if(k=='a')
		{
        	cam->cameraX--;	
		} 
        else if(k=='d')
		{
        	cam->cameraX++;	
		}
        else if(k=='i' && !isWait)
		{
            if(cursor->up) cursor = cursor->up;
            else if(insertModel(cursor,UP,1)) cursor = cursor->up;
        }
        else if(k=='k'&& !isWait)
		{
            if(cursor->down) cursor = cursor->down;
            else if(insertModel(cursor,DOWN,1)) cursor = cursor->down;
        }
        else if(k=='j'&& !isWait)
		{
            if(cursor->left) cursor = cursor->left;
            else if(insertModel(cursor,LEFT,1)) cursor = cursor->left;
        }
        else if(k=='l'&& !isWait)
		{
            if(cursor->right) cursor = cursor->right;
            else if(insertModel(cursor,RIGHT,1)) cursor = cursor->right;
        }
        else if(k=='q')
        {
        	saveModelToFile(root);
        	insertModelToTable(countModelsInFile(),root);
        	gotoxy(0,48);
        	printf("File Succesfully Saved! Enter to Continue...");
        	getchar();
        	clearLine(48);
		}
		else if(k=='o')
		{
			dfs_reset_degree(root, NULL);
			clearLine(50);
			clearLine(51);
			isWait = false;
		}
        else if(k==' ')
		{
            focusCamera(cam);
        }
        else if(k=='e'&&isWait == false)
		{
            annotateModel(root);
            isWait = true;
        }
        else if(k=='r' && isWait == false)
        {
        	deleteModel();
		}
        else if(k=='p')
        {
        	char command[1001]; 
			while(true)
			{
				clearLine(48);
				gotoxy(0,48);
				printf("Do You Really Want to Quit (Y/N): ");
				scanf("%[^\n]", command);
				getchar();
				if(strcasecmp(command,"Y")==0||strcasecmp(command,"N")==0)
				{
					break;
				}
			}
			if(strcasecmp(command,"Y")==0)
			{
				break;
			}
			clearLine(48);
		}
        if(strchr("ijkl",k)){
            initMap();
            computeBoundaries();
            loadModel();
        }
    }
}
