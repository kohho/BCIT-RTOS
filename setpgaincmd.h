#ifndef SETPGAINCMD_H
#define SETPGAINCMD_H

#include "cmdproc.h"
#include "servo.h"


class SetPgainCmd : public Cmd
{
   Servo& servo;

   public:
   SetPgainCmd (const char * name, Servo& s)			// ctor - defines a pointer, name
   : Cmd (name), servo(s) {}					// ctor - base class. Does nothing
   virtual const char * parse (istream& is, ostream&)	// note that we do not include a variable
   {
      float p;
      
	// User must enter pgain value
	   if (!(is  >> p))
	      return "Must enter pgain value";

	   if ( p < -100 || p > 100)
	      return "Pgain value must be between -100 and 100";

//		servo :: Params . pGain = p;
//		servo :: Params :: pGain = p;
		Servo :: Params ( pGain );
//		Servo :: Params p ( servo );
		   
	   return "setPoint successfully set!";
   }
   
   ~SetPgainCmd(){}						// dtor - does nothing
};

#endif

