//消除C6031警告
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)
#pragma warning(disable:6031)

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <assert.h>
#include "Main.h"

void Menu_Reader(List* pList)
{
	char choose = '\0';

	do
	{
		system("cls");//调用清屏函数

		printf("         |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                                                            |\n");
		printf("         |                         读者管理子菜单                     |\n");
		printf("         |                                                            |\n");
		printf("         |~~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                    |                   |                   |\n");
		printf("         |   1.浏览所有读者   |    2.新增读者     |    3.删除读者     |\n");
		printf("         |                    |                   |                   |\n");
		printf("         |~~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                    |                   |                   |\n");
		printf("         |     4.修改读者     |    5.证件挂失     |    0.返回上级     |\n");
		printf("         |                    |                   |                   |\n");
		printf("          ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ \n");

		choose = getch();//输入的字符不显示在屏幕，输入字符后不需输入回车符

		switch (choose)
		{
			case '1':
				Surf_Reader(pList);
				break;
			case '2':
				Add_Reader(pList);
				break;
			case '3':
				Delete_Reader(pList);
				break;
			case '4':
				Change_Reader(pList);
				break;
			case '5':
				Loss(pList);
				break;
			case '0':
				Menu_Choose();
				break;
		}
	} while (choose != '1' && choose != '2' && choose != '3' && choose != '4' && choose != '5' && choose != '0');
}