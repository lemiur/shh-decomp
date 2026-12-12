#ifndef XMLSPECIALFXDISPLAYOBJECT_H
#define XMLSPECIALFXDISPLAYOBJECT_H

#include <XMLSpecialFX_DisplayObjectBase.hpp>
#include "xmlspecialfx_depthoffieldfx.hpp"
#include "xmlspecialfx_fogfx.hpp"
#include "xmlspecialfx_weatherfxtextures.hpp"
#include "xmlspecialfx_weatherrainfx.hpp"
#include "xmlspecialfx_weathersnowfx.hpp"
#include "xmlspecialfx_weatherfogfx.hpp"
#include "xmlspecialfx_weatherparticlefogfx.hpp"
#include "xmlspecialfx_cinemafiltertintfx.hpp"
#include "xmlspecialfx_cinemafilterbrightnessfx.hpp"
#include "xmlspecialfx_cinemafiltertonemapfx.hpp"
#include "xmlspecialfx_cinemafilterbloomfx.hpp"
#include "xmlspecialfx_cinemafiltergrainfx.hpp"
#include "xmlspecialfx_cinemafilterdepthoffieldfx.hpp"
#include "xmlspecialfx_motionblur.hpp"
#include "xmlspecialfx_heathazefx.hpp"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"

template <class TRndVFXType, class TFXType, bool PostPass>
struct TXML_SFX_SharedRNDVFX_DisplayObj : public DisplayObjectBase<TFXType>
{
	TXML_SFX_SharedRNDVFX_DisplayObj(TRndVFXType& vfx)
		: m_VFX(vfx), m_bAddedToCamera(false)
	{}

	~TXML_SFX_SharedRNDVFX_DisplayObj() {}

	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void Release();
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget) { return false; }

private:
	TRndVFXType& m_VFX;
	bool m_bAddedToCamera;
	virtual void UpdateEffect();
	static eFXPassType GetFXPassType()
	{
		return PostPass ? RND_CAMFXPASS_POST : RND_CAMFXPASS_PRE;
	}
};

struct TXML_SFX_WeatherTexture_DisplayObj : public DisplayObjectBase<TWeatherFXTextures>
{
	TXML_SFX_WeatherTexture_DisplayObj() {}
	~TXML_SFX_WeatherTexture_DisplayObj() {} // STUB: SHH 0x1081b400 // 0x24 vs 0x1c. Typed Unlock fixes the base only. Folding pRM into pIF->Res()->Unlock(res) leaves 0x24 here and grows the base. Check ToAllTextures callback trials in the outer dtor.
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestState) { return false; } // FUNCTION: SHH 0x1081b470
	virtual bool Tick(float elapsedTime) { return true; } // FUNCTION: SHH 0x1081b490
private:
	TWeatherFXTextures m_CurState;
	virtual void UpdateEffect() {} // FUNCTION: SHH 0x1081b4b0
};

struct TXML_SFX_WeatherFog_DisplayObj : public DisplayObjectBase<TWeatherFogFX>
{
	TXML_SFX_WeatherFog_DisplayObj() {}
	~TXML_SFX_WeatherFog_DisplayObj() {} // FUNCTION: SHH 0x1081b560
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget) { return false; } // FUNCTION: SHH 0x1081b590
private:
	virtual void UpdateEffect();
	void CopyParametersToFogManager(const TWeatherFogFX& data);
};

struct TXML_SFX_WeatherParticleFog_DisplayObj : public DisplayObjectBase<TWeatherParticleFogFX>
{
	TXML_SFX_WeatherParticleFog_DisplayObj() : m_bAddedToCamera(false) {}
	~TXML_SFX_WeatherParticleFog_DisplayObj() {} // FUNCTION: SHH 0x1081b6d0
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget) { return false; } // FUNCTION: SHH 0x1081b700
private:
	virtual void UpdateEffect();
	void InitOnce();
	void CopyParametersToParticleFogManager(const TWeatherParticleFogFX&);
	bool m_bAddedToCamera;
};

struct TXML_SFX_WeatherRain_DisplayObj : public DisplayObjectBase<TWeatherRainFX>
{
	TXML_SFX_WeatherRain_DisplayObj() : m_bAddedToCamera(false) {}
	~TXML_SFX_WeatherRain_DisplayObj() {} // FUNCTION: SHH 0x1081b7d0
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget) { return false; } // FUNCTION: SHH 0x1081b800
private:
	void LoadResources();
	virtual void UpdateEffect();
	void InitOnce();
	bool m_bAddedToCamera;
};

struct TXML_SFX_WeatherSnow_DisplayObj : public DisplayObjectBase<TWeatherSnowFX>
{
	TXML_SFX_WeatherSnow_DisplayObj() : m_bAddedToCamera(false) {}
	~TXML_SFX_WeatherSnow_DisplayObj() {} // FUNCTION: SHH 0x1081b9c0
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget) { return false; } // FUNCTION: SHH 0x1081b9f0
private:
	virtual void UpdateEffect();
	void InitOnce();
	bool m_bAddedToCamera;
};

struct TXML_SFX_MotionBlur_DisplayObj : public DisplayObjectBase<TMotionBlurFX>
{
	TXML_SFX_MotionBlur_DisplayObj() {}
	~TXML_SFX_MotionBlur_DisplayObj() {}
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual bool Tick(float elapsed);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget) { return false; } // FUNCTION: SHH 0x1081bb20
private:
	virtual void UpdateEffect() {} // FUNCTION: SHH 0x1081bb40
};

#include "XMLSpecialFXDisplayObject.hpp"

struct TXML_SFX_HeatHaze_DisplayObj : public DisplayObjectBase<THeatHazeFX>
{
	TXML_SFX_HeatHaze_DisplayObj();
	~TXML_SFX_HeatHaze_DisplayObj();
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual bool Tick(float elapsed);
	virtual bool IsCurrentTarget(const TXMLSpecialFX*);
private:
	virtual void UpdateEffect();
};

#endif
