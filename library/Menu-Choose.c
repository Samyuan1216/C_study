//消除C6031警告
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)
#pragma warning(disable:6031)

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "Main.h"
#include "File.h"
#include "Node.h"

void Menu_Choose()
{
	List list = { NULL,NULL,NULL,NULL,NULL,NULL };

	Head_Node_R(&list);
	Head_Node_B(&list);
	Head_Node_Borrow(&list);

	FILE_R_Create(&list);
	FILE_B_Create(&list);
	FILE_Borrow_Create(&list);

	FILE_R_Read(&list);
	FILE_B_Read(&list);
	FILE_Borrow_Read(&list);

	char choose = '\0';

	do
	{
		system("cls");//调用清屏函数

		printf("         |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                                                            |\n");
		printf("         |                            选择                            |\n");
		printf("         |                                                            |\n");
		printf("         |~~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                    |                   |                   |\n");
		printf("         |     1.读者管理     |    2.图书管理     |    3.流通管理     |\n");
		printf("         |                    |                   |                   |\n");
		printf("          ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ \n");

		choose = getch();//输入的字符不显示在屏幕，输入字符后不需输入回车符

		switch (choose)
		{
			case '1':
				Menu_Reader(&list);
				break;
			case '2':
				Menu_Book(&list);
				break;
			case '3':
				Menu_Borrow(&list);
				break;
		}
	} while (choose != '1' && choose != '2' && choose != '3');

	FILE_R_Write(&list);
	FILE_B_Write(&list);
	FILE_Borrow_Write(&list);
}