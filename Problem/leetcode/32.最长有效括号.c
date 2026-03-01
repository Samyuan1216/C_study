/*
 * @lc app=leetcode.cn id=32 lang=c
 *
 * [32] 最长有效括号
 */

// @lc code=start
#include <stdlib.h>
#include <string.h>

int max(int a, int b)
{
    return a > b? a: b;
}

int longestValidParentheses(char* s)
{
    int n = strlen(s);
    int *dp = (int*)calloc(n, sizeof(int));

    int ans = 0;
    for (int i = 1; i < n; i++)
    {
        if (s[i] == ')')
        {
            int pre = i - dp[i - 1] - 1;
            if (pre >= 0 && s[pre] == '(')
            {
                dp[i] = dp[i - 1] + 2 + (pre > 0? dp[pre - 1]: 0);
            }
        }

        ans = max(ans, dp[i]);
    }

    return ans;
}
// @lc code=end

