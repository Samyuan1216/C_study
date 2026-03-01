/*
 * @lc app=leetcode.cn id=90 lang=c
 *
 * [90] 子集 II
 */

// @lc code=start
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
#include <stdlib.h>

int** DFS(int* nums, int numsSize, int index, int *path, int size, int **set, int* returnSize, int** returnColumnSizes);
int** add(int *path, int size, int **set, int *returnSize, int **returnColumnSizes);

int** subsetsWithDup(int* nums, int numsSize, int* returnSize, int** returnColumnSizes)
{
    for (int i = 1; i < numsSize; i++)
    {
        int t = nums[i], j = i - 1;
        for (j; j >= 0 && t < nums[j]; j--)
        {
            nums[j + 1] = nums[j];
        }

        nums[j + 1] = t;
    }

    *returnSize = 0;

    int m = 1 << numsSize;
    *returnColumnSizes = (int*)malloc(m * sizeof(int));

    int **set = (int**)malloc(m * sizeof(int*));
    int *path = (int*)malloc(numsSize * sizeof(int));

    set = DFS(nums, numsSize, 0, path, 0, set, returnSize, returnColumnSizes);

    free(path);

    return set;
}

int** DFS(int* nums, int numsSize, int index, int *path, int size, int **set, int* returnSize, int** returnColumnSizes)
{
    if (index == numsSize)
    {
        set = add(path, size, set, returnSize, returnColumnSizes);
    }
    else
    {
        int t = nums[index], next = index;
        for (next; next < numsSize && nums[next] == t; next++);

        for (int i = 0; i <= next - index; i++)
        {
            set = DFS(nums, numsSize, next, path, size + i, set, returnSize, returnColumnSizes);
            
            if (size + i < numsSize)
            {
                path[size + i] = t;
            }
        }
    }

    return set;
}

int** add(int *path, int size, int **set, int *returnSize, int **returnColumnSizes)
{
    (*returnColumnSizes)[*returnSize] = size;
    int* t = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++)
    {
        t[i] = path[i];
    }

    set[*returnSize] = t;
    (*returnSize)++;

    return set;
}
// @lc code=end

