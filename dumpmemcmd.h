#ifndef DUMPMEMCMD_H
#define DUMPMEMCMD_H

// derived from class notes on Jan 30, 2013

#include "cmdproc.h"
#include "iomanip.h"

class DumpMemCmd : public Cmd
{
	public:
/*ctor*/ 	DumpMemCmd (const char * name)
/*asgn*/	: Cmd(name) {}

/*fucn*/virtual const char * parse (istream& is, ostream& os)
   	{
      		size_t begin_addr;		
      		size_t end_addr;
		size_t current_addr = begin_addr;

		// User must enter start addres
      		if (!(is >> hex >> begin_addr))
			return "Need start address in hex";

		// If user does not enter end address, create a default
      		if (!(is >> hex >> end_addr))
			end_addr = begin_addr + 0x40;
		
		// User must enter an end address larger than the start address
		if (begin_addr > end_addr)
			return "End address must be larger than start address";

		// End address cannot be more than 320 bytes larger than start
		if (end_addr > (begin_addr + 320))
		{
			os << endl << "Dump command displays a maximum of 10 lines";
			end_addr = (begin_addr + 304);
		}
	
		// line feed after user data entry.		
		os << hex << endl;

		// write to terminal in 16 byte blocks
		for (current_addr = (begin_addr & 0xFFF0); current_addr < end_addr; current_addr += 16)
		{
		   os << hex << current_addr << ": ";

		// Write 16 words is blocks of 4 separated by a ' - '		   
		   for (int i = 0; i < 4; i++)
		   {
		      for (int j = 0; j < 4; j++)
		      {
		        os << hex << setw(2) << setfill('0') << int(*(reinterpret_cast<char*>(current_addr++))) << " ";
		      }

		// skip the ' - ' if this is the last group of four bytes
		        if (i < 3)
			   os << hex << setw (2) << "- ";
		   } 

		// Now write the same data but as ascii
		   current_addr -= 16;
		   os << "    ";
		   char c;

		   
		   for (int i = 0; i < 16; i++)
		   {
		       c =  *(reinterpret_cast<char*>(current_addr++));
		       (c >= ' ' && c <= '~') ? os << c : os << '.';
		   }
		   os << endl;
		}
		return 0;
  	}

	~DumpMemCmd(){}
};

#endif
