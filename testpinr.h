#ifndef TESTPINR_H	// include guard starts
#define TESTPINR_H	// every .h file

#include "chipio.h"

class TestPinR
{
    volatile char& data;
    volatile char& dir;
    char mask;

    public:
    	TestPinR (volatile char& da, volatile char& di, int bit)
    :	data(da), dir(di), mask(1<<bit)
    	{
		this -> dir |= mask;
    	}

    	void raise ()
    	{
		data |= mask;
    	}

    	void lower ()
    	{
		data &= ~mask;
    	}

   	 ~TestPinR ()
  	{
		dir &= ~mask;
   	}			
};	
#endif

