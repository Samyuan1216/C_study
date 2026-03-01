#include <stdio.h>
#include <stdlib.h>

struct data
{
    int A[100];
    int head;
    int tail;
    int length;
};
typedef struct data *Queue;

void Enqueue(Queue Q, int x);
int Dequeue(Queue Q);

int main()
{
    Queue Q = (Queue)malloc(sizeof(struct data));

    Q->head = 0;
    Q->tail = 0;
    Q->length = 10;

    Enqueue(Q, 1);
    Enqueue(Q, 5);
    Enqueue(Q, 3);

    printf("%d\n", Dequeue(Q));
    printf("%d\n", Dequeue(Q));
    
    return 0;
}

void Enqueue(Queue Q, int x)
{
    if (Q->tail == Q->length)
    {
        Q->tail = 0;
    }

    Q->A[Q->tail] = x;
    Q->tail++;
}

int Dequeue(Queue Q)
{
    int x = Q->A[Q->head];
    Q->head++;

    return x;
}