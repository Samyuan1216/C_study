#include <stdio.h>
#include <stdlib.h>

int dfs(int **s, int d[2][2], int n, int m, int i, int j);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    int **s = (int**)malloc((n + 1) * sizeof(int*));
    for (int i = 1; i <= n; i++)
    {
        s[i] = (int*)malloc((m + 1) * sizeof(int));
        for (int j = 1; j <= m; j++)
        {
            s[i][j] = 0;
        }
    }

    int d[2][2] = {{0, 1}, {1, 0}};

    int sum = dfs(s, d, n, m, 1, 1);
    printf("%d\n", sum);

    return 0;
}

int dfs(int **s, int d[2][2], int n, int m, int i, int j)
{
    if (s[i][j] > 0)
    {
        return s[i][j];
    }
    else if (i == n && j == m)
    {
        s[i][j] = 1;
        
        return s[i][j];
    }

    int sum = 0;
    for (int k = 0; k < 2; k++)
    {
        int x = i + d[k][0], y = j + d[k][1];

        if (x <= n && y <= m && (x % 2 != 0 || y % 2 != 0))
        {
            sum += dfs(s, d, n, m, x, y);
        }
    }

    s[i][j] = sum;

    return sum;
}