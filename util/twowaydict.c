// very slow two way dict hacked together from geeksforgeeks.org
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ENTRIES 100
#define MAX_LEN 64

typedef struct {
    char key[MAX_LEN];
    char value[MAX_LEN];
    bool active;
} Pair;

typedef struct {
    Pair items[MAX_ENTRIES];
    int count;
} TwoWayDict;

void dict_init(TwoWayDict *d) {
    d->count = 0;
    for (int i = 0; i < MAX_ENTRIES; i++) {
        d->items[i].active = false;
    }
}

bool dict_put(TwoWayDict *d, const char *key, const char *value) {
    // guard against duplicate keys or values
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (d->items[i].active) {
            if (strcmp(d->items[i].key, key) == 0 || strcmp(d->items[i].value, value) == 0) {
                return false;
            }
        }
    }
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (!d->items[i].active) {
            snprintf(d->items[i].key, MAX_LEN, "%s", key);
            snprintf(d->items[i].value, MAX_LEN, "%s", value);
            d->items[i].active = true;
            d->count++;
            return true;
        }
    }
    return false;
}

const char* dict_get_value(const TwoWayDict *d, const char *key) {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (d->items[i].active && strcmp(d->items[i].key, key) == 0) {
            return d->items[i].value;
        }
    }
    return NULL;
}

const char* dict_get_key(const TwoWayDict *d, const char *value) {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (d->items[i].active && strcmp(d->items[i].value, value) == 0) {
            return d->items[i].key;
        }
    }
    return NULL;
}
