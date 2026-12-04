#ifndef DISPLAYCURRENTCMD_H
#define DISPLAYCURRENTCMD_H

#include "cmdproc.h"
#include "a2d.h"

class DisplayCurrentCmd : public Cmd
{
   A2D a2d;							// create an object - initialize
   public:
   DisplayCurrentCmd (const char * name)			// ctor - defines a pointer, name
   : Cmd (name) {}						// ctor - base class. Does nothing
   virtual const char * parse (istream&, ostream& os)		// note that we do not include a variable
   {								// name for istream& because we do not 
      os << endl << "TEC current is: " << a2d.a2dread(0);		// plan to use it.
      os << endl << "RES current is: " << a2d.a2dread(1);
      return 0;
   }
   
   ~DisplayCurrentCmd(){}					// dtor - does nothing
};

#endif

