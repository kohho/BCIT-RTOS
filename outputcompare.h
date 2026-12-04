// derived from Feb 13, 2013 class notes

#ifndef OUTPUTCOMPARE_H
#define OUTPUTCOMPARE_H

#include "chipio.h"
#include "nocopy.h"

class OutputCompare : private NoCopy
{
   volatile unsigned int & tcx;	// compare reg, tc0-tc7
   unsigned mask;		// bit in int reg, mask reg's
   unsigned level;		// to set mode / level for o/p
   unsigned mode;		// bits in tctl 1,2


   public:
	OutputCompare (int num, bool enable = false)
	: tcx ((&tc0) [num]), mask (1 << num), level (ol << 2 * num), mode (om << 2 * num)
	{
		tscr |= (ten | tffca);
		tcx = tcnt -1; 	// set compare to future
		tios |= mask;	// config as compare timer
		if (enable)
		{
			tflg1 = mask;	// ack any prev compare event, clr request flip flop
			tmsk1 |= mask;	// enable interrupt @ source
		}
	}
	
	~OutputCompare ()
	{
		tmsk1 &= ~mask;
		tios &= ~mask;
		tctl1 &= ~ (mode | level);
		oc7m &= ~mask;
		oc7d &= ~mask;
	}

	// get time of last event
	unsigned prev() const { return (tcx);}

	// set time of next event
	void at (unsigned time) {tcx = time;}

	// raise of line @ specified time
	void raiseAt (unsigned time)
	{
   	   tctl1 |= mode;
   	   tctl1 |= level;
   	   at (time);
	}

	// drop output line @ specified time
	void dropAt ( unsigned time)
	{
   	   tctl1 |= mode;
   	   tctl1 &= ~level;
   	   at (time);
	}

	// oc7 is special, can override op's from oc0-6, control tcx with oc7
	void oc7 ( int level )
	{
   	   if (level < 0)
   	   {
		oc7m &= ~mask;
		oc7d &= ~mask;
   	   }
   	   else
   	   {
		if (level)
	   	   oc7d |= mask;
		else
	   	   oc7d &= ~mask;
	
		oc7m |= mask;		// oc7 affects my o/p

   	   }
	}
};
#endif


