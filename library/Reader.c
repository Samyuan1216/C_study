//消除C6031警告
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)
#pragma warning(disable:6031)

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <assert.h>
#include <time.h>
#include <string.h>
#include "Main.h"
#include "Reader.h"

void Surf_Reader(List* pList)
{
	system("cls");//调用清屏函数

	printf("浏览读者:\n");

	if (pList->head_r->next == NULL)
	{
		printf("    目前还没有读者。\n");
	}
	else
	{
		printf("    读者列表:\n");

		printf("	    读者编号	读者姓名    是否挂失	是否借阅\n");

		Bubble_Sort_R(pList);

		pList->p_r = pList->head_r->next;

		assert(pList->p_r);

		int i = 1;
		for (pList->p_r; pList->p_r != NULL; pList->p_r = pList->p_r->next)
		{
			printf("    读者 %d: %-11d %-11s %-11d %d\n", i, pList->p_r->Reader_Number, pList->p_r->name, pList->p_r->Loss, pList->p_r->Status);

			i++;
		}
	}
}

void Add_Reader(List* pList)
{
	char yes_no = '\0';

	srand((unsigned int)time(0));

	for (pList->p_r; pList->p_r->next != NULL; pList->p_r = pList->p_r->next) {}

	do
	{
		system("cls");

		printf("新增读者:\n");

		char temp_n[10] = { '\0' };
		int code = 0;

		printf("    请输入读者姓名：");
		scanf("%s", temp_n);

		reader* t = (reader*)malloc(sizeof(reader));

		assert(t);

		strcpy(t->name, temp_n);

		t->Loss = 0;

		t->Status = 0;

		while (1)
		{
			code = 99 * rand() % 10000 + 10000;

			reader* q = pList->head_r;

			for (q; q->next != NULL; q = q->next)
			{
				if (q->next->Reader_Number == code)
				{
					break;
				}
			}

			if (q->next == NULL)
			{
				t->Reader_Number = code;

				break;
			}
		}

		pList->p_r->next = t;
		pList->p_r = t;

		t->next = NULL;

		printf("要继续添加吗（Y/N）？\n");

		do
		{
			yes_no = getch();
		} while (yes_no != 'Y' && yes_no != 'y' && yes_no != 'N' && yes_no != 'n');
	} while (yes_no == 'Y' || yes_no == 'y');
}

void Delete_Reader(List* pList)
{
	char yes_no = '\0';

	if (pList->head_r->next == NULL)
	{
		system("cls");

		printf("删除读者:\n");

		printf("    目前还没有读者。\n");
	}
	else
	{
		do
		{
			system("cls");

			printf("删除读者:\n");

			if (pList->head_r->next == NULL)
			{
				printf("    目前还没有读者。\n");

				break;
			}

			int temp_num = 0;

			printf("    请输入读者编号：");
			scanf("%d", &temp_num);

			reader* q = pList->head_r;
			pList->p_r = pList->head_r->next;

			for (q, pList->p_r; pList->p_r != NULL; q = q->next, pList->p_r = pList->p_r->next)
			{
				if (pList->p_r->Reader_Number == temp_num)
				{
					q->next = pList->p_r->next;

					break;
				}
			}

			printf("要继续删除吗（Y/N）？\n");

			do
			{
				yes_no = getch();
			} while (yes_no != 'Y' && yes_no != 'y' && yes_no != 'N' && yes_no != 'n');
		} while (yes_no == 'Y' || yes_no == 'y');
	}
}

void Change_Reader(List* pList)
{
	char yes_no = '\0';

	if (pList->head_r->next == NULL)
	{
		system("cls");

		printf("修改读者:\n");

		printf("    目前还没有读者。\n");
	}
	else
	{
		do
		{
			system("cls");

			printf("修改读者:\n");

			if (pList->head_r->next == NULL)
			{
				printf("    目前还没有读者。\n");

				break;
			}

			int temp_num = 0;

			printf("    请输入读者编号：");
			scanf("%d", &temp_num);

			pList->p_r = pList->head_r->next;

			for (pList->p_r; pList->p_r != NULL; pList->p_r = pList->p_r->next)
			{
				if (pList->p_r->Reader_Number == temp_num)
				{
					printf("    请输入新读者姓名:");
					scanf("%s", pList->p_r->name);

					pList->p_r->Loss = 0;

					pList->p_r->Status = 0;

					break;
				}
			}

			printf("要继续修改吗（Y/N）？\n");

			do
			{
				yes_no = getch();
			} while (yes_no != 'Y' && yes_no != 'y' && yes_no != 'N' && yes_no != 'n');
		} while (yes_no == 'Y' || yes_no == 'y');
	}
}

void Loss(List* pList)
{
	char yes_no = '\0';

	if (pList->head_r->next == NULL)
	{
		system("cls");

		printf("证件挂失:\n");

		printf("    目前还没有读者。\n");
	}
	else
	{
		do
		{
			system("cls");

			printf("证件挂失:\n");

			if (pList->head_r->next == NULL)
			{
				printf("    目前还没有读者。\n");

				break;
			}

			int temp_num = 0;

			printf("    请输入读者编号：");
			scanf("%d", &temp_num);

			pList->p_r = pList->head_r->next;

			for (pList->p_r; pList->p_r != NULL; pList->p_r = pList->p_r->next)
			{
				if (pList->p_r->Reader_Number == temp_num)
				{
					pList->p_r->Loss = !pList->p_r->Loss;

					break;
				}
			}

			printf("要继续修改吗（Y/N）？\n");

			do
			{
				yes_no = getch();
			} while (yes_no != 'Y' && yes_no != 'y' && yes_no != 'N' && yes_no != 'n');
		} while (yes_no == 'Y' || yes_no == 'y');
	}
}