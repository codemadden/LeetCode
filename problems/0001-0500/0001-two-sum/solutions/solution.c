// Difficulty: Easy
// Topics: Array, Hash Table

#include <stdlib.h>

typedef struct {
    int key;   // number
    int value; // index
} Entry;

typedef struct {
    Entry* table;
    int size;
} HashMap;

#define HASH_SIZE 20011  // a large prime for fewer collisions

// Create hash map
HashMap* createMap() {
    HashMap* map = (HashMap*)malloc(sizeof(HashMap));
    map->size = HASH_SIZE;
    map->table = (Entry*)malloc(sizeof(Entry) * map->size);
    // An index is never negative, so -1 marks an unused slot.
    for (int i = 0; i < map->size; i++) {
        map->table[i].key = 0;
        map->table[i].value = -1;
    }
    return map;
}

// Hash function (handles negatives)
int hash(int key, int size) {
    // Widen before negating so INT_MIN is safe on LeetCode's platform.
    long long k = key;
    if (k < 0) k = -k;
    return (int)(k % size);
}

// Insert key -> value
void put(HashMap* map, int key, int value) {
    int idx = hash(key, map->size);
    while (map->table[idx].value != -1 && map->table[idx].key != key) {
        idx = (idx + 1) % map->size; // linear probing
    }
    map->table[idx].key = key;
    map->table[idx].value = value;
}

// Get value for key, or -1 if not found
int get(HashMap* map, int key) {
    int idx = hash(key, map->size);
    // An empty slot ends the probe chain. A full cycle also means a miss.
    int start = idx;
    while (map->table[idx].value != -1) {
        if (map->table[idx].key == key) {
            return map->table[idx].value;
        }
        idx = (idx + 1) % map->size;
        if (idx == start) break; // full cycle
    }
    return -1;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    HashMap* map = createMap();
    int* result = (int*)malloc(2 * sizeof(int));
    *returnSize = 2;

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        // Search earlier indices before inserting this one.
        int j = get(map, complement);
        if (j != -1) {
            result[0] = j;
            result[1] = i;
            return result;
        }
        put(map, nums[i], i);
    }

    *returnSize = 0;
    return NULL;
}
