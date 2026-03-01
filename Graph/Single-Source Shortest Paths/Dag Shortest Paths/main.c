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
    int w;
    int d;
    int f;
    Color color;
    PtrToElement next;
    PtrToNode parent;
};

struct _Element
{
    int v;
    int w;
    PtrToElement next;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
void Dag_Shortest_Paths(Graph G, Node s, int n);
void Topological_Sort(Graph G, int n);
void DFS(Graph G, int n);
void Dfs_visit(Graph G, Node u, int *time);
void Initialize_Single_Source(Graph G, Node s, int n);
void Relax(Node u, Node v, int w);
void Print_Path(Graph G, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    Node s = G[1];
     Dag_Shortest_Paths(G, s, n);

    Print_Path(G, n);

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
        int a = 0, b = 0, w = 0;
        scanf("%d %d %d", &a, &b, &w);

        Element t = (Element)malloc(sizeof(struct _Element));
        t->v = b;
        t->w = w;
        t->next = G[a]->next;
        G[a]->next = t;
    }
}

void Dag_Shortest_Paths(Graph G, Node s, int n)
{
    Topological_Sort(G, n);

    Initialize_Single_Source(G, s, n);

    for (int i = 1; i <= n; i++)
    {
        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            int j = 1;
            while (G[j]->u != v->v)
            {
                j++;
            }

            Relax(G[i], G[j], v->w);
        }
    }
}

void Topological_Sort(Graph G, int n)
{
    DFS(G, n);

    for (int i = 2; i <= n; i++)
    {
        Node t = G[i];
        int j = i - 1;
        for (j; j >= 1 && t->f > G[j]->f; j--)
        {
            G[j + 1] = G[j];
        }

        G[j + 1] = t;
    }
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
            Dfs_visit(G, G[i], time);
        }
    }
}

void Dfs_visit(Graph G, Node u, int *time)
{
    (*time)++;
    u->d = *time;
    u->color = Gray;

    for (Element v = u->next; v != NULL; v = v->next)
    {
        if (G[v->v]->color == White)
        {
            Dfs_visit(G, G[v->v], time);
        }
    }

    (*time)++;
    u->f = *time;
    u->color = Black;
}

void Initialize_Single_Source(Graph G, Node s, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->w = 10000;
        G[i]->parent = NULL;
    }

    s->w = 0;
}

void Relax(Node u, Node v, int w)
{
    if (v->w > u->w + w)
    {
        v->w = u->w + w;
        v->parent = u;
    }
}

void Print_Path(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        Node u = G[i];
        while (u != NULL)
        {
            printf("[%d: %d] ", u->u, u->w);
            
            u = u->parent;
        }

        printf("\n");
    }
}

/*
6 10
1 2 2
1 3 6
2 3 7
2 4 4
2 5 2
3 4 -1
3 5 1
4 5 -2
6 1 5
6 2 3
*/