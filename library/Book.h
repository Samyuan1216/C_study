#ifndef _Book
#define _Book

#include "Main.h"

typedef struct _book
{
	char name[10];

	int Book_Number;

	int Status;

	struct _book* next;
} book;

#endif // !_Book