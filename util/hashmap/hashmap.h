// Hashmap implementation in C, learned from github.com/benhoyt's implementation
#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdbool.h>
#include <stddef.h>

typedef struct hashmap hashmap;

// Create hash table and return pointer, or NULL if out of memory.
hashmap* hashmap_create(void);

// Free all memory, including allocated keys.
void hashmap_destroy(hashmap* map);

// Get item, given key (a NUL-terminated string). 
// Return value or NULL if key not found.
void* hashmap_get(hashmap* map, const char* key);

// Set item with given key (a NUL-terminated string) to a non-NULL value.
// Should also allocate fresh memory if key not there, like rust entry API.
// Returns address of copied key, NULL if out of memory.
const char* hashmap_set(hashmap* map, const char* key, void* value);

// Return number of items in table.
size_t hashmap_length(hashmap* map);

// An iterator that we can use like Rust.
typedef struct {
  const char* key;
  void* value;

  hashmap* _table;
  size_t _index;
} hashmap_iterator;

// Return a new iterator over the map, so we can hashmap_next().
hashmap_iterator hmi(hashmap* table);

// Go to next item in table, update key and value to current item
// Returns true if successful, false if we're at the end.
bool hashmap_next(hashmap_iterator* hashiter); // lmao

#endif




