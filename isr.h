// derived from Feb 6, 2013 class notes
#ifndef ISR_H
#define ISR_H

#include "nocopy.h"
#include "iomanip.h"
#include "iostream.h"
#include "cmdproc.h"

class Isr : private NoCopy
{
	class Ictlr& ictlr;			// my interrupt contoller
	int index;				// my slot in interrupt controller

	virtual void handler () = 0;

	friend class Ictlr;			// has access to ISR rpivate members

	protected:

	Isr (class Ictlr&, int index);
	
	virtual ~Isr();
};

class Ictlr : private NoCopy
{
	int length;				// length of table of ISR's
	class Isr ** isrTbl;

	protected:
	void runHandler (int index)		// look up ISR, call its handler
	{
		if (isrTbl [index])
			isrTbl [index] -> handler ();
		else 
		{
			;			// fatal error
		}
	}

	public:
		Ictlr (int len);
		~Ictlr ();

	void attach (Isr *);
	void detach (Isr *);
};

#endif
