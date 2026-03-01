#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <assert.h>
#include "Main.h"

void Menu_Borrow(List* pList)
{
	char choose = '\0';

	do
	{
		system("cls");//������������

		printf("         |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                                                            |\n");
		printf("         |                         ��ͨ�����Ӳ˵�                     |\n");
		printf("         |                                                            |\n");
		printf("         |~~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                    |                   |                   |\n");
		printf("         |       1.����       |      2.����       |      3.����       |\n");
		printf("         |                    |                   |                   |\n");
		printf("         |~~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                    |                   |                   |\n");
		printf("         |     4.ͼ�����     |   5.��ѯ���ļ�¼  |    0.�����ϼ�     |\n");
		printf("         |                    |                   |                   |\n");
		printf("          ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ \n");

		choose = getch();//������ַ�����ʾ����Ļ�������ַ���������س���

		switch (choose)
		{
			case '1':
				Borrow_Borrow(pList);
				break;
			case '2':
				Return_Borrow(pList);
				break;
			case '3':
				Renew_Borrow(pList);
				break;
			case '4':
				Search_Book_Borrow(pList);
				break;
			case '5':
				Search_Reader_Borrow(pList);
				break;
			case '0':
				Menu_Choose();
				break;
		}
	} while (choose != '1' && choose != '2' && choose != '3' && choose != '4' && choose != '5' && choose != '0');
}