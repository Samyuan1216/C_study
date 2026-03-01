/*
 * @lc app=leetcode.cn id=516 lang=c
 *
 * [516] 最长回文子序列
 */

// @lc code=start
#include <stdlib.h>
#include <string.h>

int f0(char *s, int l, int r);
int f(char *s, int l, int r, int **dp);

int max(int a, int b)
{
    return a > b? a: b;
}

int longestPalindromeSubseq0(char* s)
{
    int n = strlen(s);

    return f0(s, 0, n - 1);
}

int f0(char *s, int l, int r)
{
    if (l == r)
    {
        return 1;
    }

    if (l + 1 == r)
    {
        return (s[l] == s[r]? 2: 1);
    }

    if (s[l] == s[r])
    {
        return 2 + f0(s, l + 1, r - 1);
    }
    else
    {
        return max(f0(s, l + 1, r), f0(s, l, r - 1));
    }
}

int longestPalindromeSubseq(char* s)
{
    int n = strlen(s);
    int **dp = (int**)calloc(n, sizeof(int*));
    for (int i = 0; i < n; i++)
    {
        dp[i] = (int*)calloc(n, sizeof(int));
    }

    return f(s, 0, n - 1, dp);
}

int f(char *s, int l, int r, int **dp)
{
    if (l == r)
    {
        return 1;
    }

    if (l + 1 == r)
    {
        return (s[l] == s[r]? 2: 1);
    }

    if (dp[l][r] > 0)
    {
        return dp[l][r];
    }

    int ans = 0;
    if (s[l] == s[r])
    {
        ans = 2 + f(s, l + 1, r - 1, dp);
    }
    else
    {
        ans = max(f(s, l + 1, r, dp), f(s, l, r - 1, dp));
    }

    dp[l][r] = ans;

    return ans;
}

int longestPalindromeSubseq2(char* s)
{
    int n = strlen(s);
    int **dp = (int**)calloc(n, sizeof(int*));
    for (int i = 0; i < n; i++)
    {
        dp[i] = (int*)calloc(n, sizeof(int));
    }

    for (int l = n - 1; l >= 0; l--)
    {
        dp[l][l] = 1;
        if (l + 1 < n)
        {
            dp[l][l + 1] = (s[l] == s[l + 1]? 2: 1);
        }

        for (int r = l + 2; r < n; r++)
        {
            if (s[l] == s[r])
            {
                dp[l][r] = 2 + dp[l + 1][r - 1];
            }
            else
            {
                dp[l][r] = max(dp[l + 1][r], dp[l][r - 1]);
            }
        }
    }

    return dp[0][n - 1];
}

int longestPalindromeSubseq3(char* s)
{
    int n = strlen(s);
    int *dp = (int*)calloc(n, sizeof(int));

    for (int l = n - 1, leftdown = 0, backup = 0; l >= 0; l--)
    {
        dp[l] = 1;
        if (l + 1 < n)
        {
            leftdown = dp[l + 1];
            dp[l + 1] = (s[l] == s[l + 1]? 2: 1);
        }

        for (int r = l + 2; r < n; r++)
        {
            backup = dp[r];
            if (s[l] == s[r])
            {
                dp[r] = 2 + leftdown;
            }
            else
            {
                dp[r] = max(dp[r], dp[r - 1]);
            }

            leftdown = backup;
        }
    }

    return dp[n - 1];
}
// @lc code=end

