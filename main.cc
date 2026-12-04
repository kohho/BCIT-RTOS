#include "testpinr.h"
#include "malloc.h"
#include "appcmdproc.h"
#include "hc12sci.h"
#include "string.h"
#include "iostream.h"
#include "strstream.h"
#include "new.h"
#include "scibuf.h"
#include "stddef.h"
#include "cmdproc.h"
#include "iomanip.h"
#include "pwm.h"
#include "hc12ictlr.h"
#include "testtask.h"
#include "hc12timertask.h"
#include "spi.h"
#include "ltc1404.h"
#include "hc12spi.h"

const size_t stackSize = 512;

enum Priorities
{
   priTimerTask,
   priAdc,
   pritt2,
   pritt4,
   pritt5,
   priCmdProc,
   priServo
};

int main()
{
// Serial communication interface (SCI)
   Hc12Sci hc12sci (sci0, 80,16);					// create object: hc12sci

// HC12 Interrupt controller
   HC12Ictlr hc12Ictlr;							// create object: hc12Ictlr

   PwmDriver pwmDriver( hc12Ictlr, 4000 );				// create object: pwmDriver
   PwmChannel pwmTEC (pwmDriver, 0);					// create object: pwmTEC
   PwmChannel pwmRES (pwmDriver, 1);					// create object: pwmRES

   Servo servo ( stackSize, priServo);					// create object: servo
   
   HC12TimerTask ht12timertask ( stackSize, priTimerTask, hc12Ictlr );	// Derived from Task

   Hc12Spi hc12spi ( spi0 );
   Ltc1404 ltc1404 ( stackSize, priAdc, hc12spi );			// Derived from Task

// Test pin toggling	
//   TestTask tt2 (stackSize, pritt2, 2, 2, 10);			// H1:40 Derived from Task
   TestTask tt4 (stackSize, pritt4, 4, 2, 10);				// H1:38 Derived from Task
   TestTask tt5 (stackSize, pritt5, 5, 2, 10);				// H1:37 Derived from Task

// Command processor
   AppCmdProc cmdproc (stackSize, priCmdProc, &hc12sci, pwmTEC, pwmRES, ltc1404, servo);	// Derived from Task


   while (true)
   {
     Task :: yield();
   }

   return(0);
}

