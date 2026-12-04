#include "chipio.h"
#include "scibuf.h"

#ifndef HC12SCI_H
#define HC12SCI_H

/* We are defining a method of organizing memory here.  No memory has been allocated

We say: Hc12Sci is an organization of memory (class) derived from the previously defined
class called SciBuf

SciBuf is defined in scibuf.h.  SciBuf is itself derived from the base class streambuf
We could say:

Class 'Hc12Sci' is derived from 'SciBuf' which is derived from the base class,'streambuf'

stack	  base class   Derived   Derived
======	  ==========   =======   =======
*----* <- streambuf <- scibuf <- Hc12Sci
*----* <- streambuf <- scibuf <- Hc12Sci
*----* <- streambuf <- scibuf <- Hc12Sci
*----* <-------------- scibuf <- Hc12Sci
*----* <-------------- scibuf <- Hc12Sci
*----* <-------------- scibuf <- Hc12Sci
*----* <------------------------ Hc12Sci
*----* <------------------------ Hc12Sci
*----* <------------------------ Hc12Sci

*/

class Hc12Sci : public SciBuf
{
   volatile sciport& sci;
   virtual bool poll ();	// virtual: can be re-defined by derived class
   virtual char recv ();	// we are just defining prototypes here.  
   virtual void send ( char );	// hc12sci.cc has the actual declarations

   public:

   Hc12Sci (volatile sciport& s, size_t rxlen, size_t txlen);	// prototype ctor

   virtual ~Hc12Sci();						// prototype dtor
};

#endif
