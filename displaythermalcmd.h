#ifndef DISPLAYTHERMALCMD_H
#define DISPLAYTHERMAL_H

#include "cmdproc.h"
#include "pwm.h"

// 
class DisplayThermalCmd : public Cmd
{
   PwmChannel& chantec;
   PwmChannel& chanres;

   public:
   DisplayThermalCmd (const char * name, PwmChannel& c, PwmChannel& d)	// ctor - defines a pointer, name
   : Cmd (name), chantec (c), chanres (d)
   {
   }									// ctor - base class. Does nothing

   virtual const char * parse (istream&, ostream& os)			// note that we do not include a variable
   {									// name for istream& because we do not 
      os << endl << "TEC thermal flag is: " << chantec.GetFlag();	// plan to use it.
      os << endl << "RES thermal flag is: " << chanres.GetFlag();
      return 0;
   }

   ~DisplayThermalCmd(){}						// dtor - does nothing
};

#endif

