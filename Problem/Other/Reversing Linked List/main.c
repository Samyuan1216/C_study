#include <stdio.h>
#include <stdlib.h>

//定义链表结构以及ElementType
typedef int ElementType1;
typedef char ElementType2;
typedef struct Node *PtrToNode;
struct Node
{
    ElementType1 data;
    ElementType2 address[5];
    ElementType2 address_next[5];
    PtrToNode Next;
};
typedef PtrToNode List;

List Search(List L, ElementType2 address[]);
List Read(ElementType2 first_address[], ElementType1 N); //读入链表
List Reverse(List L, ElementType1 K); //反转链表
List Print(List L); //输出链表

int main()
{
    ElementType2 first_address[5] = {'\0'};
    ElementType1 N = 0, cout = 0;

    scanf("%s %d %d",  first_address, &N, &cout);

    List L = NULL;

    L = Read(first_address, N);

    return 0;
}

//寻找元素
List Search(List L, ElementType2 address[])
{


    return L;
}

//读入链表
List Read(ElementType2 first_address[], ElementType1 N)
{
    List L = NULL, L1 = NULL, p = NULL, Temp = NULL;

    for(int i = 0; i < N; i++)
    {
        Temp = (List)malloc(sizeof(struct Node));
        if (i == 0)
        {
            L1 = p = Temp;
        }
        else
        {
            p->Next = Temp;
            p = p->Next;
        }
        scanf("%s %d %s", Temp->address, &Temp->data, Temp->address_next);
        getchar();
        Temp->Next = NULL;
    }



    return L;
}

//反转链表
List Reverse(List L, ElementType1 K)
{

}

//输出链表
List Print(List L)
{

}