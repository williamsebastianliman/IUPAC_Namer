// chain.cpp
#include "chain.h"
#include "model.h"
#include "config.h"
#include "util.h"
#include <stdlib.h>
#include <stdio.h>
#include <windows.h>
#define MAX_CARBONS 10001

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
				printf("%d %d;",temp2->savedNode->coordinateX, temp2->savedNode->coordinateY);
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
    for (int i = 0; i < 4; i++) 
	{
        Node *nb = neighbors[i];
        if (nb && nb != parent) 
		{
            isLeaf = false;
            dfs_chain(nb, current, path, pathLen);
        }
    }

    if (isLeaf) 
	{
        if (pathLen >= bestChainLen) 
		{
			bestChainLen = pathLen;
			//Create Master Node
        	MasterChainNode* newMasterChainNode = createNewMasterChainNode(pathLen);
        	int hashIdx = lengthHash(pathLen);
        	
        	//Push Tail to Hash Table
        	if(chain_table_head[hashIdx] == NULL)
        	{
        		chain_table_head[hashIdx] = chain_table_tail[hashIdx] = newMasterChainNode;
			}
			else
			{
				chain_table_tail[hashIdx]->next = newMasterChainNode;
				newMasterChainNode->prev = chain_table_tail[hashIdx];
				chain_table_tail[hashIdx] = newMasterChainNode;	
			}
            
            for (int i = 0; i < pathLen; i++)
            {
            	insertCarbonToChain(path[i], newMasterChainNode);
            	bestChain[i] = path[i];
			}
        }
    }
}
MasterChainNode* maxChainArr[10001];
int getMaxChainListSize(int length)
{
	int currentSize = 0;
	int hashIdx = lengthHash(length);
	MasterChainNode* temp = chain_table_head[hashIdx];
	while(temp!=NULL)
	{
		if(temp->length == length)
		{
			maxChainArr[currentSize] = temp;
			currentSize++;
		}
		temp = temp->next;
	}
	return currentSize;
}

void makeTempPrime(MasterChainNode* masterNode)
{
	ChainNode* temp = masterNode->chainHead;
	while(temp!=NULL)
	{
		temp->savedNode->tempPrime = true;
		temp = temp->next;
	}
}
void resetTempPrime(MasterChainNode* masterNode)
{
	ChainNode* temp = masterNode->chainHead;
	while(temp!=NULL)
	{
		temp->savedNode->tempPrime = false;
		temp = temp->next;
	}
}

int nodeBranchCounter(Node* node)
{
	int branchCount = 0;
	if(node->up!=NULL && node->up->tempPrime == false)
	{
		branchCount++;
	}
	if(node->down!=NULL && node->down->tempPrime == false)
	{
		branchCount++;
	}
	if(node->left!=NULL && node->left->tempPrime == false)
	{
		branchCount++;
	}
	if(node->right!=NULL && node->right->tempPrime == false)
	{
		branchCount++;
	}
	return branchCount;
}

int listBranchCounter(MasterChainNode* chain)
{
	int totalBranchCount = 0;
	makeTempPrime(chain);
	ChainNode* temp = chain->chainHead;
	while(temp != NULL)
	{
		int bc = nodeBranchCounter(temp->savedNode);
		totalBranchCount+=bc;
		temp=temp->next;
	}
	resetTempPrime(chain);
	return totalBranchCount;
}
bool isNodeHaveBranch(Node* node)
{
	if(node->up!=NULL && node->up->tempPrime == false)
	{
		return true;
	}
	if(node->down!=NULL && node->down->tempPrime == false)
	{
		return true;
	}
	if(node->left!=NULL && node->left->tempPrime == false)
	{
		return true;
	}
	if(node->right!=NULL && node->right->tempPrime == false)
	{
		return true;
	}
	return false;
}
//Chain Numbering Section
bool giveBestNumberToChain(MasterChainNode* masterChainNode, int *idxNum)
{
	bool isLeft = true;
	ChainNode* headNode = masterChainNode->chainHead;
	//Left Numbering
	int leftArrNum[1001];
	int leftSize = 0;
	int currentLeftIdx = 1;
	while(headNode!=NULL)
	{
		if(isNodeHaveBranch(headNode->savedNode))
		{
			leftArrNum[leftSize] = currentLeftIdx;
			leftSize++;
		}
		currentLeftIdx++;
		headNode = headNode->next;
	}
	//Right Numbering
	ChainNode* tailNode = masterChainNode->chainTail;
	int rightArrNum[1001];
	int rightSize = 0;
	int currentRightIdx = 1;
	while(tailNode!=NULL)
	{
		if(isNodeHaveBranch(tailNode->savedNode))
		{
			rightArrNum[rightSize] = currentRightIdx;
			rightSize++;
		}
		currentRightIdx++;
		tailNode = tailNode->prev;
	}
	for(int i=0;i<leftSize;i++)
	{
		if(leftArrNum[i]<rightArrNum[i])
		{
			isLeft = true;
			idxNum = leftArrNum;
			break;
		}
		else if(rightArrNum[i]>leftArrNum[i])
		{
			isLeft = false;
			idxNum = rightArrNum;
			break;
		}
	}
	return isLeft;
}

SmallestNodePack* createNewSmallestNodePack(MasterChainNode* masterChainNode, int* arr)
{
	SmallestNodePack* newNodePack = (SmallestNodePack*)malloc(sizeof(SmallestNodePack));
	newNodePack->arr = arr;
	newNodePack->masterChainNode = masterChainNode;
}

MasterChainNode* chainTiebreaker()
{
	gotoxy(0,35);
	debug_hash_table();
	
	//Choose Chain Based On Branch Counter
	int branchCountBestChainSize = 0;
	MasterChainNode* best_chain_branch_count[1001];
	int branchRank[1001];
	int bestBranchCount = -1;
	
	int size = getMaxChainListSize(bestChainLen);
//	gotoxy(0,37);
//	printf("size count: %d\n", size);
	if(size == 1)
	{
		return maxChainArr[0];
	}
	for(int i=0;i<size;i++)
	{
		int bcCount = listBranchCounter(maxChainArr[i]);
		if(bcCount >= bestBranchCount)
		{
			bestBranchCount = bcCount;
			best_chain_branch_count[branchCountBestChainSize] = maxChainArr[i];
			branchRank[branchCountBestChainSize] = bcCount;
			branchCountBestChainSize++;
		}
	}
	//Filter the Chain That Is Have The Best Branch Count
	MasterChainNode* real_best_chain_branch_count[1001];
	int realBranchCountBestChainSize = 0;
	for(int i=0;i<branchCountBestChainSize;i++)
	{
		if(branchRank[i] == bestBranchCount)
		{
			real_best_chain_branch_count[realBranchCountBestChainSize] = best_chain_branch_count[i]; 
			realBranchCountBestChainSize++;
		}
	}
	gotoxy(0,42);
	printf("max branch: %d %d", bestBranchCount, realBranchCountBestChainSize);
	if(branchCountBestChainSize == 1)
	{
		return real_best_chain_branch_count[0];
	}
	//Choose Chain Based On Smallest Branch Number
	SmallestNodePack* chainNumberTable[1001];
	int chainNumberTableSize = 0;
	for(int i=0;i<branchCountBestChainSize;i++)
	{
		int chainNumbers[1001];		
		giveBestNumberToChain(best_chain_branch_count[i], chainNumbers);
		SmallestNodePack* newNodePack = createNewSmallestNodePack(real_best_chain_branch_count[i], chainNumbers);
		chainNumberTable[chainNumberTableSize] = newNodePack;
		chainNumberTableSize++;
	}
	mergeSort2D(chainNumberTable,0,chainNumberTableSize-1, bestBranchCount);
	return chainNumberTable[0]->masterChainNode;
}
void getLongestChainAll() {
    resetBacktrack(root, NONE);
    resetHashTable();
    maxChainLength = 0;
    bestChainLen   = 0;

    edgeNodeIndex = 0;
    get_all_edge_carbon(root, NONE);

    for (int i = 0; i < edgeNodeIndex; i++) 
	{
        Node *path[MAX_CARBONS];
        dfs_chain(edgeNode[i], NULL, path, 0);
    }
	MasterChainNode* bestChain = chainTiebreaker();
	ChainNode* tempNode = bestChain->chainHead;
	while(tempNode!=NULL)
	{
		tempNode->savedNode->isPrime = true;
		tempNode = tempNode->next;	
	}

    maxChainLength = bestChainLen;
}
