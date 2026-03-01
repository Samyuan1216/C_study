/*
 * @lc app=leetcode.cn id=467 lang=c
 *
 * [467] 环绕字符串中唯一的子字符串
 */

// @lc code=start
#include <stdlib.h>
#include <string.h>

int max(int a, int b)
{
    return a > b? a: b;
}

int findSubstringInWraproundString(char* s)
{
    int n = strlen(s);
    int *dp = (int*)calloc(26, sizeof(int));

    dp[s[0] - 'a'] = 1;
    for (int i = 1, cur = 0, pre = 0, len = 1; i < n; i++)
    {
        cur = s[i] - 'a';
        pre = s[i - 1] - 'a';

        if ((pre == 25 && cur == 0) || pre == cur - 1)
        {
            len++;
        }
        else
        {
            len = 1;
        }

        dp[cur] = max(dp[cur], len);
    }

    int ans = 0;
    for (int i = 0; i < 26; i++)
    {
        ans += dp[i];
    }

    return ans;
}
// @lc code=end

