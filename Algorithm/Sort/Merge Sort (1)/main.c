#include <stdio.h>

#define MAXSIZE 100

void Scan_array(int A[], int n); //输入数组
void Merge_sort(int A[], int p, int r); //归并排序
void Merge(int A[], int p, int q, int r); //合并
void Print_array(int A[], int n); //输出数组

int main()
{
    int n = 0;
    int A[MAXSIZE] = {0};

    scanf("%d", &n);

    Scan_array(A, n);

    Merge_sort(A, 0, n - 1);

    Print_array(A, n);

    return 0;
}

//输入数组
void Scan_array(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &A[i]);
    }
}

//归并排序
void Merge_sort(int A[], int p, int r)
{
    if (p < r) //中止条件
    {
        int q = 0;

        q = (p + r) / 2;

        Merge_sort(A, p, q); //左递归
        Merge_sort(A, q + 1, r); //右递归
        Merge(A, p, q, r); //合并
    }
}

//合并
void Merge(int A[], int p, int q, int r)
{
    int L[MAXSIZE] = {0}, R[MAXSIZE] = {0};
    int n1 = 0, n2 = 0;

    n1 = q - p + 1;
    n2 = r - q;

    for (int i = 0; i < n1; i++) //左边
    {
        L[i] = A[p + i];
    }

    for (int j = 0; j < n2; j++) //右边
    {
        R[j] = A[q + j + 1];
    }

    //哨兵
    L[n1] = 10000;
    R[n2] = 10000;

    //开始合并
    for (int i = 0, j = 0, k = p; k <= r; k++)
    {
        if (L[i] < R[j])
        {
            A[k] = L[i];
            i++;
        }
        else
        {
            A[k] = R[j];
            j++;
        }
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