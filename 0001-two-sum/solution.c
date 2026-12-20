/*
 * LeetCode 1 - Two Sum
 *
 * Approach: one pass with an open-addressing hash map from value to index.
 * For each number, look up its complement (target - num) before inserting,
 * so an element can never pair with itself.
 *
 * The map is sized from numsSize at runtime: the smallest power of two above
 * 2 * numsSize, which keeps the table at most half full. A free slot therefore
 * always exists, every insert lands, and no entry is dropped however large the
 * input is.
 *
 * Time: O(n) average. Space: O(n) for the map.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int key;
    int index;
    int used;
} Entry;

static int slot_for(int key, size_t capacity) {
    unsigned int x = (unsigned int)key;
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    return (int)(x % capacity);
}

/* Smallest power of two >= 2 * numsSize + 1, so the table stays half full at most. */
static size_t capacity_for(int numsSize) {
    size_t want = 2 * (size_t)numsSize + 1;
    size_t capacity = 1;
    while (capacity < want) {
        capacity *= 2;
    }
    return capacity;
}

/* LeetCode signature: return a malloc'd array of two indices, size in returnSize. */
int *twoSum(int *nums, int numsSize, int target, int *returnSize) {
    size_t capacity = capacity_for(numsSize);
    Entry *table = calloc(capacity, sizeof(Entry));
    int *answer = malloc(2 * sizeof(int));
    *returnSize = 0;
    if (table == NULL || answer == NULL) {
        free(table);
        free(answer);
        return NULL;
    }

    for (int i = 0; i < numsSize; i++) {
        long long complement = (long long)target - nums[i];

        if (complement >= -1000000000LL && complement <= 1000000000LL) {
            int start = slot_for((int)complement, capacity);
            for (size_t probe = 0; probe < capacity; probe++) {
                size_t pos = ((size_t)start + probe) % capacity;
                if (!table[pos].used) {
                    break;
                }
                if (table[pos].key == (int)complement) {
                    answer[0] = table[pos].index;
                    answer[1] = i;
                    *returnSize = 2;
                    free(table);
                    return answer;
                }
            }
        }

        int start = slot_for(nums[i], capacity);
        for (size_t probe = 0; probe < capacity; probe++) {
            size_t pos = ((size_t)start + probe) % capacity;
            if (!table[pos].used || table[pos].key == nums[i]) {
                table[pos].key = nums[i];
                table[pos].index = i;
                table[pos].used = 1;
                break;
            }
        }
    }

    free(table);
    return answer; /* returnSize stays 0: no pair */
}

static void check(const char *name, int *nums, int count, int target,
                  int want_first, int want_second) {
    int returnSize = 0;
    int *result = twoSum(nums, count, target, &returnSize);
    assert(returnSize == 2);
    printf("%-34s -> [%d, %d]\n", name, result[0], result[1]);
    assert(result[0] == want_first && result[1] == want_second);
    free(result);
}

int main(void) {
    int case1[] = {2, 7, 11, 15};
    int case2[] = {3, 2, 4};
    int case3[] = {3, 3};
    int case4[] = {-3, 4, 3, 90};

    /* Regression: 4097 distinct keys plus one more. A fixed 4096-slot table
       used to drop entries here and miss the only pair, 4097 + (-4097) = 0. */
    int big[4098];
    for (int i = 0; i < 4097; i++) {
        big[i] = i + 1;
    }
    big[4097] = -4097;

    check("example 1: [2,7,11,15], target 9", case1, 4, 9, 0, 1);
    check("example 2: [3,2,4], target 6", case2, 3, 6, 1, 2);
    check("duplicates: [3,3], target 6", case3, 2, 6, 0, 1);
    check("negatives: [-3,4,3,90], target 0", case4, 4, 0, 0, 2);
    check("many keys: 1..4097 then -4097, target 0", big, 4098, 0, 4096, 4097);

    puts("ok");
    return 0;
}
