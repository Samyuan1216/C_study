/*
 * @lc app=leetcode.cn id=264 lang=c
 *
 * [264] 丑数 II
 */

// @lc code=start
#include <stdlib.h>

int min(int a, int b)
{
    return a < b? a: b;
}

int nthUglyNumber(int n)
{
    int *dp = (int*)malloc((n + 1) * sizeof(int));
    dp[1] = 1;

    for (int i = 2, i2 = 1, i3 = 1, i5 = 1, a = 0, b = 0, c = 0, cur = 0; i <= n; i++)
    {
        a = dp[i2] * 2;
        b = dp[i3] * 3;
        c = dp[i5] * 5;
        cur = min(min(a, b), c);

        if (a == cur)
        {
            i2++;
        }

        if (b == cur)
        {
            i3++;
        }

        if (c == cur)
        {
            i5++;
        }

        dp[i] = cur;
    }

    return dp[n];
}
// @lc code=end

