#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "Main.h"

int main(int argc, char const* argv[])
{
	char yes_no = '\0';

	do
	{
		Main_Menu();

		printf("请做出选择：Y/N\n");

		do
		{
			yes_no = getch();
		} while (yes_no != 'Y' && yes_no != 'y' && yes_no != 'N' && yes_no != 'n');//内循环验证yes_no只能接收"Y""y""N""n"中的一个
	} while (yes_no == 'Y' || yes_no == 'y');//请循环输入以便显示菜单:

	return 0;
}