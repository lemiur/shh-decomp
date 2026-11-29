#ifndef FXPARTICLETEMPLATE_H
#define FXPARTICLETEMPLATE_H

struct TArchive;
struct TFXParticleCommonParams
{
	void Serialize(TArchive& aArchive);
	unsigned int m_OrientMode;
	float m_SystemLifespan;
	int m_PrecalcTicks;
	TFXParticleCommonParams();
};

#endif
