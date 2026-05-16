#include<stdio.h>
#include<stdlib.h>
#include<string.h>

/* ── Helper: extract year from date string ("YYYY" or "DD/MM/YYYY") ── */
static int extractYear(char *date) {
  int len = strlen(date);
  if (len == 0) return 0;
  if (len <= 4) return atoi(date);
  if (len >= 10) return atoi(date + 6);
  return atoi(date);
}

/* ── 1. countOccurence ── */
/* Counts the number of occurrences of a name in the file using recursion */
int countOccurence(FILE *f, char *name) {
  char line[500];
  if (!fgets(line, 500, f)) return 0;
  int count = 0;
  char *pos = line;
  while ((pos = strstr(pos, name)) != NULL) {
    count++;
    pos++;
  }
  return count + countOccurence(f, name);
}

/* ── 2. removeOccurence ── */
/* Removes all occurrences of a word from the file using recursion.
   Helper that writes non-matching lines to a temp file recursively. */
static void removeOccurenceHelper(FILE *src, FILE *dst, char *word) {
  char line[500];
  if (!fgets(line, 500, src)) return;
  /* Extract name from the line (up to '{' or '=') */
  char line_name[100] = {0};
  int i = 0;
  while (line[i] != '\0' && line[i] != '\n' && line[i] != '{' && line[i] != '=') {
    line_name[i] = line[i];
    i++;
  }
  if (i > 0 && line_name[i - 1] == ' ') line_name[i - 1] = '\0';
  else line_name[i] = '\0';
  if (strcmp(line_name, word) != 0) {
    fputs(line, dst);
  }
  removeOccurenceHelper(src, dst, word);
}

void removeOccurence(FILE *f, char *word) {
  rewind(f);
  FILE *temp = fopen("temp.txt", "w");
  removeOccurenceHelper(f, temp, word);
  fclose(temp);
  fclose(f);
  remove("sample.txt");
  rename("temp.txt", "sample.txt");
}

/* ── 3. replaceOccurence ── */
/* Replaces all occurrences of a name in the file with updated DoB/DoD */
static void replaceOccurenceHelper(FILE *src, FILE *dst, char *name, char *DoB, char *DoD) {
  char line[500];
  if (!fgets(line, 500, src)) return;
  char line_name[100] = {0};
  int i = 0;
  while (line[i] != '\0' && line[i] != '\n' && line[i] != '{' && line[i] != '=') {
    line_name[i] = line[i];
    i++;
  }
  if (i > 0 && line_name[i - 1] == ' ') line_name[i - 1] = '\0';
  else line_name[i] = '\0';
  if (strcmp(line_name, name) == 0) {
    /* Extract definition from line (after '= ') */
    char *def_start = strstr(line, "= ");
    if (def_start) {
      def_start += 2;
      char def[300] = {0};
      int j = 0;
      while (def_start[j] != '\n' && def_start[j] != '\0') {
        def[j] = def_start[j]; j++;
      }
      def[j] = '\0';
      fprintf(dst, "%s {%s-%s}= %s\n", name, DoB, DoD, def);
    } else {
      fputs(line, dst);
    }
  } else {
    fputs(line, dst);
  }
  replaceOccurenceHelper(src, dst, name, DoB, DoD);
}

void replaceOccurence(FILE *f, char *name, char *DoB, char *DoD) {
  rewind(f);
  FILE *temp = fopen("temp.txt", "w");
  replaceOccurenceHelper(f, temp, name, DoB, DoD);
  fclose(temp);
  fclose(f);
  remove("sample.txt");
  rename("temp.txt", "sample.txt");
}

/* ── 4. namePermutation ── */
/* Prints all permutations of a given name using recursion.
   Treats the name as an array of characters and generates permutations. */
static void swapChars(char *a, char *b) {
  char t = *a; *a = *b; *b = t;
}

void namePermutation(char *name, int start, int end) {
  if (start == end) {
    printf("%s\n", name);
    return;
  }
  for (int i = start; i <= end; i++) {
    swapChars(&name[start], &name[i]);
    namePermutation(name, start + 1, end);
    swapChars(&name[start], &name[i]); /* backtrack */
  }
}

/* ── 5. subseqName ── */
/* Generates all possible subsequences of a given event/word using recursion */
void subseqName(char *word, char *buf, int idx, int bidx) {
  if (word[idx] == '\0') {
    buf[bidx] = '\0';
    if (bidx > 0) printf("%s\n", buf);
    return;
  }
  /* Include current character */
  buf[bidx] = word[idx];
  subseqName(word, buf, idx + 1, bidx + 1);
  /* Exclude current character */
  subseqName(word, buf, idx + 1, bidx);
}

/* ── 6. longestSubyear ── */
/* Prints all events that overlap with the date range [date1, date2] */
static void longestSubyearHelper(TList *node, int y1, int y2) {
  if (node == NULL) return;
  int node_year = extractYear(node->DoB);
  int node_year2 = extractYear(node->DoD);
  if (node_year2 == 0) node_year2 = node_year;
  /* Check overlap: [node_year, node_year2] overlaps [y1, y2] */
  if (node_year <= y2 && y1 <= node_year2) {
    printf("  %s (years %d - %d)\n", node->name, node_year, node_year2);
  }
  longestSubyearHelper(node->next, y1, y2);
}

void longestSubyear(TList *events, char *date1, char *date2) {
  int y1 = extractYear(date1);
  int y2 = extractYear(date2);
  printf("Events overlapping with years %d - %d:\n", y1, y2);
  longestSubyearHelper(events, y1, y2);
}

/* ── 7. distinctSubseqWord ── */
/* Counts the number of distinct subsequences of the given event string */
int distinctSubseqWord(char *event, int n) {
  if (n == 0) return 1;  /* empty subsequence */
  int count = 2 * distinctSubseqWord(event, n - 1);
  /* Remove duplicates: if event[n-1] appeared before, subtract those */
  for (int i = 0; i < n - 1; i++) {
    if (event[i] == event[n - 1]) {
      count -= distinctSubseqWord(event, i);
      break;
    }
  }
  return count;
}

/* ── 8. isPalindromeWord ── */
/* Checks if a given word is a palindrome using recursion */
int isPalindromeWord(char *word, int left, int right) {
  if (left >= right) return 1;
  /* Case-insensitive comparison */
  char l = word[left], r = word[right];
  if (l >= 'A' && l <= 'Z') l += 32;
  if (r >= 'A' && r <= 'Z') r += 32;
  if (l != r) return 0;
  return isPalindromeWord(word, left + 1, right - 1);
}