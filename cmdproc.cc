#include "ctype.h"
#include "cmdproc.h"
#include "strstream.h" 
#include "string.h"
#include "iostream.h"
#include "iomanip.h"
#include "testpinr.h"

void CmdProc :: getLine (char * buf, size_t len)
{
  istream is(sbuf);
  ostream os(sbuf);

  char* bp = &buf[0];
  char* ep = &buf[len - 1];

  while (true)
  {
    int c = is.get();
    switch (c)
    {
      case '\r':
      case '\n':
        *bp = 0;
        return;		

      case 'H' - 0x40:
        if (bp > buf)
        {
          os << "\b \b" << flush;
          --bp;
        }
        break;

      default:
        if (isprint(c) && bp < ep)
        {
          os << char(c) << flush;
          *bp++ = c;
        }
        break;
    }
  }
}

void CmdProc :: present (Cmd * menu[])
{
   while (true)
   {					
	ostream os(sbuf);  		// sbuf in command processor
	os << endl << prompt << flush;
	char buf [80];			// user's command line
	getLine (buf, sizeof (buf));
	if (buf[0] != 0)		// if not just cr
	{
	   const char * error = "unknown command";
	   for ( Cmd** cmd = &menu[0]; *cmd; cmd++)
	   {
	   	istrstream iss (buf);	//istream that fetches chars from an array
		if ((*cmd) -> match (iss))
		{
		   error = (*cmd) -> parse (iss, os);
		   break;
		}
	   }
	   if (error)
	      os << endl << "error " << error;
	}
   }
}


