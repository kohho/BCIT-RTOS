// derived from March 20, 2013 class notes (audio available)

#include "timertask.h"
#include "ltc1404.h"

/******************************************************************************
*	Routine:	Ltc1404 :: Sess :: Sess
*	Description:  	Ctor - Session, need better description
*******************************************************************************/
Ltc1404 :: Sess :: Sess ( Spi& spi )
: Spi :: Sess ( spi )
{
   GlobalMask mask;		// protect port s
   ports |= selmask;		// set port s bit 7, cs
}

/******************************************************************************
*	Routine:	Ltc1404 :: Sess :: ~Sess
*	Description:  	Dtor - Session
*******************************************************************************/
Ltc1404 :: Sess :: ~Sess ()
{
   GlobalMask mask;
   ports &= ~selmask;		// drop cs line
}

/******************************************************************************
*	Routine:	Ltc1404 :: Sess :: measure
*	Description:  	Make measurement
*******************************************************************************/
int Ltc1404 :: Sess :: measure ()
{
   int buf;
   get ( &buf, sizeof ( buf ) * 8 );	// calls Hc12Spi :: get ()

   buf <<= offset;			// discard ms bits
   buf &= validBits;			// discard ls bits
   buf |= jamBit;			// set '..100'
   
   return buf;
}

/******************************************************************************
*	Routine:	Ltc1404 :: Ltc1404
*	Description:  	Ctor - set up the LTC1404 A/D converter
*******************************************************************************/
Ltc1404 :: Ltc1404 ( size_t stackSize, int priority, Spi& s )
: Task ( stackSize, priority ), spi ( s )
{
   {					// curly brackets to limit scope of GlobalMask
      GlobalMask mask;
      ddrs |= selmask;
   }					// GlobalMask goes out of scope here

   filt = Sess ( spi ).measure ();	// Gets 1st measure as starting point
   fork ();
}

/******************************************************************************
*	Routine:	Ltc1404 :: ~Ltc1404
*	Description:  	Dtor - take down the LTC1404 A/D converter
*******************************************************************************/
Ltc1404 :: ~Ltc1404()
{
   GlobalMask mask;
   ddrs &= ~selmask;
}

/******************************************************************************
*	Routine:	Ltc1404 :: main
*	Description:  	not quite sure
*******************************************************************************/
void Ltc1404 :: main ()
{
   while ( true )
   {
      TimerTask :: delay ( 100 );
      Mutex :: Lock lock ( mutex );	// protect filt from client
      raw = Sess ( spi ).measure ();
      filt = filt + (raw - filt ) / filterConst;
   }
}

/******************************************************************************
*	Routine:	Ltc1404 :: read
*	Description:  	Read A/D filtered
*******************************************************************************/
float Ltc1404 :: read () const
{
   Mutex :: Lock Lock (mutex);
   return ( filt / 32768.0 ) * vref;	// convert fixt point to fraction
}

/******************************************************************************
*	Routine:	Ltc1404 :: readRaw
*	Description:  	read Raw data
*******************************************************************************/
int Ltc1404 :: readRaw () const
{
   return raw;		// return raw, a private member
}




