#ifndef RNDVFXFOG_H
#define RNDVFXFOG_H

#include "RndVFXManager.h"
#include "../../../Standard/StdColor.h"

struct TRndVFXFog : public TRndVFX
{
private:
	TRGB m_tint;
	float m_near;
	float m_far;
	float m_volnear;
	float m_volfar;
	float m_scale;
public:
	static void Init();
	TRndVFXFog();
	virtual ~TRndVFXFog() {}
	virtual void Render();
	virtual void Release();
	void SetTint(const TRGB& col);
	void SetNearFar(const float nval, const float fval, const float volnval, const float volfval);
	void SetScale(const float scale);
};

#endif
