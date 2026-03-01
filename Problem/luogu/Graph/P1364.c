#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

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
    int v;
    int people;
    int d;
    Color color;
    PtrToNode parent;
    PtrToElement next;
};
typedef struct Data *Node;

struct Array
{
    int *s;
    int head;
    int tail;
    int length;
};
typedef struct Array *Queue;

Queue New_Queue(int n);
void Enqueue(Queue Q, int x);
int Dequeue(Queue Q);
void BFS(Node *G, int n, Node s);

int main()
{
    int n = 0;
    scanf("%d", &n);

    Node *G = (Node*)malloc((n + 1) * sizeof(Node));
    for (int i = 1; i <= n; i++)
    {
        G[i] = (Node)malloc(sizeof(struct Data));
        G[i]->v = i;
        G[i]->next = NULL;
    }

    for (int i = 1; i <= n; i++)
    {
        int p = 0, a = 0, b = 0;
        scanf("%d %d %d", &p, &a, &b);

        G[i]->people = p;

        if (a != 0)
        {
            Element t1 = (Element)malloc(sizeof(struct Value));
            t1->v = a;
            t1->next = G[i]->next;
            G[i]->next = t1;

            Element t3 = (Element)malloc(sizeof(struct Value));
            t3->v = i;
            t3->next = G[a]->next;
            G[a]->next = t3;
        }

        if (b != 0)
        {
            Element t2 = (Element)malloc(sizeof(struct Value));
            t2->v = b;
            t2->next = G[i]->next;
            G[i]->next = t2;

            Element t4 = (Element)malloc(sizeof(struct Value));
            t4->v = i;
            t4->next = G[b]->next;
            G[b]->next = t4;
        }
    }

    int min = INT_MAX;
    for (int i = 1; i <= n; i++)
    {
        BFS(G, n, G[i]);

        int sum = 0;
        for (int j = 1; j <= n; j++)
        {
            sum += abs(G[i]->d - G[j]->d) * G[j]->people;
        }

        if (sum < min)
        {
            min = sum;
        }
    }

    printf("%d\n", min);

    return 0;
}

Queue New_Queue(int n)
{
    Queue Q = (Queue)malloc(sizeof(struct Array));
    Q->length = n;
    Q->head = 0;
    Q->tail = 0;
    Q->s = (int*)malloc(Q->length * sizeof(int));

    return Q;
}

void Enqueue(Queue Q, int x)
{
    Q->s[Q->tail] = x;
    Q->tail++;

    if (Q->tail == Q->length)
    {
        Q->tail = 0;
    }
}

int Dequeue(Queue Q)
{
    int t = Q->s[Q->head];
    Q->head++;

    if (Q->head == Q->length)
    {
        Q->head = 0;
    }

    return t;
}

void BFS(Node *G, int n, Node s)
{
    for (int i = 1; i <= n; i++)
    {
        G[i]->color = White;
        G[i]->d = 0;
    }

    s->color = Gray;
    
    Queue Q = New_Queue(n);
    Enqueue(Q, s->v);

    while (Q->head != Q->tail)
    {
        int t = Dequeue(Q);
        Node u = G[t];
        for (Element v = u->next; v != NULL; v = v->next)
        {
            if (G[v->v]->color == White)
            {
                G[v->v]->color = Gray;
                G[v->v]->d = u->d + 1;
                G[v->v]->parent = u;
                Enqueue(Q, v->v);
            }
        }

        u->color = Black;
    }
}