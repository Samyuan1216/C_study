#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct _Node *Node;
typedef Node PtrToNode;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

typedef struct _Heap *Heap;

struct _Node
{
    int u;
    int h;
    int d;
    PtrToElement next;
    PtrToNode parent;
};

struct _Element
{
    int v;
    int w;
    PtrToElement next;
};

struct _Heap
{
    Node *A;
    int length;
    int heap_size;
};

Graph New_Graph(int n);
void Add_Edge(Graph G, int m);
int **Johnson(Graph G, int n);
bool Bellman_Ford(Graph G, Node s, int n);
void Dijkstra(Graph G, Node s, int n);
void Initialize_Single_Source(Graph G, Node s, int n);
void Relax(Node u, Node v, int w);
Heap New_Heap(Graph G, int n);
void Build_Min_Heap(Heap H);
void Min_Heapify(Heap H, int i);
Node Heap_Extract_Min(Heap H);
void Heap_Decrease_Key(Heap H, Node uv, int k);
int Left(int i);
int Right(int i);
int Parent(int i);
void Print(int **D, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Graph G = New_Graph(n);
    Add_Edge(G, m);

    int **D = Johnson(G, n);
    Print(D, n);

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

int **Johnson(Graph G, int n)
{
    G[0] = (Node)malloc(sizeof(struct _Node));
    G[0]->u = 0;
    G[0]->next = NULL;

    for (int i = 1; i <= n; i++)
    {
        Element t = (Element)malloc(sizeof(struct _Element));
        t->v = i;
        t->w = 0;
        t->next = G[0]->next;
        G[0]->next = t;
    }

    if (Bellman_Ford(G, G[0], n) == false)
    {
        printf("The input graph contains a negative-weight cycle.\n");
        exit(0);
    }
    else
    {
        for (int i = 0; i <= n; i++)
        {
            G[i]->h = G[i]->d;
        }

        for (int i = 0; i <= n; i++)
        {
            for (Element v = G[i]->next; v != NULL; v = v->next)
            {
                v->w = v->w + G[i]->h - G[v->v]->h;
            }
        }

        int **D = (int**)malloc((n + 1) * sizeof(int*));
        for (int i = 1; i <= n; i++)
        {
            D[i] = (int*)malloc((n + 1) * sizeof(int));
            for (int j = 1; j <= n; j++)
            {
                if (i == j)
                {
                    D[i][j] = 0;
                }
                else
                {
                    D[i][j] = 10000;
                }
            }
        }

        for (int i = 1; i <= n; i++)
        {
            Dijkstra(G, G[i], n);

            for (int j = 1; j <= n; j++)
            {
                D[i][j] = G[j]->d + G[j]->h - G[i]->h;
            }
        }

        return D;
    }
}

bool Bellman_Ford(Graph G, Node s, int n)
{
    Initialize_Single_Source(G, s, n);

    for (int i = 0; i <= n - 1; i++)
    {
        for (int j = 0; j <= n; j++)
        {
            for (Element v = G[j]->next; v != NULL; v = v->next)
            {
                Relax(G[j], G[v->v], v->w);
            }
        }
    }

    for (int i = 0; i <= n; i++)
    {
        for (Element v = G[i]->next; v != NULL; v = v->next)
        {
            if (G[v->v]->d > G[i]->d + v->w)
            {
                return false;
            }
        }
    }

    return true;
}

void Dijkstra(Graph G, Node s, int n)
{
    Initialize_Single_Source(G, s, n);

    Heap H = New_Heap(G, n);
    while (H->heap_size >= 0)
    {
        Node u = Heap_Extract_Min(H);
        for (Element v = u->next; v != NULL; v = v->next)
        {
            int t = G[v->v]->d;
            Relax(u, G[v->v], v->w);

            if (G[v->v]->d != t)
            {
                Heap_Decrease_Key(H, G[v->v], G[v->v]->d);
            }
        }
    }
}

void Initialize_Single_Source(Graph G, Node s, int n)
{
    for (int i = 0; i <= n; i++)
    {
        G[i]->d = 10000;
        G[i]->parent = NULL;
    }

    s->d = 0;
}

void Relax(Node u, Node v, int w)
{
    if (v->d > u->d + w)
    {
        v->d = u->d + w;
        v->parent = u;
    }
}

Heap New_Heap(Graph G, int n)
{
    Heap H = (Heap)malloc(sizeof(struct _Heap));
    H->length = n;

    H->A = (Node*)malloc(H->length * sizeof(Node));
    for (int i = 0; i < H->length; i++)
    {
        H->A[i] = G[i + 1];
    }

    Build_Min_Heap(H);

    return H;
}

void Build_Min_Heap(Heap H)
{
    H->heap_size = H->length - 1;

    for (int i = (H->heap_size - 1) / 2; i >= 0; i--)
    {
        Min_Heapify(H, i);
    }
}

void Min_Heapify(Heap H, int i)
{
    int l = Left(i), r = Right(i), min = 0;

    if (l <= H->heap_size && H->A[l]->d < H->A[i]->d)
    {
        min = l;
    }
    else
    {
        min = i;
    }

    if (r <= H->heap_size && H->A[r]->d < H->A[min]->d)
    {
        min = r;
    }

    if (min != i)
    {
        Node temp = H->A[min];
        H->A[min] = H->A[i];
        H->A[i] = temp;

        Min_Heapify(H, min);
    }
}

Node Heap_Extract_Min(Heap H)
{
    Node t = H->A[0];
    H->A[0] = H->A[H->heap_size];
    H->heap_size--;

    Min_Heapify(H, 0);

    return t;
}

void Heap_Decrease_Key(Heap H, Node uv, int k)
{
    int i = 0;
    for (i; i <= H->heap_size; i++)
    {
        if (H->A[i] == uv)
        {
            break;
        }
    }

    for (i; i > 0 && H->A[i]->d < H->A[Parent(i)]->d; i = Parent(i))
    {
        Node temp = H->A[Parent(i)];
        H->A[Parent(i)] = H->A[i];
        H->A[i] = temp;
    }
}

int Left(int i)
{
    return i * 2 + 1;
}

int Right(int i)
{
    return (i + 1) * 2;
}

int Parent(int i)
{
    return (i - 1) / 2;
}

void Print(int **D, int n)
{
    for (int i = 1; i <= n; i++)
    {
        printf("[ ");

        for (int j = 1; j <= n; j++)
        {
            printf("%d ", D[i][j]);
        }

        printf("]\n");
    }
}

/*
5 9
1 2 3
1 3 8
1 5 -4
2 4 1
2 5 7
3 2 4
4 1 2
4 3 -5
5 4 6
*/