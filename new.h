#include "stddef.h"	// for size_t definitiion

#ifndef NEW_H
#define NEW_H

void* operator new ( size_t size );
void* operator new[] ( size_t size );
void operator delete ( void* );
void operator delete [] ( void* );

#endif
