#include <stdio.h>
#include <stdlib.h>

enum ColorType
{
    White, Gray, Black
};
typedef enum ColorType Color;

typedef struct Value *PtrToElement;
struct Value
{
    int v;
    PtrToElement next;
};
typedef PtrToElement Element;

typedef struct Data *PtrToNode;
struct Data
{
    int d;
    int f;
    Color color;
    PtrToElement next;
};
typedef PtrToNode Node;

void DFS(Node *G, int n);
void DFS_visit(Node *G, int n, Node u, int *time);
void Topological_Sort(Node *G, int n);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Node *G = (Node*)malloc((n + 1) * sizeof(Node));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (Node)malloc((n + 1) * sizeof(struct Data));
        G[i]->next = NULL;
    }

    for (int i = 0; i < m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        Element t1 = (Element)malloc(sizeof(struct Value));
        t1->v = b;
        t1->next = G[a]->next;
        G[a]->next = t1;
    }

    Topological_Sort(G, n);

    for (int i = 1; i <= n; i++)
    {
        printf("%d ", G[i]->f);
    }

    return 0;
}

void DFS(Node *G, int n)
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
            DFS_visit(G, n, G[i], time);
        }
    }
}

void DFS_visit(Node *G, int n, Node u, int *time)
{
    (*time)++;
    u->d = *time;
    u->color = Gray;

    for (Element v = u->next; v != NULL; v = v->next)
    {
        if (G[v->v]->color == White)
        {
            DFS_visit(G, n, G[v->v], time);
        }
    }

    (*time)++;
    u->f = *time;
    u->color = Black;
}

void Topological_Sort(Node *G, int n)
{
    DFS(G, n);

    for (int i = 2; i <= n; i++)
    {
        Node v = G[i];
        int t = G[i]->f, j = i - 1;
        for (j; j >= 1 && v->f < G[j]->f; j--)
        {
            G[j + 1] = G[j];
        }

        G[j + 1] = v;
    }
}