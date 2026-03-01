#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <assert.h>
#include <time.h>
#include <string.h>
#include "Main.h"
#include "Borrow.h"

void Borrow_Borrow(List* pList)
{
	char yes_no = '\0';
	int reader_num = 0, book_num = 0;
	time_t timep;
	struct tm* t;

	if (pList->head_b->next == NULL)
	{
		system("cls");

		printf("���飺\n");

		printf("    Ŀǰ��û��ͼ�顣\n");
	}
	else
	{
		system("cls");

		printf("���飺\n");

		printf("��������߱��:");
		scanf("%d", &reader_num);

		pList->p_r = pList->head_r->next;

		for (pList->p_r; pList->p_r->next != NULL; pList->p_r = pList->p_r->next)
		{
			if (pList->p_r->Reader_Number == reader_num)
			{				
				break;
			}
		}

		if (pList->p_r->Loss == 0)
		{
			printf("������ͼ����:");
			scanf("%d", &book_num);

			for (pList->p_b; pList->p_b->next != NULL; pList->p_b = pList->p_b->next)
			{
				if (pList->p_b->Book_Number == book_num)
				{
					break;
				}
			}

			pList->p_r->Status = 1;
			pList->p_b->Status = 1;

			for (pList->p_borrow; pList->p_borrow->next != NULL; pList->p_borrow = pList->p_borrow->next) {}

			borrow* q = (borrow*)malloc(sizeof(borrow));

			assert(q);

			time(&timep);
			t = localtime(&timep);

			q->tm_year = t->tm_year;
			q->tm_yday = t->tm_yday;

			q->reader_b_num = reader_num;
			q->book_b_num = book_num;

			int flag = 0;
			printf("��ѡ�����ʱ�䣺1.һ���� 2.������:");
			scanf("%d", &flag);

			if (flag == 1)
			{
				q->Duration = 30;
			}
			else if (flag == 2)
			{
				q->Duration = 60;
			}

			pList->p_borrow->next = q;
			pList->p_borrow = q;
			q->next = NULL;
		}
	}
}

void Return_Borrow(List* pList)
{
	char yes_no = '\0';
	int reader_num = 0, book_num = 0;

	system("cls");

	printf("���飺\n");

	printf("��������߱��:");
	scanf("%d", &reader_num);

	pList->p_r = pList->head_r->next;

	for (pList->p_r; pList->p_r->next != NULL; pList->p_r = pList->p_r->next)
	{
		if (pList->p_r->Reader_Number == reader_num)
		{
			break;
		}
	}

	borrow* q = pList->head_borrow;
	pList->p_borrow = pList->head_borrow->next;

	for (q, pList->p_borrow; pList->p_borrow->next != NULL; q = q->next, pList->p_borrow = pList->p_borrow->next)
	{
		if (pList->p_borrow->reader_b_num == reader_num)
		{
			break;
		}
	}

	book_num = pList->p_borrow->book_b_num;

	for (pList->p_b; pList->p_b->next != NULL; pList->p_b = pList->p_b->next)
	{
		if (pList->p_b->Book_Number == book_num)
		{
			break;
		}
	}

	pList->p_r->Status = 0;
	pList->p_b->Status = 0;

	q->next = pList->p_borrow->next;

	free(pList->p_borrow);
}

void Renew_Borrow(List* pList)
{
	char yes_no = '\0';
	int reader_num = 0;
	time_t timep = 0;
	struct tm* t;
	struct tm t1;

	system("cls");

	printf("���裺\n");

	printf("��������߱��:");
	scanf("%d", &reader_num);

	pList->p_r = pList->head_r->next;

	for (pList->p_r; pList->p_r->next != NULL; pList->p_r = pList->p_r->next)
	{
		if (pList->p_r->Reader_Number == reader_num)
		{
			break;
		}
	}

	pList->p_borrow = pList->head_borrow->next;

	for (pList->p_borrow; pList->p_borrow->next != NULL; pList->p_borrow = pList->p_borrow->next)
	{
		if (pList->p_borrow->reader_b_num == reader_num)
		{
			break;
		}
	}

	time(&timep);
	t = localtime(&timep);

	t1 = *t;

	int t2 = 0;

	t2 = t1.tm_year - pList->p_borrow->tm_year;

	if (t2 > 0)
	{
		t1.tm_yday += (t2 * 365);
	}

	pList->p_borrow->Duration -= (t1.tm_yday - pList->p_borrow->tm_yday);

	int flag = 0;
	printf("��ѡ�����ʱ�䣺1.һ���� 2.������:");
	scanf("%d", &flag);

	if (flag == 1)
	{
		pList->p_borrow->Duration += 30;
	}
	else if (flag == 2)
	{
		pList->p_borrow->Duration += 60;
	}
}

void Search_Book_Borrow(List* pList)
{
	system("cls");
	
	int book_num = 0;

	printf("������ͼ����:");
	scanf("%d", &book_num);

	for (pList->p_b; pList->p_b->next != NULL; pList->p_b = pList->p_b->next)
	{
		if (pList->p_b->Book_Number == book_num)
		{
			break;
		}
	}

	printf("ͼ��: %-11d %-11s %d\n", pList->p_b->Book_Number, pList->p_b->name, pList->p_b->Status);
}

void Search_Reader_Borrow(List* pList)
{
	system("cls");

	int reader_num = 0, book_num = 0;

	printf("��������߱��:");
	scanf("%d", &reader_num);

	pList->p_r = pList->head_r->next;

	for (pList->p_r; pList->p_r->next != NULL; pList->p_r = pList->p_r->next)
	{
		if (pList->p_r->Reader_Number == reader_num)
		{
			break;
		}
	}

	pList->p_borrow = pList->head_borrow->next;

	for (pList->p_borrow; pList->p_borrow->next != NULL; pList->p_borrow = pList->p_borrow->next)
	{
		if (pList->p_borrow->reader_b_num == reader_num)
		{
			break;
		}
	}

	book_num = pList->p_borrow->book_b_num;

	for (pList->p_b; pList->p_b->next != NULL; pList->p_b = pList->p_b->next)
	{
		if (pList->p_b->Book_Number == book_num)
		{
			break;
		}
	}

	printf("����: %-11d %-11s %-11d %-11d %-11s\n", pList->p_r->Reader_Number, pList->p_r->name, pList->p_r->Status, pList->p_b->Book_Number, pList->p_b->name);
}