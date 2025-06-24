#ifndef MAP_H
#define MAP_H

#include "types.h"

#define MAP_ROW 50
#define MAP_COL 50
#define COORDINATE_TABLE_SIZE 30

void initMap(void);
void initCoordinateTable(void);
void insertCoordinate(int x, int y, Node *n);
TableNode* searchCoordinate(int x, int y);
void deleteCoordinate(int x, int y);

#endif
