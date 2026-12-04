#ifndef HELPCMD_H
#define HELPCMD_H

#include "cmdproc.h"

class HelpCmd : public Cmd
{
	public:
		HelpCmd (const char * name)				// ctor - defines a pointer, name
	: 	Cmd (name) {}						// ctor - base class. Does nothing
   		virtual const char * parse (istream&, ostream& os)	// note that we do not include a variable
		{							// name for istream& because we do not 
			os << endl << "Hello - writes Hello, world";	// plan to use it.
			os << endl << "Dump - dump memory to the screen";
			os << endl << "SetTec - set duty cycle for Tec";
			os << endl << "GetTec - display duty cycle for Tec";
			os << endl << "SetRes - set duty cycle for Res";
			os << endl << "GetRes - display duty cycle for Res";
			os << endl << "GetTherm - display thermal flags";
			os << endl << "GetCurr - display current";
			os << endl << "GetRaw - display raw A/D data";
			os << endl << "GetFil - display filtered A/D data";
			os << endl << "GetP - display the Pgain";
			os << endl << "Help - list of commands";
			return 0;
   		}
		~HelpCmd(){}						// dtor - does nothing
};

#endif

