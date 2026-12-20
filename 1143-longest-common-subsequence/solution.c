/*
 * LeetCode 1143 - Longest Common Subsequence
 *
 * Approach: 2D dynamic programming, dp[i][j] = length of the longest common
 * subsequence of the first i characters of text1 and the first j characters
 * of text2. If the two characters match, they extend the answer of the
 * shorter prefixes: dp[i][j] = dp[i-1][j-1] + 1. Otherwise one of the two
 * characters is dropped: dp[i][j] = max(dp[i-1][j], dp[i][j-1]).
 *
 * Only the previous row and the current row are ever read, so two rolling
 * rows of length min(n, m) + 1 are enough instead of a full table.
 *
 * Time: O(n * m). Space: O(min(n, m)) with the rolling rows.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* LeetCode signature. Returns the length of the longest common subsequence. */
int longestCommonSubsequence(char *text1, char *text2) {
    int n = (int)strlen(text1);
    int m = (int)strlen(text2);

    /* Work across the shorter string so the rows stay small. */
    if (n > m) {
        char *swap = text1;
        int temp = n;
        text1 = text2;
        text2 = swap;
        n = m;
        m = temp;
    }
    if (n == 0 || m == 0) {
        return 0;
    }

    int *prev = calloc((size_t)n + 1, sizeof(int));
    int *cur = calloc((size_t)n + 1, sizeof(int));
    if (prev == NULL || cur == NULL) {
        free(prev);
        free(cur);
        return 0;
    }

    for (int j = 1; j <= m; j++) {
        for (int i = 1; i <= n; i++) {
            if (text1[i - 1] == text2[j - 1]) {
                cur[i] = prev[i - 1] + 1;
            } else {
                cur[i] = prev[i] > cur[i - 1] ? prev[i] : cur[i - 1];
            }
        }
        /* The current row becomes the previous row for the next character. */
        int *swap = prev;
        prev = cur;
        cur = swap;
    }

    int answer = prev[n];
    free(prev);
    free(cur);
    return answer;
}

static void check(const char *name, char *text1, char *text2, int want) {
    int got = longestCommonSubsequence(text1, text2);
    printf("%-40s -> %d\n", name, got);
    assert(got == want);
}

int main(void) {
    char case1a[] = "abcde";
    char case1b[] = "ace";
    char case2a[] = "abc";
    char case2b[] = "abc";
    char case3a[] = "abc";
    char case3b[] = "def";
    char case4a[] = "abc";
    char case4b[] = "";

    check("example 1: \"abcde\" / \"ace\"", case1a, case1b, 3);
    check("example 2: \"abc\" / \"abc\"", case2a, case2b, 3);
    check("example 3: \"abc\" / \"def\"", case3a, case3b, 0);
    check("edge: \"abc\" / \"\"", case4a, case4b, 0);

    puts("ok");
    return 0;
}
