#include <stdio.h>
#include <stdlib.h>

enum Color
{
    Red, Black
};
typedef enum Color ColorType;

typedef struct Data *PtrToNode;
struct Data
{
    int key;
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

Tree RB_New_Tree();
void RB_Inorder_Tree_Walk(Tree T, Node x);
Node RB_Search_Tree(Tree T, Node x, int key);
Node RB_Minimum_Tree(Tree T, Node x);
Node RB_Maximum_Tree(Tree T, Node x);
Node RB_Successor_Tree(Tree T, Node x);
Node RB_Predecessor_Tree(Tree T, Node x);
void Left_Rotate(Tree T, Node x);
void Right_Rotate(Tree T, Node x);
void RB_Insert_Tree(Tree T, Node z);
void RB_Insert_Fixup(Tree T, Node z);
void RB_Transplant(Tree T, Node u, Node v);
void RB_Delete_Tree(Tree T, Node z);
void RB_Delete_Fixup(Tree T, Node x);
Node Scan_Node(Tree T);

int main()
{
    Tree T = RB_New_Tree();
    int n = 0;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        Node z = Scan_Node(T);

        RB_Insert_Tree(T, z);
    }

    RB_Inorder_Tree_Walk(T, T->root);
    printf("\n");

    Node z = RB_Search_Tree(T, T->root, 4);

    RB_Delete_Tree(T, z);

    RB_Inorder_Tree_Walk(T, T->root);
    printf("\n");

    return 0;
}

Tree RB_New_Tree()
{
    Tree T = (Tree)malloc(sizeof(struct Root_Nil));
    
    T->Nil = (Node)malloc(sizeof(struct Data));
    T->Nil->key = 0;
    T->Nil->parent = T->Nil;
    T->Nil->left = T->Nil;
    T->Nil->right = T->Nil;
    T->Nil->color = Black;

    T->root = T->Nil;

    return T;
}

void RB_Inorder_Tree_Walk(Tree T, Node x)
{
    if (x != T->Nil)
    {
        RB_Inorder_Tree_Walk(T, x->left);
        printf("%d ", x->key);
        RB_Inorder_Tree_Walk(T, x->right);
    }
}

Node RB_Search_Tree(Tree T, Node x, int key)
{
    if (x == T->Nil || key == x->key)
    {
        return x;
    }
    else if (key < x->key)
    {
        return RB_Search_Tree(T, x->left, key);
    }
    else
    {
        return RB_Search_Tree(T, x->right, key);
    }
}

Node RB_Minimum_Tree(Tree T, Node x)
{
    while (x->left != T->Nil)
    {
        x = x->left;
    }

    return x;
}

Node RB_Maximum_Tree(Tree T, Node x)
{
    while (x->right != T->Nil)
    {
        x = x->right;
    }

    return x;
}

Node RB_Successor_Tree(Tree T, Node x)
{
    if (x->right != T->Nil)
    {
        return RB_Minimum_Tree(T, x->right);
    }

    Node y = x->parent;

    while (y != T->Nil && x == y->right)
    {
        x = x->parent;
        y = y->parent;
    }

    return y;
}

Node RB_Predecessor_Tree(Tree T, Node x)
{
    if (x->left != T->Nil)
    {
        return RB_Maximum_Tree(T, x->left);
    }

    Node y = x->parent;

    while (y != T->Nil && x == y->left)
    {
        x = x->parent;
        y = y->parent;
    }

    return y;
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
    
    y->left = x;
    x->parent = y;
}

void Right_Rotate(Tree T, Node x)
{
    Node y = x->left;

    x->left = y->right;

    if (y->right != T->Nil)
    {
        y->right->parent = x;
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

    y->right = x;
    x->parent = y;
}

void RB_Insert_Tree(Tree T, Node z)
{
    Node x = T->root, y = T->Nil;

    while (x != T->Nil)
    {
        y = x;

        if (z->key < x->key)
        {
            x = x->left;
        }
        else
        {
            x = x->right;
        }
    }

    z->parent = y;

    if (y == T->Nil)
    {
        T->root = z;
    }
    else if (z->key < y->key)
    {
        y->left = z;
    }
    else
    {
        y->right = z;
    }

    RB_Insert_Fixup(T, z);
}

void RB_Insert_Fixup(Tree T, Node z)
{
    while (z->parent->color == Red)
    {
        if (z->parent == z->parent->parent->left)
        {
            Node y = z->parent->parent->right;

            if (y->color == Red)
            {
                z->parent->color = Black;
                y->color = Black;
                z->parent->parent->color = Red;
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
                z->parent->color = Black;
                y->color = Black;
                z->parent->parent->color = Red;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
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

void RB_Transplant(Tree T, Node u, Node v)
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
}

void RB_Delete_Tree(Tree T, Node z)
{
    Node x = T->Nil, y = z;
    ColorType y_original_color = y->color;

    if (z->left == T->Nil)
    {
        x = z->right;
        RB_Transplant(T, z, z->right);
    }
    else if (z->right == T->Nil)
    {
        x = z->left;
        RB_Transplant(T, z, z->left);
    }
    else
    {
        y = RB_Minimum_Tree(T, z->right);
        y_original_color = y->color;
        x = y->right;

        if (y->parent == z)
        {
            x->parent = y;
        }
        else
        {
            RB_Transplant(T, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        RB_Transplant(T, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    if (y_original_color == Black)
    {
        RB_Delete_Fixup(T, x);
    }
}

void RB_Delete_Fixup(Tree T, Node x)
{
    while (x != T->root && x->color == Black)
    {
        if (x == x->parent->left)
        {
            Node w = x->parent->right;

            if (w->color == Red)
            {
                w->color = Black;
                x->parent->color = Red;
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

Node Scan_Node(Tree T)
{
    Node N = (Node)malloc(sizeof(struct Data));

    N->parent = T->Nil;
    N->left = T->Nil;
    N->right = T->Nil;
    N->color = Red;
    scanf("%d", &N->key);

    return N;
}