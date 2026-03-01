/*
 * @lc app=leetcode.cn id=64 lang=c
 *
 * [64] 最小路径和
 */

// @lc code=start
#include <stdlib.h>

int f0(int **grid, int i, int j);
int f(int **grid, int **s, int i, int j);

int min(int a, int b)
{
    return a < b? a: b;
}

int minPathSum0(int** grid, int gridSize, int* gridColSize)
{
    return f0(grid, gridSize - 1, gridColSize[0] - 1);
}

int f0(int **grid, int i, int j)
{
    if (i == 0 && j == 0)
    {
        return grid[0][0];
    }

    int up = 0x7fffffff, left = 0x7fffffff;
    if (i > 0)
    {
        up = f0(grid, i - 1, j);
    }

    if (j > 0)
    {
        left = f0(grid, i, j - 1);
    }

    return grid[i][j] + min(up, left);
}

int minPathSum(int** grid, int gridSize, int* gridColSize)
{
    int **s = (int**)malloc(gridSize * sizeof(int*));
    for (int i = 0; i < gridSize; i++)
    {
        s[i] = (int*)malloc(gridColSize[i] * sizeof(int));
        for (int j = 0; j < gridColSize[i]; j++)
        {
            s[i][j] = -1;
        }
    }

    s[0][0] = grid[0][0];

    return f(grid, s, gridSize - 1, gridColSize[0] - 1);
}

int f(int **grid, int **s, int i, int j)
{
    if (s[i][j] >= 0)
    {
        return s[i][j];
    }

    int up = 0x7fffffff, left = 0x7fffffff;
    if (i > 0)
    {
        up = f(grid, s, i - 1, j);
    }

    if (j > 0)
    {
        left = f(grid, s, i, j - 1);
    }

    s[i][j] = grid[i][j] + min(up, left);

    return s[i][j];
}

int minPathSum2(int** grid, int gridSize, int* gridColSize)
{
    int **s = (int**)malloc(gridSize * sizeof(int*));
    for (int i = 0; i < gridSize; i++)
    {
        s[i] = (int*)malloc(gridColSize[i] * sizeof(int));
        for (int j = 0; j < gridColSize[i]; j++)
        {
            s[i][j] = -1;
        }
    }

    s[0][0] = grid[0][0];

    for (int i = 0; i < gridSize; i++)
    {
        for (int j = 0; j < gridColSize[i]; j++)
        {
            if (i == 0 && j == 0)
            {
                continue;
            }

            int up = 0x7fffffff, left = 0x7fffffff;
            if (i > 0)
            {
                up = s[i - 1][j];
            }

            if (j > 0)
            {
                left = s[i][j - 1];
            }

            s[i][j] = grid[i][j] + min(up, left);
        }
    }

    return s[gridSize - 1][gridColSize[0] - 1];
}

int minPathSum3(int** grid, int gridSize, int* gridColSize)
{
    int *dp = (int*)malloc(gridColSize[0] * sizeof(int));
    dp[0] = grid[0][0];

    for (int i = 0; i < gridSize; i++)
    {
        for (int j = 0; j < gridColSize[i]; j++)
        {
            if (i == 0 && j == 0)
            {
                continue;
            }

            int up = 0x7fffffff, left = 0x7fffffff;
            if (i > 0)
            {
                up = dp[j];
            }

            if (j > 0)
            {
                left = dp[j - 1];
            }

            dp[j] = grid[i][j] + min(up, left);
        }
    }

    return dp[gridColSize[0] - 1];
}
// @lc code=end

