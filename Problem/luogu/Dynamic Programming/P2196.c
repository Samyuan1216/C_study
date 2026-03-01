#include <stdio.h>
#include <stdlib.h>

typedef struct _Set *Set;
typedef Set PtrToSet;

struct _Set
{
    int i;
    int cnt;
    int *d;
    PtrToSet child;
};

void DFS(Set *S, int N);
int DFS_Aux(Set *S, int* B, int N, int index);

int main()
{
    int N = 0;
    scanf("%d", &N);

    Set *S = (Set*)malloc(N * sizeof(Set));
    for (int i = 0; i < N; i++)
    {
        S[i] = (Set)malloc(sizeof(struct _Set));
        S[i]->child = NULL;
        S[i]->i = i + 1;
        scanf("%d", &S[i]->cnt);
    }

    for (int i = 0; i < N - 1; i++)
    {
        S[i]->d = (int*)malloc((N - 1 - i) * sizeof(int));
        for (int j = 0; j < N - 1 - i; j++)
        {
            scanf("%d", &S[i]->d[j]);
        }
    }

    DFS(S, N);

    return 0;
}

void DFS(Set *S, int N)
{
    int *B = (int*)calloc(N, sizeof(int));

    int max = 0, max_i = -1;
    for (int i = 0; i < N; i++)
    {
        int t = DFS_Aux(S, B, N, i);
        if (t > max)
        {
            max = t;
            max_i = i;
        }
    }

    int flag = 0;
    for (Set t = S[max_i]; t != NULL; t = t->child)
    {
        if (flag != 0)
        {
            printf(" ");
        }

        printf("%d", t->i);
        flag++;
    }

    printf("\n%d\n", max);
}

int DFS_Aux(Set *S, int* B, int N, int index)
{
    if (index == N - 1)
    {
        return S[index]->cnt;
    }
    else if (B[index] > 0)
    {
        return B[index];
    }

    int max = S[index]->cnt;
    for (int i = 0; i < N - index - 1; i++)
    {
        if (S[index]->d[i] == 1)
        {
            int t = DFS_Aux(S, B, N, index + i + 1) + S[index]->cnt;
            if (t > max)
            {
                max = t;
                S[index]->child = S[index + i + 1];
            }
        }
    }

    B[index] = max;

    return max;
}