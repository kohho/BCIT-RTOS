// derived from Feb 20, 2013 class notes 
// added wtih Mar 6 changes for priority interrupts
#include "task.h"
#include "globalmask.h"					// statically allocated
#include "testpinr.h"
							//variables stored in .text & .bss

Task InitialTask (0, ~0);				// initial code before multitasking (stacksize is zero)
							// ~0 means 'highest unsigned value' 0xffff
							// initial task is idle task, must not block
							// stack is setup in crt0.s.  This task already has a stack
							// so we don't have to assign one for it on the heap.
Task * Task :: current = &InitialTask;			// 1st running task.
PriorityTaskList _readyList;

TaskList& readyList ( _readyList );			// No tasks ready
							// crt1 calls static ctors

register void ** spreg asm ( "s" );			// special gcc code/feature.  Allows us to use less assy code
							// can now refer to the HC12 stack pointer as 'spreg'

/******************************************************************************
*	Routine:	Task :: Task
*	Description:  	Ctor
*******************************************************************************/
Task :: Task ( size_t stackSize, unsigned pri)
   : stack (new (void *) [ stackSize / sizeof (void *)]),	
   sp ( &stack [stackSize / sizeof (void *)]),		// initializing field 'stack'.  Stack is a pointer to a void pointer (pointer that we have forgotten what
   priority ( pri )					// type of thing it is pointing to.  An array of void pointers.  "Initialize stack with what new returns  
{							// when I ask for an array of void pointers of size 'stacksize' divided by the size of a void pointer"
   if (stackSize)					// meaning 'not initial task', inital task has stack size 0
   {							// we are initializing the task's stack (not the intial task)
      *--sp = 0;					// these 2 zero's are for the debugger used in backtrace cmd
      *--sp = 0;
      *--sp = &start;					// point to 1st code for this task
   }
}

/******************************************************************************
*	Routine:	Task :: ~Task
*	Description:  	Dtor
*******************************************************************************/
Task :: ~Task ()					// dtor - we will never call
{
   delete [] ( stack );
}

/******************************************************************************
*	Routine:	Task :: dispatch
*	Description:  	Manipulates the stackpointer such that the calling task
*			will become the running task
*******************************************************************************/
void Task :: dispatch ( Task * task)			// function that does context switching
{							// registers D,X,Y are assumed to be rubbish
   current -> sp = spreg;				// stack pointer is automatically saved when we call this func.
   current = task;
   spreg = current -> sp;
}							// dispatch is called by one task but returns to a different
							// task.  A very unusual occurance

/******************************************************************************
*	Routine:	Task :: fork
*	Description:  	Move caller from running task to readyList
*******************************************************************************/
void Task :: fork ()					// called in ctor of all tasks
{							// make caller go from running to ready
   TaskList :: Node node ( &readyList);			// start new task running (put caller on ready list)
    dispatch (this);					// dispatch another task
}

/******************************************************************************
*	Routine:	Task :: start
*	Description:  	The starting point for a new task.  We have jumped here
*			(rather cleverly) by configuring the stack pointer
*******************************************************************************/
void Task :: start ()
{
   asm ( "cli");					// disable interrupts while we switch to the payload for this task
   current -> main ();					// call the payload for the task
   asm ( "sei" );					// enable interrupts.  We should NEVER return here.  If we do there is an error
   TaskList forever;					// wait forever
   forever.enqueue ();					// on a meaningless list
}

/******************************************************************************
*	Routine:	Task :: yield
*	Description:  	Running task decides to give up CPU.  Running task goes
*			to the readyList, previous 1st ready task becomes the 
*			running task
*******************************************************************************/
void Task :: yield ()
{
   readyList.enqueue ();
}

/******************************************************************************
*	Routine:	Task :: changePriority
*	Description:  	Raise or lower the priority of a task
*******************************************************************************/
void Task :: changePriority ( unsigned pri )
{
   current -> priority = pri;
   yield ();
}

/******************************************************************************
*	Routine:	TaskList :: insert
*	Description:  	Insert a node on a TaskList, but ONLY at the end.  
*			Insert is a virtual void function; there are multiple 
*			ways to insert a node onto a list. (I wrote this so check)
*******************************************************************************/
void TaskList :: insert (Node * node) 
{  
   if (node)
   {     
      // just initialize myNode to something.	
      Node * myNode = node;

      // Is the TaskList empty?  If so, just add us as the 1st entry
      if( !first )
         first = node;

      // TaskList must not be empty...
      else
      {
      // start at TaskList::first, keep incrementing until we find case where
      // myNode->next == 0 indicating end of list
         for( myNode = first; myNode->next; myNode = myNode->next )
         {
	   ;
         }
      // myNode is the last node on the list (at this time).  We are going to insert
      // ourselves afterwards so myNode->next should now point to us 'node'
         myNode->next = node;
      }
      // Now WE are the last node on the list so 'next' points to 0
      node->next = 0; 
   }
   node->list = this;
}

/******************************************************************************
*	Routine:	TaskList :: remove
*	Description:  	Remove a node from anywhere on a TaskList.  There is only
*			one way to remove a node from a list, here it is.
*******************************************************************************/
TaskList::Node * TaskList :: remove (Node * node)
{
   if (node)
   {
      // Just initialize myNode to something (to be safe)
      Node * myNode = node;

      //  Check to see if myNode is 1st on task list
      if( first == node )
          first = node->next;    

      // Our node must not have been 1st on task list
      else
      {
         for( myNode = first; myNode->next !=node; myNode = myNode->next  )
         {
	   ;
         }
         // myNode->next DOES equal our node so... 
         // myNode is the current node that was pointing to us.  It should now 
         // point to whatever WE were pointing to.
         myNode->next = node->next;
      }

      // as per our invariants - node-next and node-list must point to zero when we remove
      // them from the list
       node->next = 0; 
       node->list = 0;
   }
   return node;
}

/******************************************************************************
*	Routine:	TaskList :: enqueue
*	Description:  	Place running task on a waitList.  Make 1st task on the
*			readyList the running task
*******************************************************************************/
void TaskList :: enqueue ( unsigned msec )		// put caller on a task list
{
   Node node (this, msec);				// creating this node puts caller on whatever list 'this' represents
   Task :: dispatch (readyList.first-> task);		// the 1st node on this list becomes the running task.
}

/******************************************************************************
*	Routine:	TaskList :: dequeue
*	Description:  	Move a task from a waitList to the readyList
*******************************************************************************/
void TaskList :: dequeue ()
{
   GlobalMask mask;
   readyList.insert (remove ( first ) );			
							// move 1st node to ready list
}

/******************************************************************************
*	Routine:	ModTimeTaskList :: past
*	Description:  	I believe we are checking to see if the wait-time for this 
			task has elapsed.
*******************************************************************************/
bool ModTimeTaskList :: past ( unsigned now )
{
   return first && int ( now - first -> time ) >= 0; 	// if 'first' = 0 then we return without evaluating further
}						     	// int (now...) is a cast converting unsigned to signed
					  	     	// we are looking for positive or negative

/******************************************************************************
*	Routine:	ModTimeTaskList :: insert
*	Description:  	Insert a node on an ordered list, ordered by time
*******************************************************************************/
void ModTimeTaskList :: insert (TaskList :: Node * node)
{
    TestPinR tp2 (portdlc, ddrdlc, 2);			//DEBUG
    tp2.raise();					//DEBUG
   if (node)
   {     	
      Node * myNode = node;	 			// just initialize myNode to something (avoide compiler warning)

      Node * prevNode = myNode;				// ... set prevNode to the same thing

      if( !first )					// CASE: Empty list
      {
         first = node;
         node->next = 0;
      }
      else 						// TaskList must not be empty...      
      {							//CASE: Last on list
	for ( myNode = first; myNode->next; myNode = myNode->next )
        {
	   ; 						// cycle to end of list
	}
	
	if (myNode->time <= node->time)			// yes we are last on list, set the
        {
	   myNode->next = node;
	   node->next = 0;
        }
        
        else						// CASE: Somewhere in the middle of the list
        {
	   for ( myNode = first; myNode->time <= node->time; myNode = myNode->next )
           {
		prevNode = myNode;  			// cycle to our place in list
	   }
	   
	   node->next = myNode;  
	   
           (myNode == first) ? first = node : prevNode = node; 
        }
      }
      node->list = this;				// 'this' is a tasklist
   }
   tp2.lower();						//DEBUG
}

/******************************************************************************
*	Routine:	PriorityTaskList :: insert
*	Description:  	Insert a node on an ordered list, ordered by priority
*                       '0' indicates highest priority, the lowest numbered
*                       (highest priority) tasks are at the beginning of the list
*	Date:		Created on March 6, 2013
*******************************************************************************/
void PriorityTaskList :: insert ( TaskList :: Node * node )
{
   /* insert node into this list according to the priority of the task
   that the node holds.  Use lowerthan() */

   Node * currNode = node; 				// initalize node to something to start
   Node * prevNode = node;

   if (node)
   {
      // CASE: Empty list
      if ( first == 0 )
      {
         first = node;
         node->next = 0;
      }
      else
      {
         // CASE: 1st in (non-empty) list
         if ( first->task->priority > node->task->priority )
         { 
            node->next = first;
            first = node;
         }
         else
         {
      	   // CASE: Highest # on list (lowest priority)
      	   for ( currNode = first; currNode->next; currNode = currNode->next )
      	   {
	      ; 						// cycle to end of list
      	   }

      	   if ( currNode->task->priority <= node->task->priority )	// yes we are last on list, set the
      	   {
               currNode->next = node;
               node->next = 0;
      	   }
  	   else
	   { 
      	      // CASE: between two priorities on list
      	      for ( currNode = first; currNode->task->priority <= node->task->priority; currNode = currNode->next )
      	      {
	          prevNode = currNode;  			// cycle to our place in list
      	      }
	   
      	      node->next = currNode;  
     	      prevNode->next = node;
	   }
         }
      }
      node->list = this;					// 'this' is a tasklist
   }
}

/******************************************************************************
*	Routine:	Mutex :: aquire
*	Description:  	Lock the Mutex
*	Date:		based on class notes March 13, 2013
*******************************************************************************/
void Mutex :: aquire ()
{
   SchedLock Lock;
   while (holder)
   {
      enqueue ();
   }

   holder = Task :: getcurrent();
}

/******************************************************************************
*	Routine:	Mutex :: release
*	Description:  	Release the Mutex
*	Date:		based on class notes March 13, 2013
*******************************************************************************/
void Mutex :: release ()
{
   SchedLock Lock;
   holder = 0;
   dequeue ();
}





