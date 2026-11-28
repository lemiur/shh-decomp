#ifndef ISTATIC_H
#define ISTATIC_H

#include "IMesh.h"

struct TVector;
struct TRGB;











struct IStatic : public IMesh /* +0x0 */ {
	INSTANCE_DECLARE(IStatic, IMesh, true) // FUNCTION: SHH 0x1042c2c0 // FUNCTION: SHH 0x1042c2f0 // FUNCTION: SHH 0x1042c390 // FUNCTION: SHH 0x1042c3c0 // FUNCTION: SHH 0x1042c3e0
	IStatic(); // istatic.cpp:21
	virtual ~IStatic(); // override, istatic.cpp:36
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, istatic.cpp:41
	virtual bool Init(); // override, istatic.cpp:58
	virtual void Prop_Serialize(); // override, istatic.cpp:77



	virtual TRGB QueryWireColor() const; // STUB: SHH 0x1042c3f0 (inline at istatic.h:29: needs the inline TRGB(float, float, float) constructor)

	virtual bool AcceptDefaultGIN() const { return false; } // FUNCTION: SHH 0x1042c440
	virtual bool SlayEd_CanBeStreamed() { return true; } // FUNCTION: SHH 0x1042c450
}; // sizeof 0x390 (X360: 0x380)

#endif
