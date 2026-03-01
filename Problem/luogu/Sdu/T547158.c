#include <stdio.h>
#include <stdlib.h>

int Climb_The_Stairs(int n);

int main()
{
    int n = 0;
    scanf("%d", &n);

    printf("%d\n", Climb_The_Stairs(n));

    return 0;
}

int Climb_The_Stairs(int n)
{
    int *p = (int*)malloc((n + 1) * sizeof(int));

    for (int i = 0; i <= n; i++)
    {
        p[i] = 0;
    }

    p[1] = 1;
    p[2] = 2;

    for (int i = 3; i <= n; i++)
    {
        for (int j = 1; j <= 2; j++)
        {
            p[i] += p[i - j];
        }
    }

    return p[n];
}