#include <stdio.h>
#include <stdlib.h>

typedef struct _Node *Node;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

struct _Node
{
    int u;
    int status;
    PtrToElement next;
};

struct _Element
{
    int v;
    PtrToElement next;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void DFS(Graph G, int n);
void DFS_visit(Graph G, int *DFN, int *Low, int *Num, int n, int i, int p);
int min(int a, int b);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    DFS(G, n);

    return 0;
}

Graph New_Graph(int n)
{
    Graph G = (Graph)malloc((n + 1) * sizeof(Node));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct _Node));
        G[i]->u = i;
        G[i]->status = 0;
        G[i]->next = NULL;
    }

    return G;
}

void Add_Edge(Graph G, int m)
{
    for (int i = 1; i <= m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        Element t1 = (Element)malloc(sizeof(struct _Element));
        t1->v = b;
        t1->next = G[a]->next;
        G[a]->next = t1;

        Element t2 = (Element)malloc(sizeof(struct _Element));
        t2->v = a;
        t2->next = G[b]->next;
        G[b]->next = t2;
    }
}

void DFS(Graph G, int n)
{
    int *DFN = (int*)malloc((n + 1) * sizeof(int));
    int *Low = (int*)malloc((n + 1) * sizeof(int));
    for (int i = 1; i <= n; i++)
    {
        DFN[i] = 0;
        Low[i] = 0;
    }

    int *Num = (int*)malloc(sizeof(int));
    *Num = 0;

    for (int i = 1; i <= n; i++)
    {
        if (DFN[i] == 0)
        {
            DFS_visit(G, DFN, Low, Num, n, i, 0);
        }
    }

    int index = 0;
    for (int i = 1; i <= n; i++)
    {
        if (G[i]->status == 1)
        {
            index++;
        }
    }

    printf("%d\n", index);

    int t = 0;
    for (int i = 1; i <= n; i++)
    {
        if (G[i]->status == 1)
        {
            if (t != 0)
            {
                printf(" ");
            }

            printf("%d", G[i]->u);
            t++;
        }
    }
}

void DFS_visit(Graph G, int *DFN, int *Low, int *Num, int n, int i, int p)
{
    (*Num)++;
    DFN[i] = Low[i] = *Num;

    int t = 0;
    for (Element v = G[i]->next; v != NULL; v = v->next)
    {
        if (DFN[v->v] == 0)
        {
            if (p == 0)
            {
                t++;
            }

            DFS_visit(G, DFN, Low, Num, n, v->v, i);

            if (p != 0 && DFN[i] <= Low[v->v])
            {
                G[i]->status = 1;
            }

            Low[i] = min(Low[i], Low[v->v]);
        }
        else if (v->v != p)
        {
            Low[i] = min(Low[i], DFN[v->v]);
        }
    }

    if (t >= 2)
    {
        G[i]->status = 1;
    }
}

int min(int a, int b)
{
    return a < b? a: b;
}