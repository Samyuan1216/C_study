#include <stdio.h>
#include <stdlib.h>

typedef struct _Node *Node;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

enum ColorType
{
    White, Gray, Black
};
typedef enum ColorType Color;

struct _Node
{
    int u;
    int d;
    int f;
    Color color;
    PtrToElement next;
};

struct _Element
{
    int v;
    PtrToElement next;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int n);
void Topological_Sort(Graph G, int n);
void DFS(Graph G, int n);
void DFS_Visit(Graph G, int *time, int n, Node u);
void sort(Graph G, int n);

int main()
{
    int n = 0;
    scanf("%d", &n);

    Graph G = New_Graph(n);
    Add_Edge(G, n);

    Topological_Sort(G, n);

    for (int i = 1; i <= n; i++)
    {
        if (i != 1)
        {
            printf(" ");
        }

        printf("%d", G[i]->u);
    }

    return 0;
}

Graph New_Graph(int n)
{
    Graph G = (Graph)malloc((n + 1) * sizeof(Node));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct _Node));
        G[i]->u = i;
        G[i]->next = NULL;
    }

    return G;
}

void Add_Edge(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        while (1)
        {
            int a = 0;
            scanf("%d", &a);

            if (a == 0)
            {
                break;
            }

            Element t = (Element)malloc(sizeof(struct _Element));
            t->v = a;
            t->next = G[i]->next;
            G[i]->next = t;
        }
    }
}

void Topological_Sort(Graph G, int n)
{
    DFS(G, n);

    sort(G, n);
}

void DFS(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->color = White;
        G[i]->d = 0;
        G[i]->f = 0;
    }

    int *time = (int*)malloc(sizeof(int));
    *time = 0;

    for (int i = 1; i <= n; i++)
    {
        if (G[i]->color == White)
        {
            DFS_Visit(G, time, n, G[i]);
        }
    }
}

void DFS_Visit(Graph G, int *time, int n, Node u)
{
    (*time)++;
    u->d = *time;
    u->color = Gray;

    for (Element v = u->next; v != NULL; v = v->next)
    {
        if (G[v->v]->color == White)
        {
            DFS_Visit(G, time, n, G[v->v]);
        }
    }

    (*time)++;
    u->f = *time;
    u->color = Black;
}

void sort(Graph G, int n)
{
    for (int i = 2; i <= n; i++)
    {
        int j = i - 1;
        Node u = G[i];
        for (j; j >= 1 && u->f > G[j]->f; j--)
        {
            G[j + 1] = G[j];
        }

        G[j + 1] = u;
    }
}