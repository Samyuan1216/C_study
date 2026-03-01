/*
 * @lc app=leetcode.cn id=983 lang=c
 *
 * [983] 最低票价
 */

// @lc code=start
#include <stdlib.h>

int min(int a, int b)
{
    return a < b? a: b;
}

int mincostTickets0(int* days, int daysSize, int* costs, int costsSize)
{
    int durations[] = {1, 7, 30};

    return f0(days, daysSize, costs, costsSize, durations, 0);
}

int f0(int* days, int daysSize, int* costs, int costsSize, int durations[], int i)
{
    if (i == daysSize)
    {
        return 0;
    }

    int ans = 0x7fffffff;
    for (int k = 0, j = i; k < 3; k++)
    {
        while (j < daysSize && days[i] + durations[k] > days[j])
        {
            j++;
        }

        ans = min(ans, costs[k] + f0(days, daysSize, costs, costsSize, durations, j));
    }

    return ans;
}

int mincostTickets(int* days, int daysSize, int* costs, int costsSize)
{
    int durations[] = {1, 7, 30};
    
    int *dp = (int*)malloc(daysSize * sizeof(int));
    for (int i = 0; i < daysSize; i++)
    {
        dp[i] = 0x7fffffff;
    }

    return f(days, daysSize, costs, costsSize, durations, 0, dp);
}

int f(int* days, int daysSize, int* costs, int costsSize, int durations[], int i, int *dp)
{
    if (i == daysSize)
    {
        return 0;
    }
    else if (dp[i] < 0x7fffffff)
    {
        return dp[i];
    }

    int ans = 0x7fffffff;
    for (int k = 0, j = i; k < 3; k++)
    {
        while (j < daysSize && days[i] + durations[k] > days[j])
        {
            j++;
        }

        ans = min(ans, costs[k] + f(days, daysSize, costs, costsSize, durations, j, dp));
    }

    dp[i] = ans;

    return ans;
}

int mincostTickets2(int* days, int daysSize, int* costs, int costsSize)
{
    int durations[] = {1, 7, 30};
    
    int *dp = (int*)malloc((daysSize + 1) * sizeof(int));
    dp[daysSize] = 0;
    for (int i = 0; i < daysSize; i++)
    {
        dp[i] = 0x7fffffff;
    }

    for (int i = daysSize - 1; i >= 0; i--)
    {
        for (int k = 0, j = i; k < 3; k++)
        {
            while (j < daysSize && days[i] + durations[k] > days[j])
            {
                j++;
            }

            dp[i] = min(dp[i], costs[k] + dp[j]);
        }
    }

    return dp[0];
}
// @lc code=end

