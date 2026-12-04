#ifndef SCIBUF_H
#define SCIBUF_H

// derived from class notes on Jan 23, 2013

#include "stddef.h"					// size_t
#include "iostream.h"
// #include "pure.h"

#include "nocopy.h"					// avoids copying and assignment of class objects



// Defining a new class called SciBuf derived from streambuf

class SciBuf : public streambuf, private NoCopy 
{
	private:
   		char * rxbuf;				// begin and end
   		char * rxend;				// of receiver buff
   		char * txbuf;				// begin and end of
   		char * txend;				// transmit buffer

   		virtual bool poll() = 0;		// "virtual" + "= 0" means: MUST be defined by derived class
   		virtual char recv() = 0;		//  get a char
   		virtual void send(char) = 0;		//  send a char

	protected:
		virtual int overflow (int);
		virtual int underflow ();
		virtual int sync();

   		SciBuf (size_t rxlen, size_t txlen);	// ctor prototype
   		virtual ~SciBuf ();			// xtor prototype
};

#endif

