#include <stdio.h>
// #include <stdlib.h>
// // #include"linked_list.h"
#include "stack.c"

struct TTree {
  struct TTree *right_child;
  char name[50];
  char definition[300];
  char DoB[10];
  char DoD[10];
  struct TTree *left_child;
};
typedef struct TTree TTree;

TTree *insertTree(TTree *tr, TList *node) {
  if (tr == NULL) {
    TTree *new_node = malloc(sizeof(TTree));
    strcpy(new_node->name, node->name);
    strcpy(new_node->definition, node->definition);
    strcpy(new_node->DoB, node->DoB);
    strcpy(new_node->DoD, node->DoD);

    new_node->right_child = new_node->left_child = NULL;
    return new_node;
  }

  if (strcmp(tr->name, node->name) < 0) {
    tr->right_child = insertTree(tr->right_child, node);
  } else {
    tr->left_child = insertTree(tr->left_child, node);
  }

  return tr;
}

TTree *toTree(TStack *stack) {
  TTree *tr = NULL;

  tr = insertTree(tr, (stack)->top);
  pop(stack);

  while (!isEmpty(*stack)) {
    tr = insertTree(tr, (stack)->top);
    pop(stack);
  }

  return tr;
}

TTree *fillTree(FILE *f) {
  if (!f) {
    printf("Could not read file\n");
    return NULL;
  }
  // getting name from a file

  char info[500];
  TTree *tr = malloc(sizeof(TTree));
  fgets(info, 500, f);
  char name[100];
  int i;
  for (i = 0; info[i] != '{'; i++) {
    name[i] = info[i];
  }
  name[i - 1] = '\0';
  strcpy(tr->name, name);

  while (fgets(info, 500, f)) {
    char name[100];
    for (i = 0; info[i] != '{'; i++) {
      name[i] = info[i];
    }
    name[i - 1] = '\0';
    TList *node = malloc(sizeof(TList));
    strcpy(node->name, name);
    insertTree(tr, node);
    free(node);
  }
  return tr;
}

TTree *getInfoNameTree(TTree *tr, char *name) {
  if (tr == NULL) {
    return NULL;
  } else if (strcmp(tr->name, name) == 0) {
    return tr;
  }

  if (strcmp(tr->name, name) > 0) {
    return getInfoNameTree(tr->left_child, name);
  } else {
    return getInfoNameTree(tr->right_child, name);
  }
}

TTree *addNameBST(TTree *tr, char *name, char *DoB, char *DoD) {
  TList *node = malloc(sizeof(TList));
  strcpy(node->name, name);
  strcpy(node->DoB, DoB);
  strcpy(node->DoD, DoD);

  tr = insertTree(tr, node);
  return tr;
}

TTree *getMinTree(TTree *tr) {
  if (tr == NULL)
    return NULL;
  TTree *node = tr->right_child;

  while (node->left_child->left_child != NULL)
    node = node->left_child;

  return node;
}

TTree *deleteNameBST(TTree *tr, char *name) {
  if (tr == NULL) {
    return NULL;
  } else if (strcmp(tr->name, name) == 0) {
    // getting minimum
    if (tr->left_child == NULL) {
      TTree *temp = tr->right_child;
      free(tr);
      return temp;
    } else if (tr->right_child == NULL) {
      TTree *temp = tr->right_child;
      free(tr);
      return temp;
    }
    TTree *pre_min = getMinTree(tr);
    // copy all the information here
    TTree *min = pre_min->left_child;
    pre_min->left_child = NULL;
    min->right_child = tr->right_child;
    min->left_child = tr->left_child;
    free(tr);
    return min;
  }

  if (strcmp(tr->name, name) > 0) {
    tr->left_child = deleteNameBST(tr->left_child, name);
  } else {
    tr->right_child = deleteNameBST(tr->right_child, name);
  }

  return tr;
}

/* -------------------- displayTree ----------------------------*/
void displayTree(TTree *R) {
  if (R != NULL) {
    printf("%s, ", R->name);
    displayTree(R->right_child);
    displayTree(R->left_child);
  };
}

/* ── updateNameBST ── */
TTree *updateNameBST(TTree *tr, char *name, char *def, char *DoB, char *DoD) {
  if (tr == NULL) return NULL;
  if (strcmp(tr->name, name) == 0) {
    strcpy(tr->definition, def);
    strcpy(tr->DoB, DoB);
    strcpy(tr->DoD, DoD);
    return tr;
  }
  if (strcmp(tr->name, name) > 0)
    tr->left_child = updateNameBST(tr->left_child, name, def, DoB, DoD);
  else
    tr->right_child = updateNameBST(tr->right_child, name, def, DoB, DoD);
  return tr;
}

/* ── traversalBSTinOrder ── */
void traversalBSTinOrder(TTree *tr) {
  if (tr == NULL) return;
  traversalBSTinOrder(tr->left_child);
  printf("(%s, Birth: %s, Death: %s)\n", tr->name, tr->DoB, tr->DoD);
  traversalBSTinOrder(tr->right_child);
}

/* ── traversalBSTpreOrder ── */
void traversalBSTpreOrder(TTree *tr) {
  if (tr == NULL) return;
  printf("(%s, Birth: %s, Death: %s)\n", tr->name, tr->DoB, tr->DoD);
  traversalBSTpreOrder(tr->left_child);
  traversalBSTpreOrder(tr->right_child);
}

/* ── traversalBSTpostOrder ── */
void traversalBSTpostOrder(TTree *tr) {
  if (tr == NULL) return;
  traversalBSTpostOrder(tr->left_child);
  traversalBSTpostOrder(tr->right_child);
  printf("(%s, Birth: %s, Death: %s)\n", tr->name, tr->DoB, tr->DoD);
}

/* ── heightSizeBST helpers ── */
static int treeHeight(TTree *tr) {
  if (tr == NULL) return 0;
  int lh = treeHeight(tr->left_child);
  int rh = treeHeight(tr->right_child);
  return 1 + (lh > rh ? lh : rh);
}

static int treeSize(TTree *tr) {
  if (tr == NULL) return 0;
  return 1 + treeSize(tr->left_child) + treeSize(tr->right_child);
}

void heightSizeBST(TTree *tr) {
  printf("Height: %d\n", treeHeight(tr));
  printf("Size: %d\n", treeSize(tr));
}

/* ── lowestCommonAncestor ── */
TTree *lowestCommonAncestor(TTree *tr, char *word1, char *word2) {
  if (tr == NULL) return NULL;
  if (strcmp(tr->name, word1) > 0 && strcmp(tr->name, word2) > 0)
    return lowestCommonAncestor(tr->left_child, word1, word2);
  if (strcmp(tr->name, word1) < 0 && strcmp(tr->name, word2) < 0)
    return lowestCommonAncestor(tr->right_child, word1, word2);
  return tr;
}

/* ── countNodesRange ── */
/* Counts nodes whose birth year is within [l, h] */
static int getYearFromDate(char *date) {
  int len = strlen(date);
  if (len == 0) return 0;
  if (len <= 4) return atoi(date);
  if (len >= 10) return atoi(date + 6);
  return atoi(date);
}

int countNodesRange(TTree *tr, int l, int h) {
  if (tr == NULL) return 0;
  int year = getYearFromDate(tr->DoB);
  int count = (year >= l && year <= h) ? 1 : 0;
  count += countNodesRange(tr->left_child, l, h);
  count += countNodesRange(tr->right_child, l, h);
  return count;
}

/* ── inOrderSuccessor ── */
TTree *inOrderSuccessor(TTree *tr, char *word) {
  TTree *successor = NULL;
  TTree *current = tr;
  while (current != NULL) {
    if (strcmp(current->name, word) > 0) {
      successor = current;
      current = current->left_child;
    } else {
      current = current->right_child;
    }
  }
  return successor;
}

/* ── BSTMirror ── */
TTree *BSTMirror(TTree *tr) {
  if (tr == NULL) return NULL;
  TTree *mirrored = malloc(sizeof(TTree));
  strcpy(mirrored->name, tr->name);
  strcpy(mirrored->definition, tr->definition);
  strcpy(mirrored->DoB, tr->DoB);
  strcpy(mirrored->DoD, tr->DoD);
  mirrored->left_child = BSTMirror(tr->right_child);
  mirrored->right_child = BSTMirror(tr->left_child);
  return mirrored;
}

/* ── isBalancedBST ── */
int isBalancedBST(TTree *tr) {
  if (tr == NULL) return 1;
  int lh = treeHeight(tr->left_child);
  int rh = treeHeight(tr->right_child);
  int diff = lh - rh;
  if (diff < -1 || diff > 1) return 0;
  return isBalancedBST(tr->left_child) && isBalancedBST(tr->right_child);
}

/* ── BTSMerge helpers ── */
static int storeInOrder(TTree *tr, TList **arr, int idx) {
  if (tr == NULL) return idx;
  idx = storeInOrder(tr->left_child, arr, idx);
  arr[idx] = malloc(sizeof(TList));
  strcpy(arr[idx]->name, tr->name);
  strcpy(arr[idx]->definition, tr->definition);
  strcpy(arr[idx]->DoB, tr->DoB);
  strcpy(arr[idx]->DoD, tr->DoD);
  arr[idx]->next = NULL;
  idx++;
  idx = storeInOrder(tr->right_child, arr, idx);
  return idx;
}

static TTree *sortedArrayToBST(TList **arr, int start, int end) {
  if (start > end) return NULL;
  int mid = (start + end) / 2;
  TTree *node = malloc(sizeof(TTree));
  strcpy(node->name, arr[mid]->name);
  strcpy(node->definition, arr[mid]->definition);
  strcpy(node->DoB, arr[mid]->DoB);
  strcpy(node->DoD, arr[mid]->DoD);
  node->left_child = sortedArrayToBST(arr, start, mid - 1);
  node->right_child = sortedArrayToBST(arr, mid + 1, end);
  return node;
}

static void mergeSortedArrays(TList **a, int na, TList **b, int nb,
                               TList **merged, int *nm) {
  int i = 0, j = 0, k = 0;
  while (i < na && j < nb) {
    if (strcmp(a[i]->name, b[j]->name) <= 0) merged[k++] = a[i++];
    else merged[k++] = b[j++];
  }
  while (i < na) merged[k++] = a[i++];
  while (j < nb) merged[k++] = b[j++];
  *nm = k;
}

TTree *BTSMerge(TTree *tr1, TTree *tr2) {
  int s1 = treeSize(tr1);
  int s2 = treeSize(tr2);
  TList **arr1 = malloc(s1 * sizeof(TList *));
  TList **arr2 = malloc(s2 * sizeof(TList *));
  storeInOrder(tr1, arr1, 0);
  storeInOrder(tr2, arr2, 0);
  TList **merged = malloc((s1 + s2) * sizeof(TList *));
  int nm = 0;
  mergeSortedArrays(arr1, s1, arr2, s2, merged, &nm);
  TTree *result = sortedArrayToBST(merged, 0, nm - 1);
  free(arr1);
  free(arr2);
  free(merged);
  return result;
}

/* ───────────── old main (commented out – use main.c instead) ─────────────
int main() {
  FILE *f = fopen("sample.txt", "r");
  if (f == NULL) {
    printf("File have not been read\n");
    return 1;
  }
  TList *head = getPersonality(f);
  TList *header = getDatePersonality(f);
  TList *merged = mergeNodes(head, header);
  TStack *stk = toStack(merged);
  TTree *tr = toTree(stk);
  TTree *info = getInfoNameTree(tr, "Emir Abdelkader");
  printf("(%s, Birth: %s, Death: %s, Definition:%s, size: %d) --> \n",
         info->name, info->DoB, info->DoD, info->definition,
         (int)(strlen(info->definition)));
  return 0;
}
*/
