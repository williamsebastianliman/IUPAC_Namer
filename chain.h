// chain.h
#ifndef CHAIN_H
#define CHAIN_H

#include "types.h"

void getLongestChainAll(Node* roots, int deg,ChainSummary* currentSummary);
void annotateModel(Node* roots);
void dfs_reset_degree(Node *n, Node *parent);
void insertModelToTable(int identifier, Node* root);

#endif
