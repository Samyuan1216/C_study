/*
 * @lc app=leetcode.cn id=1143 lang=c
 *
 * [1143] 最长公共子序列
 */

// @lc code=start
#include <stdlib.h>
#include <string.h>

int f01(char *text1, char *text2, int i, int j);
int f02(char *text1, char *text2, int len1, int len2);
int f(char *text1, char *text2, int **dp, int len1, int len2);

int max(int a, int b)
{
    return a > b? a: b;
}

int longestCommonSubsequence01(char* text1, char* text2)
{
    int n = strlen(text1);
    int m = strlen(text2);

    return f01(text1, text2, n - 1, m - 1);
}

int f01(char *text1, char *text2, int i, int j)
{
    if (i < 0 || j < 0)
    {
        return 0;
    }

    int p1 = f01(text1, text2, i - 1, j - 1);
    int p2 = f01(text1, text2, i - 1, j);
    int p3 = f01(text1, text2, i, j - 1);
    int p4 = (text1[i] == text2[j]? (p1 + 1): 0);

    return max(max(p1, p2), max(p3, p4));
}

int longestCommonSubsequence02(char* text1, char* text2)
{
    int n = strlen(text1);
    int m = strlen(text2);

    return f02(text1, text2, n, m);
}

int f02(char *text1, char *text2, int len1, int len2)
{
    if (len1 == 0 || len2 == 0)
    {
        return 0;
    }

    int ans = 0;
    if (text1[len1 - 1] == text2[len2 - 1])
    {
        ans = f02(text1, text2, len1 - 1, len2 - 1) + 1;
    }
    else
    {
        ans = max(f02(text1, text2, len1 - 1, len2), f02(text1, text2, len1, len2 - 1));
    }

    return ans;
}

int longestCommonSubsequence(char* text1, char* text2)
{
    int n = strlen(text1);
    int m = strlen(text2);

    int **dp = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 0; i <= n; i++)
    {
        dp[i] = (int*)malloc((m + 1) * sizeof(int));
        for (int j = 0; j <= m; j++)
        {
            dp[i][j] = -1;
        }
    }

    return f(text1, text2, dp, n, m);
}

int f(char *text1, char *text2, int **dp, int len1, int len2)
{
    if (len1 == 0 || len2 == 0)
    {
        return 0;
    }
    else if (dp[len1][len2] >= 0)
    {
        return dp[len1][len2];
    }

    int ans = 0;
    if (text1[len1 - 1] == text2[len2 - 1])
    {
        ans = f(text1, text2, dp, len1 - 1, len2 - 1) + 1;
    }
    else
    {
        ans = max(f(text1, text2, dp, len1 - 1, len2), f(text1, text2, dp, len1, len2 - 1));
    }

    dp[len1][len2] = ans;

    return ans;
}

int longestCommonSubsequence2(char* text1, char* text2)
{
    int n = strlen(text1);
    int m = strlen(text2);

    int **dp = (int**)calloc(n + 1, sizeof(int*));
    for (int i = 0; i <= n; i++)
    {
        dp[i] = (int*)calloc(m + 1, sizeof(int));
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            if (text1[i - 1] == text2[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    return dp[n][m];
}

int longestCommonSubsequence3(char* text1, char* text2)
{
    if (strlen(text1) < strlen(text2))
    {
        char *temp = text1;
        text1 = text2;
        text2 = temp;
    }

    int n = strlen(text1);
    int m = strlen(text2);

    int *dp = (int*)calloc(m + 1, sizeof(int));

    for (int i = 1; i <= n; i++)
    {
        int leftup = 0, backup = 0;
        for (int j = 1; j <= m; j++)
        {
            backup = dp[j];
            if (text1[i - 1] == text2[j - 1])
            {
                dp[j] = leftup + 1;
            }
            else
            {
                dp[j] = max(dp[j], dp[j - 1]);
            }

            leftup = backup;
        }
    }

    return dp[m];
}
// @lc code=end

