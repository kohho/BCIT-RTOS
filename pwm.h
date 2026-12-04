// derived from Feb 13, 2013 class notes
// Added TestPinR back in on April 7th, 2013
#ifndef PWM_H
#define PWM_H

#include "nocopy.h"
#include "isr.h"
#include "outputcompare.h"
#include "testpinr.h"


class PwmDriver : public Isr
{
   class PwmChannel * first;	// list of channels
   const unsigned period;	// period in 8 mhz ticks  - I moved this from private to public (now back to orig. pos)
   int phase;			// current phase: 0 or 1
   OutputCompare OcTick;	// twice cycle rate
   OutputCompare OcOff;		// turns off pwm
//   TestPinR tp2;		// DEBUG

   void attach (PwmChannel *);	// attach channel to list - I moved this from private to public (now back to orig. pos)
   friend class PwmChannel;
   virtual void handler ();	// ocTick interrupt handler

public:
   PwmDriver (Ictlr& ic, unsigned period);
};

class PwmChannel : private NoCopy
{
   PwmDriver& driver;		// driver I'm attached to
   PwmChannel * next;		// next channel or 0 in list
   float dutyCycle;		// dutycycle 0 to 1
   int direction;		// left or right
   unsigned OnTimeBuf;		// temp storage for PWM ontime
   unsigned onTime;		// current PWM on-time
   OutputCompare OcPwm;
   OutputCompare OcDir;
   OutputCompare OcBrk;
   int channelnum;
//   TestPinR tp2;		// DEBUG

   void handler (int phase, unsigned nextCycle);
   friend class PwmDriver;
   public:
      PwmChannel (PwmDriver&, int chanNum);
      void SetDuty (float);
      float GetDuty () const;
      bool GetFlag (); 
};

#endif

