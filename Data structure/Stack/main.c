#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct data
{
    int A[100];
    int top;
};
typedef struct data *Stack;

void print_stack(Stack S);
bool IsEmpty(Stack S);
void push(Stack S, int x);
int pop(Stack S);

int main()
{
    Stack S = (Stack)malloc(sizeof(struct data));

    S->top = 0;

    push(S, 1);
    push(S, 5);
    push(S, 3);

    printf("%d\n", pop(S));
    printf("%d\n", pop(S));

    return 0;
}

bool IsEmpty(Stack S)
{
    bool i = false;

    if (S->top == 0)
    {
        i = true;
    }

    return i;
}

void push(Stack S, int x)
{
    S->A[S->top] = x;
    S->top++;
}

int pop(Stack S)
{
    int x = 0;

    if (IsEmpty(S) == true)
    {
        printf("Stack is empty.\n");

        exit(1);
    }
    else
    {
        S->top--;
        x = S->A[S->top];
    }

    return x;
}