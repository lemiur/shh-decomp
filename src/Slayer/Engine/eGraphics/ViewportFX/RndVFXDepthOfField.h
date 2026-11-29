#ifndef RNDVFXDEPTHOFFIELD_H
#define RNDVFXDEPTHOFFIELD_H

#include "RndVFXManager.h"

struct TRndVFXDepthOfField : public TRndVFX
{
private:
	float m_DOFPower;
	float m_nearPlane;
	float m_focusPlane;
	float m_farPlane;
public:
	static void PreAllocateTextures();
	TRndVFXDepthOfField();
	virtual ~TRndVFXDepthOfField() {}
	static void Init();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void Render();
	virtual void Release();
	void SetParams(float power, float _near, float focusPoint, float _far);
};

#endif
