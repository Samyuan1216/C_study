#include <stdio.h>
#include <stdlib.h>

struct index
{
    float e[6][6];
    float w[6][6];
    int root[5][5];
};
typedef struct index *Element;

typedef struct Data *PtrToNode;
struct Data
{
    int key;
    PtrToNode parent;
    PtrToNode left;
    PtrToNode right;
};
typedef PtrToNode Node;

Element Opetimal_BST(float p[], float q[], int n);
Node Construct_Optimal_BST(int root[5][5], int i, int j);
void Inorder_Tree_Walk(Node N);

int main()
{
    float p[5] = {0.15, 0.10, 0.05, 0.10, 0.20};
    float q[6] = {0.05, 0.10, 0.05, 0.05, 0.05, 0.10};
    int n = 5;

    Element E = Opetimal_BST(p, q, n);
    Node N = Construct_Optimal_BST(E->root, 0, 4);

    Inorder_Tree_Walk(N);

    return 0;
}
 
Element Opetimal_BST(float p[], float q[], int n)
{
    Element E = (Element)malloc(sizeof(struct index));

    for (int i = 0; i <= n; i++)
    {
        E->e[i][i] = q[i];
        E->w[i][i] = q[i];
    }

    for (int l = 1; l <= n; l++)
    {
        for (int i = 0; i <= n - l; i++)
        {
            int j = i + l;

            E->e[i][j] = 1000;
            E->w[i][j] = E->w[i][j - 1] + p[j - 1] + q[j];

            for (int r = i; r < j; r++)
            {
                float t = E->e[i][r] + E->e[r + 1][j] + E->w[i][j];

                if (t < E->e[i][j])
                {
                    E->e[i][j] = t;
                    E->root[i][j - 1] = r;
                }
            }
        }
    }

    return E;
}

Node Construct_Optimal_BST(int root[5][5], int i, int j)
{
    Node N = (Node)malloc(sizeof(struct Data));
    N->key = root[i][j];
    N->parent = N->left = N->right = NULL;

    if (i != root[i][j] || j != root[i][j])
    {
        if (i < root[i][j])
        {
            Node t = Construct_Optimal_BST(root, i, root[i][j] - 1);
            N->left = t;
            t->parent = N;
        }
        
        if (j > root[i][j])
        {
            Node t = Construct_Optimal_BST(root, root[i][j] + 1, j);
            N->right = t;
            t->parent = N;
        }
    }

    return N;
}

void Inorder_Tree_Walk(Node N)
{
    if (N != NULL)
    {
        Inorder_Tree_Walk(N->left);
        printf("%d ", N->key);
        Inorder_Tree_Walk(N->right);
    }
}