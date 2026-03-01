#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "Main.h"
#include "File.h"

void FILE_R_Create(List* pList)
{
	pList->fp_r = NULL;

	pList->fp_r = fopen("Reader.txt", "a");

	fclose(pList->fp_r);
}

void FILE_B_Create(List* pList)
{
	pList->fp_b = NULL;

	pList->fp_b = fopen("Book.txt", "a");

	fclose(pList->fp_b);
}

void FILE_Borrow_Create(List* pList)
{
	pList->fp_borrow = NULL;

	pList->fp_borrow = fopen("Borrow.txt", "a");

	fclose(pList->fp_borrow);
}

void FILE_R_Read(List* pList)
{
	pList->fp_r = NULL;

	pList->fp_r = fopen("Reader.txt", "r");

	getc(pList->fp_r);

	if (feof(pList->fp_r) == 0)
	{
		rewind(pList->fp_r);

		while (feof(pList->fp_r) == 0)
		{
			reader* q = (reader*)malloc(sizeof(reader));

			assert(q);

			fscanf(pList->fp_r, "%d %s %d %d\n", &q->Reader_Number, q->name, &q->Loss, &q->Status);

			pList->p_r->next = q;
			pList->p_r = q;

			q->next = NULL;
		}

		pList->p_r = pList->head_r;
	}

	fclose(pList->fp_r);
}

void FILE_B_Read(List* pList)
{
	pList->fp_b = NULL;

	pList->fp_b = fopen("Book.txt", "r");

	getc(pList->fp_b);

	if (feof(pList->fp_b) == 0)
	{
		rewind(pList->fp_b);

		while (feof(pList->fp_b) == 0)
		{
			book* q = (book*)malloc(sizeof(book));

			assert(q);

			fscanf(pList->fp_b, "%d %s %d\n", &q->Book_Number, q->name, &q->Status);

			pList->p_b->next = q;
			pList->p_b = q;

			q->next = NULL;
		}

		pList->p_b = pList->head_b;
	}

	fclose(pList->fp_b);
}

void FILE_Borrow_Read(List* pList)
{
	pList->fp_borrow = NULL;

	pList->fp_borrow = fopen("Borrow.txt", "r");

	getc(pList->fp_borrow);

	if (feof(pList->fp_borrow) == 0)
	{
		rewind(pList->fp_borrow);

		while (feof(pList->fp_borrow) == 0)
		{
			borrow* q = (borrow*)malloc(sizeof(borrow));

			assert(q);

			fscanf(pList->fp_borrow, "%d %d %d %d %d\n", &q->reader_b_num, &q->book_b_num, &q->Duration, &q->tm_year, &q->tm_yday);

			q->tm_year += 1900;

			pList->p_borrow->next = q;
			pList->p_borrow = q;

			q->next = NULL;
		}

		pList->p_borrow = pList->head_borrow;
	}

	fclose(pList->fp_borrow);
}

void FILE_R_Write(List* pList)
{
	pList->p_r = pList->head_r;
	
	pList->fp_r = NULL;

	pList->fp_r = fopen("Reader.txt", "w");

	if (pList->p_r->next != NULL)
	{
		pList->p_r = pList->p_r->next;
		
		for (pList->p_r; pList->p_r != NULL; pList->p_r = pList->p_r->next)
		{
			fprintf(pList->fp_r, "%d %s %d %d\n", pList->p_r->Reader_Number, pList->p_r->name, pList->p_r->Loss, pList->p_r->Status);
		}
	}

	fclose(pList->fp_r);
}

void FILE_B_Write(List* pList)
{
	pList->p_b = pList->head_b;

	pList->fp_b = NULL;

	pList->fp_b = fopen("Book.txt", "w");

	if (pList->p_b->next != NULL)
	{
		pList->p_b = pList->p_b->next;

		for (pList->p_b; pList->p_b != NULL; pList->p_b = pList->p_b->next)
		{
			fprintf(pList->fp_b, "%d %s %d\n", pList->p_b->Book_Number, pList->p_b->name, pList->p_b->Status);
		}
	}

	fclose(pList->fp_b);
}

void FILE_Borrow_Write(List* pList)
{
	pList->p_borrow = pList->head_borrow;

	pList->fp_borrow = NULL;

	pList->fp_borrow = fopen("Borrow.txt", "w");

	if (pList->p_borrow->next != NULL)
	{
		pList->p_borrow = pList->p_borrow->next;

		pList->p_borrow->tm_year -= 1900;

		for (pList->p_borrow; pList->p_borrow != NULL; pList->p_borrow = pList->p_borrow->next)
		{
			fprintf(pList->fp_borrow, "%d %d %d %d %d\n", pList->p_borrow->reader_b_num, pList->p_borrow->book_b_num, pList->p_borrow->Duration, pList->p_borrow->tm_year, pList->p_borrow->tm_yday);
		}
	}

	fclose(pList->fp_borrow);
}
