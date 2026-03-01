#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "Main.h"

void Main_Menu()
{
	char choose = '\0', yes_no = '\0';

	do
	{
		system("cls");//������������

		printf("         |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                                                            |\n");
		printf("         |                           ���˵�                           |\n");
		printf("         |                                                            |\n");
		printf("         |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
		printf("         |                              |                             |\n");
		printf("         |            1.ѡ��            |             0.�˳�          |\n");
		printf("         |                              |                             |\n");
		printf("          ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ \n");

		choose = getch();//������ַ�����ʾ����Ļ�������ַ���������س���

	
		if (choose == '1')
		{
			Menu_Choose();
		}
		else if (choose == '0')
		{
			exit(0);
		}
	} while (choose != '1' && choose != '0');
}