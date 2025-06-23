// types.h
#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>

//Multiple Linkedlist Node
typedef struct node {
	int deegre;
    int coordinateX, coordinateY;
    int hydrogenCount;
    bool isPrime;
    bool tempPrime;
    struct node *up, *down, *left, *right;
    struct node *backtrack, *backtrack2;
} Node;

//Hashtable Node
typedef struct tableNode {
    Node *node;
    struct tableNode *next, *prev;
} TableNode;

//Individual Carbon Node In Chain
typedef struct chainNode {
    Node *savedNode;
    struct chainNode *next, *prev;
} ChainNode;

//Node Saving Whole Carbon Chain
typedef struct masterChainNode {
    int length;
    ChainNode *chainHead, *chainTail;
    struct masterChainNode *next, *prev;
} MasterChainNode;

//Camera Struct
typedef struct camera {
    int cameraX, cameraY;
    int cameraWidth, cameraHeight;
} Camera;

//SmallestNodePack Struct
typedef struct SmallestNodePack {
	MasterChainNode* masterChainNode;
	int* arr;
} SmallestNodePack;

typedef struct ChainSummary{
	int deg;
	int carbonCount;
	int branchIdx[1001];
	bool isEnd;
	struct ChainSummary* chainSummaries[1001];
	int branchCount;
	char name[1001];
} ChainSummary;

typedef struct ModelRoot{
	int identifier;
	Node* rootNode;
	struct ModelRoot* next;
	struct ModelRoot* prev;
} ModelRoot;

//Multiple Linked List Root
extern Node *root;

//Cursor Pointing To a Node
extern Node *cursor;

//Logic Map to Save Carbon Map
extern Node *logicMap[1001][1001];

//Map Boundaries
extern int mapMinX, mapMaxX;
extern int mapMinY, mapMaxY;


extern int normalizedBoundariesX, normalizedBoundariesY;
extern TableNode *coordinate_table_head[];
extern TableNode *coordinate_table_tail[];
extern MasterChainNode *chain_table_head[];
extern MasterChainNode *chain_table_tail[];

#endif
