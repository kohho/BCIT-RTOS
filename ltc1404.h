#ifndef LTC1404_H
#define LTC1404_H

#include "chipio.h"
#include "spi.h"

/******************************************************************************
*	Class:		Ltc1404 : Task 
*	Description:  	LTC1404 class derived from Task
*******************************************************************************/
class Ltc1404 : public Task
{
   Spi& spi;						// SPI to A/D
   static const int selmask = 1 << 7;			// CS mask in port s

   // A/D conversion O/P format
   static const int offset = 2;				// # of junk msb bits
   static const int validBits = ((~0) << ( 16-12 ));	// valid bits mask
   static const int jamBit = (~validBits +1) >> 1;	// jam bit

   // Conversion & filtering
   static const int filterConst = 128;			// 'f' in our formula
   static const float vref = 2.048;			// A/D reference voltage

   mutable Mutex mutex;					// serialization between task & client
   int raw;						// latest raw meas. as fraction of full scale
   float filt;						// latest filtered meas. as fraction of full scale

   // session class ( does a measurement)
   class Sess : public Spi :: Sess
   {
      public:
       Sess ( Spi& );
      ~Sess ();
       int measure ();					// read A/D
   };

   virtual void main ();				// filtering task

   public:
   Ltc1404 ( size_t stackSize, int priority, Spi& s);
   virtual ~Ltc1404 ();

   float read () const;					// read filtered meas - one method to the outside world;
   int readRaw () const;				// read the raw value
};

#endif

