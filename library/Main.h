#ifndef _Main_Menu
#define _Main_Menu

#include "Reader.h"
#include "Book.h"
#include "Borrow.h"

typedef struct _list
{
	reader* head_r;
	reader* p_r;

	FILE* fp_r;

	book* head_b;
	book* p_b;

	FILE* fp_b;

	borrow* head_borrow;
	borrow* p_borrow;

	FILE* fp_borrow;
} List;

void Main_Menu();

void Menu_Choose();

void Menu_Reader(List* pList);

void Surf_Reader(List* pList);

void Add_Reader(List* pList);

void Delete_Reader(List* pList);

void Change_Reader(List* pList);

void Loss(List* pList);

void Bubble_Sort_R(List* pList);

void Menu_Book(List* pList);

void Add_Book(List* pList);

void Delete_Book(List* pList);

void Change_Book(List* pList);

void Surf_Book(List* pList);

void Bubble_Sort_B(List* pList);

void Menu_Borrow(List* pList);

void Borrow_Borrow(List* pList);

void Return_Borrow(List* pList);

void Renew_Borrow(List* pList);

void Search_Book_Borrow(List* pList);

void Search_Reader_Borrow(List* pList);

#endif // _Main_Menu