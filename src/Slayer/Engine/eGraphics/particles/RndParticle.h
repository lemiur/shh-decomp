#ifndef RNDPARTICLE_H
#define RNDPARTICLE_H

#include "StdColor.h"
#include "StdMathVector.h"
#include "StdNormal.h"
// One particle: position, velocity, colour, size, rotation, texture frame and age.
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
	// Starts without a link to a next particle; the other values are not set.
	TParticle() : indexNext(0xffff) {} // FUNCTION: SHH 0x11009270
	void SetNextIndex(unsigned short next) { indexNext = next; }
	unsigned short GetNextIndex();
	virtual TParticle* Next() { return 0; } // FUNCTION: SHH 0x1021c620
	virtual TParticle* GetPoolPointer() const { return 0; } // FUNCTION: SHH 0x1021c630
};
// Block of 32 particles, linked into the particle list of one effect or into the free list.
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

// Packs a TColor into the particle vertex colour, alpha in the high byte, then blue, green and red. The macro name
// is inferred; retail evaluates its argument once per channel (RenderPages builds four TColor temporaries).
#define PARTICLE_STREAM_COLOR(c) (((c).a << 24) | ((c).b << 16) | ((c).g << 8) | (c).r)

// One particle vertex in the control stream of a TRndParticleGeom (X360 rndparticle.h).
struct TParticleStream
{
	TVectorP m_vPosition;
	float m_size;
	unsigned int m_vColor;
	unsigned int m_normal_frame;
	unsigned int m_velocity;
	short m_vRotation;
	short m_vAspect;

	void Set(const TParticle& p); // rndparticle.h:173
};
// Packs a particle into the vertex format. Only the direction of the velocity is kept, not the speed.
inline void TParticleStream::Set(const TParticle& p)
{
	TVectorP v(p.wsVel);
	v.Normalize();

	m_vPosition = p.wsPt;
	m_size = p.wsSize;
	m_vColor = PARTICLE_STREAM_COLOR(p.wsColor);
	m_normal_frame = (p.wsFrame << 24) | (p.normal.z << 16) | (p.normal.y << 8) | p.normal.x;
	m_velocity = (static_cast<unsigned char>(v.z * 127.0 + 128.0) << 16) | (static_cast<unsigned char>(v.y * 127.0 + 128.0) << 8) | static_cast<unsigned char>(v.x * 127.0 + 128.0);
	m_vRotation = p.wsRotation;
	m_vAspect = static_cast<short>(p.wsAspect * 64.0);
}

#include "StdGlobalResource.h"

struct TRndTexture;
struct TRndParticleGeom;
// Settings for drawing one batch of particles: textures, blending, tints, flags and geometry.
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
