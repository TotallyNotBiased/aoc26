// A minheap hacked together primarily from github.com/robin-thomas
// adapted to work with a key value pair because I needed it for
// a specific problem, should generalize it later

#ifndef MINHEAP_C
#define MINHEAP_C

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int key;
    int value;  // we're sorting on value for k highest
} KVPair;

typedef struct {
    KVPair *data;
    size_t size;
    size_t capacity;
} MinHeap;

static void swap(KVPair *a, KVPair *b) {
    KVPair temp = *a;
    *a = *b;
    *b = temp;
}

MinHeap* heap_create(size_t initial_capacity) {
    MinHeap *h = malloc(sizeof(MinHeap));
    if (!h) return NULL;
    
    h->data = malloc(sizeof(KVPair) * initial_capacity);
    if (!h->data) {
        free(h);
        return NULL;
    }
    
    h->size = 0;
    h->capacity = initial_capacity;
    return h;
}

void heap_free(MinHeap *h) {
    if (h) {
        free(h->data);
        free(h);
    }
}

static void heapify_up(MinHeap *h, size_t index) {
    while (index > 0) {
        size_t parent = (index - 1) / 2;
        if (h->data[index].value < h->data[parent].value) {
            swap(&h->data[index], &h->data[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

static void heapify_down(MinHeap *h, size_t index) {
    while (true) {
        size_t smallest = index;
        size_t left = 2 * index + 1;
        size_t right = 2 * index + 2;

        if (left < h->size && h->data[left].value < h->data[smallest].value) {
            smallest = left;
        }
        if (right < h->size && h->data[right].value < h->data[smallest].value) {
            smallest = right;
        }

        if (smallest != index) {
            swap(&h->data[index], &h->data[smallest]);
            index = smallest;
        } else {
            break;
        }
    }
}

bool heap_push(MinHeap *h, int key, int value) {
    if (h->size == h->capacity) {
        size_t new_cap = h->capacity == 0 ? 4 : h->capacity * 2;
        KVPair *new_data = realloc(h->data, sizeof(KVPair) * new_cap);
        if (!new_data) return false;
        
        h->data = new_data;
        h->capacity = new_cap;
    }

    h->data[h->size] = (KVPair){.key = key, .value = value};
    heapify_up(h, h->size);
    h->size++;
    return true;
}

bool heap_pop(MinHeap *h, KVPair *out) {
    if (h->size == 0) return false;

    if (out) {
        *out = h->data[0];
    }

    h->size--;
    if (h->size > 0) {
        h->data[0] = h->data[h->size];
        heapify_down(h, 0);
    }
    return true;
}

bool heap_peek(const MinHeap *h, KVPair *out) {
    if (h->size == 0) return false;
    if (out) *out = h->data[0];
    return true;
}

#endif
