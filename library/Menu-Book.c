#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <assert.h>
#include "Main.h"

void Menu_Book(List* pList)
{
	char choose = '\0';

	do
	{
		system("cls");//������������

		printf("         |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                                                            |\n");
		printf("         |                         ͼ������Ӳ˵�                     |\n");
		printf("         |                                                            |\n");
		printf("         |~~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                    |                   |                   |\n");
		printf("         |     1.����ͼ��     |    2.ɾ��ͼ��     |    3.�޸�ͼ��     |\n");
		printf("         |                    |                   |                   |\n");
		printf("         |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                              |                             |\n");
		printf("         |        4.�������ͼ��        |          0.�����ϼ�         |\n");
		printf("         |                              |                             |\n");
		printf("          ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ \n");

		choose = getch();//������ַ�����ʾ����Ļ�������ַ���������س���

		switch (choose)
		{
			case '1':
				Add_Book(pList);
				break;
			case '2':
				Delete_Book(pList);
				break;
			case '3':
				Change_Book(pList);
				break;
			case '4':
				Surf_Book(pList);
				break;
			case '0':
				Menu_Choose();
				break;
		}
	} while (choose != '1' && choose != '2' && choose != '3' && choose != '4' && choose != '0');
}