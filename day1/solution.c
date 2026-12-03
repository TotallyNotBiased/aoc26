#include <stdio.h>
#include <stdlib.h>
#include "../util/hashmap/hashmap.h"
#include "../util/minheap.c"

int main() {
  size_t k = 3; // we want kth most frequent numbers

  // first open file
  FILE *file = fopen("input.txt", "r");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  // this is NOT a good hashmap
  hashmap* map = hashmap_create();

  char buffer[256];
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    // we assume we're only ever storing numbers in value, even though
    // the API says the value can be anything (void*)
    // hashmap_get returns NULL if not there and a pointer to the
    // value if there.
    int* number = hashmap_get(map, buffer);
    if (number != NULL) {
      (*number)++;
    } else {
      int* n = malloc(sizeof *n);
      *n = 1;
      hashmap_set(map, buffer, n);
    }
  }

  fclose(file);

  // make an iterator over our hashmap
  hashmap_iterator mapiter = hmi(map);
  MinHeap* minheap = heap_create(10); 
  KVPair discard;

  while (hashmap_next(&mapiter)) {
    heap_push(minheap, atoi(mapiter.key), *(int*)mapiter.value);
    if (minheap->size > k) {
      heap_pop(minheap, &discard);
    }
  }

  int result = 1; // multiplicative identity
  for (size_t i=0; i<k; i++) {
    KVPair operand;
    heap_pop(minheap, &operand);
    printf("Key: %d, frequency: %d\n", operand.key, operand.value);
    result *= operand.key;
  }

  printf("Multiple of 3 most frequent values: %d\n", result);
  // make an iterator over our hashmap

  hashmap_iterator mapiter2 = hmi(map);
  MinHeap* maxheap = heap_create(10); 

  while (hashmap_next(&mapiter2)) {
    heap_push(maxheap, atoi(mapiter2.key), -*(int*)mapiter2.value);
    if (maxheap->size > k) {
      heap_pop(maxheap, &discard);
    }
  }

  result = 1;
  for (size_t i=0; i<k; i++) {
    KVPair operand;
    heap_pop(maxheap, &operand);
    printf("Key: %d, frequency: %d\n", operand.key, operand.value);
    result *= operand.key;
  }

  printf("Multiple of 3 least frequent values: %d\n", result);

  return 0;
}
