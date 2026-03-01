#include <stdio.h>
#include <stdlib.h>

typedef struct _Set *Set;
typedef Set PtrToSet;
typedef Set *List;

struct _Set
{
	int d;
	int t;
	PtrToSet p;
};

void Union(Set a, Set b, List L, int n);
void Link(Set a, Set b, List L, int n);
Set Find_Set(Set a);

int main()
{
	int n = 0, m = 0;
	scanf("%d %d", &n, &m);
	
	List L = (List)malloc((n + 1) * sizeof(Set));
	for (int i = 1; i <= n; i++)
	{
		L[i] = (Set)malloc(sizeof(struct _Set));
		L[i]->t = 0;
		L[i]->d = 0;
		L[i]->p = L[i];
	}
	
	for (int i = 1; i <= m; i++)
	{
		int x = 0, a = 0, b = 0;
		scanf("%d %d %d", &x, &a, &b);
		
		if (x == 1)
		{
			Union(L[a], L[b], L, n);
		}
		else if (x == 2)
		{
			Find_Set(L[a])->t += b;
		}
	}
	
	for (int i = 1; i <= n; i++)
	{
		Set t = Find_Set(L[i]);
		if (t != L[i])
		{
			printf("%d ", t->t + L[i]->t);
		}
		else
		{
			printf("%d ", t->t);
		}
	}
	
	return 0;
}

void Union(Set a, Set b, List L, int n)
{
	Link(Find_Set(a), Find_Set(b), L, n);
}

void Link(Set a, Set b, List L, int n)
{
	if (a != b)
	{
		if (a->d > b->d)
		{
			int t = b->t - a->t;
			b->t = t; 
			for (int i = 1; i <= n; i++)
			{
				if (L[i] != b && Find_Set(L[i]) == b)
				{
					L[i]->t += t;
				}
			}
			
			b->p = a;
		}
		else
		{
			int t = a->t - b->t;
			a->t = t;
			for (int i = 1; i <= n; i++)
			{
				if (L[i] != a && Find_Set(L[i]) == a)
				{
					L[i]->t += t;
				}
			}
			
			a->p = b;
			
			if (a->d == b->d)
			{
				b->d++;
			}
		}
	}
}

Set Find_Set(Set a)
{
	if (a->p != a)
	{
		a->p = Find_Set(a->p);
	}
	
	return a->p;
}