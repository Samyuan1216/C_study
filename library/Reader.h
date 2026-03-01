#ifndef _Reader
#define _Reader

#include "Main.h"

typedef struct _reader
{	
	char name[10];

	int Reader_Number;

	int Loss;

	int Status;

	struct _reader* next;
} reader;

#endif // !Reader