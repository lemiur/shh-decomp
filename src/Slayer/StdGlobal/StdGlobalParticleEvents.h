#ifndef STDGLOBALPARTICLEEVENTS_H
#define STDGLOBALPARTICLEEVENTS_H

#include "../Engine/eGraphics/particles/FXEventMapper.h"
extern const char* PARTICLE_EVENT_NAMES[]; // StdGlobalParticleEvents.cpp
struct TFXEvent
{
	TFXEvent(EParticleEventMsg msg) : m_msg(msg) {}
	TFXEvent(EParticleEventMsg msg, int subMsg);
	TFXEvent(EParticleEventMsg msg, int subMsg, const TVector& point);
	TFXEvent(EParticleEventMsg msg, int subMsg, const TVector& normal, const TVector& point)
		: m_msg(msg), m_subMsg(subMsg), m_point(point), m_normal(normal)
	{
	}

	EParticleEventMsg m_msg;
	int m_subMsg;
	TVector m_point;
	TVector m_normal;
};

#endif
