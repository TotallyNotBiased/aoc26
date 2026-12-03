#include <stdio.h>
#include <stdlib.h>
#include "../util/twowaydict.c"

int sub_wrap_1_to_n(int x, int d, int n) {
  int r = (x - 1 - d) % n;
  if (r < 0) {
      r += n;
  }
  return r + 1;
}

int main() {
  FILE *file = fopen("input.txt", "r");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  // Thinking: do I need an infinite string? No, not really.
  // I can imagine a number representing a position along the 
  // strip. 1, 2, 3, 4, 5, etc. If I begin at 1, then
  // I should be able to calculate my next position based
  // on where I am, updating the count as I go.
  // 
  // Rules: I am at n. N modulo 6 should tell me where I am.
  // N modulo 6 = 0? I'm at position 6, or 12, etc. That
  // means I'm at v.
  //
  // The current rule should move me along no more than 6.
  // If the rule is v and I'm on v, that means I move 6.
  // N modulo 6 = 0: v, so r=1,o=2,y=3,g=4,b=5,v=6.
  // N modulo 6 = 1: r, so r=6,o=1,y=2,g=3,b=4,v=5.
  //
  // I can actually hardcode this lookup table
  // for a guaranteed O(n). That's boring though.
  //
  // That's pretty interesting. I should be able to make a
  // dictionary where k:v, k being the letter and v being the
  // number to move. I should then add a number based on what
  // my current position is and then modulo it again to wrap it.
  //
  // So say my modulo value is 2, so I know I'm at 'o'.
  // My current instruction is v, so I look it up on the table.
  // If the default table is r=1, o=2, y=3, g=4, b=5, v=6
  // then I see 6, but I need to move 4, so I'm 2 high. 
  //
  // In fact that holds for all of them. r?
  // 1-2, wrapping around 6 when I hit 0, so I need to move 5.
  // So we can conclude that it's stock table at modulo 6 minus
  // current modulo.
  //
  // I need a double dictionary, which I have written.
  
  TwoWayDict ctoi;
  dict_init(&ctoi);

  dict_put(&ctoi, "r", "1");
  dict_put(&ctoi, "o", "2");
  dict_put(&ctoi, "y", "3");
  dict_put(&ctoi, "g", "4");
  dict_put(&ctoi, "b", "5");
  dict_put(&ctoi, "v", "6");


  // and I need a way to wrap around a subtraction.
  // did I mention I like modulo

  // Now I have to begin at the beginning. We need something
  // to track position, and current instruction.
  
  int pos = 1;
  int instruction;

  while ((instruction = fgetc(file)) != EOF) {
    if (instruction == '\n' || instruction == '\r') continue; // guard vs whitespace
    // takes the char representation of instruction as an int, casts it back
    // into a char, then casts it inline into a string.
    int move = atoi(dict_get_value(&ctoi,(char[]){(char)instruction, '\0'}));
    // did I ever tell you the story of null terminated string the
    // unwise?
    
    // now we have the base movement, that we need to subtract current modulo from.
    int modulo = pos % 6;

    move = sub_wrap_1_to_n(move, modulo, 6);
    
    // now we know how much to move.
    pos += move;
    // wait that's it, I didn't need to make a double dict lol
  }

  printf("Moved: %d\n", pos - 1); // we started at 1 and we need to know how much we moved
                                        // and not where we are

  rewind(file);

  // part 2:
  //
  // so it seems that we have a rule here. since we have all the letters (I think)
  // we can safely say that we start with all the rs, then all the vs, etc. etc. etc.
  // so we don't need to calculate at all, we just need to count.
  //
  // hashumapu time
  //
  // actually hashmap is hugely overcomplicated, we can make an array
  // indexed on colour, so r,o,y,g,b,v -> 0..5

  int counts[6] = {0};

  while ((instruction = fgetc(file)) != EOF) {
    if (instruction == '\n' || instruction == '\r') continue; // guard vs whitespace

    int colour = atoi(dict_get_value(&ctoi,(char[]){(char)instruction, '\0'}));

    counts[colour - 1]++;
  }

  int order[6] = {0, 5, 4, 3, 2, 1}; // r v b g y o
  pos = 0; // start on red
  int total = 0;

  for (int i = 0; i < 6; i++) { // for each colour
    int colour = order[i]; // we're on that colour
    if (counts[colour] == 0) continue; // if not there, skip

    total += (colour - pos + 5) % 6 + 1; // first time we enter the cluster
    total += 6 * (counts[colour] - 1); // rest of the cluster is all 6
    pos = colour;
  }
   
  printf("Rearranged distance: %d\n", total); 

  fclose(file);

  return 0;
} 
