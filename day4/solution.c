#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../util/hashmap/hashmap.h"

#define MAX_SIZE 64

int max_instructions_in_string(char *s) {
  char wild = '?';
  int total = 0;

  s[strcspn(s, "\r\n")] = '\0'; // strip newlines
  size_t len = strlen(s);
  char* root = malloc(len + 1);

  for(int pos = 1; pos <= len; pos++) {
    memset(root, wild, pos);
    root[pos] = '\0'; // DENNIS WHY

    size_t i; // looping again from the start
    for (i = 0; i < len; i++) {
      if (s[i] == wild) continue; // we don't care about wildcards
      size_t r = i % pos; // if not wild, we jump in multiples of its
                          // distance from the start
      if (root[r] == wild) root[r] = s[i]; // if we find a match, we 
                                           // turn the wildcard matchy
      else if (root[r] != s[i])
        break; // then if we find a mismatch, conflict. try a larger substring
               // which is the next pos loop.
    }
    // no conflict, so we're good. add to total.
    if (i == len) { total += pos; break; }  
  }
  free(root);

  return total; 
}

int main() {
  FILE *file = fopen("input.txt", "r");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  char** barcodes = (char**)malloc(0);

  char line[MAX_SIZE];
  int i = 0;

  while (fgets(line, sizeof(line), file)) {
    barcodes = (char**)realloc(barcodes, (i + 1) * sizeof(char*));
    barcodes[i] = (char*)malloc(strlen(line) + 1);
    strcpy(barcodes[i], line);
    i++;
  }

  barcodes = (char**)realloc(barcodes, (i + 1) * sizeof(char*));
  barcodes[i] = NULL;

  fclose(file);

  // so we can get trivial cases out of the way. use a hashset and then
  // if just 1 char, or just ? or just 1 and ? then the answer is one and return.
  // if number of different values is == to the length, then answer is length.
  // that's a few edge cases.
  //
  // serena: it has to do with the distance between the non question mark chars.
  // and the number of them.
  //
  // if the number of non wildcards is 2, then max is 3?
  // r?y ryy
  //
  // substring sprintf("Total instructions: %d", total);
  //
  // s + s
  // 
  // ryy?v??
  //
  // r + r + r...
  // ry + ry + ry...
  // ryy + ryy...
  // ryyyv... <-
  //
  // serena: 4 chars, space of 1 = 5?
  // also check for repeating characters
  //
  // we have to then test somehow. maybe using a bytewise AND mask.
  // no it's a bytewise OR -> ? always goes through, and then we check
  // if the characters match if there is no ? in the test case.
  //
  // the solution will never have a ? anyway, we just pick a letter.
  // it matters which one we pick BUT we can try all of them?
  //
  // so with the length thing, maybe we can think of length as a multiple from
  // the start. so 1, 3, 6, etc. is repeating.
  //
  // so if we take a o??v???y, we need to key on 'o' and check against the rest
  // of the string. do we find it at repeating intervals? no, not until after v.
  // that locks o away until position 5, which is the first place that it can
  // repeat? No, it can repeat before then.
  //
  // so we need to take into account stopping. so if we say o, then stop, obviously
  // wrong. oo stop, also wrong. o?o stop, also wrong. so we are forced to take at
  // MINIMUM o????o stop. that CAN work because the second o is cut off at the end.
  //
  // So for length l, let's say, every character needs to mirror itself across
  // the string.
  //
  // If you match a wildcard, that's ok as long as the pattern continues.
  // As soon as you don't match two non wildcard characters, boom dead, next.
  // AND we're not sliding around the string doing crazy stuff
  // because we're anchored to the front.

  // moved out for part 2

  int total = 0;
  for (int code = 0; barcodes[code] != NULL; code++) {
    char s[64];
    strcpy(s, barcodes[code]);
    total += max_instructions_in_string(s);
  }

  printf("Total instructions: %d\n", total);

  // part 2:
  // just use same algo.
  // stripping whitespace is a nightmare though.
  size_t total_len = 0;
  size_t count = 3968;

  for (size_t i = 0; i < count; i++) {
      if (!barcodes[i]) continue;
      for (const char* p = barcodes[i]; *p != '\0'; p++) {
          if (!isspace((unsigned char)*p)) {
              total_len++;
          }
      }
  }

  char* result = malloc(total_len + 1);

  // copy non-whitespace characters
  size_t pos = 0;
  for (size_t i = 0; i < count; i++) {
      if (!barcodes[i]) continue;
      for (const char* p = barcodes[i]; *p != '\0'; p++) {
          if (!isspace((unsigned char)*p)) {
              result[pos++] = *p;
          }
      }
  }
  result[pos] = '\0';
  
  printf("Total instructions (long string): %d", max_instructions_in_string(result));
  
  return 0;
}
