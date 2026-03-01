#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Data
{
    int c[8][7];
    int b[7][6];
};
typedef struct Data *LCS;

LCS LCS_Length(char X[], char Y[]);
void Print_LCS(LCS l, char X[], int i, int j);
LCS Memorized_LCS_Length(char X[], char Y[]);
int Memorized_LCS_Length_Aux(char X[], char Y[], LCS l, int i, int j);

int main()
{
    char X[8], Y[7];
    strcpy(X, "ABCBDAB");
    strcpy(Y, "BDCABA");

    // LCS l = LCS_Length(X, Y);
    LCS l = Memorized_LCS_Length(X, Y);
    Print_LCS(l, X, 7, 6);

    return 0;
}

LCS LCS_Length(char X[], char Y[])
{
    int m = strlen(X);
    int n = strlen(Y);

    LCS l = (LCS)malloc(sizeof(struct Data));
    
    for (int i = 0; i <= m; i++)
    {
        l->c[i][0] = 0;
    }

    for (int j = 0; j <= n; j++)
    {
        l->c[0][j] = 0;
    }

    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (X[i - 1] == Y[j - 1])
            {
                l->c[i][j] = l->c[i - 1][j - 1] + 1;
                l->b[i - 1][j - 1] = 0;
            }
            else if (l->c[i - 1][j] >= l->c[i][j - 1])
            {
                l->c[i][j] = l->c[i - 1][j];
                l->b[i - 1][j - 1] = 1;
            }
            else
            {
                l->c[i][j] = l->c[i][j - 1];
                l->b[i - 1][j - 1] = 2;
            }
        }
    }

    return l;
}

void Print_LCS(LCS l, char X[], int i, int j)
{
    if (i == 0 || j == 0)
    {
        return;
    }

    if (l->b[i - 1][j - 1] == 0)
    {
        Print_LCS(l, X, i - 1, j - 1);

        printf("%c", X[i - 1]);
    }
    else if (l->b[i - 1][j - 1] == 1)
    {
        Print_LCS(l, X, i - 1, j);
    }
    else
    {
        Print_LCS(l, X, i, j - 1);
    }
}

LCS Memorized_LCS_Length(char X[], char Y[])
{
    int m = strlen(X), n = strlen(Y);
    LCS l = (LCS)malloc(sizeof(struct Data));

    for (int i = 0; i <= m; i++)
    {
        for (int j = 0; j <= n; j++)
        {
            l->c[i][j] = 0;
        }
    }
    
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            l->b[i][j] = -1;
        }
    }

    Memorized_LCS_Length_Aux(X, Y, l, m, n);

    return l;
}

int Memorized_LCS_Length_Aux(char X[], char Y[], LCS l, int i, int j)
{
    if (i == 0 || j == 0 || l->b[i - 1][j - 1] >= 0)
    {
        return l->c[i][j];
    }

    if (X[i - 1] == Y[j - 1])
    {
        l->c[i][j] = Memorized_LCS_Length_Aux(X, Y, l, i - 1, j - 1) + 1;
        l->b[i - 1][j - 1] = 0;
    }
    else if (Memorized_LCS_Length_Aux(X, Y, l, i - 1, j) >= Memorized_LCS_Length_Aux(X, Y, l, i, j - 1))
    {
        l->c[i][j] = l->c[i - 1][j];
        l->b[i - 1][j - 1] = 1;
    }
    else
    {
        l->c[i][j] = l->c[i][j - 1];
        l->b[i - 1][j - 1] = 2;
    }

    return l->c[i][j];
}