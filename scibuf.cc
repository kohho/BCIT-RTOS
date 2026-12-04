// Derived from class notes on Jan 23, 2013
// remember, this is a cc file, we are DECLARING variables
// memory is being set aside and structured as per our instructions.

#include "scibuf.h"
#include "iostream.h"
#include "new.h"

#include "chipio.h"
#include "hc12sci.h"
#include "malloc.h"
#include "stddef.h"
#include "testpinr.h"
// #include "pure.h"

/*
:: scope operator (is used to define a member of a class from outside the class definition)
In this instance, I believe we are defining the constructor and the destructor
--- rxbuf, rxend, txbuf, and txend are defined in scibuf.h ---
--- This member function, SciBuf
*/
SciBuf :: SciBuf (size_t rxlen, size_t txlen) : // SciBuf takes as arguments rxlen and txlen
    rxbuf (new char [rxlen]),			// set up the rxbuf on the heap to be rxlen long
    rxend (rxbuf + rxlen),			// calculate the end location of rxbuf
    txbuf (new char [txlen]),			// set up the txbuf on the heap to be txlen long
    txend (txbuf + txlen)			// calculate the end location of txbuf
{
    setg (rxbuf, rxend, rxend);			// set up get area pointers ???
    setp (txbuf, txend);			// set up put area pointers ???
}
// end of SciBuf Constructor declaration

SciBuf :: ~SciBuf ()				
{
   delete rxbuf;
   delete txbuf;
}	
// end of SciBuf Desctructor declaration
    
int SciBuf :: underflow ()
{
  char * p = rxbuf;
  do
    *p++ =  recv();	// wait for input    
 
  while ((p < rxend) && poll());
  setg (rxbuf, rxbuf, p);
  return rxbuf[0];
}
   
int SciBuf :: sync ()
{
   for (char *p = txbuf; p < pptr(); p++)
       send (*p);

   setp (txbuf, txend);
   return (0);
}
   
int SciBuf :: overflow (int c)
{
   sync ();
   return (sputc(c));
}


bool SciBuf :: poll()
{
   return (true);
}

char SciBuf :: recv()
{
   return ('A');
}

void SciBuf :: send (char a)
{
}

