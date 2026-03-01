#ifndef _Borrow
#define _Borrow

#include <time.h>
#include "Main.h"

typedef struct _borrow
{
	int reader_b_num;

	int book_b_num;

	int tm_year;

	int tm_yday;

	int Duration;

	struct _borrow* next;
} borrow;

#endif // !_Borrow