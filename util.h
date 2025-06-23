#ifndef UTIL_H
#define UTIL_H
#include "types.h"


int normalizeX(int x);
int normalizeY(int y);
char* countToCarbon(int hydrogenCount);
void mergeSort2D(SmallestNodePack *arr[], int left, int right, int column);
char* getAlkaneName(int carbonCount);
char* getAlkylName(int carbonCount);
void saveModelToFile(Node *root);
Node* loadModelFromFile(int modelToLoad);
void loadAllModel();
int countModelsInFile();
ModelRoot* searchModel(int identifier);

#endif
