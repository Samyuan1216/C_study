/*
 * @lc app=leetcode.cn id=79 lang=c
 *
 * [79] 单词搜索
 */

// @lc code=start
#include <stdbool.h>
#include <string.h>

bool f(char** board, int boardSize, int* boardColSize, int i, int j, char* word, int k, int n);

bool exist(char** board, int boardSize, int* boardColSize, char* word)
{
    int n = strlen(word);
    for (int i = 0; i < boardSize; i++)
    {
        for (int j = 0; j < boardColSize[i]; j++)
        {
            if (f(board, boardSize, boardColSize, i, j, word, 0, n) == true)
            {
                return true;
            }
        }
    }

    return false;
}

bool f(char** board, int boardSize, int* boardColSize, int i, int j, char* word, int k, int n)
{
    if (k == n)
    {
        return true;
    }

    if (i < 0 || i >= boardSize || j < 0 || j >= boardColSize[0] || board[i][j] != word[k])
    {
        return false;
    }

    char temp = board[i][j];
    board[i][j] = '\0';

    bool ans = f(board, boardSize, boardColSize, i + 1, j, word, k + 1, n) || f(board, boardSize, boardColSize, i - 1, j, word, k + 1, n) || f(board, boardSize, boardColSize, i, j + 1, word, k + 1, n) || f(board, boardSize, boardColSize, i, j - 1, word, k + 1, n);

    board[i][j] = temp;

    return ans;
}
// @lc code=end

