// StdPlacementNew.h -- construct an object in storage the caller owns.
#ifndef STDPLACEMENTNEW_H
#define STDPLACEMENTNEW_H

#include <new.h>

























































// Constructs a T in memory that the caller provides. The caller must also call the destructor.
template <class T>
inline T* placement_new(void* where) { return new (where) T(); }
// Constructs a T from one argument in memory that the caller provides.
template <class T, class A1>
inline T* placement_new(void* where, const A1& a1) { return new (where) T(a1); } // FUNCTION: SHH 0x10097490 // FUNCTION: SHH 0x1009db80

#endif
