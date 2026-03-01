#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <assert.h>
#include <time.h>
#include <string.h>
#include "Main.h"
#include "Book.h"

void Add_Book(List* pList)
{
	char yes_no = '\0';

	srand((unsigned int)time(0));

	for (pList->p_b; pList->p_b->next != NULL; pList->p_b = pList->p_b->next) {}

	do
	{
		system("cls");

		printf("����ͼ��:\n");

		char temp_n[10] = { '\0' };
		int code = 0;

		printf("    ������ͼ�����ƣ�");
		scanf("%s", temp_n);

		book* t = (book*)malloc(sizeof(book));

		assert(t);

		strcpy(t->name, temp_n);

		t->Status = 0;

		while (1)
		{
			code = 99 * rand() % 10000 + 20000;

			book* q = pList->head_b;

			for (q; q->next != NULL; q = q->next)
			{
				if (q->next->Book_Number == code)
				{
					break;
				}
			}

			if (q->next == NULL)
			{
				t->Book_Number = code;

				break;
			}
		}

		pList->p_b->next = t;
		pList->p_b = t;

		t->next = NULL;

		printf("Ҫ����������Y/N����\n");

		do
		{
			yes_no = getch();
		} while (yes_no != 'Y' && yes_no != 'y' && yes_no != 'N' && yes_no != 'n');
	} while (yes_no == 'Y' || yes_no == 'y');
}

void Delete_Book(List* pList)
{
	char yes_no = '\0';

	if (pList->head_b->next == NULL)
	{
		system("cls");

		printf("ɾ��ͼ��:\n");

		printf("    Ŀǰ��û��ͼ�顣\n");
	}
	else
	{
		do
		{
			system("cls");

			printf("ɾ��ͼ��:\n");

			if (pList->head_b->next == NULL)
			{
				printf("    Ŀǰ��û��ͼ�顣\n");

				break;
			}

			int temp_num = 0;

			printf("    ������ͼ���ţ�");
			scanf("%d", &temp_num);

			book* q = pList->head_b;
			pList->p_b = pList->head_b->next;

			for (q, pList->p_b; pList->p_b != NULL; q = q->next, pList->p_b = pList->p_b->next)
			{
				if (pList->p_b->Book_Number == temp_num)
				{
					q->next = pList->p_b->next;

					break;
				}
			}

			printf("Ҫ����ɾ����Y/N����\n");

			do
			{
				yes_no = getch();
			} while (yes_no != 'Y' && yes_no != 'y' && yes_no != 'N' && yes_no != 'n');
		} while (yes_no == 'Y' || yes_no == 'y');
	}
}

void Change_Book(List* pList)
{
	char yes_no = '\0';

	if (pList->head_b->next == NULL)
	{
		system("cls");

		printf("�޸�ͼ��:\n");

		printf("    Ŀǰ��û��ͼ�顣\n");
	}
	else
	{
		do
		{
			system("cls");

			printf("�޸�ͼ��:\n");

			if (pList->head_b->next == NULL)
			{
				printf("    Ŀǰ��û��ͼ�顣\n");

				break;
			}

			int temp_num = 0;

			printf("    ������ͼ���ţ�");
			scanf("%d", &temp_num);

			pList->p_b = pList->head_b->next;

			for (pList->p_b; pList->p_b != NULL; pList->p_b = pList->p_b->next)
			{
				if (pList->p_b->Book_Number == temp_num)
				{
					printf("    ��������ͼ������:");
					scanf("%s", pList->p_b->name);

					pList->p_b->Status = 0;

					break;
				}
			}

			printf("Ҫ�����޸���Y/N����\n");

			do
			{
				yes_no = getch();
			} while (yes_no != 'Y' && yes_no != 'y' && yes_no != 'N' && yes_no != 'n');
		} while (yes_no == 'Y' || yes_no == 'y');
	}
}

void Surf_Book(List* pList)
{
	system("cls");//������������

	printf("���ͼ��:\n");

	if (pList->head_b->next == NULL)
	{
		printf("    Ŀǰ��û��ͼ�顣\n");
	}
	else
	{
		printf("    ͼ���б�:\n");

		printf("	    ͼ����	ͼ������    �Ƿ����\n");

		Bubble_Sort_B(pList);

		pList->p_b = pList->head_b->next;

		assert(pList->p_b);

		int i = 1;
		for (pList->p_b; pList->p_b != NULL; pList->p_b = pList->p_b->next)
		{
			printf("    ͼ�� %d: %-11d %-11s %d\n", i, pList->p_b->Book_Number, pList->p_b->name, pList->p_b->Status);

			i++;
		}
	}
}
