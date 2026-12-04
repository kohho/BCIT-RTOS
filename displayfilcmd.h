#ifndef DISPLAYFIL_H
#define DISPLAYRIL_H

#include "cmdproc.h"
#include "ltc1404.h"
#include "iomanip.h"

class DisplayFilCmd : public Cmd
{
   Ltc1404& ltc;
	public:
		DisplayFilCmd (const char * name, Ltc1404& l)				// ctor - defines a pointer, name
	: 	Cmd (name), ltc(l) {}							// ctor - base class. Does nothing
   		virtual const char * parse (istream&, ostream& os)		// note that we do not include a variable
		{								// name for istream& because we do not 
			os << endl << "Filtered value from A/D: " << setprecision(3) << ltc.read();	// plan to use it.
			return 0;
   		}
		~DisplayFilCmd(){}						// dtor - does nothing
};

#endif

