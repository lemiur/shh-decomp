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

#endif
