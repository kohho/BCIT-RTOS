// Derived from March 20, 2013 class notes

#ifndef HC12SPI_H
#define HC12SPI_H

#include "chipio.h"
#include "spi.h"

class Hc12Spi : public Spi
{
   volatile spiport& port;	// SPI port hardware
   virtual void put ( const void * buf, int bits )
   {
      const char * p = static_cast < const char * > (buf);
      
      for ( int i = 0; i < bits/8; i++)
      {
	port.spdr = *p++;	// send one byte
	while ((port.spsr & port.spif) == 0 )
		;
      }
   }

   virtual void get ( void * buf, int bits )
   {
      char * p = static_cast < char * > ( buf );

      for (int i = 0; i < bits/8; i++ )
      {
	port.spdr = 0;		// swap byte with target
	while ((port.spsr & port.spif) == 0 )
		;

	*p++ = port.spdr;
      }
   }

   public:
   
   Hc12Spi ( volatile spiport& s )
   : port ( s )
   {
      ddrs |= 0xE0;		// turn on chip select, clk, data as outputs
      port.spcr1 = port.spe | port.mstr | port.cpha;
      port.spdr = 0;
   }

   virtual ~Hc12Spi ()
   {
      port.spcr1 = port.cpha;
   }
};


#endif
