/*
 * @lc app=leetcode.cn id=198 lang=c
 *
 * [198] 打家劫舍
 */

// @lc code=start
#include <limits.h>
int rob_aux(int *nums, int *S, int numSize, int i);

int rob(int* nums, int numsSize)
{
    int *S = (int*)malloc(numsSize * sizeof(int));
    for (int i = 0; i < numsSize; i++)
    {
        S[i] = -1;
    }

    return rob_aux(nums, S, numsSize, 0);
}

int rob_aux(int *nums, int *S, int numsSize, int i)
{
    if (i >= numsSize)
    {
        return 0;
    }
    else if (numsSize == 2)
    {
        int max = nums[i];
        if (nums[i + 1] > max)
        {
            max = nums[i + 1];
        }

        return max;
    }
    else if (i == numsSize - 1)
    {
        return nums[i];
    }
    else if (S[i] >= 0)
    {
        return S[i];
    }

    int max = INT_MIN;
    int n = nums[i] + rob_aux(nums, S, numsSize, i + 2);
    int m = nums[i + 1] + rob_aux(nums, S, numsSize, i + 3);

    if (n > m)
    {
        max = n;
    }
    else
    {
        max = m;
    }

    S[i] = max;

    return S[i];
}
// @lc code=end

