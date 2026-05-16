#ifndef RECURSION_H
#define RECURSION_H
#include "linked_list.h"

int countOccurence(FILE *f, char *name);
void removeOccurence(FILE *f, char *word);
void replaceOccurence(FILE *f, char *name, char *DoB, char *DoD);
void namePermutation(char *name, int start, int end);
void subseqName(char *word, char *buf, int idx, int bidx);
void longestSubyear(TList *events, char *date1, char *date2);
int distinctSubseqWord(char *event, int n);
int isPalindromeWord(char *word, int left, int right);

#endif
