#include<stdio.h>
#include<stdlib.h>
#include<string.h>
/* tree.c includes stack.c which includes linked_list.c */
#include"tree.c"
#include"recursion.c"



/* ── Forward declarations for tree types used in menu ── */

void printSeparator() {
  printf("\n════════════════════════════════════════════════════════════════\n");
}

void printHeader(char *title) {
  printSeparator();
  printf("  %s\n", title);
  printSeparator();
}

void waitForUser() {
  printf("\nPress Enter to continue...");
  getchar();
  getchar();
}

void linkedListMenu(TList **s, TList **a, TList **merged) {
  int choice;
  do {
    printHeader("LINKED LIST & QUEUE OPERATIONS");
    printf("  1.  Display Personalities (name + definition)\n");
    printf("  2.  Display Dates (name + DoB + DoD)\n");
    printf("  3.  Display Merged List (full info)\n");
    printf("  4.  Search by Name\n");
    printf("  5.  Search by Date of Birth\n");
    printf("  6.  Search by Date of Death\n");
    printf("  7.  Find Similar Personalities (by year)\n");
    printf("  8.  Count/Find Personalities by keyword\n");
    printf("  9.  Sort Alphabetically\n");
    printf("  10. Sort by Name Length\n");
    printf("  11. Sort by Age\n");
    printf("  12. Find Palindromes in definitions\n");
    printf("  13. Merge Lists (Doubly Linked)\n");
    printf("  14. Merge Lists (Circular)\n");
    printf("  15. Add Personality\n");
    printf("  16. Add Event\n");
    printf("  17. Delete Personality\n");
    printf("  18. Update Personality\n");
    printf("  19. Priority Queue by Name Words\n");
    printf("  20. Priority Queue by Age\n");
    printf("  21. Convert Merged to Queue\n");
    printf("  0.  Back to Main Menu\n");
    printf("\n  Choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1: printHeader("Personalities"); displayLLL(*s); waitForUser(); break;
      case 2: printHeader("Dates"); displayDateLLL(*a); waitForUser(); break;
      case 3: printHeader("Merged List"); FullDisplay(*merged); waitForUser(); break;
      case 4: {
        char name[50];
        printf("  Enter name: "); getchar(); fgets(name, 50, stdin);
        name[strcspn(name, "\n")] = '\0';
        TList *found = findPersonality(*merged, name);
        if (found) printf("  Name: %s\n  Def: %s\n  DoB: %s\n  DoD: %s\n",
                          found->name, found->definition, found->DoB, found->DoD);
        waitForUser(); break;
      }
      case 5: {
        char dob[20];
        printf("  Enter Date of Birth: "); getchar(); fgets(dob, 20, stdin);
        dob[strcspn(dob, "\n")] = '\0';
        TList *node = malloc(sizeof(TList)); strcpy(node->DoB, dob);
        getInfoByDates(*merged, node); free(node);
        waitForUser(); break;
      }
      case 6: {
        char dod[20];
        printf("  Enter Date of Death: "); getchar(); fgets(dod, 20, stdin);
        dod[strcspn(dod, "\n")] = '\0';
        TList *node = malloc(sizeof(TList)); strcpy(node->DoD, dod);
        getInfoByDates2(*merged, node); free(node);
        waitForUser(); break;
      }
      case 7: {
        char year[10];
        printf("  Enter year (e.g. 1920): "); getchar(); fgets(year, 10, stdin);
        year[strcspn(year, "\n")] = '\0';
        TList *sim = similarPersonality(*merged, year, year);
        if (sim) { printHeader("Similar Personalities"); FullDisplay(sim); }
        else printf("  No matches found.\n");
        waitForUser(); break;
      }
      case 8: {
        char kw[50];
        printf("  Enter keyword: "); getchar(); fgets(kw, 50, stdin);
        kw[strcspn(kw, "\n")] = '\0';
        TList *results = countPersonality(*merged, kw);
        if (results) { printHeader("Matching Personalities"); FullDisplay(results); }
        else printf("  No matches found.\n");
        waitForUser(); break;
      }
      case 9: {
        printHeader("Sorted Alphabetically");
        TList *sorted = sortWords(*merged);
        FullDisplay(sorted);
        waitForUser(); break;
      }
      case 10: {
        printHeader("Sorted by Name Length");
        TList *sorted = sortWords2(*merged);
        FullDisplay(sorted);
        waitForUser(); break;
      }
      case 11: {
        printHeader("Sorted by Age");
        TList *sorted = sortPersonality(*merged);
        FullDisplay(sorted);
        waitForUser(); break;
      }
      case 12: {
        printHeader("Palindromes in Definitions");
        TList *pals = palindromeName(*merged);
        if (pals) displayLLL(pals);
        else printf("  No palindromes found.\n");
        waitForUser(); break;
      }
      case 13: {
        printHeader("Doubly Linked Merged List");
        *merged = mergeNodes(*s, *a);
        FullDisplay(*merged);
        waitForUser(); break;
      }
      case 14: {
        printHeader("Circular Merged List");
        TList *circ = merge2Nodes(*s, *a);
        displayCircular(circ);
        waitForUser(); break;
      }
      case 15: {
        char n[50], dob[10], dod[10], def[300];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        printf("  DoB: "); fgets(dob, 10, stdin); dob[strcspn(dob,"\n")]='\0';
        printf("  DoD: "); fgets(dod, 10, stdin); dod[strcspn(dod,"\n")]='\0';
        printf("  Definition: "); fgets(def, 300, stdin); def[strcspn(def,"\n")]='\0';
        FILE *f = fopen("sample.txt", "r+");
        addPersonality(f, s, a, n, dob, dod, def);
        /* Reload merged list */
        f = fopen("sample.txt", "r");
        TList *ns = getPersonality(f); TList *na = getDatePersonality(f); fclose(f);
        *s = ns; *a = na; *merged = mergeNodes(*s, *a);
        printf("  Personality added!\n");
        waitForUser(); break;
      }
      case 16: {
        char ev[50], dt[20], def[300];
        printf("  Event name: "); getchar(); fgets(ev, 50, stdin); ev[strcspn(ev,"\n")]='\0';
        printf("  Date: "); fgets(dt, 20, stdin); dt[strcspn(dt,"\n")]='\0';
        printf("  Description: "); fgets(def, 300, stdin); def[strcspn(def,"\n")]='\0';
        FILE *f = fopen("sample.txt", "r+");
        addEvent(f, NULL, ev, dt, def);
        printf("  Event added!\n");
        waitForUser(); break;
      }
      case 17: {
        char n[50];
        printf("  Name to delete: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        FILE *f = fopen("sample.txt", "r+");
        *s = deletePersonality(f, *s, *a, n);
        f = fopen("sample.txt", "r");
        *a = getDatePersonality(f); fclose(f);
        *merged = mergeNodes(*s, *a);
        printf("  Deleted.\n");
        waitForUser(); break;
      }
      case 18: {
        char n[50], dob[10], dod[10], def[300];
        printf("  Name to update: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        printf("  New DoB: "); fgets(dob, 10, stdin); dob[strcspn(dob,"\n")]='\0';
        printf("  New DoD: "); fgets(dod, 10, stdin); dod[strcspn(dod,"\n")]='\0';
        printf("  New Definition: "); fgets(def, 300, stdin); def[strcspn(def,"\n")]='\0';
        FILE *f = fopen("sample.txt", "r+");
        updatePersonality(f, *s, *a, n, def, dob, dod);
        f = fopen("sample.txt", "r");
        TList *ns = getPersonality(f); TList *na = getDatePersonality(f); fclose(f);
        *s = ns; *a = na; *merged = mergeNodes(*s, *a);
        printf("  Updated.\n");
        waitForUser(); break;
      }
      case 19: {
        printHeader("Priority Queue by Name Word Count");
        TQueue *q = sName(*merged);
        displayQueue(q);
        waitForUser(); break;
      }
      case 20: {
        printHeader("Priority Queue by Age");
        TQueue *q = Page(*merged);
        displayQueue(q);
        waitForUser(); break;
      }
      case 21: {
        printHeader("Merged List as Queue");
        TQueue *q = toQueue(*merged);
        displayQueue(q);
        waitForUser(); break;
      }
      case 0: break;
      default: printf("  Invalid choice.\n"); break;
    }
  } while (choice != 0);
}

void stackMenu(TList *merged) {
  TStack *stk = toStack(merged);
  int choice;
  do {
    printHeader("STACK OPERATIONS");
    printf("  1.  Display Stack\n");
    printf("  2.  Search Personality in Stack\n");
    printf("  3.  Sort Stack by Name\n");
    printf("  4.  Delete from Stack\n");
    printf("  5.  Update in Stack\n");
    printf("  6.  Stack to Queue\n");
    printf("  7.  Stack to Sorted List\n");
    printf("  8.  Add to Sorted Stack\n");
    printf("  9.  Sort by Definition Length\n");
    printf("  10. Short Definitions Stack\n");
    printf("  11. Get Smallest Definition\n");
    printf("  12. Check if Personality was Killed\n");
    printf("  13. Reverse Stack (Recursive)\n");
    printf("  14. Continuous/Overlapping Search\n");
    printf("  0.  Back to Main Menu\n");
    printf("\n  Choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1: printHeader("Stack Contents"); displayStack(*stk); waitForUser(); break;
      case 2: {
        char n[50];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        TList *info = getInfoPersonality(stk, n);
        if (info) printf("  Name: %s\n  Def: %s\n  DoB: %s\n  DoD: %s\n",
                         info->name, info->definition, info->DoB, info->DoD);
        else printf("  Not found.\n");
        waitForUser(); break;
      }
      case 3:
        sortNameStack(stk);
        printf("  Stack sorted alphabetically.\n");
        displayStack(*stk); waitForUser(); break;
      case 4: {
        char n[50];
        printf("  Name to delete: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        deleteName(stk, n);
        printf("  Deleted from stack.\n"); waitForUser(); break;
      }
      case 5: {
        char n[50], dob[10], dod[10], def[300];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        printf("  New DoB: "); fgets(dob, 10, stdin); dob[strcspn(dob,"\n")]='\0';
        printf("  New DoD: "); fgets(dod, 10, stdin); dod[strcspn(dod,"\n")]='\0';
        printf("  New Def: "); fgets(def, 300, stdin); def[strcspn(def,"\n")]='\0';
        updateStack(stk, n, dob, dod, def);
        printf("  Updated.\n"); waitForUser(); break;
      }
      case 6: {
        printHeader("Stack converted to Queue");
        TQueue *q = stackToQueue(stk);
        displayQueue(q); waitForUser(); break;
      }
      case 7: {
        printHeader("Stack converted to Sorted List");
        TList *list = stackToList(stk);
        FullDisplay(list); waitForUser(); break;
      }
      case 8: {
        char n[50], dob[10], dod[10], def[300];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        printf("  DoB: "); fgets(dob, 10, stdin); dob[strcspn(dob,"\n")]='\0';
        printf("  DoD: "); fgets(dod, 10, stdin); dod[strcspn(dod,"\n")]='\0';
        printf("  Def: "); fgets(def, 300, stdin); def[strcspn(def,"\n")]='\0';
        addNameStack(stk, n, dob, dod, def);
        printf("  Added to sorted stack.\n"); waitForUser(); break;
      }
      case 9:
        sortDefinition(stk);
        printf("  Sorted by definition word count.\n");
        displayStack(*stk); waitForUser(); break;
      case 10: {
        printHeader("Short Definition Stack");
        TStack *ps = pronounciationStack(stk);
        displayStack(*ps); waitForUser(); break;
      }
      case 11: {
        TStack *copy = toStack(merged);
        char *sm = getSmallest(copy);
        printf("  Smallest definition: %s\n", sm); waitForUser(); break;
      }
      case 12: {
        char n[50];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        if (isPersonalityKilled(stk, n)) printf("  Yes, %s was killed.\n", n);
        else printf("  No, %s was not killed (or not found).\n", n);
        waitForUser(); break;
      }
      case 13:
        recRevStack(stk);
        printf("  Stack reversed.\n");
        displayStack(*stk); waitForUser(); break;
      case 14:
        continuousSearch(stk);
        waitForUser(); break;
      case 0: break;
      default: printf("  Invalid choice.\n"); break;
    }
  } while (choice != 0);
}

void treeMenu(TList *merged) {
  TStack *stk = toStack(merged);
  TTree *tr = toTree(stk);
  int choice;
  do {
    printHeader("BINARY SEARCH TREE OPERATIONS");
    printf("  1.  Display Tree (Pre-Order)\n");
    printf("  2.  In-Order Traversal\n");
    printf("  3.  Pre-Order Traversal\n");
    printf("  4.  Post-Order Traversal\n");
    printf("  5.  Search by Name\n");
    printf("  6.  Add Personality to BST\n");
    printf("  7.  Delete from BST\n");
    printf("  8.  Update in BST\n");
    printf("  9.  Height & Size\n");
    printf("  10. Lowest Common Ancestor\n");
    printf("  11. Count Nodes in Year Range\n");
    printf("  12. In-Order Successor\n");
    printf("  13. Mirror Tree\n");
    printf("  14. Check if Balanced\n");
    printf("  15. Fill Tree from File\n");
    printf("  0.  Back to Main Menu\n");
    printf("\n  Choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1: printHeader("Tree (Pre-Order)"); displayTree(tr); printf("\n"); waitForUser(); break;
      case 2: printHeader("In-Order Traversal"); traversalBSTinOrder(tr); waitForUser(); break;
      case 3: printHeader("Pre-Order Traversal"); traversalBSTpreOrder(tr); waitForUser(); break;
      case 4: printHeader("Post-Order Traversal"); traversalBSTpostOrder(tr); waitForUser(); break;
      case 5: {
        char n[50];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        TTree *info = getInfoNameTree(tr, n);
        if (info) printf("  Name: %s\n  Def: %s\n  DoB: %s\n  DoD: %s\n",
                         info->name, info->definition, info->DoB, info->DoD);
        else printf("  Not found.\n");
        waitForUser(); break;
      }
      case 6: {
        char n[50], dob[10], dod[10];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        printf("  DoB: "); fgets(dob, 10, stdin); dob[strcspn(dob,"\n")]='\0';
        printf("  DoD: "); fgets(dod, 10, stdin); dod[strcspn(dod,"\n")]='\0';
        tr = addNameBST(tr, n, dob, dod);
        printf("  Added to BST.\n"); waitForUser(); break;
      }
      case 7: {
        char n[50];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        tr = deleteNameBST(tr, n);
        printf("  Deleted from BST.\n"); waitForUser(); break;
      }
      case 8: {
        char n[50], dob[10], dod[10], def[300];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        printf("  New DoB: "); fgets(dob, 10, stdin); dob[strcspn(dob,"\n")]='\0';
        printf("  New DoD: "); fgets(dod, 10, stdin); dod[strcspn(dod,"\n")]='\0';
        printf("  New Def: "); fgets(def, 300, stdin); def[strcspn(def,"\n")]='\0';
        updateNameBST(tr, n, def, dob, dod);
        printf("  Updated in BST.\n"); waitForUser(); break;
      }
      case 9: heightSizeBST(tr); waitForUser(); break;
      case 10: {
        char w1[50], w2[50];
        printf("  Name 1: "); getchar(); fgets(w1, 50, stdin); w1[strcspn(w1,"\n")]='\0';
        printf("  Name 2: "); fgets(w2, 50, stdin); w2[strcspn(w2,"\n")]='\0';
        TTree *lca = lowestCommonAncestor(tr, w1, w2);
        if (lca) printf("  LCA: %s\n", lca->name);
        else printf("  Not found.\n");
        waitForUser(); break;
      }
      case 11: {
        int l, h;
        printf("  Start year: "); scanf("%d", &l);
        printf("  End year: "); scanf("%d", &h);
        printf("  Nodes in range [%d, %d]: %d\n", l, h, countNodesRange(tr, l, h));
        waitForUser(); break;
      }
      case 12: {
        char n[50];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        TTree *succ = inOrderSuccessor(tr, n);
        if (succ) printf("  Successor: %s\n", succ->name);
        else printf("  No successor.\n");
        waitForUser(); break;
      }
      case 13: {
        printHeader("Mirror Tree");
        TTree *mirror = BSTMirror(tr);
        displayTree(mirror); printf("\n");
        waitForUser(); break;
      }
      case 14:
        printf("  Tree is %s.\n", isBalancedBST(tr) ? "balanced" : "NOT balanced");
        waitForUser(); break;
      case 15: {
        FILE *f = fopen("sample.txt", "r");
        tr = fillTree(f); fclose(f);
        printf("  Tree filled from file.\n"); waitForUser(); break;
      }
      case 0: break;
      default: printf("  Invalid choice.\n"); break;
    }
  } while (choice != 0);
}

void recursionMenu(TList *merged) {
  int choice;
  do {
    printHeader("RECURSION OPERATIONS");
    printf("  1.  Count Occurrences of name in file\n");
    printf("  2.  Remove Occurrences from file\n");
    printf("  3.  Replace Occurrences in file\n");
    printf("  4.  Name Permutations\n");
    printf("  5.  Subsequences of a word\n");
    printf("  6.  Events overlapping year range\n");
    printf("  7.  Distinct Subsequences count\n");
    printf("  8.  Palindrome Check\n");
    printf("  0.  Back to Main Menu\n");
    printf("\n  Choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1: {
        char n[50];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        FILE *f = fopen("sample.txt", "r");
        rewind(f);
        int count = countOccurence(f, n); fclose(f);
        printf("  '%s' appears %d time(s) in the file.\n", n, count);
        waitForUser(); break;
      }
      case 2: {
        char n[50];
        printf("  Word to remove: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        FILE *f = fopen("sample.txt", "r+");
        removeOccurence(f, n);
        printf("  All lines containing '%s' removed.\n", n);
        waitForUser(); break;
      }
      case 3: {
        char n[50], dob[10], dod[10];
        printf("  Name: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        printf("  New DoB: "); fgets(dob, 10, stdin); dob[strcspn(dob,"\n")]='\0';
        printf("  New DoD: "); fgets(dod, 10, stdin); dod[strcspn(dod,"\n")]='\0';
        FILE *f = fopen("sample.txt", "r+");
        replaceOccurence(f, n, dob, dod);
        printf("  Replaced.\n");
        waitForUser(); break;
      }
      case 4: {
        char n[20];
        printf("  Word (short, <15 chars): "); getchar(); fgets(n, 20, stdin); n[strcspn(n,"\n")]='\0';
        if (strlen(n) > 8) { printf("  Too long for permutations (max 8 chars).\n"); waitForUser(); break; }
        printHeader("Permutations");
        namePermutation(n, 0, strlen(n) - 1);
        waitForUser(); break;
      }
      case 5: {
        char n[20];
        printf("  Word (short, <10 chars): "); getchar(); fgets(n, 20, stdin); n[strcspn(n,"\n")]='\0';
        if (strlen(n) > 10) { printf("  Too long.\n"); waitForUser(); break; }
        char buf[20];
        printHeader("Subsequences");
        subseqName(n, buf, 0, 0);
        waitForUser(); break;
      }
      case 6: {
        char d1[20], d2[20];
        printf("  Start date/year: "); getchar(); fgets(d1, 20, stdin); d1[strcspn(d1,"\n")]='\0';
        printf("  End date/year: "); fgets(d2, 20, stdin); d2[strcspn(d2,"\n")]='\0';
        longestSubyear(merged, d1, d2);
        waitForUser(); break;
      }
      case 7: {
        char n[30];
        printf("  Word: "); getchar(); fgets(n, 30, stdin); n[strcspn(n,"\n")]='\0';
        int count = distinctSubseqWord(n, strlen(n));
        printf("  Distinct subsequences: %d\n", count);
        waitForUser(); break;
      }
      case 8: {
        char n[50];
        printf("  Word: "); getchar(); fgets(n, 50, stdin); n[strcspn(n,"\n")]='\0';
        if (isPalindromeWord(n, 0, strlen(n) - 1))
          printf("  '%s' IS a palindrome.\n", n);
        else
          printf("  '%s' is NOT a palindrome.\n", n);
        waitForUser(); break;
      }
      case 0: break;
      default: printf("  Invalid choice.\n"); break;
    }
  } while (choice != 0);
}

int main() {
  FILE *f = fopen("sample.txt", "r");
  if (f == NULL) {
    printf("Error: Could not open sample.txt\n");
    return 1;
  }
  TList *s = getPersonality(f);
  TList *a = getDatePersonality(f);
  fclose(f);
  TList *merged = mergeNodes(s, a);

  int choice;
  do {
    printHeader("HISTORY OF ALGERIA DATABASE");
    printf("  ╔══════════════════════════════════════════╗\n");
    printf("  ║  1. Linked List & Queue Operations       ║\n");
    printf("  ║  2. Stack Operations                     ║\n");
    printf("  ║  3. Binary Search Tree Operations        ║\n");
    printf("  ║  4. Recursion Operations                 ║\n");
    printf("  ║  0. Exit                                 ║\n");
    printf("  ╚══════════════════════════════════════════╝\n");
    printf("\n  Choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1: linkedListMenu(&s, &a, &merged); break;
      case 2: stackMenu(merged); break;
      case 3: treeMenu(merged); break;
      case 4: recursionMenu(merged); break;
      case 0: printf("\n  Goodbye!\n\n"); break;
      default: printf("  Invalid choice.\n"); break;
    }
  } while (choice != 0);

  return 0;
}