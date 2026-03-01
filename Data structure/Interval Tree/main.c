#include <stdio.h>
#include <stdlib.h>

enum Color
{
    Red, Black
};
typedef enum Color ColorType;

struct index
{
    int low;
    int high;
};
typedef struct index Interval;

typedef struct Data *PtrToNode;
struct Data
{
    Interval i;
    int max;
    PtrToNode parent;
    PtrToNode left;
    PtrToNode right;
    ColorType color;
};
typedef PtrToNode Node;

struct Root_Nil
{
    Node root;
    Node Nil;
};
typedef struct Root_Nil *Tree;

Tree Interval_New_Tree();
int max(int a, int b, int c);
void Left_Rotate(Tree T, Node x);
void Right_Rotate(Tree T, Node x);
Node Interval_Minimum_Tree(Tree T, Node x);
void Interval_Insert_Tree(Tree T, Node z);
void Interval_Insert_Fixup(Tree T, Node z);
void Interval_Transplant(Tree T, Node u, Node v);
void Interval_Delete_Tree(Tree T, Node z);
void Interval_Delete_Fixup(Tree T, Node x);
void Interval_Inorder_Tree_Walk(Tree T, Node x);
Node Interval_Search(Tree T, Interval i);
int IsOverlap(Interval i, Interval j);
Node Scan_Node(Tree T);

int main()
{
    Tree T = Interval_New_Tree();

    int n = 0;
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        Node x = Scan_Node(T);

        Interval_Insert_Tree(T, x);
    }

    Interval_Inorder_Tree_Walk(T, T->root);
    printf("\n");

    Interval i;
    i.low = 22;
    i.high = 25;
    Node x = Interval_Search(T, i);
    printf("[%d,%d],%d\n", x->i.low, x->i.high, x->max);

    Interval_Delete_Tree(T, x);
    Interval_Inorder_Tree_Walk(T, T->root);
    printf("\n");

    return 0;
}

Tree Interval_New_Tree()
{
    Tree T = (Tree)malloc(sizeof(struct Root_Nil));

    T->Nil = (Node)malloc(sizeof(struct Data));
    T->Nil->i.low = 0;
    T->Nil->i.high = 0;
    T->Nil->max = 0;
    T->Nil->parent = T->Nil;
    T->Nil->left = T->Nil;
    T->Nil->right = T->Nil;
    T->Nil->color = Black;
    T->root = T->Nil;
    
    return T;
}

int max(int a, int b, int c)
{
    int max = a;

    if (a < b)
    {
        max = b;
    }

    if (c > max)
    {
        max = c;
    }

    return max;
}

void Left_Rotate(Tree T, Node x)
{
    Node y = x->right;
    x->right = y->left;

    if (y->left != T->Nil)
    {
        y->left->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == T->Nil)
    {
        T->root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }

    x->parent = y;
    y->left = x;

    y->max = x->max;
    x->max = max(x->i.high, x->left->max, x->right->max);
}

void Right_Rotate(Tree T, Node x)
{
    Node y = x->left;
    x->left = y->right;

    if (y->right != T->Nil)
    {
        T->root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }

    y->right = x;
    x->parent = y;

    y->max = x->max;
    x->max = max(x->i.high, x->left->max, x->right->max);
}

Node Interval_Minimum_Tree(Tree T, Node x)
{
    Node z = x;

    while(z->left != T->Nil)
    {
        z = z->left;
    }

    return z;
}

void Interval_Insert_Tree(Tree T, Node z)
{
    Node x = T->root, y = T->Nil;

    while(x != T->Nil)
    {
        y = x;

        if (z->i.low < x->i.low)
        {
            x = x->left;
        }
        else
        {
            x = x->right;
        }

        y->max = max(y->max, z->max, 0);
    }

    z->parent = y;

    if (y == T->Nil)
    {
        T->root = z;
    }
    else if (z->i.low < y->i.low)
    {
        y->left = z;
    }
    else
    {
        y->right = z;
    }

    Interval_Insert_Fixup(T, z);
}

void Interval_Insert_Fixup(Tree T, Node z)
{
    while (z->parent->color == Red)
    {
        if (z->parent == z->parent->parent->left)
        {
            Node y = z->parent->parent->right;

            if (y->color == Red)
            {
                z->parent->parent->color = Red;
                z->parent->color = Black;
                y->color = Black;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    z = z->parent;
                    Left_Rotate(T, z);
                }

                z->parent->color = Black;
                z->parent->parent->color = Red;
                Right_Rotate(T, z->parent->parent);
            }
        }
        else
        {
            Node y = z->parent->parent->left;

            if (y->color == Red)
            {
                z->parent->parent->color = Red;
                z->parent->color = Black;
                y->color = Black;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    Right_Rotate(T, z);
                }

                z->parent->color = Black;
                z->parent->parent->color = Red;
                Left_Rotate(T, z->parent->parent);
            }
        }
    }

    T->root->color = Black;
}

void Interval_Transplant(Tree T, Node u, Node v)
{
    if (u->parent == T->Nil)
    {
        T->root = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }

    v->parent = u->parent;
    v->max = max(v->i.high, v->left->max, v->right->max);
}

void Interval_Delete_Tree(Tree T, Node z)
{
    Node x = T->Nil, y = z;
    ColorType y_original_color = y->color;

    if (z->left == T->Nil)
    {
        x = z->right;
        Interval_Transplant(T, z, z->right);
    }
    else if (z->right == T->Nil)
    {
        x = z->left;
        Interval_Transplant(T, z, z->left);
    }
    else
    {
        y = Interval_Minimum_Tree(T, z->right);
        x = y->right;
        y_original_color = y->color;

        if (y->parent == z)
        {
            x->parent = y;
        }
        else
        {
            Interval_Transplant(T, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        Interval_Transplant(T, y, z);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    Node t = x->parent;
    while (t != T->Nil)
    {
        t->max = max(t->i.high, t->left->max, t->right->max);
        t = t->parent;
    }

    if (y_original_color == Black)
    {
        Interval_Delete_Fixup(T, x);
    }
}

void Interval_Delete_Fixup(Tree T, Node x)
{
    while (x != T->Nil && x->color == Black)
    {
        if (x == x->parent->left)
        {
            Node w = x->parent->right;

            if (w->color == Red)
            {
                x->parent->color = Red;
                w->color = Black;
                Left_Rotate(T, x->parent);
                w = x->parent->right;
            }

            if (w->left->color == Black && w->right->color == Black)
            {
                w->color = Red;
                x = x->parent;
            }
            else
            {
                if (w->right->color == Black)
                {
                    w->left->color = Black;
                    w->color = Red;
                    Right_Rotate(T, w);
                    w = x->parent->right;
                }

                w->color = x->parent->color;
                x->parent->color = Black;
                w->right->color = Black;
                Left_Rotate(T, x->parent);
                x = T->root;
            }
        }
        else
        {
            Node w = x->parent->left;

            if (w->color == Red)
            {
                w->color = Black;
                x->parent->color = Red;
                Right_Rotate(T, x->parent);
                w = x->parent->left;
            }

            if (w->left->color == Black && w->right->color == Black)
            {
                w->color = Red;
                x = x->parent;
            }
            else
            {
                if (w->left->color == Black)
                {
                    w->right->color = Black;
                    w->color = Red;
                    Left_Rotate(T, w);
                    w = x->parent->left;
                }

                w->color = x->parent->color;
                x->parent->color = Black;
                w->left->color = Black;
                Right_Rotate(T, x->parent);
                x = T->root;
            }
        }
    }

    x->color = Black;
}

void Interval_Inorder_Tree_Walk(Tree T, Node x)
{
    if (x != T->Nil)
    {
        Interval_Inorder_Tree_Walk(T, x->left);
        printf("[%d,%d],%d ", x->i.low, x->i.high, x->max);
        Interval_Inorder_Tree_Walk(T, x->right);
    }
}

Node Interval_Search(Tree T, Interval i)
{
    Node x = T->root;

    while (x != T->Nil && !IsOverlap(i, x->i))
    {
        if (x->left != T->Nil && i.low <= x->left->max)
        {
            x = x->left;
        }
        else
        {
            x = x->right;
        }
    }

    return x;
}

int IsOverlap(Interval i, Interval j)
{
    int a = 0;

    if (i.low <= j.high && i.high >= j.low)
    {
        a = 1;
    }

    return a;
}

Node Scan_Node(Tree T)
{
    Node N = (Node)malloc(sizeof(struct Data));

    N->parent = T->Nil;
    N->left = T->Nil;
    N->right = T->Nil;
    N->color = Red;
    scanf("%d%d", &N->i.low, &N->i.high);
    N->max = N->i.high;

    return N;
}