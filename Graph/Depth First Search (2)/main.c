#include <stdio.h>
#include <stdlib.h>

typedef struct _Node *Node;
typedef Node PtrToNode;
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
    PtrToNode parent;
};

struct _Element
{
    int v;
    PtrToElement next;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void DFS(Graph G, int n);
void DFS_Visit(Graph G, Node u, int *time);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    DFS(G, n);

    for (int i = 1; i <= n; i++)
    {
        if (G[i]->color == Black)
        {
            printf("[%d: %d/%d] ", G[i]->u, G[i]->d, G[i]->f);
        }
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

void Add_Edge(Graph G, int m)
{
    for (int i = 1; i <= m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        Element t = (Element)malloc(sizeof(struct _Element));
        t->v = b;
        t->next = G[a]->next;
        G[a]->next = t;
    }
}

void DFS(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->color = White;
        G[i]->d = 0;
        G[i]->f = 0;
        G[i]->parent = NULL;
    }

    int *time = (int*)malloc(sizeof(int));
    *time = 0;

    for (int i = 1; i <= n; i++)
    {
        if (G[i]->color == White)
        {
            DFS_Visit(G, G[i], time);
        }
    }
}

void DFS_Visit(Graph G, Node u, int *time)
{
    (*time)++;
    u->d = *time;
    u->color = Gray;

    for (Element v = u->next; v != NULL; v = v->next)
    {
        if (G[v->v]->color == White)
        {
            G[v->v]->parent = u;
            DFS_Visit(G, G[v->v], time);
        }
    }

    (*time)++;
    u->f = *time;
    u->color = Black;
}

/*
6 8
1 2
1 3
2 4
3 2
4 3
5 4
5 6
6 6
*/