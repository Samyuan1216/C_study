#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "Main.h"
#include "Reader.h"
#include "Book.h"

void Bubble_Sort_R(List* pList)
{
	pList->p_r = pList->head_r->next;

	for (pList->p_r; pList->p_r != NULL; pList->p_r = pList->p_r->next)
	{
		reader* index = pList->p_r;
		reader* p = pList->p_r->next;

		for (p; p != NULL; p = p->next)
		{
			if (index->Reader_Number < p->Reader_Number)
			{
				index = p;
			}
		}

		if (pList->p_r != index)
		{
			int temp_num = index->Reader_Number;
			index->Reader_Number = pList->p_r->Reader_Number;
			pList->p_r->Reader_Number = temp_num;

			char temp_name[10] = { '\0' };
			strcpy(temp_name, index->name);
			strcpy(index->name, pList->p_r->name);
			strcpy(pList->p_r->name, temp_name);

			int temo_status = index->Status;
			index->Status = pList->p_r->Status;
			pList->p_r->Status = temo_status;
		}
	}
}

void Bubble_Sort_B(List* pList)
{
	pList->p_b = pList->head_b->next;

	for (pList->p_b; pList->p_b != NULL; pList->p_b = pList->p_b->next)
	{
		book* index = pList->p_b;
		book* p = pList->p_b->next;

		for (p; p != NULL; p = p->next)
		{
			if (index->Book_Number < p->Book_Number)
			{
				index = p;
			}
		}

		if (pList->p_b != index)
		{
			int temp_num = index->Book_Number;
			index->Book_Number = pList->p_b->Book_Number;
			pList->p_b->Book_Number = temp_num;

			char temp_name[10] = { '\0' };
			strcpy(temp_name, index->name);
			strcpy(index->name, pList->p_b->name);
			strcpy(pList->p_b->name, temp_name);
		}
	}
}