#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct _Node *Node;
typedef Node PtrToNode;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

struct _Node
{
    int u;
    int d;
    PtrToNode parent;
    PtrToElement next;
};

struct _Element
{
    int v;
    int w;
    PtrToElement next;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
bool Bellman_Ford(Graph G, Node s, int n);
void Initialize_Single_Source(Graph G, Node s, int n);
void Relax(Graph G, Node u, Node v, int w);
void Print_Paths(Graph G, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    bool status = Bellman_Ford(G, G[1], n);

    if (status == true)
    {
        Print_Paths(G, n);
    }
    else
    {
        printf("NO!\n");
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
        int a = 0, b = 0, w = 0;
        scanf("%d %d %d", &a, &b, &w);

        Element t = (Element)malloc(sizeof(struct _Element));
        t->v = b;
        t->w = w;
        t->next = G[a]->next;
        G[a]->next = t;
    }
}

bool Bellman_Ford(Graph G, Node s, int n)
{
    Initialize_Single_Source(G, s, n);

    for (int i = 1; i <= n - 1; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            Node u = G[j];
            for (Element v = u->next; v != NULL; v = v->next)
            {
                Relax(G, u, G[v->v], v->w);
            }
        }
    }

    for (int i = 1; i <= n; i++)
    {
        Node u = G[i];
        for (Element v = u->next; v != NULL; v = v->next)
        {
            if (G[v->v]->d > u->d + v->w)
            {
                return false;
            }
        }
    }

    return true;
}

void Initialize_Single_Source(Graph G, Node s, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->d = 10000;
        G[i]->parent = NULL;
    }

    s->d = 0;
}

void Relax(Graph G, Node u, Node v, int w)
{
    if (v->d > u->d + w)
    {
        v->d = u->d + w;
        v->parent = u;
    }
}

void Print_Paths(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        Node u = G[i];
        while (u != NULL)
        {
            printf("[%d: %d] ", u->u, u->d);

            u = u->parent;
        }

        printf("\n");
    }
}

/*
8 11
1 2 3
1 3 5
1 4 2
2 5 -4
3 6 6
4 7 3
5 8 4
6 3 -3
6 8 8 
7 4 -6
7 8 7
*/

/*
5 10
1 2 6
1 3 7
2 3 8
2 4 5
2 5 -4
3 4 -3
3 5 9
4 2 -2
5 4 7
5 1 2
*/