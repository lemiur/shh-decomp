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
	virtual TParticle* Next() { return 0; } // FUNCTION: SHH 0x1021c620
	virtual TParticle* GetPoolPointer() const { return 0; } // FUNCTION: SHH 0x1021c630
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

#include "../../../StdGlobal/StdGlobalResource.h"

struct TRndTexture;
struct TRndParticleGeom;

struct TParticleRenderAttributes
{
	unsigned int m_AlignMode;
	unsigned int m_BlendMode;
	TResource<TRndTexture> m_TextureHandle;
	TResource<TRndTexture> m_pNormalMap;
	TResource<TRndTexture> m_pHeightMap;
	int m_ParticleCount;
	int m_nTexFrameCount;
	unsigned char m_nTexFrameCountAcross;
	unsigned char m_nTexFrameCountDown;
	float m_fFadeMult;
	TVector m_SpinCenter;
	TRGB m_diffuseTint;
	TRGB m_specularTint;
	float m_specularPower;
	float m_refractionScale;
	unsigned int m_renderFlags;
	TRndParticleGeom* m_pParticleGeom;

	TParticleRenderAttributes()
		: m_AlignMode(0), m_BlendMode(0), m_nTexFrameCount(1),
		  m_diffuseTint(1.0f, 1.0f, 1.0f), m_specularTint(1.0f, 1.0f, 1.0f)
	{
		m_SpinCenter.Zero();
		m_renderFlags = 0;
		m_pParticleGeom = 0;
	}
};

#endif
