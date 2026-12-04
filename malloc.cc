#include "malloc.h"
#include "stddef.h"

extern char heap_beg;
extern char heap_end;		// I don't believe we need heap_end, I'm not using it
extern char heap_lim;		// from "hc12-coff-ld -- verbose"

static char * freeptr = &heap_beg;

void* malloc(size_t size)
{
  if ((freeptr + size) < &heap_lim)
  {
	freeptr += size;
	return (freeptr - size);
  }
  else
   return (0);

}

void free (void*)
{

}
