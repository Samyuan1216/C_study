#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct _Stack *Stack;
struct _Stack
{
    int *A;
    int length;
    int top;
};

Stack New_Stack(int n);
bool Is_Empty(Stack S);
int Pop(Stack S);
void Push(Stack S, int x);
void Reverse(Stack S);
int Bottom_Out(Stack S);

int main()
{
    Stack S = New_Stack(5);
    for (int i = 1; i <= 5; i++)
    {
        Push(S, i);
    }

    Reverse(S);

    for (int i = 1; i <= 5; i++)
    {
        printf("%d\n", Pop(S));
    }

    return 0;
}

Stack New_Stack(int n)
{
    Stack S = (Stack)malloc(sizeof(struct _Stack));
    S->length = n;
    S->top = -1;
    S->A = (int*)malloc(S->length * sizeof(int));

    return S;
}

bool Is_Empty(Stack S)
{
    return S->top == -1? true: false;
}

int Pop(Stack S)
{
    int t = S->A[S->top];
    S->top--;

    return t;
}

void Push(Stack S, int x)
{
    S->top++;
    S->A[S->top] = x;
}

void Reverse(Stack S)
{
    if (Is_Empty(S) == true)
    {
        return;
    }
    else
    {
        int ans = Bottom_Out(S);
        Reverse(S);
        Push(S, ans);
    }
}

int Bottom_Out(Stack S)
{
    int ans = Pop(S);

    if (Is_Empty(S) == true)
    {
        return ans;
    }
    else
    {
        int next = Bottom_Out(S);
        Push(S, ans);

        return next;
    }
}