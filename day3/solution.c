#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

int main() {
  FILE *file = fopen("input.txt", "r");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  int cols = 0;
  int rows = 0;
  char line[MAX_LENGTH];

  // find size of forest
  while (fgets(line, sizeof(line), file) != NULL) {
    line[strcspn(line, "\r\n")] = '\0';

    cols = strlen(line);
    rows++;
  }

  printf("Rows: %d, Cols: %d\n", rows, cols);

  bool **forest = malloc(rows * sizeof(bool *));
  if (!forest) {
    return 1;
  }

  // allocate the rows and init them to false
  for (size_t i = 0; i < rows; i++) {
    forest[i] = calloc(cols, sizeof(bool));
    if (!forest[i]) {
        for (size_t k = 0; k < i; k++) free(forest[k]);
        free(forest);
        return 1;
    }
  }

  rewind(file);

  int r = 0, c = 0, ch;
  while ((ch = fgetc(file)) != EOF && r < rows) {
    if (ch == '\n') {
      r++;
      c = 0;
    } else if (c < cols) {
      if (ch == '#') { 
        forest[r][c++] = true;
      } else {
        c++;
      }
    }
  }

  fclose(file);

  int squarecount = 0;

  // Thinking: Serena says we only need to check trees,
  // and then we only need to check along the same x and y.
  // if we find on x, we quickly check y, and if we don't
  // then we kill the branch. if we do, then we check the
  // fourth coordinate, and if we find it then we've found a square!
  // if we check only looking down and left, we'll never
  // find a duplicate, and we will always find all of them.
  //
  // actually even better, just store a list of coordinates
  // but we'll do it the naive way first.

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (!forest[i][j]) continue; 
      if (j+1 > cols) continue;
      for (int sx = j + 1; sx <= cols; sx++) {
        if ((i + (sx-j)) > rows - 1) continue; // guard against out of bounds
        if (!forest[i][sx]) continue; // check to the right
        if (!forest[i+(sx-j)][j]) continue; // check the same distance down
        if (!forest[i+(sx-j)][sx]) continue; // check the opposite corner
        // if we get here we've found a square
        squarecount++;
      }
    }
  }

  printf("Squares: %d\n", squarecount);

  // part 2: god damnit I should have started with the coordinates
  // what's the definition of a square in a coordinate system? 
  // welcome everyone' fav: sqrt(exp2(x1,y1) + exp2 (x2,y2))
  // actually you don't even need that. you can do a coordinate test
  // where you traverse clockwise with a pre-set move, rotated
  // 90 degrees each time and see if you can hit your original square
  // by jumping on a tree each time.
  //
  // if you can, that's a square. if you only check down and to the right
  // for the first one, you should theoretically hit every square and
  // see no duplicates. HOWEVER you do need to do a qudrant search that
  // narrows each time.
  //
  // i wonder if there's a cool spiral to be drawn here.


  squarecount = 0;

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (!forest[i][j]) continue; 
      for (int sx = j + 1; sx < cols; sx++) {
        for (int sy = i; sy < rows; sy++) { // we are FOUR LOOPS DEEP
          // if we are not at a tree, we exit candidate search
          if (!forest[sy][sx]) continue;
          // to track the moves. we begin 1 to the right
          int move_x = sx-j;
          int move_y = sy-i;

          // each point is a rotated vector 
          int x2 = sx - move_y, y2 = sy + move_x;
          int x3 = j  - move_y, y3 = i  + move_x;

          // we only need to check these to cover all bounds
          if (x3 < 0 || y2 >= rows) continue;

          if (forest[y2][x2] && forest[y3][x3]) squarecount++;
        }
      }
    }
  }
  printf("Rotated Squares: %d\n", squarecount);
  



  

  
  
  return 0;
}
