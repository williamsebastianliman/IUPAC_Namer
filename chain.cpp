// chain.cpp
#include "chain.h"
#include "model.h"
#include "config.h"
#include <stdlib.h>
#include <stdio.h>

MasterChainNode *chain_table_head[CHAIN_TABLE_SIZE];
MasterChainNode *chain_table_tail[CHAIN_TABLE_SIZE];
Node *edgeNode[1001];
int edgeNodeIndex = 0;
int maxChainLength = -1;

static void resetHashTable(){
    for(int i=0;i<CHAIN_TABLE_SIZE;i++)
        chain_table_head[i] = chain_table_tail[i] = NULL;
}

static void resetBacktrack(Node *n,int dir){
    if(!n) return;
    n->backtrack2 = NULL;
    if(dir!=DOWN) resetBacktrack(n->up, UP);
    if(dir!=UP) resetBacktrack(n->down, DOWN);
    if(dir!=RIGHT) resetBacktrack(n->left, LEFT);
    if(dir!=LEFT) resetBacktrack(n->right, RIGHT);
}

static int lengthHash(int l){
    return l % CHAIN_TABLE_SIZE;
}

static ChainNode* createNewChainNode(Node *n){
    ChainNode *c = (ChainNode*)malloc(sizeof *c);
    c->savedNode = n; c->next = c->prev = NULL;
    return c;
}

static MasterChainNode* createNewMasterChainNode(int l){
    MasterChainNode *m = (MasterChainNode*)malloc(sizeof *m);
    m->length = l; m->chainHead = m->chainTail = NULL;
    m->next = m->prev = NULL;
    return m;
}

static void insertCarbonToChain(Node *n, MasterChainNode *m){
    ChainNode *c = createNewChainNode(n);
    if(!m->chainHead) m->chainHead = m->chainTail = c;
    else { m->chainTail->next = c; c->prev = m->chainTail; m->chainTail = c; }
}

static void traverseLongest(){
    int idx = lengthHash(maxChainLength);
    for(MasterChainNode *m=chain_table_head[idx]; m; m=m->next)
        if(m->length==maxChainLength){
            for(ChainNode *c=m->chainHead; c; c=c->next)
                c->savedNode->isPrime = true;
            break;
        }
}

static int longest_chain_dfs(Node *n,int len,int dir,Node *prev){
    if(n){
        if(dir!=DOWN) longest_chain_dfs(n->up, len+1, UP, n);
        else n->backtrack2 = n->up;
        if(dir!=UP) longest_chain_dfs(n->down, len+1, DOWN, n);
        else n->backtrack2 = n->down;
        if(dir!=RIGHT) longest_chain_dfs(n->left, len+1, LEFT, n);
        else n->backtrack2 = n->left;
        if(dir!=LEFT) longest_chain_dfs(n->right, len+1, RIGHT, n);
        else n->backtrack2 = n->right;
    } else {
        if(len>maxChainLength){
            maxChainLength = len;
            MasterChainNode *m = createNewMasterChainNode(len);
            int idx = lengthHash(len);
            if(!chain_table_head[idx]) chain_table_head[idx] = chain_table_tail[idx] = m;
            else { chain_table_tail[idx]->next = m; m->prev = chain_table_tail[idx]; chain_table_tail[idx] = m; }
            for(Node *t=prev; t; t=t->backtrack2)
                insertCarbonToChain(t, m);
        }
    }
    return 0;
}

static void longest_chain_all_dfs(Node *n,int dir){
    if(!n) return;
    if(n->hydrogenCount==3||n->hydrogenCount==4)
        edgeNode[edgeNodeIndex++] = n;
    if(dir!=DOWN) longest_chain_all_dfs(n->up, UP);
    if(dir!=UP) longest_chain_all_dfs(n->down, DOWN);
    if(dir!=RIGHT) longest_chain_all_dfs(n->left, LEFT);
    if(dir!=LEFT) longest_chain_all_dfs(n->right, RIGHT);
}

void getLongestChainAll(){
    edgeNodeIndex = 0;
    maxChainLength = -1;
    resetHashTable();
    longest_chain_all_dfs(root, NONE);
    for(int i=0;i<edgeNodeIndex;i++){
        longest_chain_dfs(edgeNode[i], 0, NONE, NULL);
        resetBacktrack(root, NONE);
    }
    traverseLongest();
}
