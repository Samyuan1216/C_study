#include <stdio.h>
#include <stdlib.h>

typedef struct Node *PtrToNode;
struct Node
{
    int key;
    PtrToNode parent;
    PtrToNode left;
    PtrToNode right;
};
typedef PtrToNode Tree;

Tree New_Tree();
void Free_Tree(Tree T);
void Inorder_Tree_Walk(Tree T);
Tree Search_Tree(Tree T, int key);
Tree Minimum_Tree(Tree T);
Tree Maximum_Tree(Tree T);
Tree Successor_Tree(Tree T);
Tree Predecessor_Tree(Tree T);
void Insert_Tree(Tree *T, Tree z);
void Transplant(Tree *T, Tree u, Tree v);
void Delete_Tree(Tree *T, Tree z);
Tree Scan_Node();

int main()
{
    Tree T = New_Tree();
    int n = 0;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        Tree x = Scan_Node();

        Insert_Tree(&T, x);
    }

    Inorder_Tree_Walk(T);
    printf("\n");

    Tree x = Search_Tree(T, 4);

    Delete_Tree(&T, x);

    Inorder_Tree_Walk(T);
    printf("\n");

    Free_Tree(T);

    return 0;
}

Tree New_Tree()
{
    Tree T = NULL;

    return T;
}

void Free_Tree(Tree T)
{
    if (T != NULL)
    {
        Free_Tree(T->left);
        Free_Tree(T->right);
        free(T);
    }
}

void Inorder_Tree_Walk(Tree T)
{
    if (T != NULL)
    {
        Inorder_Tree_Walk(T->left);
        printf("%d ", T->key);
        Inorder_Tree_Walk(T->right);
    }
}

Tree Search_Tree(Tree T, int key)
{
    if (T == NULL || key == T->key)
    {
        return T;
    }
    else if (key > T->key)
    {
        return Search_Tree(T->right, key);
    }
    else
    {
        return Search_Tree(T->left, key);
    }
}

Tree Minimum_Tree(Tree T)
{
    Tree temp = T;

    while (temp->left != NULL)
    {
        temp = temp->left;
    }

    return temp;
}

Tree Maximum_Tree(Tree T)
{
    Tree temp = T;

    while (temp->right != NULL)
    {
        temp = temp->right;
    }

    return temp;
}

Tree Successor_Tree(Tree T)
{
    if (T->right != NULL)
    {
        return Minimum_Tree(T->right);
    }

    Tree y = T->parent, temp = T;

    while (y != NULL && y->right == temp)
    {
        temp = temp->parent;
        y = y->parent;
    }

    return y;
}

Tree Predecessor_Tree(Tree T)
{
    if (T->left != NULL)
    {
        return Maximum_Tree(T->left);
    }

    Tree y = T->parent, temp = T;

    while (y != NULL && y->left == temp)
    {
        temp = temp->parent;
        y = y->parent;
    }

    return y;
}

void Insert_Tree(Tree *T, Tree z)
{
    Tree y = NULL, x = *T;

    while (x != NULL)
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

    if (y == NULL)
    {
        *T = z;
    }
    else if (z->key < y->key)
    {
        y->left = z;
    }
    else
    {
        y->right = z;
    }
}

void Transplant(Tree *T, Tree u, Tree v)
{
    if (u->parent == NULL)
    {
        *T = v;
    }
    else if (u == u->parent->left)
    {
        u->parent->left = v;
    }
    else
    {
        u->parent->right = v;
    }

    if (v != NULL)
    {
        v->parent = u->parent;
    }
}

void Delete_Tree(Tree *T, Tree z)
{
    if (z->left == NULL)
    {
        Transplant(T, z, z->right);
    }
    else if (z->right == NULL)
    {
        Transplant(T, z, z->left);
    }
    else
    {
        Tree y = Minimum_Tree(z->right);
        
        if (y != z->right)
        {
            Transplant(T, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        Transplant(T, z, y);
        y->left = z->left;
        y->left->parent = y;
    }
}

Tree Scan_Node()
{
    Tree x = (Tree)malloc(sizeof(struct Node));

    x->parent = NULL;
    x->left = NULL;
    x->right = NULL;
    scanf("%d", &x->key);

    return x;
}