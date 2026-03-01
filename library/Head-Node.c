#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "Main.h"
#include "Node.h"

void Head_Node_R(List* pList)
{
	pList->head_r = (reader*)malloc(sizeof(reader));
	pList->p_r = pList->head_r;

	assert(pList->head_r);

	pList->head_r->next = NULL;
}

void Head_Node_B(List* pList)
{
	pList->head_b = (book*)malloc(sizeof(book));
	pList->p_b = pList->head_b;

	assert(pList->head_b);

	pList->head_b->next = NULL;
}

void Head_Node_Borrow(List* pList)
{
	pList->head_borrow = (borrow*)malloc(sizeof(borrow));
	pList->p_borrow = pList->head_borrow;

	assert(pList->head_borrow);

	pList->head_borrow->next = NULL;
}