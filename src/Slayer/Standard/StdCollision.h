// StdCollision.h -- the result of a collision test.
#ifndef STDCOLLISION_H
#define STDCOLLISION_H

#include "StdMathVector.h"

struct TCollision {
	TVector contactPoint; /* +0x000 */
	TVector boundPoint; /* +0x010 */
	TVector normal; /* +0x020 */
	float t; /* +0x030 */
	unsigned int m_surfaceMaterialId; /* +0x034 */
	bool detected; /* +0x038 */
	unsigned char flags; /* +0x039 */
	// stdcollision.h:46, emitted out of line at 0x10147cb0 (DialogueInput.obj)
	TCollision() : contactPoint(0.0f, 0.0f, 0.0f), boundPoint(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), t(1.0f), m_surfaceMaterialId(0), detected(false), flags(0) {}
	void Copy(const TCollision*);
	// stdcollision.h:59, emitted out of line at 0x10422570 (IMesh.obj)
	void Reset()
	{
		m_surfaceMaterialId = 0;
		detected = false;
		t = 1.0e38f;
		contactPoint.Zero();
		boundPoint.Zero();
		normal.Zero();
		flags = 0;
	}
}; // sizeof 0x40











































// TSphere: LF_STRUCTURE 0xAD08
// home: c:\slayer\main\slayer\standard\stdcollision.h (3 line entries in 1 of its procs)
// parameter names: 1 of 1 methods have a body in the PDB
// needs: TVectorP (by value)
struct TSphere {
    TSphere()
    {

        radius = 0.0f;
        center.Set(0.0f, 0.0f, 0.0f);
    }
    // [compiler-generated] TSphere(const TSphere&);
    float radius; /* +0x000 */
    TVectorP center; /* +0x004 */
}; // sizeof 0x10

#endif
