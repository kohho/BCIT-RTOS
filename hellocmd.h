#ifndef HELLOCMD_H
#define HELLOCMD_H

#include "cmdproc.h"

/*
stack	  base class   	Derived   
======	  ==========   ==========   
*----* <--- Cmd <----- HelloCmd
*----* <--- Cmd <----- HelloCmd
*----* <--- Cmd <----- HelloCmd
*----* <-------------- HelloCmd
*----* <-------------- HelloCmd
*----* <-------------- HelloCmd
*/

class HelloCmd : public Cmd
{
	public:
		HelloCmd (const char * name)				// ctor - defines a pointer, name
	: 	Cmd (name) {}						// ctor - base class. Does nothing
   		virtual const char * parse (istream&, ostream& os)	// note that we do not include a variable
		{							// name for istream& because we do not 
			os << endl << "Hello, World!";			// plan to use it.
			return 0;
   		}
		~HelloCmd(){}						// dtor - does nothing
};

#endif

