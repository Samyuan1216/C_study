/*
 * @lc app=leetcode.cn id=42 lang=c
 *
 * [42] 接雨水
 */

// @lc code=start
struct Data
{
    int *A;
    int top;
};
typedef struct Data *Stack;

int trap(int* height, int heightSize);
Stack New_Stack(int heightSize);
void push(Stack S, int x);
int pop(Stack S);

int trap(int* height, int heightSize)
{
    Stack S = New_Stack(heightSize);
    int sum = 0;

    for (int i = 0; i < heightSize; i++)
    {
        if (S->top == -1 || height[i] <= S->A[S->top])
        {
            push(S, height[i]);
        }
        else if (S->A[0] == 0)
        {
            while (S->top >= 0)
            {
                pop(S);
            }

            push(S, height[i]);
        }
        else if (height[i] >= S->A[0])
        {
            while (S->top > 0)
            {
                int t = pop(S);
                sum += S->A[0] - t;
            }

            pop(S);
            push(S, height[i]);
        }
        else
        {
            int j = 0;
            while (height[i] > S->A[S->top])
            {
                int t = pop(S);
                sum += height[i] - t;
                j++;
            }

            while (j >= 0)
            {
                push(S, height[i]);
                j--;
            }
        }
    }

    return sum;
}

Stack New_Stack(int heightSize)
{
    Stack S = (Stack)malloc(sizeof(struct Data));
    S->A = (int*)malloc(heightSize * sizeof(int));
    S->top = -1;

    return S;
}

void push(Stack S, int x)
{
    S->top++;
    S->A[S->top] = x;
}

int pop(Stack S)
{
    int x = S->A[S->top];
    S->top--;

    return x;
}
// @lc code=end

