#include "hc12sci.h"
#include "scibuf.h"
#include "task.h"

//       |-----Define class functions   
//	 |			  begin field initializations ------|
Hc12Sci :: Hc12Sci (volatile sciport& s, size_t rxlen, size_t txlen) :
SciBuf (rxlen, txlen), sci (s)
{
   sci.sccr2 |= (sci.re | sci.te);
}

// Declare dtor for class Hc12Sci
Hc12Sci :: ~Hc12Sci()
{
   sci.sccr2 &= ~(sci.re|sci.te);
}

bool Hc12Sci :: poll () // is a char avail without waiting?
{
   return (sci.scsr1 & sci.rdrf);
}

char Hc12Sci :: recv () // wait if necessary, receive 2 char
{
   while (!poll())
   {
    Task::yield();
   }
	
   return(sci.scdrl);
}

void Hc12Sci :: send (char c)
{
   while (!(sci.scsr1 & sci.tdre))
   {
      Task::yield();
   }
   sci.scdrl = c;
}
