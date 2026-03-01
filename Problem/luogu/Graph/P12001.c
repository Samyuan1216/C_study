#include <stdio.h>
#include <stdlib.h>

typedef struct _Node *Node;
typedef Node PtrToNode;
typedef Node *Graph;

typedef struct _Element *Element;
typedef Element PtrToElement;

typedef enum
{
    White, Gray, Black
} Color;

struct _Node
{
    int u;
    int a;
    int d;
    Color color;
    PtrToElement next;
    PtrToNode parent;
};

struct _Element
{
    int v;
    PtrToElement next;
};

void DFS(Graph G, int n);
void DFS_visit(Graph G, Node u, int time);
Element Prime(int maxa);

int main()
{
    int n = 0, q = 0;
    scanf("%d %d", &n, &q);

    Graph G = (Graph)malloc((n + 1) * sizeof(Node));
    int maxa = 0;
    for (int i = 1; i <= n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct _Node));
        G[i]->u = i;
        G[i]->next = NULL;

        scanf("%d", &G[i]->a);

        if (G[i]->a > maxa)
        {
            maxa = G[i]->a;
        }
    }

    for (int i = 1; i <= n - 1; i++)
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

    DFS(G, n);

    Element prime = Prime(maxa);

    for (int i = 1; i <= q; i++)
    {
        int a = 0, b = 0;
        scanf("%d %d", &a, &b);

        int *num = (int*)malloc((maxa + 1) * sizeof(int));
        for (int i = 0; i <= maxa; i++)
        {
            num[i] = 0;
        }

        int cnt = 0;
        Node x = G[a], y = G[b];
        while (x != y)
        {
            if (x->d >= y->d)
            {
                if (prime[x->a].v == 1 && num[x->a] == 0)
                {
                    cnt++;
                    num[x->a] = 1;
                }
                else if (prime[x->a].v == 0 && num[x->a] == 0)
                {
                    for (Element t = prime[x->a].next; t != NULL; t = t->next)
                    {
                        if (num[t->v] == 0)
                        {
                            cnt++;
                            num[t->v] = 1;
                        }
                    }

                    num[x->a] = 1;
                }

                x = x->parent;
            }
            else
            {
                if (prime[y->a].v == 1 && num[y->a] == 0)
                {
                    cnt++;
                    num[y->a] = 1;
                }
                else if (prime[y->a].v == 0 && num[y->a] == 0)
                {
                    for (Element t = prime[y->a].next; t != NULL; t = t->next)
                    {
                        if (num[t->v] == 0)
                        {
                            cnt++;
                            num[t->v] = 1;
                        }
                    }

                    num[y->a] = 1;
                }

                y = y->parent;
            }
        }

        if (prime[x->a].v == 1 && num[x->a] == 0)
        {
            cnt++;
            num[x->a] = 1;
        }
        else if (prime[x->a].v == 0 && num[x->a] == 0)
        {
            for (Element t = prime[x->a].next; t != NULL; t = t->next)
            {
                if (num[t->v] == 0)
                {
                    cnt++;
                    num[t->v] = 1;
                }
            }

            num[x->a] = 1;
        }

        printf("%d\n", cnt);

        free(num);
    }

    return 0;
}

void DFS(Graph G, int n)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->color = White;
        G[i]->d = 0;
        G[i]->parent = NULL;
    }

    int time = 0;
    DFS_visit(G, G[1], time);
}

void DFS_visit(Graph G, Node u, int time)
{
    time++;
    u->d = time;
    u->color = Gray;

    for (Element v = u->next; v != NULL; v = v->next)
    {
        if (G[v->v]->color == White)
        {
            G[v->v]->parent = u;
            DFS_visit(G, G[v->v], time);
        }
    }

    u->color = Black;
}

Element Prime(int maxa)
{
    Element prime = (Element)malloc((maxa + 1) * sizeof(struct _Element));
    for (int i = 0; i <= maxa; i++)
    {
        prime[i].v = 1;
        prime[i].next = NULL;
    }

    prime[0].v = prime[1].v = 0;
    for (int i = 2; i <= maxa; i++)
    {
        if (prime[i].v == 1)
        {
            for (int j = 2 * i; j <= maxa; j += i)
            {
                prime[j].v = 0;

                Element t = (Element)malloc(sizeof(struct _Element));
                t->v = i;
                t->next = prime[j].next;
                prime[j].next = t;
            }
        }
    }

    return prime;
}