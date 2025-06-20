// chain.cpp
#include "chain.h"
#include "model.h"
#include "config.h"
#include <stdlib.h>
#include <stdio.h>
#include <windows.h>
#define MAX_CARBONS 1001

static Node*  bestChain[MAX_CARBONS];
static int    bestChainLen;


static void gotoxy(int x, int y) 
{
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

//Hash Table Head and Tail for Longest Sequence Backtracking
MasterChainNode *chain_table_head[CHAIN_TABLE_SIZE];
MasterChainNode *chain_table_tail[CHAIN_TABLE_SIZE];


Node *edgeNode[1001];
int edgeNodeIndex = 0;
int maxChainLength = -1;

//Resetting HashTable
static void resetHashTable(){
    for(int i=0;i<CHAIN_TABLE_SIZE;i++)
        chain_table_head[i] = chain_table_tail[i] = NULL;
}

//Recursively Traverse All Node In the Multiple Linked List
//And Reset The Backtrack Attribute
static void resetBacktrack(Node *n,int dir){
    if(!n)
	{
    	return;	
	} 
    n->backtrack2 = NULL;
    if(dir!=DOWN)
	{
		resetBacktrack(n->up, UP);	
	}
    if(dir!=UP) 
	{
    	resetBacktrack(n->down, DOWN);
	}
    if(dir!=RIGHT)
	{
    	resetBacktrack(n->left, LEFT);
	} 
    if(dir!=LEFT)
	{
    	resetBacktrack(n->right, RIGHT);		
	} 
}

//Normalize Hashtable Index
static int lengthHash(int l){
    return l % CHAIN_TABLE_SIZE;
}

//Create New Carbon Node
static ChainNode* createNewChainNode(Node *n){
    ChainNode *c = (ChainNode*)malloc(sizeof *c);
    c->savedNode = n; c->next = c->prev = NULL;
    return c;
}

//Create New Master Node Containing The Whole Sequence
static MasterChainNode* createNewMasterChainNode(int l){
    MasterChainNode *m = (MasterChainNode*)malloc(sizeof *m);
    m->length = l;
	m->chainHead = m->chainTail = NULL;
    m->next = m->prev = NULL;
    return m;
}

//Inserting Carbon to Sequence In The Nested Linked List
static void insertCarbonToChain(Node *n, MasterChainNode *m){
    ChainNode *c = createNewChainNode(n);
    if(!m->chainHead) m->chainHead = m->chainTail = c;
    else { m->chainTail->next = c; c->prev = m->chainTail; m->chainTail = c; }
}

//Algorithm to Get The Longest Carbon Chain In The Hashtable and 
static void traverseLongest()
{
    int idx = lengthHash(maxChainLength);
    for(MasterChainNode *m=chain_table_head[idx]; m; m=m->next)
        if(m->length==maxChainLength)
		{
            for(ChainNode *c=m->chainHead; c; c=c->next)
            {
            	c->savedNode->isPrime = true;
			}
            break;
        }
}

static void debug_multiple_list_state(Node *n, int dir)
{
	if(n==NULL)
	{
		return;
	}
	printf("%d %d", n->coordinateX, n->coordinateY);
	if(n->backtrack2)
	{
		printf(" %d %d\n", n->backtrack2->coordinateX, n->backtrack2->coordinateY);
	}
	
	if(dir != RIGHT)
	{
		debug_multiple_list_state(n->left, LEFT);
	}
	
	if(dir != LEFT)
	{
		debug_multiple_list_state(n->right, RIGHT);
	}
	
	if(dir != DOWN)
	{
		debug_multiple_list_state(n->up, UP);
	}
	
	if(dir!=UP)
	{
		debug_multiple_list_state(n->down, DOWN);
	}
}

//Get All Starting Node In The Edge of The
//Carbon Structure
static void get_all_edge_carbon(Node *n,int dir){
    if(!n)
	{	
    	return;	
	}
	n->isPrime = false;
    if(n->hydrogenCount==3||n->hydrogenCount==4)
    {
    	edgeNode[edgeNodeIndex++] = n;
	}
    if(dir!=DOWN)
	{
		get_all_edge_carbon(n->up, UP);
	} 
    if(dir!=UP)
	{
		get_all_edge_carbon(n->down, DOWN);	
	} 
    if(dir!=RIGHT)
	{
    	get_all_edge_carbon(n->left, LEFT);	
	}
    if(dir!=LEFT)
	{
		get_all_edge_carbon(n->right, RIGHT);	
	}
}

void debug_edge_carbon()
{
	for(int i=0;i<edgeNodeIndex;i++)
	{
		printf("%d ", edgeNode[i]->hydrogenCount);
	}
	printf("\n");
}

void debug_hash_table()
{
	for(int i=0;i<CHAIN_TABLE_SIZE;i++)
	{
		MasterChainNode* temp = chain_table_head[i];
		if(temp == NULL)
		{
			continue;
		}
		printf("IDX %d: ", i);
		while(temp != NULL)
		{
			ChainNode* temp2 = temp->chainHead;
			while (temp2 != NULL)
			{
				printf("%d %d %d;",temp2->savedNode->hydrogenCount, temp2->savedNode->isPrime, temp->length);
				temp2 = temp2->next;
			}
			printf(" --> ");
			temp = temp->next;
		}
		printf("\n");
	}
}
static void dfs_chain(Node *current, Node *parent, Node *path[], int pathLen) {
    path[pathLen++] = current;

    bool isLeaf = true;
    Node *neighbors[4] = { current->up, current->down, current->left, current->right };
    for (int i = 0; i < 4; i++) {
        Node *nb = neighbors[i];
        if (nb && nb != parent) {
            isLeaf = false;
            dfs_chain(nb, current, path, pathLen);
        }
    }

    if (isLeaf) {
        if (pathLen > bestChainLen) {
            bestChainLen = pathLen;
            for (int i = 0; i < pathLen; i++)
                bestChain[i] = path[i];
        }
    }
}
void getLongestChainAll() {
    resetBacktrack(root, NONE);
    maxChainLength = 0;
    bestChainLen   = 0;

    edgeNodeIndex = 0;
    get_all_edge_carbon(root, NONE);

    for (int i = 0; i < edgeNodeIndex; i++) {
        Node *path[MAX_CARBONS];
        dfs_chain(edgeNode[i], NULL, path, 0);
    }

    for (int i = 0; i < bestChainLen; i++) {
        Node *n = bestChain[i];
        n->isPrime = true;
    }

    maxChainLength = bestChainLen;
}



