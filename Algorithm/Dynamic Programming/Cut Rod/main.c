#include <stdio.h>
#include <stdlib.h>

struct Data
{
    int max;
    int *s;
};
typedef struct Data *Number;

int max(int a, int b);
int Cut_Rod(int p[], int n);
int Memorized_Cut_Rod(int p[], int n);
int Memorized_Cut_Rod_Aux(int p[], int n, int r[]);
int Bottom_Up_Cut_Rod(int p[], int n);
Number Extended_Bottom_Up_Cut_Rod(int p[], int n);
void Print_Cut_Rod_Solution(int p[], int n);

int main()
{
    int n = 10;
    int p[10] = {1, 5, 8, 9, 10, 17, 17, 20, 24, 30};

    Print_Cut_Rod_Solution(p, n);

    return 0;
}

int max(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    else
    {
        return b;
    }
}

int Cut_Rod(int p[], int n)
{
    if (n == 0)
    {
        return 0;
    }

    int q = -1;
    for (int i = 1; i <= n; i++)
    {
        q = max(q, p[i - 1] + Cut_Rod(p, n - i));
    }

    return q;
}

int Memorized_Cut_Rod(int p[], int n)
{
    int r[100] = {};

    for (int i = 0; i < n; i++)
    {
        r[i] = -1;
    }

    return Memorized_Cut_Rod_Aux(p, n, r);
}

int Memorized_Cut_Rod_Aux(int p[], int n, int r[])
{
    if (r[n] >= 0)
    {
        return r[n];
    }

    int q = 0;

    if (n == 0)
    {
        q = 0;
    }
    else
    {
        q = -1;

        for (int i = 1; i < n; i++)
        {
            q = max(q, p[i - 1] + Memorized_Cut_Rod_Aux(p, n - i, r));
        }
    }

    r[n] = q;

    return q;
}

int Bottom_Up_Cut_Rod(int p[], int n)
{
    int r[100] = {};

    for (int j = 1; j <= n; j++)
    {
        int q = -1;
        for (int i = 1; i <= j; i++)
        {
            q = max(q, p[i - 1] + r[j - i]);
        }

        r[j] = q;
    }

    return r[n];
}

Number Extended_Bottom_Up_Cut_Rod(int p[], int n)
{
    int r[100] = {};

    Number x = (Number)malloc(sizeof(struct Data));
    x->max = 0;
    x->s = (int*)malloc(n * sizeof(int));

    for (int j = 1; j <= n; j++)
    {
        int q = -1;
        for (int i = 1; i <= j; i++)
        {
            if (q < p[i - 1] + r[j - i])
            {
                q = p[i - 1] + r[j - i];

                x->s[j] = i;
            }
        }

        r[j] = q;
    }

    x->max = r[n];

    return x;
}

void Print_Cut_Rod_Solution(int p[], int n)
{
    Number x = Extended_Bottom_Up_Cut_Rod(p, n);

    while (n != 0)
    {
        printf("%d ", x->s[n]);

        n -= x->s[n];
    }

    printf("\n");
}