#include <stdio.h>
#include <stdlib.h>

typedef struct _Node *Node;
typedef Node PtrToNode;

typedef struct _Queue *Queue;

enum ColorType
{
    White, Gray, Black
};
typedef enum ColorType Color;

struct _Node
{
    int i;
    int j;
    int step;
    char c;
    Color color;
    PtrToNode parent;
};

struct _Queue
{
    Node *A;
    int length;
    int head;
    int tail;
};

void BFS(Node **G, Node s, int D[4][2], Queue Q, int n);
Queue New_Queue(int n);
void Enqueue(Queue Q, Node t);
Node Dequeue(Queue Q);

int main()
{
    int n = 0, m = 0;
    scanf("%d %d", &n, &m);

    Node **G = (Node**)malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++)
    {
        G[i] = (Node*)malloc(n * sizeof(Node));
        for (int j = 0; j < n; j++)
        {
            G[i][j] = (Node)malloc(sizeof(struct _Node));
            G[i][j]->c = '0';
            G[i][j]->i = i;
            G[i][j]->j = j;
            G[i][j]->step = 0;
            G[i][j]->color = White;
            G[i][j]->parent = NULL;
        }
    }

    for (int i = 0; i < n; i++)
    {
        char *str = (char*)malloc((n + 1) * sizeof(char));
        scanf("%s", str);

        for (int j = 0; j < n; j++)
        {
            G[i][j]->c = str[j];
        }

        free(str);
    }

    int **s = (int**)malloc(m * sizeof(int*));
    for (int i = 0; i < m; i++)
    {
        s[i] = (int*)malloc(2 * sizeof(int));
        scanf("%d %d", &s[i][0], &s[i][1]);
    }

    int D[4][2] = {{0, 1}, {0, -1}, {-1, 0}, {1, 0}};

    Queue Q = New_Queue(n);
    for (int i = 0; i < m; i++)
    {
        BFS(G, G[s[i][0] - 1][s[i][1] - 1], D, Q, n);
    }

    for (int i = 0; i < m; i++)
    {
        printf("%d\n", G[s[i][0] - 1][s[i][1] - 1]->parent->step);
    }

    return 0;
}

void BFS(Node **G, Node s, int D[4][2], Queue Q, int n)
{
    if (s->parent != NULL)
    {
        return;
    }

    s->color = Gray;
    s->step++;
    
    Enqueue(Q, s);

    while (Q->head != Q->tail)
    {
        Node u = Dequeue(Q);
        u->parent = s;

        for (int i = 0; i < 4; i++)
        {
            if ((u->i + D[i][0] >= 0 && u->i + D[i][0] < n && u->j + D[i][1] >= 0 && u->j + D[i][1] < n) && G[u->i + D[i][0]][u->j + D[i][1]]->color == White && G[u->i + D[i][0]][u->j + D[i][1]]->c != u->c)
            {
                Node v = G[u->i + D[i][0]][u->j + D[i][1]];
                v->color = Gray;
                s->step++;
                Enqueue(Q, v);
            }
        }

        u->color = Black;
    }
}

Queue New_Queue(int n)
{
    Queue Q = (Queue)malloc(sizeof(struct _Queue));
    Q->head = 0;
    Q->tail = 0;
    Q->length = n * n;

    Q->A = (Node*)malloc((n * n) * sizeof(Node));

    return Q;
}

void Enqueue(Queue Q, Node t)
{
    Q->A[Q->tail] = t;
    Q->tail++;

    if (Q->tail == Q->length)
    {
        Q->tail = 0;
    }
}

Node Dequeue(Queue Q)
{
    Node t = Q->A[Q->head];
    Q->head++;

    if (Q->head == Q->length)
    {
        Q->head = 0;
    }

    return t;
}