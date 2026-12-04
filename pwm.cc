// Derived from Feb. 13, 2013 notes
// Added TestPinR back in on April 7th, 2013

#include "globalmask.h"
#include "chipio.h"
#include "hc12ictlr.h"		
#include "pwm.h"
#include "testpinr.h"

static const int transDelay = 8; // min delay between transitions, units are Tcounts

PwmDriver :: PwmDriver (Ictlr& ic, unsigned p)
: Isr (ic, HC12Ictlr :: isTc3),
      first (0),
      period (p),
      phase (0),
      OcTick (3, true),
      OcOff (7)
{
   OcTick.at(tcnt + period / 2);		// set time of 1st interrupt
}

void PwmDriver :: handler ()
{
//   TestPinR tp2 (portdlc, ddrdlc, 2);		//DEBUG
//   tp2.raise();

   // advance ocTick, resets request flip flop

   // advance phase
   phase = (phase + 1) & 1;

   // setup ocOff once per cycle
   if (phase == 0)
   {
        OcTick.raiseAt (OcTick.prev() + period / 2);
	OcOff.at(OcTick.prev() + period / 2);
   }
   else
   {
         OcTick.dropAt (OcTick.prev() + period / 2);
   }

   for (PwmChannel * chan = first; chan; chan = chan ->  next)
	chan -> handler (phase, OcOff.prev());

//   tp2.lower();			// *** DEBUG CODE ***
}

PwmChannel :: PwmChannel (PwmDriver& dr, int num)
: driver (dr), next (0), dutyCycle (0), OnTimeBuf (0), onTime (0),
  OcPwm (num * 4 +1), // oc1 oc5
  OcDir (num * 4 + 0),
  OcBrk (num * 4 + 2),
  channelnum (num)			// needed for my getflag routine
{
   GlobalMask mask;
   OcPwm.oc7 (0); // when oc7 occurs set ocPwm line low
   driver.attach (this);
}

void PwmChannel :: handler (int phase, unsigned nextCycle)
{
   unsigned period = driver.period;

   if (phase == 0) 			// phase 0
   {
      onTime = OnTimeBuf;		//pickup ontime synchronously

      if (onTime < period / 2)
	   OcPwm.raiseAt (nextCycle - onTime);

      OcBrk.raiseAt (nextCycle + period + 2 * transDelay);
   }
   else
   {
      if (onTime >= period / 2)
      	OcPwm.raiseAt (nextCycle + period - onTime);

      if (direction >= 0)
	OcDir.raiseAt (nextCycle + transDelay);
      else
	OcDir.dropAt (nextCycle + transDelay);
   }
}


void PwmChannel :: SetDuty (float duty)	// -1 to +1
{
   dutyCycle = duty;			// I'm guessing this is what dir is initialized to?
   int dir = dutyCycle >= 0 ? 1 : -1;			// extract sign

   unsigned ontm = unsigned (driver.period * duty * dir);
   // create an unsigned on time from period, duty cycle : 0 -> period

   unsigned maxPeriod = driver.period - 4 * transDelay;
   ontm = ontm < maxPeriod ? ontm : maxPeriod;
   
   // calculations complete, put results where handler can find them, 
   // must mask interrupts

   GlobalMask mask;
   direction = dir;
   dutyCycle = duty;
   OnTimeBuf = ontm;
}

float PwmChannel :: GetDuty () const
{
   GlobalMask mask;
   return dutyCycle;
}

bool PwmChannel :: GetFlag ()
{
   int channelmask = channelnum;
   int read_portp = portp;	// read the port

   if (channelmask == 0)
      channelmask = 0x02;	// TEC flag @ port-p PP1
   else
      channelmask = 0x08;	// RES flag @ port-p PP3

   return (read_portp &= channelmask);
}

void PwmDriver :: attach (PwmChannel * chan)
{
   GlobalMask Mask;		// protect list from octick interrupt
   chan -> next = first;
   first = chan;
}

