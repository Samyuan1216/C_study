#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct Data *PtrToNode;
struct Data
{
    int x;
    int dist;
    PtrToNode next;
};
typedef PtrToNode Node;
typedef Node *Graph;

Graph init(int n);
void AddEdge(Graph G, int u, int v, int dist);
Graph Build_Graph();

int main()
{
    Graph G = Build_Graph();

    return 0;
}

Graph init(int n)
{
    Graph G = (Graph)malloc(n * sizeof(Node));
    for (int i = 0; i < n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct Data));
        G[i]->x = i;
        G[i]->dist = INT_MAX;
        G[i]->next = NULL;
    }

    return G;
}

void AddEdge(Graph G, int u, int v, int dist)
{
    Node n = (Node)malloc(sizeof(struct Data));
    n->x = v;
    n->dist = dist;
    n->next = NULL;

    Node t = G[u]->next;
    n->next = t;
    G[u]->next = n;
}

Graph Build_Graph()
{
    int m = 0;
    scanf("%d", &m);

    Graph G = init(m);

    for (int i = 0; i < m; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);
        AddEdge(G, a, b, 1);
    }

    return G;
}