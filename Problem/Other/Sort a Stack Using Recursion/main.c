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
void Sort(Stack S);
int Deep(Stack S);
int Max_Num(Stack S, int deep);
int Times(Stack S,  int deep, int max);
void Down(Stack S, int deep, int max, int time);
int max(int a, int b);

int main()
{
    int n = 0;
    scanf("%d", &n);

    Stack S = New_Stack(n);
    for (int i = 1; i <= n; i++)
    {
        int a = 0;
        scanf("%d", &a);

        Push(S, a);
    }

    Sort(S);

    for (int i = 1; i <= n; i++)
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

void Sort(Stack S)
{
    int deep = Deep(S);
    while (deep > 0)
    {
        int max = Max_Num(S, deep);
        int time = Times(S, deep, max);
        Down(S, deep, max, time);

        deep -= time;
    }
}

int Deep(Stack S)
{
    if (Is_Empty(S) == true)
    {
        return 0;
    }
    else
    {
        int ans = Pop(S);
        int deep = Deep(S) + 1;
        Push(S, ans);

        return deep;
    }
}

int Max_Num(Stack S, int deep)
{
    if (deep == 0)
    {
        return 0;
    }
    else
    {
        int ans = Pop(S);
        int max_n = max(ans, Max_Num(S, deep - 1));
        Push(S, ans);

        return max_n;
    }
}

int Times(Stack S,  int deep, int max)
{
    if (deep == 0)
    {
        return 0;
    }
    else
    {
        int ans = Pop(S);
        int rest_time = Times(S, deep - 1, max);
        int times = rest_time + (ans == max? 1: 0);
        Push(S, ans);

        return times;
    }
}

void Down(Stack S, int deep, int max, int time)
{
    if (deep == 0)
    {
        for (int i = 0; i < time; i++)
        {
            Push(S, max);
        }
    }
    else
    {
        int ans = Pop(S);
        Down(S, deep - 1, max, time);

        if (ans != max)
        {
            Push(S, ans);
        }
    }
}

int max(int a, int b)
{
    return a > b? a: b;
}