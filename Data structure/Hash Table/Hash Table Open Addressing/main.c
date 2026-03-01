#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Data
{
    int key;
    char *val;
};
typedef struct Data *Pair;

struct HashMap
{
    int size;
    int capacity;
    double loud_thres;
    int extra_ratio;
    Pair *buckets;
    Pair TOMBSTONE;
};
typedef struct HashMap *HashMap_OpenAddressing;

HashMap_OpenAddressing New_HashMap();
void Del_HashMap(HashMap_OpenAddressing Hash);
int Hash_Func(HashMap_OpenAddressing Hash, int key, int i);
double Load_Factor(HashMap_OpenAddressing Hash);
Pair Find_Bucket(HashMap_OpenAddressing Hash, int key);
void Put_Bucket(HashMap_OpenAddressing Hash, int key, char *val);
void Remove_Bucket(HashMap_OpenAddressing Hash, int key);
void Extend_HashMap(HashMap_OpenAddressing Hash);
void Print_HashMap(HashMap_OpenAddressing Hash);

int main()
{
    HashMap_OpenAddressing Hash = New_HashMap();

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

    Put_Bucket(Hash, 0, a);
    Put_Bucket(Hash, 5, b);
    Put_Bucket(Hash, 8, c);
    Put_Bucket(Hash, 5, d);

    Pair temp = Find_Bucket(Hash, 5);

    printf("%s\n", temp->val);

    Put_Bucket(Hash, 2, e);
    Remove_Bucket(Hash, 2);

    Print_HashMap(Hash);

    Del_HashMap(Hash);

    return 0;
}

HashMap_OpenAddressing New_HashMap()
{
    HashMap_OpenAddressing Hash = (HashMap_OpenAddressing)malloc(sizeof(struct HashMap));

    Hash->size = 0;
    Hash->capacity = 8;
    Hash->loud_thres = 2.0 / 3.0;
    Hash->extra_ratio = 2;
    Hash->buckets = (Pair*)malloc(Hash->capacity * sizeof(Pair));

    for (int i = 0; i < Hash->capacity; i++)
    {
        Hash->buckets[i] = NULL;
    }

    Hash->TOMBSTONE = (Pair)malloc(sizeof(struct Data));
    Hash->TOMBSTONE->key = -1;
    Hash->TOMBSTONE->val = (char*)malloc(3);
    strcpy(Hash->TOMBSTONE->val, "-1");

    return Hash;
}

void Del_HashMap(HashMap_OpenAddressing Hash)
{
    for (int i = 0; i < Hash->capacity; i++)
    {
        if (Hash->buckets[i] != NULL)
        {
            free(Hash->buckets[i]->val);
            free(Hash->buckets[i]);
        }
    }
    
    free(Hash->buckets);
    free(Hash);
}

int Hash_Func(HashMap_OpenAddressing Hash, int key, int i)
{
    int hash_key = 0;

    hash_key = (key + i) % Hash->capacity;

    return hash_key;
}

double Load_Factor(HashMap_OpenAddressing Hash)
{
    int load = 0;

    load = (double)Hash->size / (double)Hash->capacity;

    return load;
}

Pair Find_Bucket(HashMap_OpenAddressing Hash, int key)
{
    int index = -1, first_tombstone = -1;

    for (int i = 0; i < Hash->capacity; i++)
    {
        int hash_key = Hash_Func(Hash, key, i);

        if (Hash->buckets[hash_key] == NULL)
        {
            break;
        }

        if (Hash->buckets[hash_key]->key == key)
        {
            if (first_tombstone != -1)
            {
                Hash->buckets[first_tombstone] = Hash->buckets[hash_key];
                Hash->buckets[hash_key] = Hash->TOMBSTONE;
                hash_key = first_tombstone;
            }

            index = hash_key;

            break;
        }

        if (first_tombstone == -1 && Hash->buckets[hash_key] == Hash->TOMBSTONE)
        {
            first_tombstone = hash_key;
        }
    }

    return Hash->buckets[index];
}

void Put_Bucket(HashMap_OpenAddressing Hash, int key, char *val)
{
    if (Load_Factor(Hash) > Hash->loud_thres)
    {
        Extend_HashMap(Hash);
    }

    for (int i = 0; i < Hash->capacity; i++)
    {
        int hash_key = Hash_Func(Hash, key, i);

        if (Hash->buckets[hash_key] == NULL)
        {
            Pair temp = (Pair)malloc(sizeof(struct Data));

            temp->val = (char*)malloc(strlen(val) + 1);
            temp->key = key;
            strcpy(temp->val, val);
            Hash->buckets[hash_key] = temp;
            Hash->size++;

            break;
        }
    }
}

void Remove_Bucket(HashMap_OpenAddressing Hash, int key)
{
    for (int i = 0; i < Hash->capacity; i++)
    {
        int hash_key = Hash_Func(Hash, key, i);

        if (Hash->buckets[hash_key]->key == key)
        {
            Pair temp = Hash->buckets[hash_key];

            Hash->buckets[hash_key] = Hash->TOMBSTONE;
            free(temp->val);
            free(temp);

            break;
        }
    }
}

void Extend_HashMap(HashMap_OpenAddressing Hash)
{
    HashMap_OpenAddressing New_Hash = (HashMap_OpenAddressing)malloc(sizeof(struct HashMap));

    New_Hash->size = Hash->size;
    New_Hash->capacity = Hash->capacity * Hash->extra_ratio;
    New_Hash->loud_thres = Hash->loud_thres;
    New_Hash->extra_ratio = Hash->extra_ratio;
    New_Hash->TOMBSTONE = Hash->TOMBSTONE;
    New_Hash->buckets = (Pair*)malloc(New_Hash->capacity * sizeof(Pair));

    for (int i = 0; i < New_Hash->capacity; i++)
    {
        New_Hash->buckets[i] = NULL;
    }

    for (int i = 0; i < Hash->capacity; i++)
    {
        if (Hash->buckets[i] != NULL)
        {
            Put_Bucket(New_Hash, Hash->buckets[i]->key, Hash->buckets[i]->val);

            free(Hash->buckets[i]->val);
            free(Hash->buckets[i]);
        }
    }

    free(Hash->buckets);
    free(Hash);

    Hash = New_Hash;
}

void Print_HashMap(HashMap_OpenAddressing Hash)
{
    for (int i = 0; i < Hash->capacity; i++)
    {
        printf("[ ");

        if (Hash->buckets[i] == NULL)
        {
            printf("NULL");
        }
        else if(Hash->buckets[i] == Hash->TOMBSTONE)
        {
            printf("TOMBSTONE");
        }
        else
        {
            printf("%d -> %s", Hash->buckets[i]->key, Hash->buckets[i]->val);
        }

        printf(" ]\n");
    }
}