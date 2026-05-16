#ifndef STACK_H
#define STACK_H
#include "linked_list.h"

typedef struct TStack {
    TList *top;
    int size;
} TStack;

void push(TStack *stack, char *name, char *DoB, char *DoD, char *definition);
void pushNode(TStack *stack, TList *node);
int isEmpty(TStack stack);
void pop(TStack *stack);
void recursiveDisplay(TStack stack);
void displayStack(TStack stack);
TStack *toStack(TList *merged);
TList *getInfoPersonality(TStack *stk, char *name);
TStack *pushSorted(TStack *stk, TList *node, int (*compare)(TList *, TList *));
TStack *sortNameStack(TStack *s);
TStack *deleteName(TStack *s, char *name);
TStack *updateStack(TStack *s, char *name, char *DoB, char *DoD, char *definition);
TQueue *stackToQueue(TStack *stk);
TList *s2l(TStack *stk);
TList *stackToList(TStack *stk);
TStack *addNameStack(TStack *s, char *name, char *DoB, char *DoD, char *definition);
int compareDef(TList *n1, TList *n2);
TStack *sortDefinition(TStack *stk);
int isShort(char *statement);
TStack *pronounciationStack(TStack *s);
char *getSmallest(TStack *stack);
int searchWord(char *text, char *word);
int isPersonalityKilled(TStack *stk, char *word);
TStack *pushBottom(TStack *stk, TList *node);
TStack *recRevStack(TStack *stk);
void continuousSearch(TStack *stk);

#endif
