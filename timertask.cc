#include "timertask.h"

/******************************************************************************
*	Routine:	TimerTask :: theTimerTask
*	Description:  	TBD
*	Date:		Created on Feb 27, 2013 from class notes
*******************************************************************************/
TimerTask * TimerTask :: theTimerTask;
// pointer to the timer task object.  A singleton object
// remember ( i think ), thisTimerTask was created as static so it 
// must be initialized somewhere.

TimerTask :: TimerTask ( size_t stackSize, unsigned pri, int r)
: Task ( stackSize, pri), rate ( r ), now ( 0 )
{
   theTimerTask = this;
}

TimerTask :: ~TimerTask ()
{
   theTimerTask = 0;
}

/******************************************************************************
*	Routine:	TimerTask :: delay
*	Description:  	delay for x msec
*	Date:		Created on Feb 27, 2013 from class notes
*******************************************************************************/
void TimerTask :: delay ( unsigned msec )
{
   theTimerTask -> clientlist.enqueue ( theTimerTask -> now + msec);
}

/******************************************************************************
*	Routine:	TimerTask :: main
*	Description:  	The payload?
*	Date:		Created on Feb 27, 2013 from class notes
*******************************************************************************/
void TimerTask :: main ()
{
   while ( true )
   {
      ticklist.enqueue ();		// block on the ticklist
      for ( int i = 0; i < rate; i++)
      {
	now++;
	while (clientlist.past ( now )) // is 'now' >= the 1st task on clientlist?
	   clientlist.dequeue ();	// yes, dequeue that 1st task
      }
   }
}

/******************************************************************************
*	Routine:	TimerTask :: tick
*	Description:  	The payload?
*	Date:		Created on Feb 27, 2013 from class notes
*******************************************************************************/
void TimerTask :: tick ()
{
    ticklist.dequeue();
}
