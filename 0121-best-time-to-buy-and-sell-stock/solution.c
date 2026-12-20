/*
 * LeetCode 121 - Best Time to Buy and Sell Stock
 *
 * Approach: one pass while remembering the index of the cheapest price so
 * far. Each day's best trade is "buy at that cheapest price, sell today", so
 * keep the running maximum of price - cheapest. The cheapest price is always
 * from an earlier day, so a sell can never come before its buy.
 *
 * Time: O(n), single pass. Space: O(1).
 */

#include <assert.h>
#include <stdio.h>

/* LeetCode signature. Returns 0 when no profit is possible. */
int maxProfit(int *prices, int pricesSize) {
    if (pricesSize < 2) {
        return 0;
    }

    int cheapest = 0;
    int best = 0;
    for (int day = 1; day < pricesSize; day++) {
        if (prices[day] < prices[cheapest]) {
            cheapest = day;
        } else if (prices[day] - prices[cheapest] > best) {
            best = prices[day] - prices[cheapest];
        }
    }
    return best;
}

static void check(const char *name, int *prices, int count, int want) {
    int got = maxProfit(prices, count);
    printf("%-34s -> %d\n", name, got);
    assert(got == want);
}

int main(void) {
    int case1[] = {7, 1, 5, 3, 6, 4};
    int case2[] = {7, 6, 4, 3, 1};
    int case3[] = {2, 4, 1};
    int case4[] = {1};

    check("example 1: [7,1,5,3,6,4]", case1, 6, 5);
    check("falling: [7,6,4,3,1]", case2, 5, 0);
    check("example 3: [2,4,1]", case3, 3, 2);
    check("single day: [1]", case4, 1, 0);

    puts("ok");
    return 0;
}
