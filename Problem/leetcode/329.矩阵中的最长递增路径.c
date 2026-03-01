/*
 * @lc app=leetcode.cn id=329 lang=c
 *
 * [329] 矩阵中的最长递增路径
 */

// @lc code=start
#include <stdlib.h>

int f0(int **matrix, int matrixSize, int* matrixColSize, int i, int j);
int f(int **matrix, int matrixSize, int* matrixColSize, int i, int j, int **dp);

int max(int a, int b)
{
    return a > b? a: b;
}

int longestIncreasingPath0(int** matrix, int matrixSize, int* matrixColSize)
{
    int ans = 0;
    for (int i = 0; i < matrixSize; i++)
    {
        for (int j = 0; j < matrixColSize[i]; j++)
        {
            ans = max(ans, f0(matrix, matrixSize, matrixColSize, i, j));
        }
    }

    return ans;
}

int f0(int **matrix, int matrixSize, int* matrixColSize, int i, int j)
{
    int next = 0;

    if (i > 0 && matrix[i][j] < matrix[i - 1][j])
    {
        next = max(next, f0(matrix, matrixSize, matrixColSize, i - 1, j));
    }

    if (i + 1 < matrixSize && matrix[i][j] < matrix[i + 1][j])
    {
        next = max(next, f0(matrix, matrixSize, matrixColSize, i + 1, j));
    }

    if (j > 0 && matrix[i][j] < matrix[i][j - 1])
    {
        next = max(next, f0(matrix, matrixSize, matrixColSize, i, j - 1));
    }

    if (j + 1 < matrixColSize[0] && matrix[i][j] < matrix[i][j + 1])
    {
        next = max(next, f0(matrix, matrixSize, matrixColSize, i, j + 1));
    }

    return next + 1;
}

int longestIncreasingPath(int** matrix, int matrixSize, int* matrixColSize)
{
    int **dp = (int**)calloc(matrixSize, sizeof(int*));
    for (int i = 0; i < matrixSize; i++)
    {
        dp[i] = (int*)calloc(matrixColSize[i], sizeof(int));
    }

    int ans = 0;
    for (int i = 0; i < matrixSize; i++)
    {
        for (int j = 0; j < matrixColSize[i]; j++)
        {
            ans = max(ans, f(matrix, matrixSize, matrixColSize, i, j, dp));
        }
    }

    return ans;
}

int f(int **matrix, int matrixSize, int* matrixColSize, int i, int j, int **dp)
{
    if (dp[i][j] > 0)
    {
        return dp[i][j];
    }

    int next = 0;

    if (i > 0 && matrix[i][j] < matrix[i - 1][j])
    {
        next = max(next, f(matrix, matrixSize, matrixColSize, i - 1, j, dp));
    }

    if (i + 1 < matrixSize && matrix[i][j] < matrix[i + 1][j])
    {
        next = max(next, f(matrix, matrixSize, matrixColSize, i + 1, j, dp));
    }

    if (j > 0 && matrix[i][j] < matrix[i][j - 1])
    {
        next = max(next, f(matrix, matrixSize, matrixColSize, i, j - 1, dp));
    }

    if (j + 1 < matrixColSize[0] && matrix[i][j] < matrix[i][j + 1])
    {
        next = max(next, f(matrix, matrixSize, matrixColSize, i, j + 1, dp));
    }

    dp[i][j] = next + 1;

    return dp[i][j];
}
// @lc code=end

