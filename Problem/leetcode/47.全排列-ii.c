/*
 * @lc app=leetcode.cn id=47 lang=c
 *
 * [47] 全排列 II
 */

// @lc code=start
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
#include <stdlib.h>

int **DFS(int* nums, int numsSize, int index, int **set, int* returnSize, int** returnColumnSizes);
int **add(int* nums, int numsSize, int **set, int* returnSize, int** returnColumnSizes);
void swap(int *nums, int index, int i);

int** permuteUnique(int* nums, int numsSize, int* returnSize, int** returnColumnSizes)
{
    int m = 1;
    for (int i = 1; i <= numsSize; i++)
    {
        m *= i;
    }

    *returnSize = 0;
    *returnColumnSizes = (int*)malloc(m * sizeof(int));

    int **set = (int**)malloc(m * sizeof(int*));

    set = DFS(nums, numsSize, 0, set, returnSize, returnColumnSizes);

    return set;
}

int **DFS(int* nums, int numsSize, int index, int **set, int* returnSize, int** returnColumnSizes)
{
    if (index == numsSize - 1)
    {
        set = add(nums, numsSize, set, returnSize, returnColumnSizes);
    }
    else
    {
        int *number = (int*)calloc(21, sizeof(int));

        for (int i = index; i < numsSize; i++)
        {
            if (number[nums[i] + 10] == 0)
            {
                number[nums[i] + 10] = 1;
                swap(nums, index, i);
                DFS(nums, numsSize, index + 1, set, returnSize, returnColumnSizes);
                swap(nums, index, i);
            }
        }

        free(number);
    }

    return set;
}

int **add(int* nums, int numsSize, int **set, int* returnSize, int** returnColumnSizes)
{
    int *t = (int*)malloc(numsSize * sizeof(int));
    for (int i = 0; i < numsSize; i++)
    {
        t[i] = nums[i];
    }

    set[*returnSize] = t;
    (*returnColumnSizes)[*returnSize] = numsSize;
    (*returnSize)++;

    return set;
}

void swap(int *nums, int index, int i)
{
    int temp = nums[index];
    nums[index] = nums[i];
    nums[i] = temp;
}
// @lc code=end

