#ifndef TCAPSULEDEF_H
#define TCAPSULEDEF_H

#include "StdMathMatrix.h"
#include "StdMathVector.h"

struct TCapsuleDef {
	TMatrix4 m_transform; /* +0x000 */
	TVector m_endPoint1; /* +0x040 */
	TVector m_endPoint2; /* +0x050 */
	float m_length; /* +0x060 */
	float m_radius; /* +0x064 */
	bool m_enabled; /* +0x068 */
	TCapsuleDef() // FUNCTION: SHH 0x10562c00
		: m_transform(true),
		  m_endPoint1(0.0f, 0.0f, 0.0f),
		  m_endPoint2(0.0f, 1.0f, 0.0f),
		  m_length(0.0f),
		  m_radius(0.0f),
		  m_enabled(true)
	{
	}
	TVector m_p1; /* +0x070 */
	TVector m_p2; /* +0x080 */
	TVector worldP1; /* +0x090 */
	TVector worldP2; /* +0x0A0 */
	TVector targetP1; /* +0x0B0 */
	TVector targetP2; /* +0x0C0 */
	TMatrix4 m_lastWorldTransform; /* +0x0D0 */
	TMatrix4* m_worldTransform; /* +0x110 */
	float length; /* +0x114 */
	bool m_allowSubdivision; /* +0x118 */
	int debugHighlightCount; /* +0x11C */
}; // sizeof 0x120

#endif
