// derived from class 8 feb 20 notes
// added to from mar 6 notes

#ifndef TASK_H
#define TASK_H

#include "stddef.h"
#include "nocopy.h"
#include "globalmask.h"

/******************************************************************************
*	Class:		Task 
*	Description:  	Definition for a Task
*******************************************************************************/
class Task : private NoCopy
{ 
   void ** stack;			// Base of stack
   void ** sp;				// Saved sp when not running
   static Task * current;		// Points to running task.
					// Only one current task (static)
   static void start ();		// Calls task :: main()
   static void dispatch (Task * t);	// Switch context to task t "takes a task pointer"
   virtual void main() {}		// every task has a 'virtual void main()' - the payload
   friend class TaskList;

   protected:
   void fork ();			// start task

   public:
   unsigned priority;			// New for project-9
   Task (size_t stackSize, unsigned pri);	//priority new for project-9
   virtual ~Task();			//we will not write

    /******************************************************************************
    *	Class:		prototypes
    *	Description:  	see task.cc for definitions
    *******************************************************************************/  
   static void yield();			// prototype - 'Task :: yield'
   static void changePriority ( unsigned pri );

    /******************************************************************************
    *	Class:		getcurrent
    *	Description:  	gets the current task???
    *******************************************************************************/  
   static Task * const getcurrent()	// "a helper method"
   { 
      return current;
   }

    /******************************************************************************
    *	Class:		LowerThan 
    *	Description:  	find out if task is lower priority
    *******************************************************************************/  
   bool LowerThan ( const Task * task ) const
   {
      return priority > task -> priority;// numerically greater-than means lower priority
   }

   /******************************************************************************
   *	Class:		getPriority
   *	Description:  	get the priority of the given task
   *******************************************************************************/
   unsigned getPriority () const
   {
      return priority;
   }
};

/******************************************************************************
*	Class:		TaskList 
*	Description:  	Definition for the basic TaskList
*******************************************************************************/
class TaskList : private NoCopy
{
   protected:
   struct Node				// Private to class TaskList
   {
      TaskList * list;			// Declaration of the class 'Node'.  List this node is on
      Node * next;			// Next node in list " full name (for Node) is TaskList :: Node "
      Task * const task;
      unsigned int time;		// new - needed for project-9
      GlobalMask mask;

      Node (TaskList * l, unsigned msec = 0)	// ctor " takes a tasklist pointer we'll call l"
      :list (l), next (0), task (Task :: getcurrent()), time (msec)   // Save l in the list pointer, set next
      {					// to 0, there is no next node yet.  Set Task to getcurrent.
         list -> insert ( this );	//Build a task for the currently running node 
      }
     
      ~Node ()
      {
	list -> remove ( this );
      }
   };					// No more code needed for class Node.  It is all contained in the definition
					
   friend Node;				// We don't have to say 'friend "class" Node' as the compilier has seen Node
					// We are now back onto the declaration of 'TaskList'
   Node * first;			// 1st Node in the list
   virtual void insert ( Node * );	// prototype - TaskList :: insert
					// 'virtual' implies that we are going to derive from this. There will be
					// different ways to insert on the list
   Node * remove ( Node * );		// prototype - 'TaskList :: remove'
					// 'remove' is not virtual meaning there is only one way to remove
   public:
   TaskList () : first (0) {}		// ctor - takes no arguments, just sets 1st to zero - that's all it does
   virtual ~TaskList () {}		// dtor - virtual dtor does nothing for the base class
   void enqueue (unsigned msec = 0);	// prototype - 'TaskList :: enqueue'
   void dequeue ();			// prototype - 'TaskList :: dequeue'
};

/******************************************************************************
*	Class:		PriorityTaskList : TaskList 
*	Description:  	Definition for a priority-based tasklist
*******************************************************************************/
class PriorityTaskList : public TaskList
{
   virtual void insert ( TaskList :: Node *);

   public:
   PriorityTaskList () {}
};
/******************************************************************************
*	Class:		ModTimeTaskList : TaskList 
*	Description:  	Definition for a TaskList organized by time
*******************************************************************************/
class ModTimeTaskList : public TaskList
{
   virtual void insert ( Node * node );	// prototype - 'ModTimeTaskList :: insert' 
   public:
      ModTimeTaskList () {}		// ctor
      bool past ( unsigned now );	// prototype - 'ModTimeTaskList :: past' 
};

/******************************************************************************
*	Class:		SchedLock 
*	Description:  	I believe, change priority of a task
*	Date:		created March 6, 2013
*******************************************************************************/
class SchedLock					// RAII class
{
   unsigned oldPri;				// original priority

   public:
   SchedLock ( unsigned newPri = 0 )
   : 
   oldPri ( Task :: getcurrent () -> getPriority())
   {
      if ( newPri < oldPri )
      {
   	Task :: changePriority ( newPri );
      }
   }

   ~SchedLock ()
   {
      Task :: changePriority ( oldPri );
   }
};

/******************************************************************************
*	Class:		Mutex
*	Description:  	Method to lock access to a hardware port (for example)
*	Date:		based on class notes March 13, 2013
*******************************************************************************/
class Mutex : public TaskList
{
   const Task * holder;			// THE condition varialbe data that can be
   void aquire ();			// ... ready or not ready
   void release ();			// private, RAII

   public:
   Mutex() : holder(0) {}		// nobody holding the mutex initially
   
   class Lock				// name is actually 'Mutex :: Lock"
   {
      Mutex& mutex;			// the mutex that this lock is locking
      public:
      Lock ( Mutex& m ) : mutex ( m )	// 
      {
	  mutex.aquire();
      }

      ~Lock ()
      {
  	  mutex.release();
      }
   };
   friend class Lock;
};

#endif

