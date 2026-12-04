#ifndef A2D_H
#define A2D_H

#include "chipio.h"

// --- Init_A2D --- //
// Set ATDCTL2
// Set ATDCTL3
// Set ATDCTL4

// --- Convert --- //
// Set ATDCTL5
// Wait for sequence complete flag
// Get result
/******************************************************************************
*	Class:		A2D
*	Description:  	Read the analog port on the Hc12
*******************************************************************************/
class A2D
{
    public:
   A2D ()				// ctor
   {
      atdctl2 = 0x80;			// allow A2D to function normally
					// ... A2D Flags clear normally & disable interrupts
      for (int i = 0; i < 200; i++); 	// time needed for A2D to stabilize
      atdctl3 = 0x00;			// Select continue conversion in BGND Mode
					// ... Ignore FREEZE in ATDCTL3
      atdctl4 = 0x01;			// Select Final Sample time = 2 A/D clocks
					// ... Prescaler = Div by 4 (PRS4:0 = 1)
   }

   ~A2D () {}				// dtor - does nothing
   
   unsigned a2dread(int ch )
   {
      int myCh = ch;
      int convComp;

      // Start conversion   TEC = 0x02       RES = 0x03
      myCh == 0 ? atdctl5 = 0x02 : atdctl5 = 0x03;

      // Set mask to read 'Conversion Complete' flag
      myCh == 0 ? convComp = 0x02 : convComp = 0x03;
      
      // Wait for conversion to complete
      while (!(atdstat1 & convComp));

      // Get conversion result
      return ( myCh == 0 ? adr2 : adr3);
   }
  
};

#endif

