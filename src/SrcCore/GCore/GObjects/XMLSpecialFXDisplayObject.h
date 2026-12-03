#ifndef XMLSPECIALFXDISPLAYOBJECT_H
#define XMLSPECIALFXDISPLAYOBJECT_H

#include <XMLSpecialFX_DisplayObjectBase.hpp>
#include "XMLSpecialFX_WeatherFXTextures.hpp"
#include "XMLSpecialFX_WeatherFogFX.hpp"
#include "XMLSpecialFX_WeatherParticleFogFX.hpp"
#include "XMLSpecialFX_WeatherRainFX.hpp"
#include "XMLSpecialFX_WeatherSnowFX.hpp"
#include "XMLSpecialFX_MotionBlur.hpp"
#include "XMLSpecialFX_HeatHazeFX.hpp"

struct TXML_SFX_WeatherParticleFog_DisplayObj : public DisplayObjectBase<TWeatherParticleFogFX>
{
	TXML_SFX_WeatherParticleFog_DisplayObj();
	~TXML_SFX_WeatherParticleFog_DisplayObj();
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget);
private:
	virtual void UpdateEffect();
	void InitOnce();
	void CopyParametersToParticleFogManager(const TWeatherParticleFogFX&);
	bool m_bAddedToCamera;
};

struct TXML_SFX_WeatherRain_DisplayObj : public DisplayObjectBase<TWeatherRainFX>
{
	TXML_SFX_WeatherRain_DisplayObj();
	~TXML_SFX_WeatherRain_DisplayObj();
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget);
private:
	void LoadResources();
	virtual void UpdateEffect();
	void InitOnce();
	bool m_bAddedToCamera;
};

struct TXML_SFX_WeatherSnow_DisplayObj : public DisplayObjectBase<TWeatherSnowFX>
{
	TXML_SFX_WeatherSnow_DisplayObj();
	~TXML_SFX_WeatherSnow_DisplayObj();
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget);
private:
	virtual void UpdateEffect();
	void InitOnce();
	bool m_bAddedToCamera;
};

struct TXML_SFX_WeatherFog_DisplayObj : public DisplayObjectBase<TWeatherFogFX>
{
	TXML_SFX_WeatherFog_DisplayObj();
	~TXML_SFX_WeatherFog_DisplayObj();
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget);
private:
	virtual void UpdateEffect();
	void CopyParametersToFogManager(const TWeatherFogFX& data);
};

struct TXML_SFX_WeatherTexture_DisplayObj : public DisplayObjectBase<TWeatherFXTextures>
{
	TXML_SFX_WeatherTexture_DisplayObj();
	~TXML_SFX_WeatherTexture_DisplayObj();
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual void PushNewState(const TXMLSpecialFX* pNewState, int channel);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestState);
	virtual bool Tick(float elapsedTime);
private:
	TWeatherFXTextures m_CurState;
	virtual void UpdateEffect();
};

struct TXML_SFX_MotionBlur_DisplayObj : public DisplayObjectBase<TMotionBlurFX>
{
	TXML_SFX_MotionBlur_DisplayObj();
	~TXML_SFX_MotionBlur_DisplayObj();
	virtual void Init(const TXMLSpecialFX* pInitialState);
	virtual bool Tick(float elapsed);
	virtual bool IsCurrentTarget(const TXMLSpecialFX* pTestTarget);
private:
	virtual void UpdateEffect();
};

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
