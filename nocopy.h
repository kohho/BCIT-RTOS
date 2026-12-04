// $Id: nocopy.h,v 1.1 2013-02-22 22:23:25 cdempsey Exp $

// nocopy.h			   Copyright (C) 2006, Real-Time Systems Inc.
//------------------------------------------- All Rights Reserved -----------
//
//	Private Base Class for Non-Copyable Classes
//
//	Inspired by Boost library noncopyable class
//
//---------------------------------------------------------------------------

#ifndef NOCOPY_H
#define NOCOPY_H


class NoCopy
{
  NoCopy(const NoCopy&);
  const NoCopy& operator = (const NoCopy&);

protected:
  NoCopy() {}
  ~NoCopy() {}
};


#endif // NOCOPY_H

