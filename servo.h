#ifndef SERVO_H
#define SERVO_H
#include "task.h"

/******************************************************************************
*	Class:		Servo 
*	Description:  	Paramaters and methods for PID control of Servo
*******************************************************************************/
class Servo : public Task
{  
   public:
   /*-----------------------------------------------
   /	Class:		Params
   /	Description:	PID paramaters - we WRITE these
   /-----------------------------------------------*/
   class Params
   {
      friend Servo;

      public:
      float setPoint;
      int pGain;
      float iGain;
      float dGain;
      float iLimit;		// integral limit
				// deadband, lock band output limits
      Params ()
      {
      }

      ~Params()
      {
      }
   };

   /*-----------------------------------------------
   /	Class:		Status
   /	Description:	Status of servo - we READ these
   /-----------------------------------------------*/
  class Status
   {
      friend Servo;

      public:
//      Params& params;		// Can't seem to initialize this properly, need to move on
      float input;		// measurement
      float error;
      float prevError;
      float iError;		// intergal error
      float output;		// of compensator

      Status ()
      {
         
      }

      ~Status ()
      {
      }   
   };

   /*-----------------------------------------------
   /	Class:		main
   /	Description:	Payload
   /-----------------------------------------------*/
   virtual void main ()
   {
      while (true)
      {
         ;	// temporary
	  // get input from A/D
	  // calculate error
	  // calculate error - previous error
	  // accumulate integral error
	  // output = pgain * error + dgain * derror + igain * ierror
	  // write output to pwm
	  // use delay 100
      }
   }

   /*-----------------------------------------------
   /	method:		operator Params ( read )
   /	Description:	read Servo status params
   /-----------------------------------------------*/
   operator Params() 	 		// does not modify DEBUG: I had to remove 'const'
   {
      Mutex :: Lock lock (mutex);	// lock the mutex
      return params;			// make a copy of the config obmects
   }

   /*-----------------------------------------------
   /	method:		operator = ??? no clue
   /	Description:	write Servo control params
   /-----------------------------------------------*/
   void operator = ( const Params& p )
   {
      Mutex :: Lock lock (mutex);	// lock the mutex
      params = p;			// params are private
   }
   
   /*-----------------------------------------------
   /	Class:		Servo
   /	Description:	The constructor
   /-----------------------------------------------*/
   Servo (size_t stackSize, unsigned pri)
   : Task ( stackSize, pri )
   {
   }   // we want to create a task for servo

   /*-----------------------------------------------
   /	Class:		~Servo
   /	Description:	The desctuctor
   /-----------------------------------------------*/
   ~Servo () {}

   private:
   Params params;
   Status status;
   Mutex mutex;
   float setPoint;
};

/*
class ServoDisplay : public Task, public cmd
{
   Servo& servo;	// via ctor
   Semaphore sem;	// allows us to share console

   virtual void main ()
   {
      while ( true )
      {
	Task :: delay ( 100 );	// same rate as servo
	
        // display servo status object  - I'm just faking it here
      }

   }
}
*/
#endif
