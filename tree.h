#ifndef TREE_H
#define TREE_H
#include "stack.h"

typedef struct TTree {
    struct TTree *right_child;
    char name[50];
    char definition[300];
    char DoB[10];
    char DoD[10];
    struct TTree *left_child;
} TTree;

TTree *insertTree(TTree *tr, TList *node);
TTree *toTree(TStack *stack);
TTree *fillTree(FILE *f);
TTree *getInfoNameTree(TTree *tr, char *name);
TTree *addNameBST(TTree *tr, char *name, char *DoB, char *DoD);
TTree *getMinTree(TTree *tr);
TTree *deleteNameBST(TTree *tr, char *name);
void displayTree(TTree *R);
TTree *updateNameBST(TTree *tr, char *name, char *def, char *DoB, char *DoD);
void traversalBSTinOrder(TTree *tr);
void traversalBSTpreOrder(TTree *tr);
void traversalBSTpostOrder(TTree *tr);
void heightSizeBST(TTree *tr);
TTree *lowestCommonAncestor(TTree *tr, char *word1, char *word2);
int countNodesRange(TTree *tr, int l, int h);
TTree *inOrderSuccessor(TTree *tr, char *word);
TTree *BSTMirror(TTree *tr);
int isBalancedBST(TTree *tr);
TTree *BTSMerge(TTree *tr1, TTree *tr2);

#endif
