#ifndef HC12TIMERTASK_H
#define HC12TIMERTASK_H

#include "chipio.h"
#include "isr.h"
#include "timertask.h"
#include "testpinr.h"

/******************************************************************************
*	Class:		HC12TimerTask : isr : TimerTask
*	Description:  	TimerTask based on the HC12 interrupt controller
*	Date:		Created on Feb 27, 2013 from class notes
*
*	Notes:		rti = 0x80
8			rtr = 0x07
*******************************************************************************/
class HC12TimerTask : public Isr, public TimerTask	// derived from two classes
{
   virtual void handler ()				// sole purpose of an Isr
   {							// is to supply handler method
//      TestPinR tp2 (portdlc, ddrdlc, 2);			//DEBUG
//      tp2.raise();
      rtiflg = rti;					// acknowledge real-time interrupt
      tick ();						// advance the system time
//      tp2.lower();
   }

   const int rtr = rtr1;				// chipio, set the rti to 1 ms
   public:
      HC12TimerTask (size_t stackSize, unsigned pri, Ictlr& ic)
      : Isr (ic, HC12Ictlr :: isRti),			// interrupt controller, and which slot? isRti
      TimerTask (stackSize, pri, 1 << ( rtr - 1 ))
      {
	rtictl = rti | rtr;				// enable rti interrupt, rate select, divider chain
							// ... bypassed M68HC128.pdf page 118
	fork ();					// take the caller, put him on the readyList then
      }							// dispatch the new task right away
   virtual ~HC12TimerTask ()
   {
      rtictl &= ~rti;
   }
};

#endif
