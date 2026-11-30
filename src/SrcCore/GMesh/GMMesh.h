#ifndef GMMESH_H
#define GMMESH_H

#include "../../Slayer/StdGlobal/StdGlobalResource.h"

namespace HavokAnimationAPI { struct THavokAnimData; }
struct TAnimPlayStateEntry {
	int AdvanceTime(float elapsed, bool looping); // gmmesh.cpp:82
	float Length(); // gmmesh.h:36
	bool IsPlayingBackwards(); // gmmesh.h:37
	float m_time; /* +0x000 */
	float m_speed; /* +0x004 */
	float m_startTime; /* +0x008 */
	float m_endTime; /* +0x00C */
	bool m_additive; /* +0x010 */
	bool m_syncToDriver; /* +0x011 */
	float m_weight; /* +0x014 */
	TResource<HavokAnimationAPI::THavokAnimData> m_animation; /* +0x018 */
}; // sizeof 0x1C

#endif
