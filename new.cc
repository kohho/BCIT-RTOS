#include "new.h"
#include "malloc.h"

void * operator new ( size_t size )
{
   void * MemPtr = malloc( size );
   if (!(MemPtr))
	asm ( "jmp _start");
   return  ( MemPtr );
}

void * operator new[] (size_t size)
{
   void * MemPtr = malloc( size );
   if (!(MemPtr))
	asm ( "jmp _start");
   return  ( MemPtr );
}

void operator delete ( void* p1 )
{
   free(p1);
}

void operator delete[] ( void* p1 )
{
   free( p1 );
}

