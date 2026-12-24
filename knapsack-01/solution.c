/*
 * 0/1 Knapsack (standalone problem, not from LeetCode)
 *
 * Given n items, each with a weight weights[i] and a value values[i], and a
 * bag that can carry at most `capacity` weight, choose a subset of the items
 * with the largest possible total value. Every item is either taken once or
 * not taken at all - that "0/1" is why you cannot take half an item, and why
 * you cannot take the same item twice.
 *
 * The recurrence. dp[i][w] is the best value you can get from the first i
 * items with a bag of size w:
 *
 *     dp[i][w] = max(dp[i-1][w],                          // leave item i out
 *                    values[i] + dp[i-1][w - weights[i]]) // take item i
 *
 * The first choice skips item i, so the answer is whatever the first i-1 items
 * already gave for the same bag. The second choice takes item i: add its value
 * and give the first i-1 items what is left of the bag, w - weights[i]. The
 * "i-1" in that second term is what keeps it 0/1 - once item i is taken it is
 * gone from the smaller subproblem, so it can never be picked up again.
 * Base cases: dp[0][w] = 0 for every w (no items, no value), and a cell where
 * w < weights[i] simply cannot take item i.
 *
 * The space-optimised version keeps one array instead of the whole table, and
 * it must walk the capacity DOWNWARDS:
 *
 *     for (w = capacity; w >= weights[i]; w--)
 *         dp[w] = max(dp[w], values[i] + dp[w - weights[i]]);
 *
 * dp[w] reads dp[w - weights[i]], which is a cell to its left. Walking down
 * means that cell has not been touched yet in this pass, so it still holds the
 * answer for the first i-1 items - exactly what the recurrence asks for.
 * Walking up would overwrite that cell first, and then item i could be taken
 * again and again; the result would be the unbounded-knapsack answer, which is
 * too large.
 *
 * Time: O(n * W) for both versions, every cell of the table is filled once.
 * Space: O(n * W) for the 2D table, O(W) for the 1D array.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static int max_int(int a, int b) {
    return a > b ? a : b;
}

/*
 * Classic version: fill the whole (n + 1) x (capacity + 1) table.
 * Row 0 is the empty bag (no items), column 0 is a bag of size 0.
 * Returns the best total value.
 */
int knapsack2d(int *weights, int *values, int n, int capacity) {
    if (n <= 0 || capacity <= 0) {
        return 0;
    }

    /* One allocation for the whole (n + 1) x (capacity + 1) table. dp is a
     * pointer to a row of capacity + 1 ints, so dp[i][w] still reads like the
     * table in the recurrence, and calloc hands back every cell as 0 - which
     * is exactly the base case for row 0 (no items) and column 0 (empty bag). */
    int (*dp)[capacity + 1] = calloc((size_t)(n + 1), sizeof *dp);
    if (dp == NULL) {
        return 0;
    }

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= capacity; w++) {
            /* Leave item i out: the first i-1 items, same bag. */
            dp[i][w] = dp[i - 1][w];
            /* Take item i, but only if it fits. Item i is the array's i-1
             * because row 0 of the table means "no items". */
            if (weights[i - 1] <= w) {
                dp[i][w] = max_int(
                    dp[i][w],
                    values[i - 1] + dp[i - 1][w - weights[i - 1]]
                );
            }
        }
    }

    int best = dp[n][capacity];
    free(dp);
    return best;
}

/*
 * Space-optimised version: one array of size capacity + 1, capacity walked
 * downwards so each item is used at most once.
 */
int knapsack1d(int *weights, int *values, int n, int capacity) {
    if (n <= 0 || capacity <= 0) {
        return 0;
    }

    int *dp = calloc((size_t)capacity + 1, sizeof(int));
    if (dp == NULL) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        for (int w = capacity; w >= weights[i]; w--) {
            dp[w] = max_int(dp[w], values[i] + dp[w - weights[i]]);
        }
    }

    int best = dp[capacity];
    free(dp);
    return best;
}

static void check(const char *name, int got, int want) {
    printf("%-42s -> %d\n", name, got);
    assert(got == want);
}

int main(void) {
    /* Normal case: the bag cannot hold everything, so it has to choose.
     * Best is the 3-weight (value 4) and 4-weight (value 5) items: 7 fits. */
    int weights1[] = {1, 3, 4, 5};
    int values1[] = {1, 4, 5, 7};
    check("normal, capacity 7 (2D table)", knapsack2d(weights1, values1, 4, 7), 9);
    check("normal, capacity 7 (1D array)", knapsack1d(weights1, values1, 4, 7), 9);

    /* Every item is heavier than the bag, so nothing can be taken at all. */
    int weights2[] = {5, 6};
    int values2[] = {10, 20};
    check("item heavier than capacity (2D table)", knapsack2d(weights2, values2, 2, 4), 0);
    check("item heavier than capacity (1D array)", knapsack1d(weights2, values2, 2, 4), 0);

    /* Zero capacity: a legal bag that fits nothing, so the answer is 0. */
    int weights3[] = {1, 2};
    int values3[] = {5, 6};
    check("zero capacity (2D table)", knapsack2d(weights3, values3, 2, 0), 0);
    check("zero capacity (1D array)", knapsack1d(weights3, values3, 2, 0), 0);

    /* Everything fits, so the best is simply every item's value added up. */
    int weights4[] = {2, 3};
    int values4[] = {4, 5};
    check("everything fits, capacity 10 (2D table)", knapsack2d(weights4, values4, 2, 10), 9);
    check("everything fits, capacity 10 (1D array)", knapsack1d(weights4, values4, 2, 10), 9);

    puts("ok");
    return 0;
}
