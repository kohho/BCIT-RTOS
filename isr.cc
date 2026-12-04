// derived from Feb 6, 2013 class notes
#include "isr.h"

Isr :: Isr (Ictlr& ic, int i)
: ictlr (ic), index (i)
{
   ictlr.attach(this);
}

Isr :: ~Isr()
{
   ictlr.detach(this);
}

Ictlr :: Ictlr (int len)	// number of interrupt sources
: length (len), isrTbl (new Isr * [length])
{
   for (int i=0; i < length; i++)
	isrTbl [i] = 0;
}

Ictlr :: ~Ictlr()
{
   delete [] (isrTbl);
}

void Ictlr :: attach (Isr * isr)
{
   if (isr -> index < length)
   	isrTbl[isr -> index] = isr;
}

void Ictlr :: detach (Isr * isr)
{
   if (isr -> index < length)
	isrTbl [isr -> index] = 0;
}
