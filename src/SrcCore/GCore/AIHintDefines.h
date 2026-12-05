#ifndef AIHINTDEFINES_H
#define AIHINTDEFINES_H

#include "StdMathVector.h"

struct THintUsageRequest
{
	unsigned int m_coverFlags; /* +0x000 */
	int m_currentCoverSlot; /* +0x004 */
	unsigned int m_hTarget; /* +0x008 */

	THintUsageRequest() { Reset(); }
	void Reset()
	{
		m_coverFlags = 0;
		m_currentCoverSlot = -1;
		m_hTarget = 0;
	}
}; // sizeof 0xC

struct THintUsageResponse
{
	unsigned int m_coverFlags; /* +0x000 */
	int m_coverSlot; /* +0x004 */
	TVector m_vPosition; /* +0x010 */
	float m_fOffset; /* +0x020 */
	unsigned int m_coverFlagFavored; /* +0x024 */

	THintUsageResponse() : m_coverFlags(0), m_coverSlot(-1), m_fOffset(0.0f) {}
	void Reset()
	{
		m_coverSlot = 0;
		m_coverFlags = 0;
		m_fOffset = 0.0f;
		m_coverFlagFavored = 0;
		m_vPosition.Zero();
	}
}; // sizeof 0x30

#endif
