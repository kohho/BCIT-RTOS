#ifndef SETPWMCMD_H
#define SETPWMCMD_H

#include "cmdproc.h"
#include "pwm.h"

/*
stack	  base class   	Derived   
======	  ==========   ==========   
*----* <--- Cmd <----- SetPwmCmd
*----* <--- Cmd <----- SetPwmCmd
*----* <--- Cmd <----- SetPwmCmd
*----* <-------------- SetPwmCmd
*----* <-------------- SetPwmCmd
*----* <-------------- SetPwmCmd
*/

class SetPwmCmd : public Cmd
{
   PwmChannel& chan;

   public:
	SetPwmCmd (const char * name, PwmChannel& c)			// ctor - defines a pointer, name
		:  Cmd (name), chan (c)	    		       		// ctor - base class. Does nothing
	{
	}

	virtual const char * parse (istream& is, ostream&)	        // note that we do not include a variable
	{							
	   float duty;
	   // User must enter duty cycle    		   
	   if (!(is  >> duty))
	      return "Need PWM duty cycle";

	   if ( duty < -1 || duty > 1)
	      return "Need PWM duty cycle within -1 to 1 range";

	   // need to set Pwm Duty here
	   chan.SetDuty(duty);
		   
	   return "PWM Duty cycle set successfully !";
   	}

	~SetPwmCmd(){}							// dtor - does nothing
};

#endif

