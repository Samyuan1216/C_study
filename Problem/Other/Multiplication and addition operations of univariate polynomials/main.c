#include <stdio.h>
#include <stdlib.h>

//定义链表结构以及ElementType
typedef int ElementType;
typedef struct Node *PtrToNode;
struct Node
{
    ElementType zhishu;
    ElementType xishu;
    PtrToNode Next;
};
typedef PtrToNode List;

List Read(); //读入链表
List add(List L1, List L2); //将两个链表相加
List multiply(List L1, List L2); //将两个链表相乘
List delete(List L); //删除0系数项
List print(List L); //输出链表

int main()
{
    List LA = NULL, LM = NULL, L1 = NULL, L2 = NULL;
    L1 = Read();
    L2 = Read();

    LM = multiply(L1, L2);
    LA = add(L1, L2);

    if (LM != NULL)
    {
        LM = delete(LM);
    }

    if (LA != NULL)
    {
        LA = delete(LA);
    }


    print(LM);
    print(LA);

    return 0;
}

//读入链表
List Read()
{
    int N = 0;
    scanf("%d", &N);

    List L = NULL, p = NULL, Temp = NULL;

    for(int i = 0; i < N; i++)
    {
        Temp = (List)malloc(sizeof(struct Node));

        if (i == 0)
        {
            L = p = Temp;
        }
        else
        {
            p->Next = Temp;
            p = p->Next;
        }

        scanf("%d%d", &Temp->xishu, &Temp->zhishu);

        Temp->Next = NULL;
    }

    return L;
}

//将两个链表相加
List add(List L1, List L2)
{
    List L = NULL, p = NULL, T1 = NULL, T2 = NULL, Temp = NULL;
    T1 = L1;
    T2 = L2;
    
    int i = 0;
    while (T1 != NULL && T2 != NULL)
    {
        if (T1->zhishu > T2->zhishu)
        {
            Temp = (List)malloc(sizeof(struct Node));

            Temp->xishu = T1->xishu;
            Temp->zhishu = T1->zhishu;
            T1 = T1->Next;
        }
        else if(T1->zhishu < T2->zhishu)
        {
            Temp = (List)malloc(sizeof(struct Node));

            Temp->xishu = T2->xishu;
            Temp->zhishu = T2->zhishu;
            T2 = T2->Next;
        }
        else
        {
            Temp = (List)malloc(sizeof(struct Node));

            Temp->xishu = T1->xishu + T2->xishu;
            Temp->zhishu = T1->zhishu;
            T1 = T1->Next;
            T2 = T2->Next;
        }
        if (i == 0)
        {
            L = p = Temp;
        }
        else
        {
            p->Next = Temp;
            p = p->Next;
        }

        Temp->Next = NULL;
        i++;
    }

    while (T1 != NULL)
    {
        Temp = (List)malloc(sizeof(struct Node));

        Temp->xishu = T1->xishu;
        Temp->zhishu = T1->zhishu;
        T1 = T1->Next;

        if (p == NULL)
        {
            L = p = Temp;
        }
        else
        {
            p->Next = Temp;
            p = p->Next;
        }

        Temp->Next = NULL;
    }

    while (T2 != NULL)
    {
        Temp = (List)malloc(sizeof(struct Node));

        Temp->xishu = T2->xishu;
        Temp->zhishu = T2->zhishu;
        T2 = T2->Next;

        if (p == NULL)
        {
            L = p = Temp;
        }
        else
        {
            p->Next = Temp;
            p = p->Next;
        }

        Temp->Next = NULL;
        i++;
    }

    return L;
}

//将两个链表相乘
List multiply(List L1, List L2)
{
    List L = NULL, Lt = NULL, p = NULL, T1 = NULL, T2 = NULL, Temp = NULL;
    T1 = L1;
    T2 = L2;

    for (T2; T2 != NULL; T2 = T2->Next)
    {
        int i = 0;
        for (T1, i; T1 != NULL; T1 = T1->Next, i++)
        {
            Temp = (List)malloc(sizeof(struct Node));

            Temp->xishu = T1->xishu * T2->xishu;
            Temp->zhishu = T1->zhishu + T2->zhishu;

            if (i == 0)
            {
                Lt = p = Temp;
            }
            else
            {
                p->Next = Temp;
                p = p->Next;
            }
            
            Temp->Next = NULL;
        }

        L = add(L, Lt);
        T1 = L1;
    }

    return L;
}

//删除0系数项
List delete(List L)
{
    while (L->xishu == 0)
    {
        List Temp = NULL;
        Temp = L;

        L = L->Next;
        free(Temp);

        if (L == NULL)
        {
            break;
        }
    }

    List Lt = NULL;
    Lt = L;

    for (Lt; Lt != NULL; Lt = Lt->Next)
    {
        List p = NULL;
        p = Lt->Next;

        if (p == NULL)
        {
            break;
        }

        if (p->xishu == 0)
        {
            Lt->Next = p->Next;
            free(p);
        }
    }

    return L;
}

//输出链表
List print(List L)
{
    if (L == NULL)
    {
        printf("0 0");
    }

    int i = 0;
    while (L != NULL)
    {
        if (i != 0)
        {
            printf(" ");
        }
        printf("%d %d", L->xishu, L->zhishu);
        L = L->Next;
        i++;
    }

    printf("\n");
}