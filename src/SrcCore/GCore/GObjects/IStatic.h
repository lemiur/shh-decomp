#ifndef ISTATIC_H
#define ISTATIC_H

#include "IMesh.h"

struct TVector;
struct TRGB;










// A mesh that is a fixed part of the level: its physics body never moves.
struct IStatic : public IMesh /* +0x0 */ {
	INSTANCE_DECLARE(IStatic, IMesh, true) // FUNCTION: SHH 0x1042c2c0 // FUNCTION: SHH 0x1042c2f0 // FUNCTION: SHH 0x1042c390 // FUNCTION: SHH 0x1042c3c0 // FUNCTION: SHH 0x1042c3e0
	IStatic(); // istatic.cpp:21
	virtual ~IStatic(); // override, istatic.cpp:36
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, istatic.cpp:41
	virtual bool Init(); // override, istatic.cpp:58
	virtual void Prop_Serialize(); // override, istatic.cpp:77


	// Returns white, the colour of static meshes in wireframe mode.
	virtual TRGB QueryWireColor() const { return TRGB(1.0f, 1.0f, 1.0f); } // FUNCTION: SHH 0x1042c3f0
	// Always returns false. A GIN is a data file (.gin) named after the mesh file. No code asks this question.
	virtual bool AcceptDefaultGIN() const { return false; } // FUNCTION: SHH 0x1042c440
	virtual bool SlayEd_CanBeStreamed() { return true; } // FUNCTION: SHH 0x1042c450
}; // sizeof 0x390 (X360: 0x380)

#endif
