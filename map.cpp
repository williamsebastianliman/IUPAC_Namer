// map.cpp
#include "map.h"
#include <stdlib.h>

//Logic Map Is The Map That Get Rendered in Render.cpp
Node *logicMap[1001][1001];
int mapMinX = MAP_ROW+1000, mapMaxX = -MAP_ROW-1000;
int mapMinY = MAP_COL+1000, mapMaxY = -MAP_COL-1000;
int normalizedBoundariesX, normalizedBoundariesY;
TableNode *coordinate_table_head[COORDINATE_TABLE_SIZE];
TableNode *coordinate_table_tail[COORDINATE_TABLE_SIZE];

void initMap() {
    for(int i=0;i<MAP_ROW;i++)
        for(int j=0;j<MAP_COL;j++)
            logicMap[i][j] = NULL;
}

void initCoordinateTable() {
    for(int i=0;i<COORDINATE_TABLE_SIZE;i++)
        coordinate_table_head[i] = coordinate_table_tail[i] = NULL;
}

static int getCoordinateHash(int x,int y){
    x++; y+=2;
    if(x<0) x*=-2;
    if(y<0) y*=-3;
    return (x*2 + y) % COORDINATE_TABLE_SIZE;
}

void insertCoordinate(int x,int y, Node *n){
    int idx = getCoordinateHash(x,y);
    TableNode *t = (TableNode*)malloc(sizeof *t);
    t->node = n;
    t->next = NULL;
    t->prev = coordinate_table_tail[idx];
    if(!coordinate_table_head[idx])
    {
    	coordinate_table_head[idx] = t;
	}
	else
	{
		coordinate_table_tail[idx]->next = t;
	}   
    coordinate_table_tail[idx] = t;
}

void deleteCoordinate(int x, int y)
{
    int idx = getCoordinateHash(x, y);
    TableNode *t = coordinate_table_head[idx];

    while (t) {
        if (t->node->coordinateX == x && t->node->coordinateY == y) {
            if (t->prev) {
                t->prev->next = t->next;
            } else {
                coordinate_table_head[idx] = t->next;
            }
            if (t->next) {
                t->next->prev = t->prev;
            } else {
                coordinate_table_tail[idx] = t->prev;
            }
            free(t);
            return;
        }
        t = t->next;
    }
}

TableNode* searchCoordinate(int x,int y){
    int idx = getCoordinateHash(x,y);
    for(TableNode *t = coordinate_table_head[idx]; t; t = t->next)
        if(t->node->coordinateX == x && t->node->coordinateY == y)
            return t;
    return NULL;
}
