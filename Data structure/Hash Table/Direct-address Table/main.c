#include <stdio.h>
#include <stdlib.h>

struct Data
{
    int data;
    int key;
};
typedef struct Data *Table;

void Direct_address_Insert(Table T[], Table t);
Table Direct_address_Search(Table T[], Table t);
void Direct_address_Delete(Table T[], Table t);

int main()
{
    Table T[100] = {};
    Table t1 = (Table)malloc(sizeof(struct Data));

    t1->data = 3;
    t1->key = 5;

    Direct_address_Insert(T, t1);

    printf("%d\n", T[t1->key]->data);

    Table t2 = (Table)malloc(sizeof(struct Data));

    t2->data = 5;
    t2->key = 3;

    Direct_address_Insert(T, t2);

    printf("%d\n", T[t2->key]->data);

    Table t3 = Direct_address_Search(T, t1);

    printf("%d\n", T[t3->key]->data);

    return 0;
}

void Direct_address_Insert(Table T[], Table t)
{
    T[t->key] = (Table)malloc(sizeof(struct Data));
    T[t->key]->data = t->data;
    T[t->key]->key = t->key;
}

Table Direct_address_Search(Table T[], Table t)
{
    return T[t->key];
}

void Direct_address_Delete(Table T[], Table t)
{
    Table temp = T[t->key];

    T[t->key] = NULL;
    free(temp);
}