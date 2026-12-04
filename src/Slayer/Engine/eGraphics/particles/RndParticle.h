#ifndef RNDPARTICLE_H
#define RNDPARTICLE_H

#include "StdColor.h"
#include "StdMathVector.h"
#include "StdNormal.h"

struct TParticle
{
	TVectorP wsPt;
	float wsSize;
	TColor wsColor;
	TRFNormal normal;
	TVectorP wsVel;
	float wsAspect;
	unsigned short wsRotation;
	unsigned short wsColorStart;
	float wsAge;
	float wsLifetime;
	float wsLifetimeRcp;
	unsigned char wsFrame;
	unsigned char flags;
	unsigned short indexNext;

	TParticle() : indexNext(0xffff) {} // FUNCTION: SHH 0x11009270
	void SetNextIndex(unsigned short next) { indexNext = next; }
	unsigned short GetNextIndex();
	virtual TParticle* Next() { return 0; }
	virtual TParticle* GetPoolPointer() const { return 0; }
};

struct TParticlePage
{
	enum { PARTICLES_PER_PAGE = 32 }; // Inferred name for the number of particles in a page.
	TParticle m_particles[PARTICLES_PER_PAGE];
	int m_numActive;
	TParticlePage* m_pNext;
	TParticlePage** m_ppThis;

	void Clear()
	{
		m_numActive = 0;
		m_ppThis = 0;
		m_pNext = 0;
	}

	TParticlePage() { Clear(); }
};

#endif
