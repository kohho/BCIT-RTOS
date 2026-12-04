#ifndef DISPLAYPWMCMD_H
#define DISPLAYPWMCMD_H

#include "cmdproc.h"
#include "iomanip.h"
#include "iostream.h"

class DisplayPwmCmd : public Cmd
{
   PwmChannel& chan;
   
   public:
      DisplayPwmCmd (const char * name, PwmChannel& c)		// ctor - defines a pointer, name
      : Cmd (name), chan(c)					// ctor - base class. Does nothing
      {
      }
  
      virtual const char * parse (istream&, ostream& os)	// note that we do not inc. a variable
      {								// name for istream& because we do not 			
	os << endl << "Duty cycle is: " << setprecision(3) << chan.GetDuty();	// plan to use it.
	return 0;
      }

      ~DisplayPwmCmd() 						// dtor - does nothing
      {
      }
};

#endif

