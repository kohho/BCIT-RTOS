// derived from Feb 27, 2013 class notes
#ifndef TIMERTASK_H
#define TIMERTASK_H

#include "task.h"

class TimerTask : public Task
{
   ModTimeTaskList clientlist;		// Tasks wait on the clientlist until their desired wakeup times arrive
   TaskList ticklist;			// timer task waits here for an RTI (ONLY the timer task waits here)
   int rate;				// msec per tick
   unsigned now;			// wall clock time
   static TimerTask * theTimerTask;
   virtual void main ();
   protected:
   TimerTask ( size_t stackSize, unsigned pri, int rate);
   virtual ~TimerTask ();
   void tick();				// called by derived class isr handler
   public:
   static void delay ( unsigned msec );
};

#endif
