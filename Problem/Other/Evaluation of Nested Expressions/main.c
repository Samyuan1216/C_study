#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _Array *Array;
struct _Array
{
    int A[20];
    int length;
};

int Calculator(char Str[], int *where);
void Put(Array number, Array op, int cur, char c);
int Calculate(Array number, Array op);
Array New_Array();
int Get(Array A);
void Add(Array A, int x);

int main()
{
    char Str[100] = {};
    scanf("%s", Str);

    int *where = (int*)malloc(sizeof(int));
    *where = 0;

    int sum = Calculator(Str, where);
    printf("%d\n", sum);

    return 0;
}

int Calculator(char Str[], int *where)
{
    Array number = New_Array();
    Array op = New_Array();

    int cur = 0;

    while (*where < strlen(Str) && Str[*where] != ')')
    {
        if (Str[*where] >= '0' && Str[*where] <= '9')
        {
            cur = cur * 10 + (Str[*where] - '0');
        }
        else if (Str[*where] != '(')
        {
            Put(number, op, cur, Str[*where]);
            cur = 0;
        }
        else
        {
            (*where)++;
            cur = Calculator(Str, where);
        }

        (*where)++;
    }

    Put(number, op, cur, '+');

    return Calculate(number, op);
}

void Put(Array number, Array op, int cur, char c)
{
    if (number->length == 0 || op->A[op->length - 1] == '+' || op->A[op->length - 1] == '-')
    {
        Add(number, cur);
        Add(op, c);
    }
    else
    {
        int num = Get(number);
        char o = Get(op);

        if (o == '*')
        {
            cur = num * cur;
        }
        else
        {
            cur = num / cur;
        }

        Add(number, cur);
        Add(op, c);
    }
}

int Calculate(Array number, Array op)
{
    int sum = number->A[0];
    for (int i = 1; i < number->length; i++)
    {
        sum += op->A[i - 1] == '+'? number->A[i]: -number->A[i];
    }

    return sum;
}

Array New_Array()
{
    Array A = (Array)malloc(sizeof(struct _Array));
    A->length = 0;

    return A;
}

int Get(Array A)
{
    A->length--;
    
    return A->A[A->length];
}

void Add(Array A, int x)
{
    A->A[A->length] = x;
    A->length++;
}

// 36-(4*(3+2*(1-6))+5)+17