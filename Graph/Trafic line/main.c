#include <stdio.h>
#include <stdlib.h>

typedef struct Data *PtrToNode;
struct Data
{
    int x;
    int dist;
    PtrToNode next;
};
typedef PtrToNode Node;

void dfs(Node *G, int *DFN, int *Low, int *Num, int n, int i, int p);
int min(int a, int b);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Node *G = (Node*)malloc((n + 1) * sizeof(Node));
    int *DFN = (int*)malloc((n + 1) * sizeof(int));
    int *Low = (int*)malloc((n + 1) * sizeof(int));
    for (int i = 1; i <= n; i++)
    {
        G[i] = NULL;
        DFN[i] = 0;
        Low[i] = 0;
    }

    for (int i = 0; i < m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        Node t1 = (Node)malloc(sizeof(struct Data));
        t1->x = b;
        t1->dist = 1;
        t1->next = G[a];
        G[a] = t1;

        Node t2 = (Node)malloc(sizeof(struct Data));
        t2->x = a;
        t2->dist = 1;
        t2->next = G[b];
        G[b] = t2;
    }

    int *Num = (int*)malloc(sizeof(int));
    *Num = 1;

    dfs(G, DFN, Low, Num, n, 1, 0);

    return 0;
}

void dfs(Node *G, int *DFN, int *Low, int *Num, int n, int i, int p)
{
    DFN[i] = Low[i] = *Num;
    (*Num)++;

    for (Node t = G[i]; t != NULL; t = t->next)
    {
        if (DFN[t->x] == 0)
        {
            dfs(G, DFN, Low, Num, n, t->x, i);
            Low[i] = min(Low[i], Low[t->x]);
        }
        else if (t->x != p)
        {
            Low[i] = min(Low[i], DFN[t->x]);
        }
    }

    for (Node t = G[i]; t != NULL; t = t->next)
    {
        if (DFN[i] < Low[t->x])
        {
            printf("[%d -> %d]\n", i, t->x);
        }
    }    
}

int min(int a, int b)
{
    return a < b? a: b;
}