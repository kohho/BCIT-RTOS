// Derived from March 20, 2013 class notes

#ifndef SPI_H
#define SPI_H

#include "nocopy.h"	// for the mutex
#include "task.h"

/******************************************************************************
*	Class:		Spi
*	Description:  	Serial peripheral interface
*******************************************************************************/
class Spi : private NoCopy
{
   Mutex mutex;		// allows sharing of SPI
   virtual void put ( const void * buf, int bits ) = 0;
   virtual void get ( void * buff, int bits ) = 0;

   protected:		
      Spi () {}
      virtual ~Spi () {}

   public:
      class Sess
      {
	Spi& spi;	// an SPI device
	Mutex :: Lock lock;

	public:
	   Sess ( Spi& s) : spi ( s), lock ( spi.mutex ) {}

	   void put ( const void * buf, int len )
	   {
	      spi.put (buf, len );
	   }

	   void get ( void * buf, int len )
	   {
	      spi.get ( buf, len );
	   }

      };
      friend class Sess;
};
#endif

