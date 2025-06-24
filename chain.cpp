// chain.cpp
#include "chain.h"
#include "model.h"
#include "config.h"
#include "util.h"
#include <stdlib.h>
#include <stdio.h>
#include <windows.h>
#include <string.h>
#define MAX_CARBONS 10001

static Node*  bestChain[MAX_CARBONS];
static int    bestChainLen;

Node* activeRoots[1001];
ChainSummary* activeSummaries[1001];
int activeRootsSize = 0;
int currentDeg = 1;
bool rootRemaining = true;

static void gotoxy(int x, int y) 
{
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

static void clearLine(int y) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(h, &info);

    COORD start = { 0, (SHORT)y };
    DWORD written;
    FillConsoleOutputCharacterA(h, ' ', info.dwSize.X, start, &written);
    FillConsoleOutputAttribute(h, info.wAttributes, info.dwSize.X, start, &written);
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
static void dfs_chain(Node *current, Node *parent, Node *path[], int pathLen) 
{
    path[pathLen++] = current;

    bool isLeaf = true;
    Node *neighbors[4] = { current->up, current->down, current->left, current->right };
    for (int i = 0; i < 4; i++) 
	{
        Node *nb = neighbors[i];
        if (nb && nb != parent && nb->isPrime == false) 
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
	if(node->up!=NULL && node->up->tempPrime == false && node->up->isPrime == false)
	{
		branchCount++;
	}
	if(node->down!=NULL && node->down->tempPrime == false && node->down->isPrime == false)
	{
		branchCount++;
	}
	if(node->left!=NULL && node->left->tempPrime == false && node->left->isPrime == false)
	{
		branchCount++;
	}
	if(node->right!=NULL && node->right->tempPrime == false && node->right->isPrime == false)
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
//Chain Numbering Section
void debugMasterChainNode(MasterChainNode* masterChainNode)
{
	ChainNode* chainNode = masterChainNode->chainHead;
	while(chainNode!=NULL)
	{
		printf("%d %d;", chainNode->savedNode->coordinateX, chainNode->savedNode->coordinateY);
		chainNode = chainNode->next;
	}
}
bool giveBestNumberToChain(MasterChainNode* masterChainNode, int *idxNum)
{
	makeTempPrime(masterChainNode);
	bool isLeft = true;
	ChainNode* headNode = masterChainNode->chainHead;
	
	//Left Numbering
	int leftArrNum[1001];
	int leftSize = 0;
	int currentLeftIdx = 1;
	while(headNode!=NULL)
	{
		int bc = nodeBranchCounter(headNode->savedNode);
		if(bc>0)
		{
			for(int i=0;i<bc;i++)
			{
				leftArrNum[leftSize] = currentLeftIdx;
				leftSize++;
			}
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
		int bc = nodeBranchCounter(tailNode->savedNode);
		if(bc>0)
		{
			for(int i=0;i<bc;i++)
			{
				rightArrNum[rightSize] = currentRightIdx;
				rightSize++;
			}
		}
		currentRightIdx++;
		tailNode = tailNode->prev;
	}
	bool isFound = false;
	for(int i=0;i<leftSize;i++)
	{
		if(leftArrNum[i]<rightArrNum[i])
		{
			isLeft = true;
			for(int j=0;j<leftSize;j++)
			{
				idxNum[j] = leftArrNum[j];
			}
			isFound = true;
			break;
		}
		else if(rightArrNum[i]<leftArrNum[i])
		{
			isLeft = false;
			for(int j=0;j<rightSize;j++)
			{
				idxNum[j] = rightArrNum[j];
			}
			isFound = true;
			break;
		}
	}
	if(!isFound)
	{
		for(int j=0;j<leftSize;j++)
		{
			idxNum[j] = leftArrNum[j];
		}
	}
	resetTempPrime(masterChainNode);
	return isLeft;
}

SmallestNodePack* createNewSmallestNodePack(MasterChainNode* masterChainNode, int* arr)
{
	SmallestNodePack* newNodePack = (SmallestNodePack*)malloc(sizeof(SmallestNodePack));
	newNodePack->arr = arr;
	newNodePack->masterChainNode = masterChainNode;
	return newNodePack;
}

MasterChainNode* chainTiebreaker()
{
	
	//Choose Chain Based On Branch Counter
	int branchCountBestChainSize = 0;
	MasterChainNode* best_chain_branch_count[1001];
	int branchRank[1001];
	int bestBranchCount = -1;
	
	int size = getMaxChainListSize(bestChainLen);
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
	if(realBranchCountBestChainSize == 1)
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
ChainSummary* createNewChainSummary()
{
	ChainSummary* newChainSummary = (ChainSummary*)malloc(sizeof(ChainSummary));
	newChainSummary->branchCount = 0;
	newChainSummary->isEnd = false;
	newChainSummary->deg = 0;
	strcpy(newChainSummary->name,"");
	for(int i=0;i<1000;i++)
	{
		newChainSummary->branchIdx[i] = NULL;
		newChainSummary->chainSummaries[i] = NULL;
	}
	return newChainSummary;
}
void initializeBranchRoot(Node* node, int deg)
{
	if(node->up&&node->up->isPrime==false)
	{
		node->up->deegre = deg+1;
		activeRoots[activeRootsSize] = node->up;
		activeSummaries[activeRootsSize] = createNewChainSummary();
		activeRootsSize++;			
	}
	if(node->down&&node->down->isPrime==false)
	{
		node->down->deegre = deg+1;
		activeRoots[activeRootsSize] = node->down;
		activeSummaries[activeRootsSize] = createNewChainSummary();
		activeRootsSize++;
	}
	if(node->left&&node->left->isPrime==false)
	{
		node->left->deegre = deg+1;
		activeRoots[activeRootsSize] = node->left;
		activeSummaries[activeRootsSize] = createNewChainSummary();
		activeRootsSize++;			
	}
	if(node->right&&node->right->isPrime==false)
	{
		node->right->deegre = deg+1;
		activeRoots[activeRootsSize] = node->right;
		activeSummaries[activeRootsSize] = createNewChainSummary();
		activeRootsSize++;			
	}
	
}
bool isEndChain(MasterChainNode* masterNode)
{
	ChainNode* temp = masterNode->chainHead;
	bool streakEmpty = true;
	while(temp!=NULL)
	{
		if(temp->savedNode->up!=NULL&&temp->savedNode->up->isPrime==false||temp->savedNode->left!=NULL&&temp->savedNode->left->isPrime==false||temp->savedNode->down!=NULL&&temp->savedNode->down->isPrime==false||temp->savedNode->right!=NULL&&temp->savedNode->right->isPrime==false)
		{
			return false;
		}
		temp = temp->next;
	}
	return true;
}

//Enrich Summary Must Be Called After IsPrime Is Already Set
int call_count = 0;
void enrichSummary(MasterChainNode* masterNode, ChainSummary* currentSummary, int deg)
{
	currentSummary->deg = deg;
	int numIdx[1001];
	int min = activeRootsSize;
	
	bool isLeft = giveBestNumberToChain(masterNode, numIdx);
	
	if(isLeft)
	{
		ChainNode* temp = masterNode->chainHead;
		while(temp!=NULL)
		{
			initializeBranchRoot(temp->savedNode,deg);
			temp = temp->next;
		}
		
	}
	else
	{
		ChainNode* temp = masterNode->chainTail;
		while(temp!=NULL)
		{
			initializeBranchRoot(temp->savedNode, deg);
			temp = temp->prev;
		}
	}
	int max = activeRootsSize;
	//Set Chain Summaries
	for(int i=min;i<max;i++)
	{
		currentSummary->chainSummaries[currentSummary->branchCount] = activeSummaries[i];
		currentSummary->branchCount++;
	}
	
	//Set Branch Index
	for(int i=0;i<currentSummary->branchCount;i++)
	{
		currentSummary->branchIdx[i] = numIdx[i];
	}
	//Set Chain Ending Status
	currentSummary->isEnd = isEndChain(masterNode);
}
void getLongestChainAll(Node* roots, int deg, ChainSummary* currentSummary, bool forceRoot) {
    resetBacktrack(roots, NONE);
    resetHashTable();
    maxChainLength = 0;
    bestChainLen   = 0;

    edgeNodeIndex = 0;
    get_all_edge_carbon(roots, NONE);
	
	if(!forceRoot)
	{
		for(int i = 0; i < edgeNodeIndex; i++) 
		{
	        Node *path[MAX_CARBONS];
	        dfs_chain(edgeNode[i], NULL, path, 0);
	    }
	}
	else
	{
		Node *path[MAX_CARBONS];
		dfs_chain(roots, NULL, path, 0);
	}
    
	MasterChainNode* bestChain = chainTiebreaker();
	ChainNode* tempNode = bestChain->chainHead;
	
	int carbonCount = 0;
	while(tempNode!=NULL)
	{
		tempNode->savedNode->deegre = deg;
		tempNode->savedNode->isPrime = true;
		tempNode = tempNode->next;
		carbonCount++;	
	}
	
	currentSummary->carbonCount = carbonCount;
	
	enrichSummary(bestChain,currentSummary, deg);
    maxChainLength = bestChainLen;
}
Node* initialChainArr[1001];
int currentInitialIdx = 0;
Node* initialLongestChain(Node* roots)
{
	resetBacktrack(roots, NONE);
    resetHashTable();
    maxChainLength = 0;
    bestChainLen   = 0;
    edgeNodeIndex = 0;
    get_all_edge_carbon(roots, NONE);
    for(int i = 0; i < edgeNodeIndex; i++) 
	{
        Node *path[MAX_CARBONS];
        dfs_chain(edgeNode[i], NULL, path, 0);
    }
    MasterChainNode* bestChain = chainTiebreaker();
	ChainNode* tempNode = bestChain->chainHead;
	return tempNode->savedNode;
}
void resetAnnotation()
{
	activeRootsSize = 0;
	currentDeg = 1;
	rootRemaining = true;
}
int count_test = 1;
ChainSummary* rootSummary;
void debugSummary(ChainSummary* chainSummary)
{
	for(int i=42;i<52;i++)
	{
		clearLine(i);
	}
	printf("carbon count: %d\n", chainSummary->carbonCount);
	printf("branch count: %d\n", chainSummary->branchCount);
	printf("branch idx: ");
	for(int i=0;i<chainSummary->branchCount;i++)
	{
		printf("%d ", chainSummary->branchIdx[0]);
	}
	printf("\n");
	if(chainSummary->chainSummaries[0])
	{
		printf("child overview: %d\n", chainSummary->chainSummaries[0]->branchCount);
	}
	printf("name: %s\n", chainSummary->name);
	printf("is end: %d\n", chainSummary->isEnd);
}

typedef struct {
    int   loc;
    char  name[64];
} Substituent;

static int _cmp_sub(const void *A, const void *B) {
    const Substituent *a = (const Substituent*)A;
    const Substituent *b = (const Substituent*)B;
    int c = strcmp(a->name, b->name);
    return c ? c : (a->loc - b->loc);
}

static int _cmp_int(const void *A, const void *B) {
    return *(int*)A - *(int*)B;
}

Node* findRootInDeegreOne(Node* root)
{
	
}

char* resolveNameRec(ChainSummary *cs) {
    if (cs->isEnd) {
        if (cs->deg == 1) {
            char *alk = getAlkaneName(cs->carbonCount);
            strcpy(cs->name, alk);
            return cs->name;
        } else {
            char *alkyl = getAlkylName(cs->carbonCount);
            strcpy(cs->name, alkyl);
            return cs->name;
        }
    }

    Substituent subs[1001];
    int nsubs = 0;
    for (int i = 0; i < cs->branchCount; i++) {
        ChainSummary *ch = cs->chainSummaries[i];
        if (!ch) continue;
        if (ch->name[0] == '\0') 
            resolveNameRec(ch);

        subs[nsubs].loc = cs->branchIdx[i];
        strncpy(subs[nsubs].name, ch->name, sizeof subs[nsubs].name);
        subs[nsubs].name[sizeof subs[nsubs].name - 1] = 0;
        nsubs++;
    }

    qsort(subs, nsubs, sizeof *subs, _cmp_sub);

    char *out = cs->name;
    out[0] = 0;
    strcat(out, "(");

    int idx = 0;
    while (idx < nsubs) {
        const char *root = subs[idx].name;
        int locs[1001], count = 0;
        do {
            locs[count++] = subs[idx].loc;
            idx++;
        } while (idx < nsubs && strcmp(subs[idx].name, root) == 0);

        qsort(locs, count, sizeof *locs, _cmp_int);

        for (int i = 0; i < count; i++) {
            if (i) strcat(out, ",");
            char num[8];
            sprintf(num, "%d", locs[i]);
            strcat(out, num);
        }
        strcat(out, "-");

        if (count > 1) {
            strcat(out, getPrefix(count));
        }

        strcat(out, root);
        strcat(out, "-");
    }

    strcat(out, getAlkaneName(cs->carbonCount));
    strcat(out, ")");

    return out;
}
void resolveName(ChainSummary* chainSummary)
{
	char* finalName = resolveNameRec(chainSummary);
	clearLine(50);
	gotoxy(0,50);
	printf("IUPAC NAME: %s\n", finalName);
	printf("Press O to Remove Annotation\n");
}
void annotateModel(Node* roots)
{
	//Reset Chain Summary and Active Root
	resetAnnotation();
	
	//Change Root to Be Always At Deegre One Chain
	roots = initialLongestChain(roots);
	//Initialize First Root
	activeRoots[0] = roots;
	activeSummaries[0] = createNewChainSummary();
	activeRootsSize++;
	bool firstTime = true;
	
	while(activeRootsSize)
	{
		bool isFound = false;
		
		Node* processedRoot[1001];
		ChainSummary* processedSummary[1001];
		int processedRootSize=0;
		for(int i=0;i<activeRootsSize;i++)
		{
			if(activeRoots[i]->deegre == currentDeg)
			{
				processedRoot[processedRootSize] = activeRoots[i];
				processedSummary[processedRootSize] = activeSummaries[i]; 
				processedRootSize++;
			}
		}
		for(int i=0;i<processedRootSize;i++)
		{
			if(firstTime)
			{
				firstTime = false;
				isFound = true;
				getLongestChainAll(processedRoot[i], currentDeg, processedSummary[i],false);
				rootSummary = processedSummary[i];	
			}
			else
			{
				isFound = true;
				getLongestChainAll(processedRoot[i], currentDeg, processedSummary[i],true);
			}
		}
		if(!isFound)
		{
			break;
		}
		currentDeg++;
	}
	resolveName(rootSummary);
}
void dfs_reset_degree(Node *n, Node *parent) 
{
    if (!n) return;
    n->deegre = 1;
    n->isPrime = false;
    if (n->up    && n->up    != parent) dfs_reset_degree(n->up,    n);
    if (n->down  && n->down  != parent) dfs_reset_degree(n->down,  n);
    if (n->left  && n->left  != parent) dfs_reset_degree(n->left,  n);
    if (n->right && n->right != parent) dfs_reset_degree(n->right, n);
}

