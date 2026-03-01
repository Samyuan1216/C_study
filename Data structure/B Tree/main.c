#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Data *PtrToNode;
struct Data
{
    char *key;
    int n;
    bool leaf;
    PtrToNode *c;
};
typedef PtrToNode Node;

struct Trunk
{
    Node root;
    int t;
};
typedef struct Trunk *Tree;

struct Index
{
    Node x;
    int i;
};
typedef struct Index *Element;

Node Allocation_Node(Tree T);
Element B_Tree_Search(Node x, char k);
Tree B_Tree_Create();
void B_Tree_Split_Child(Tree T, Node x, int i);
void B_Tree_Insert(Tree T, char k);
void B_Tree_Insert_NonFull(Tree T, Node x, char k);
void B_Tree_Delete(Tree T, Node x, char k);
void Print_B_Tree(Tree T, Node x, int i);

int main()
{
    Tree T = B_Tree_Create();
    int n = 21;

    //FSQKCLHTVWMRNPABXYDZE
    for (int i = 0; i < n; i++)
    {
        char c = '\0';
        scanf("%c", &c);

        B_Tree_Insert(T, c);
    }

    Element e = B_Tree_Search(T->root, 'P');

    Print_B_Tree(T, T->root, 0);
    printf("%c\n", e->x->key[e->i]);

    B_Tree_Delete(T, T->root, 'W');
    Print_B_Tree(T, T->root, 0);

    return 0;
}

Node Allocation_Node(Tree T)
{
    Node x = (Node)malloc(sizeof(struct Data));
    x->key = (char*)malloc((2 * T->t - 1) * sizeof(char));
    x->c = (PtrToNode*)malloc((2 * T->t) * sizeof(struct Data));

    for (int i = 0; i < 2 * T->t - 1; i++)
    {
        x->key[i] = '\0';
    }

    for (int i = 0; i < 2 * T->t; i++)
    {
        x->c[i] = NULL;
    }

    return x;
}

Element B_Tree_Search(Node x, char k)
{
    int i = 0;

    while (i < x->n && k > x->key[i])
    {
        i++;
    }

    if (i < x->n && k == x->key[i])
    {
        Element E = (Element)malloc(sizeof(struct Index));
        E->x = x;
        E->i = i;

        return E;
    }
    else if (x->leaf == true)
    {
        return NULL;
    }
    else
    {
        return B_Tree_Search(x->c[i], k);
    }
}

Tree B_Tree_Create()
{
    Tree T = (Tree)malloc(sizeof(struct Trunk));
    T->t = 2;

    Node x = Allocation_Node(T);
    x->leaf = true;
    x->n = 0;

    T->root = x;

    return T;
}

void B_Tree_Split_Child(Tree T, Node x, int i)
{
    Node y = x->c[i], z = Allocation_Node(T);
    z->leaf = y->leaf;
    z->n = T->t - 1;

    for (int j = 0; j < T->t - 1; j++)
    {
        z->key[j] = y->key[T->t + j];
    }

    if (y->leaf == false)
    {
        for (int j = 0; j < T->t; j++)
        {
            z->c[j] = y->c[T->t + j];
        }
    }

    y->n = T->t - 1;

    for (int j = x->n; j >= i + 1; j--)
    {
        x->c[j + 1] = x->c[j];
    }

    x->c[i + 1] = z;

    for (int j = x->n - 1; j >= i; j--)
    {
        x->key[j + 1] = x->key[j];
    }

    x->key[i] = y->key[T->t - 1];
    x->n++;
}

void B_Tree_Insert(Tree T, char k)
{
    Node r = T->root;

    if (r->n == 2 * T->t - 1)
    {
        Node s = Allocation_Node(T);
        T->root = s;
        s->leaf = false;
        s->n = 0;
        s->c[0] = r;

        B_Tree_Split_Child(T, s, 0);
        B_Tree_Insert_NonFull(T, s, k);
    }
    else
    {
        B_Tree_Insert_NonFull(T, r, k);
    }
}

void B_Tree_Insert_NonFull(Tree T, Node x, char k)
{
    int i = x->n - 1;

    if (x->leaf == true)
    {
        while (i >= 0 && k < x->key[i])
        {
            x->key[i + 1] = x->key[i];
            i--;
        }

        x->key[i + 1] = k;
        x->n++;
    }
    else
    {
        while (i >= 0 && k < x->key[i])
        {
            i--;
        }

        i++;

        if (x->c[i]->n == 2 * T->t - 1)
        {
            B_Tree_Split_Child(T, x, i);

            if (k > x->key[i])
            {
                i++;
            }
        }

        B_Tree_Insert_NonFull(T, x->c[i], k);
    }
}

void B_Tree_Delete(Tree T, Node x, char k)
{
    bool exist = false;

    int i = x->n - 1;
    for (i; i >= 0 && k <= x->key[i]; i--)
    {
        if (k == x->key[i])
        {
            i--;
            exist = true;
            break;
        }
    }

    i++;

    if (exist == true)
    {
        if (x->leaf == true)
        {
            for (int j = i; j < x->n - 1; j++)
            {
                x->key[j] = x->key[j + 1];
            }

            x->n--;
        }
        else if (x->c[i]->n >= T->t)
        {
            Node y = x->c[i], t = y;
            while (t->leaf == false)
            {
                t = t->c[t->n];
            }

            x->key[i] = t->key[t->n - 1];
            B_Tree_Delete(T, y, t->key[t->n - 1]);
        }
        else if (x->c[i + 1]->n >= T->t)
        {
            Node y = x->c[i + 1], t = y;
            while (t->leaf == false)
            {
                t = t->c[0];
            }

            x->key[i] = t->key[0];
            B_Tree_Delete(T, y, t->key[0]);
        }
        else
        {
            Node y = x->c[i], z = x->c[i + 1];
            y->key[y->n] = x->key[i];

            for (int j = 0; j < z->n; j++)
            {
                y->key[y->n + j + 1] = z->key[j];
            }

            if (z->leaf == false)
            {
                for (int j = 0; j <= z->n; j++)
                {
                    y->c[y->n + j + 1] = z->c[j];
                }
            }

            for (int j = i; j < x->n; j++)
            {
                x->key[j] = x->key[j + 1];
            }

            for (int j = i + 1; j <= x->n; j++)
            {
                x->c[j] = x->c[j + 1];
            }

            y->n += T->t;
            x->n--;
            B_Tree_Delete(T, y, k);

            if (x == T->root && x->n == 0)
            {
                T->root = y;
            }
        }
    }
    else if (x->c[i]->n == T->t - 1)
    {
        if (i > 0 && x->c[i - 1]->n >= T->t)
        {
            Node y = x->c[i], z = x->c[i - 1];

            for (int j = y->n - 1; j >= 0; j--)
            {
                y->key[j + 1] = y->key[j];
            }

            if (z->leaf == false)
            {
                for (int j = y->n; j >= 0; j--)
                {
                    y->c[j + 1] = y->c[j];
                }
            }

            y->key[0] = x->key[i - 1];
            y->c[0] = z->c[z->n];
            x->key[i - 1] = z->key[z->n - 1];
            y->n++;
            z->n--;

            B_Tree_Delete(T, y, k);
        }
        else if (i < x->n && x->c[i + 1]->n >= T->t)
        {
            Node y = x->c[i], z = x->c[i + 1];

            y->key[y->n] = x->key[i + 1];
            y->c[y->n + 1] = z->c[0];
            x->key[i + 1] = z->key[0];
            y->n++;

            for (int j = 0; j < z->n - 1; j++)
            {
                z->key[j] = z->key[j + 1];
            }

            if (z->leaf == false)
            {
                for (int j = 0; j <= z->n - 1; j++)
                {
                    z->c[j] = z->c[j + 1];
                }
            }

            z->n--;

            B_Tree_Delete(T, y, k);
        }
        else if (i < x->n)
        {
            Node y = x->c[i], z = x->c[i + 1];
            y->key[y->n] = x->key[i];

            for (int j = 0; j < z->n; j++)
            {
                y->key[y->n + j + 1] = z->key[j];
            }

            if (z->leaf == false)
            {
                for (int j = 0; j <= z->n; j++)
                {
                    y->c[y->n + j + 1] = z->c[j];
                }
            }

            for (int j = i; j < x->n; j++)
            {
                x->key[j] = x->key[j + 1];
            }

            for (int j = i + 1; j <= x->n; j++)
            {
                x->c[j] = x->c[j + 1];
            }

            y->n += T->t;
            x->n--;
            B_Tree_Delete(T, y, k);

            if (x == T->root && x->n == 0)
            {
                T->root = y;
            }
        }
        else
        {
            Node y = x->c[i - 1], z = x->c[i];
            y->key[y->n] = x->key[i];

            for (int j = 0; j < z->n; j++)
            {
                y->key[y->n + j + 1] = z->key[j];
            }

            if (z->leaf == false)
            {
                for (int j = 0; j <= z->n; j++)
                {
                    y->c[y->n + j + 1] = z->c[j];
                }
            }

            for (int j = i; j < x->n; j++)
            {
                x->key[j] = x->key[j + 1];
            }

            for (int j = i + 1; j <= x->n; j++)
            {
                x->c[j] = x->c[j + 1];
            }

            y->n += T->t;
            x->n--;
            B_Tree_Delete(T, y, k);

            if (x == T->root && x->n == 0)
            {
                T->root = y;
            }
        }
    }
    else
    {
        B_Tree_Delete(T, x->c[i], k);
    }
}

void Print_B_Tree(Tree T, Node x, int i)
{
    printf("%d: ", i);

    for (int j = 0; j < x->n; j++)
    {
        printf("[%d: %c] ", j, x->key[j]);
    }

    printf("\n");

    if (x->leaf == false)
    {
        for (int j = 0; j <= x->n; j++)
        {
            Print_B_Tree(T, x->c[j], i + 1);
        }
    }
}