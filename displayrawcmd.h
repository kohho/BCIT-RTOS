#ifndef DISPLAYRAW_H
#define DISPLAYRAW_H

#include "cmdproc.h"
#include "ltc1404.h"
#include "iomanip.h"

class DisplayRawCmd : public Cmd
{
   Ltc1404& ltc;
	public:
		DisplayRawCmd (const char * name, Ltc1404& l)			// ctor - defines a pointer, name
	: 	Cmd (name), ltc(l) {}						// ctor - base class. Does nothing
   		virtual const char * parse (istream&, ostream& os)		// note that we do not include a variable
		{								// name for istream& because we do not 
			os << endl << "Raw value from A/D: " << ltc.readRaw();	// plan to use it.
			return 0;
   		}
		~DisplayRawCmd(){}						// dtor - does nothing
};

#endif

