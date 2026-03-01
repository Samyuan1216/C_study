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
    int index;
    int status;
    Color color;
    PtrToElement next;
};

struct _Element
{
    int v;
    PtrToElement next;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void Strongly_Connected_Component(Graph G, int n);
void DFS(Graph G, int n);
void DFS_Visit(Graph G, int *time, int n, Node u);
Graph New_Graph_T(Graph G, int n);
void DFS_T(Graph G_T, int n);
void DFS_Visit_T(Graph G_T, int n, Node u, int index);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    Strongly_Connected_Component(G, n);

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

void Strongly_Connected_Component(Graph G, int n)
{
    DFS(G, n);

    Graph G_T = New_Graph_T(G, n);

    DFS_T(G_T, n);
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

Graph New_Graph_T(Graph G, int n)
{
    Graph G_T = (Graph)malloc((n + 1) * sizeof(Node));

    for (int i = 1; i <= n; i++)
    {
        G_T[i] = (Node)malloc(sizeof(struct _Node));
        G_T[i]->u = i;
        G_T[i]->next = NULL;
        G_T[i]->f = G[i]->f;
        G_T[i]->index = -1;
        G_T[i]->status = 0;
    }

    for (int i = 1; i <= n; i++)
    {
        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            Element t = (Element)malloc(sizeof(struct _Element));
            t->v = i;
            t->next = G_T[v->v]->next;
            G_T[v->v]->next = t;
        }
    }

    for (int i = 2; i <= n; i++)
    {
        int j = i - 1;
        Node t = G_T[i];
        for (j; j >= 1 && t->f > G_T[j]->f; j--)
        {
            G_T[j + 1] = G_T[j];
        }

        G_T[j + 1] = t;
    }

    return G_T;
}

void DFS_T(Graph G_T, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G_T[i]->color = White;
    }

    int index = 0;
    for (int i = 1; i <= n; i++)
    {
        if (G_T[i]->color == White)
        {
            DFS_Visit_T(G_T, n, G_T[i], index);
            index++;
        }
    }

    for (int i = 2; i <= n; i++)
    {
        int j = i - 1;
        Node t = G_T[i];
        for (j; j >= 1 && t->u < G_T[j]->u; j--)
        {
            G_T[j + 1] = G_T[j];
        }

        G_T[j + 1] = t;
    }

    printf("%d\n", index);
    for (int i = 0; i < index; i++)
    {
        int x = 0;
        for (int j = 1; j <= n; j++)
        {
            if (G_T[j]->status == 0)
            {
                x = G_T[j]->index;
                break;
            }
        }

        int t = 0;
        for (int j = 1; j <= n; j++)
        {
            if (G_T[j]->index == x)
            {
                if (t != 0)
                {
                    printf(" ");
                }

                printf("%d", G_T[j]->u);
                G_T[j]->status = 1;
                t++;
            }
        }

        printf("\n");
    }
}

void DFS_Visit_T(Graph G_T, int n, Node u, int index)
{
    u->color = Gray;
    u->index = index;

    for (Element v = u->next; v != NULL; v = v->next)
    {
        int i = 1;
        while (G_T[i]->u != v->v)
        {
            i++;
        }

        if (G_T[i]->color == White)
        {
            DFS_Visit_T(G_T, n, G_T[i], index);
        }
    }

    u->color = Black;
}