#ifndef DISPLAYPGAINCMD_H
#define DISPLAYPGAINCMD_H

#include "cmdproc.h"
#include "servo.h"


class DisplayPgainCmd : public Cmd
{
   Servo& servo;
   public:
   DisplayPgainCmd (const char * name, Servo& s)				// ctor - defines a pointer, name
   : Cmd (name), servo(s) {}						// ctor - base class. Does nothing
   virtual const char * parse (istream&, ostream& os)	// note that we do not include a variable
   {	
 //     Servo :: Params p ( servo );						// Create a Params object called p, I think
      os << endl << "Pgain value: " << setprecision(3) << 12345.67 ;		// DEBUG
      return 0;
   }
   
   ~DisplayPgainCmd(){}						// dtor - does nothing
};

#endif

