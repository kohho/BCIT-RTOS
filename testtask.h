#ifndef TESTTASK_H
#define TESTASK_H

#include "task.h"
#include "timertask.h"


class TestTask : public Task
{
   int mask;					// bit to toggle
   int times;
   int dly;					// # of pulses
   Mutex mutex;					// mutex

   virtual void main ()
   {
      Mutex :: Lock lock (mutex);		// lock the mutex
      while (true)
      {
 	TimerTask::delay( dly );
	for ( int i = 0; i < times; i++)
	{
	   portdlc |= mask;
	   portdlc &= ~mask;
	}
        Task :: yield ();			
      }
   }						// mutex goes out of scope here
   
   public:
   TestTask ( size_t stackSize, unsigned pri, int b, int t, int d)
   : Task (stackSize, pri), mask (1 << b), times (t), dly(d)
   {
      ddrdlc |= mask;				// set to o/p bit
      fork ();					// fork is called in ctor of all tasks,
   }						// caller (TestTask) goes from running to ready
   virtual ~TestTask()
   {
      ddrdlc &= ~mask;
      ddrdlc &= ~mask;
   }
};
#endif

