#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Data
{
    int key;
    char *val;
};
typedef struct Data *Pair;

typedef struct Link *PtrToNode;
struct Link
{
    Pair pair;
    PtrToNode next;
};
typedef PtrToNode Node;

struct HashMap
{
    int size;
    int capacity;
    double loadThres;
    int extraRatio;
    Node *buckets;
};
typedef struct HashMap *HashMapChaining;

HashMapChaining newHashMapChaining();
void delHashMapChaining(HashMapChaining Hash);
int HashFunc(HashMapChaining Hash, int key);
double loadFacter(HashMapChaining Hash);
char *get(HashMapChaining Hash, int key);
void put(HashMapChaining Hash, int key, char* val);
void extend(HashMapChaining Hash);
void removeItem(HashMapChaining Hash, int key);
void print(HashMapChaining Hash);

int main()
{
    HashMapChaining Hash = newHashMapChaining();

    char *a = (char*)malloc(7);
    strcpy(a, "askdjh");
    char *b = (char*)malloc(9);
    strcpy(b, "sdafkljh");
    char *c = (char*)malloc(6);
    strcpy(c, "oidfu");
    char *d = (char*)malloc(10);
    strcpy(d, "sodivuosd");
    char *e = (char*)malloc(12);
    strcpy(e, "sodifuosdiu");

    put(Hash, 0, a);
    put(Hash, 5, b);
    put(Hash, 8, c);
    put(Hash, 5, d);

    printf("%s\n", get(Hash, 5));

    put(Hash, 2, e);
    removeItem(Hash, 2);

    print(Hash);

    return 0;
}

HashMapChaining newHashMapChaining()
{
    HashMapChaining Hash = (HashMapChaining)malloc(sizeof(struct HashMap));

    Hash->size = 0;
    Hash->capacity = 4;
    Hash->loadThres = 2.0 / 3.0;
    Hash->extraRatio = 2;
    Hash->buckets = (Node*)malloc(Hash->capacity * sizeof(Node));

    for (int i = 0; i < Hash->capacity; i++)
    {
        Hash->buckets[i] = NULL;
    }

    return Hash;
}

void delHashMapChaining(HashMapChaining Hash)
{
    for (int i = 0; i < Hash->capacity; i++)
    {
        Node cur = Hash->buckets[i];

        while (cur != NULL)
        {
            Node temp = cur;
            cur = cur->next;

            free(temp->pair->val);
            free(temp->pair);
            free(temp);
        }
    }

    free(Hash->buckets);
    free(Hash);
}

int HashFunc(HashMapChaining Hash, int key)
{
    int index = key % Hash->capacity;

    return index;
}

double loadFacter(HashMapChaining Hash)
{
    double load = (double)Hash->size / (double)Hash->capacity;

    return load;
}

char *get(HashMapChaining Hash, int key)
{
    int index = HashFunc(Hash, key);

    Node cur = Hash->buckets[index];

    while (cur != NULL)
    {
        if (cur->pair->key == key)
        {
            break;
        }

        cur = cur->next;
    }

    return cur->pair->val;
}

void put(HashMapChaining Hash, int key, char* val)
{
    if (loadFacter(Hash) > Hash->loadThres)
    {
        extend(Hash);
    }

    int index = HashFunc(Hash, key);
    Node cur = Hash->buckets[index];

    while (cur != NULL)
    {
        if (cur->pair->key == key)
        {
            free(cur->pair->val);
            cur->pair->val = (char*)malloc(strlen(val) + 1);
            strcpy(cur->pair->val, val);

            break;
        }

        cur = cur->next;
    }

    if (cur == NULL)
    {
        Pair newPair = (Pair)malloc(sizeof(struct Data));

        newPair->key = key;
        newPair->val = (char*)malloc(strlen(val) + 1);
        strcpy(newPair->val, val);

        Node newNode = (Node)malloc(sizeof(struct Link));

        newNode->pair = newPair;
        newNode->next = Hash->buckets[index];
        Hash->buckets[index] = newNode;
        Hash->size++;
    }
}

void extend(HashMapChaining Hash)
{
    int OldCapcity = Hash->capacity;
    Node *OldBuckets = Hash->buckets;

    Hash->capacity *= Hash->extraRatio;
    Hash->buckets = (Node*)malloc(Hash->capacity * sizeof(Node));

    for (int i = 0; i < Hash->capacity; i++)
    {
        Hash->buckets[i] = NULL;
    }

    Hash->size = 0;

    for (int i = 0; i < OldCapcity; i++)
    {
        Node cur = OldBuckets[i];

        while (cur != NULL)
        {
            put(Hash, cur->pair->key, cur->pair->val);

            Node temp = cur;
            cur = cur->next;

            free(temp->pair);
            free(temp);
        }
    }
}

void removeItem(HashMapChaining Hash, int key)
{
    int index = HashFunc(Hash, key);

    Node cur = Hash->buckets[index];
    Node pre = NULL;

    while (cur != NULL)
    {
        if (cur->pair->key == key)
        {
            if (pre == NULL)
            {
                Hash->buckets[index] = cur->next;
            }
            else
            {
                pre->next = cur->next;
            }

            free(cur->pair->val);
            free(cur->pair);
            free(cur);

            Hash->size--;

            break;
        }

        pre = cur;
        cur = cur->next;
    }
}

void print(HashMapChaining Hash)
{
    for (int i = 0; i < Hash->capacity; i++)
    {
        Node cur = Hash->buckets[i];

        printf("[ ");

        while (cur != NULL)
        {
            printf("%d --> %s, ", cur->pair->key, cur->pair->val);

            cur = cur->next;
        }

        printf("]\n");
    }
}