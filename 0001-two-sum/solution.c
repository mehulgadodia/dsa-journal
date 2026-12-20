/*
 * LeetCode 1 - Two Sum
 *
 * Approach: one pass with an open-addressing hash map from value to index.
 * For each number, look up its complement (target - num) before inserting,
 * so an element can never pair with itself.
 *
 * Time: O(n) average. Space: O(n) for the map.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 4096 /* well above 2 * 10^4 / load factor, no resizing */

typedef struct {
    int key;
    int index;
    int used;
} Entry;

static int slot_for(int key) {
    unsigned int x = (unsigned int)key;
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    return (int)(x % TABLE_SIZE);
}

/* LeetCode signature: return a malloc'd array of two indices, size in returnSize. */
int *twoSum(int *nums, int numsSize, int target, int *returnSize) {
    Entry *table = calloc(TABLE_SIZE, sizeof(Entry));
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
            int start = slot_for((int)complement);
            for (int probe = 0; probe < TABLE_SIZE; probe++) {
                int pos = (start + probe) % TABLE_SIZE;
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

        int start = slot_for(nums[i]);
        for (int probe = 0; probe < TABLE_SIZE; probe++) {
            int pos = (start + probe) % TABLE_SIZE;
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

    check("example 1: [2,7,11,15], target 9", case1, 4, 9, 0, 1);
    check("example 2: [3,2,4], target 6", case2, 3, 6, 1, 2);
    check("duplicates: [3,3], target 6", case3, 2, 6, 0, 1);
    check("negatives: [-3,4,3,90], target 0", case4, 4, 0, 0, 2);

    puts("ok");
    return 0;
}
