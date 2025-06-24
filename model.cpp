#include "model.h"
#include "map.h"
#include "config.h"
#include "util.h"
#include "types.h"
#include <stdlib.h>
#include <stdio.h>
#include <windows.h>
//Root and Cursor
Node *root = NULL;
Node *cursor = NULL;

static void gotoxy(int x, int y) 
{
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}
//Get Map Boundaries In The Multiple Linked List
static void boundaryDFS(Node *n, int dir)
{
    if(!n)
	{
    	return;	
	}
    if(n->coordinateX < mapMinX)
	{
    	mapMinX = n->coordinateX;	
	}
    if(n->coordinateX > mapMaxX)
	{
    	mapMaxX = n->coordinateX;	
	}
    if(n->coordinateY < mapMinY)
	{
		mapMinY = n->coordinateY;	
	}
    if(n->coordinateY > mapMaxY)
	{
    	mapMaxY = n->coordinateY;	
	}
    if(dir!=DOWN)
	{
    	boundaryDFS(n->up, UP);	
	} 
    if(dir!=UP)
	{
    	boundaryDFS(n->down, DOWN);	
	}
    if(dir!=RIGHT)
	{
		boundaryDFS(n->left, LEFT);	
	}
    if(dir!=LEFT)
	{
		boundaryDFS(n->right, RIGHT);	
	}
}

//Calculate & Normalize Map Boundaries From Negative Based Coord
//To Array Based Coord
void computeBoundaries()
{
    mapMinX = MAP_ROW+1000;
    mapMaxX = -MAP_ROW-1000;
    mapMinY = MAP_COL+1000;
    mapMaxY = -MAP_COL-1000;
    boundaryDFS(root, NONE);
    normalizedBoundariesX = mapMaxX - mapMinX;
    normalizedBoundariesY = mapMaxY - mapMinY;
}

//Load Current Node to The Logic Map
static void loadDFS(Node *n,int dir)
{
    if(!n)
	{
		return;	
	}
    int nx = normalizeX(n->coordinateX);
    int ny = normalizeY(n->coordinateY);
    logicMap[ny][nx] = n;
    if(dir!=DOWN)
	{
		loadDFS(n->up, UP);	
	}
    if(dir!=UP)
	{
    	loadDFS(n->down, DOWN);	
	} 
    if(dir!=RIGHT)
	{
    	loadDFS(n->left, LEFT);	
	}
    if(dir!=LEFT)
	{
    	loadDFS(n->right, RIGHT);	
	}
}

//Load Multiple Linked List Model to Map
void loadModel()
{
    initMap();
    computeBoundaries();
    loadDFS(root, NONE);
}

//Function to Create New Node Object
Node* createNewNode(int h)
{
    Node* n = (Node*)malloc(sizeof *n);
    n->deegre = 1;
    n->hydrogenCount = h;
    n->up = n->down = n->left = n->right = NULL;
    n->backtrack = n->backtrack2 = NULL;
    n->coordinateX = n->coordinateY = 0;
    n->isPrime = false;
    n->tempPrime = false;
    return n;
}


//Insert Node into Multiple Linked List
Node* insertModel(Node *at,int dir,int h)
{
	//Recalculate Map Boundaries
    computeBoundaries();
    
    //Load Multiple Linked List to Map Array
    loadModel();
    Node* newN = createNewNode(h);
    if(!root)
	{
        root = newN;
        cursor = root;
        insertCoordinate(0,0,root);
        return root;
    }
    int x = at->coordinateX, y = at->coordinateY;
    bool ok = false;
    switch(dir)
	{
        case UP:
            if(!logicMap[normalizeY(y+1)][normalizeX(x)] && (normalizedBoundariesY+1<MAP_ROW||normalizedBoundariesY == MAP_ROW-1 && normalizeY(y+1) >= 0)){
                newN->coordinateX = x;
                newN->coordinateY = y+1;
                at->up = newN;
                newN->down = at;
                ok = true;
            }
            break;
        case DOWN:
            if(!logicMap[normalizeY(y-1)][normalizeX(x)]  && (normalizedBoundariesY+1<MAP_ROW||normalizedBoundariesY == MAP_ROW-1 && normalizeY(y-1) < MAP_ROW)){
                newN->coordinateX = x;
                newN->coordinateY = y-1;
                at->down = newN;
                newN->up = at;
                ok = true;
            }
            break;
        case LEFT:
            if(!logicMap[normalizeY(y)][normalizeX(x-1)] && (normalizedBoundariesX+1<MAP_COL||normalizedBoundariesX == MAP_COL-1 && normalizeX(x-1) >= 0)){
                newN->coordinateX = x-1;
                newN->coordinateY = y;
                at->left = newN;
                newN->right = at;
                ok = true;
            }
            break;
        case RIGHT:
            if(!logicMap[normalizeY(y)][normalizeX(x+1)] && (normalizedBoundariesX+1<MAP_COL||normalizedBoundariesX == MAP_COL-1 && normalizeX(x+1) < MAP_COL)){
                newN->coordinateX = x+1;
                newN->coordinateY = y;
                at->right = newN;
                newN->left = at;
                ok = true;
            }
            break;
    }
    if(ok)
	{
        newN->hydrogenCount = 3;
        at->hydrogenCount--;
        newN->backtrack = at;
        insertCoordinate(newN->coordinateX,newN->coordinateY,newN);
        return newN;
    }
//    free(newN);
    return NULL;
}

static void _dfs_temp(Node *n, Node *parent, bool val) {
    if (!n) return;
    n->tempPrime = val;
    if (n->up    && n->up    != parent) _dfs_temp(n->up,    n, val);
    if (n->down  && n->down  != parent) _dfs_temp(n->down,  n, val);
    if (n->left  && n->left  != parent) _dfs_temp(n->left,  n, val);
    if (n->right && n->right != parent) _dfs_temp(n->right, n, val);
}

void resetTempPrime() {
    _dfs_temp(root, NULL, false);
}

void addTempPrime() {
    _dfs_temp(root, NULL, true);
}
void deleteModel()
{
	if(cursor == root)
	{
		return;
	}
	//Save The Node
	Node* upNode = cursor->up;
	Node* downNode = cursor->down;
	Node* leftNode = cursor->left;
	Node* rightNode = cursor->right;
	
	//Delete The Link
	if(upNode)
	{
		upNode->hydrogenCount++;
		upNode->down = NULL;
	}
	if(downNode)
	{
		downNode->hydrogenCount++;
		downNode->up = NULL;
	}
	if(leftNode)
	{
		leftNode->hydrogenCount++;
		leftNode->right = NULL;
	}
	if(rightNode)
	{
		rightNode->hydrogenCount++;
		rightNode->left = NULL;
	}
	
	addTempPrime();
	
	if(upNode && upNode->tempPrime)
	{
		cursor = upNode;
	}
	else if(downNode && downNode->tempPrime)
	{
		cursor = downNode;
	}
	else if(leftNode && leftNode->tempPrime)
	{
		cursor = leftNode;
	}
	else if(rightNode && rightNode->tempPrime)
	{
		cursor = rightNode;
	}
	else
	{
		cursor = root;
	}
	resetTempPrime();
	loadModel();
}

static void dfsInsertCoordinates(Node *n, Node *parent) {
    if (!n) return;
    insertCoordinate(n->coordinateX, n->coordinateY, n);
    if (n->up    && n->up    != parent) dfsInsertCoordinates(n->up,    n);
    if (n->down  && n->down  != parent) dfsInsertCoordinates(n->down,  n);
    if (n->left  && n->left  != parent) dfsInsertCoordinates(n->left,  n);
    if (n->right && n->right != parent) dfsInsertCoordinates(n->right, n);
}

void setBacktrack(Node *n, Node *parent) {
    if (!n) return;
    // assign the backtrack pointer
    n->backtrack = parent;
    // now recurse into neighbors, but never go back up the backtrack
    if (n->up    && n->up    != parent) setBacktrack(n->up,    n);
    if (n->down  && n->down  != parent) setBacktrack(n->down,  n);
    if (n->left  && n->left  != parent) setBacktrack(n->left,  n);
    if (n->right && n->right != parent) setBacktrack(n->right, n);
}
void prepareLoadedModel(Node *root) {
    initMap();
    computeBoundaries();
    loadDFS(root, NONE);
    setBacktrack(root, NULL);
    dfsInsertCoordinates(root, NULL);
}
Node* linkModel(Node* from, Node* at, int dir)
{
	if(dir == UP)
	{
		from->up = at;
	}
	else if(dir == DOWN)
	{
		from->down = at;
	}
	else if(dir == LEFT)
	{
		from->left = at;
	}
	else if(dir == RIGHT)
	{
		from->right = at;
	}
}
