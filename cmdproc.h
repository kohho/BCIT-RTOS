#ifndef CMDPROC_H
#define CMDPROC_H

#include "iomanip.h"  // includes iostream.h.  Look in querbach directory
#include "iostream.h" // not called for in class notes but needed for streambuf
#include "stddef.h"   // for size_t
#include "string.h"
#include "nocopy.h"
#include "task.h"

class Cmd : private NoCopy  // we don't want to think of the implications of copying this class
{
	private:
		const char * name;	//characters in string can't be changed

	public: 
		Cmd (const char * n)	// base class - ctor
		: name (n) {}		// assign n to name (i believe), and do nothing i.e. {}

		bool match (istream& is)
		{
			char buf[20];   // holds current command
			return (is >> setw (sizeof(buf)) >> buf && strcmp (buf, name) == 0);
	
			// get a token from is, compare with name
			// '==0' means: they are the same
			// setw tells istream to limit # of chars to bring in (limit buffer size)
		}

		virtual const char * parse (istream&, ostream&) = 0;  // optional error message

		virtual ~Cmd() {}
};

class CmdProc//, private NoCopy
{
   private:
   streambuf * sbuf;
   const char * prompt;
   void getLine (char * buf, size_t len);

   public:
   void present (Cmd * menu[]);		// menu is an array of pointers to commands

   CmdProc (streambuf * sb, const char * p)
   : sbuf (sb), prompt (p) 
   {
   }					// caller (CmdProc) goes from running to ready
};

#endif
