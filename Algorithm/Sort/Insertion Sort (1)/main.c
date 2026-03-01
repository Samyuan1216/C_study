#include <stdio.h>

#define MAXSIZE 100

void Scan_array(int A[], int n); //读入数组
void Insertion_sort(int A[], int n); //插入排序
void Print_array(int A[], int n); //输出数组

int main()
{
    int n = 0; //记录数组大小
    int A[MAXSIZE] = {0}; //数组

    scanf("%d", &n); //输入数组大小

    Scan_array(A, n); //读入

    Insertion_sort(A, n); //排序

    Print_array(A, n); //输出

    return 0;
}

//读入数组
void Scan_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);
    }
}

//插入排序
void Insertion_sort(int A[], int n)
{
    int p = 0;
    
    p = n - 1; //数组下标

    //到最小截止
    if (p > 0)
    {
        Insertion_sort(A, p); //递归 从数组最小时开始

        int key = 0, i = 0; //开始插入

        key = A[p];
        i = p - 1;

        while (i >= 0 && A[i] > key)
        {
            A[i + 1] = A[i];
            i--;
        }
        
        A[i + 1] = key;
    }
}

//输出数组
void Print_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d", A[i]);
    }
}