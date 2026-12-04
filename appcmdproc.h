#ifndef APPCMDPROC_H
#define APPCMDPROC_H


#include "cmdproc.h"

#include "hellocmd.h"
#include "helpcmd.h"

#include "pwm.h"
#include "dumpmemcmd.h"

#include "setpwmcmd.h"
#include "setpgaincmd.h"

#include "displaypwmcmd.h"
#include "displaythermalcmd.h"
#include "displaycurrentcmd.h"
#include "displayrawcmd.h"
#include "displayfilcmd.h"
#include "displaypgaincmd.h"



class AppCmdProc : public Task, public CmdProc 		//':' means “is derived from”
{
   PwmChannel& pwmTec;
   PwmChannel& pwmRes;
   Ltc1404&  ltc;
   Servo& svo;

   public:
   AppCmdProc (size_t stackSize, unsigned pri, streambuf * sbuf, PwmChannel& tc, PwmChannel& rc, Ltc1404& l, Servo& v)	// streambuf is in the 'hc12sci' object
   : Task ( stackSize, pri ), CmdProc ( sbuf, "TEC>" ), pwmTec ( tc ), pwmRes ( rc ), ltc (l), svo ( v )	// call base class ctors
   {
      fork ();
   }

   void main()					// not the tradional main
   {
      Cmd * menu[] = 
      {
	new HelloCmd ("Hello"),
	new DumpMemCmd ("Dump"),
	new SetPwmCmd ("SetTec", pwmTec),
	new DisplayPwmCmd ("GetTec", pwmTec),
	new SetPwmCmd ("SetRes", pwmRes),
	new DisplayPwmCmd ("GetRes", pwmRes),
	new DisplayThermalCmd ("GetTherm", pwmTec, pwmRes),
	new DisplayCurrentCmd ("GetCurr"),
	new HelpCmd ("Help"),
	new DisplayRawCmd ("GetRaw", ltc),
	new DisplayFilCmd("GetFil", ltc),
        new DisplayPgainCmd("GetP", svo),
	new SetPgainCmd ( "SetP", svo), 
	0
      };						// table of commands

      present (menu);	
 
      for (Cmd** cmd = &menu[0]; *cmd; cmd++)		// we should never end up here
         delete *cmd;
   }
};

#endif

