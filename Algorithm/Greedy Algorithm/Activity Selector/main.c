#include <stdio.h>
#include <stdlib.h>

typedef struct Data *PtrToNode;
struct Data
{
    int start;
    int end;
    PtrToNode next;
};
typedef PtrToNode Node;
typedef Node *Head;

void Recursive_Activity_Selector(int s[], int f[], int k, int n, Head H);
void Greedy_Activity_Selector(int s[], int f[], int n, Head H);
Head New_Head();
void Insert_Node(Head H, int s, int e);

int main()
{
    Head H = New_Head();
    int s[12] = {0, 1, 3, 0, 5, 3, 5, 6, 8, 8, 2, 12};
    int f[12] = {0, 4, 5, 6, 7, 9, 9, 10, 11, 12,14, 16};

    //Recursive_Activity_Selector(s, f, 0, 11, H);
    Greedy_Activity_Selector(s, f, 11, H);

    return 0;
}

void Recursive_Activity_Selector(int s[], int f[], int k, int n, Head H)
{
    int m = k + 1;

    while (m <= n && s[m] < f[k])
    {
        m++;
    }

    if (m <= n)
    {
        Insert_Node(H, s[m], f[m]);
        Recursive_Activity_Selector(s, f, m, n, H);
    }
}

void Greedy_Activity_Selector(int s[], int f[], int n, Head H)
{
    Insert_Node(H, s[1], f[1]);

    int k = 1;
    for (int m = 2; m <= n; m++)
    {
        if (s[m] >= f[k])
        {
            Insert_Node(H, s[m], f[m]);
            k = m;
        }
    }
}

Head New_Head()
{
    Node N = (Node)malloc(sizeof(struct Data));
    N->start = -1;
    N->end = -1;
    N->next = NULL;

    Head H = (Head)malloc(sizeof(Node));
    H = &N;

    return H;
}

void Insert_Node(Head H, int s, int e)
{
    Node N = (Node)malloc(sizeof(struct Data));
    N->start = s;
    N->end = e;
    N->next = NULL;

    Node x = *H, y = NULL;
    while (x != NULL)
    {
        y = x;
        x = x->next;
    }

        y->next = N;
}