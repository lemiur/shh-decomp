#ifndef XMLSPECIALFXSTATEMANAGER_HPP
#define XMLSPECIALFXSTATEMANAGER_HPP

#include "XMLSpecialFXDisplayObject.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXDepthOfField.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXFog.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXCinemaFilters.h"
#include "../../../Slayer/Engine/eGraphics/ViewportFX/RndVFXHeatHaze.h"
#include "StdAssert.h"
#include "StdSimple.h"
// Keeps the special effects that are shown now, one display object for each type of effect.
struct TXMLStateManager
{
	TXMLStateManager() // FUNCTION: SHH 0x1081ae00
		: m_DepthOfField(m_RND_DepthOfField),
		  m_Fog(m_RND_Fog),
		  m_CinemaFilterTint(m_RND_CinemaFilters),
		  m_HeatHaze(m_RND_HeatHaze),
		  m_CinemaFilterBrightness(m_RND_CinemaFilters),
		  m_CinemaFilterToneMap(m_RND_CinemaFilters),
		  m_CinemaFilterBloom(m_RND_CinemaFilters),
		  m_CinemaFilterDepthOfField(m_RND_CinemaFilters),
		  m_CinemaFilterGrain(m_RND_CinemaFilters)
	{}

	void Reset();
	void ReleaseAll();
	void HandleMapUnload();
	void Init(const TXMLSpecialFX* effect);
	void PreCache(const TXMLSpecialFX* effect);
	void Push(const TXMLSpecialFX* effect, int channel);
	bool IsCurrentTarget(const TXMLSpecialFX* effect);
	void Tick(float elapsed);
	void ClearChannel(int channel);
	void ClearChannel(XMLSpecialFXType type, int channel);
	void ClearEffectToGlobal(XMLSpecialFXType type);









	bool IsValidXMLSpecialFXType(XMLSpecialFXType fxType)
	{
		bool check = (fxType >= XML_SFX_FIRST && fxType < XML_SFX_COUNT);
		ASSERT(check);
		return check;
	}

private:
	TRndVFXDepthOfField m_RND_DepthOfField;
	TRndVFXFog m_RND_Fog;
	TRndVFXCinemaFilters m_RND_CinemaFilters;
	TRndVFXHeatHaze m_RND_HeatHaze;

	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXDepthOfField, TDepthOfFieldFX, true> m_DepthOfField;
	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXFog, TFogFX, false> m_Fog;
	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXCinemaFilters, TCinemaFilterTintFX, true> m_CinemaFilterTint;
	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXHeatHaze, THeatHazeFX, true> m_HeatHaze;
	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXCinemaFilters, TCinemaFilterBrightnessFX, true> m_CinemaFilterBrightness;
	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXCinemaFilters, TCinemaFilterToneMapFX, true> m_CinemaFilterToneMap;
	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXCinemaFilters, TCinemaFilterBloomFX, true> m_CinemaFilterBloom;
	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXCinemaFilters, TCinemaFilterDepthOfFieldFX, true> m_CinemaFilterDepthOfField;
	TXML_SFX_SharedRNDVFX_DisplayObj<TRndVFXCinemaFilters, TCinemaFilterGrainFX, true> m_CinemaFilterGrain;

	TXML_SFX_WeatherTexture_DisplayObj m_WeatherTexture;
	TXML_SFX_WeatherFog_DisplayObj m_WeatherFog;
	TXML_SFX_WeatherParticleFog_DisplayObj m_WeatherParticleFog;
	TXML_SFX_WeatherRain_DisplayObj m_WeatherRain;
	TXML_SFX_WeatherSnow_DisplayObj m_WeatherSnow;
	TXML_SFX_MotionBlur_DisplayObj m_MotionBlur;

	IDisplayObject& GetDisplayObjectByEffectType(XMLSpecialFXType type);
};


// Returns the display object for a type of effect. For an unknown type, returns one that does nothing.
IDisplayObject& TXMLStateManager::GetDisplayObjectByEffectType(XMLSpecialFXType type) // FUNCTION: SHH 0x108179a0
{
	switch (type)
	{
	case XML_SFX_DEPTH_OF_FIELD:
		return m_DepthOfField;

	case XML_SFX_FOG:
		return m_Fog;

	case XML_SFX_WEATHER_TEXTURES:
		return m_WeatherTexture;

	case XML_SFX_WEATHER_RAIN:
		return m_WeatherRain;

	case XML_SFX_WEATHER_SNOW:
		return m_WeatherSnow;




	case XML_SFX_WEATHER_FOG:
		return m_WeatherFog;

	case XML_SFX_WEATHER_PARTICLEFOG:
		return m_WeatherParticleFog;

	case XML_SFX_CINEMAFILTERTINT:
		return m_CinemaFilterTint;

	case XML_SFX_CINEMAFILTERBRIGHTNESS:
		return m_CinemaFilterBrightness;

	case XML_SFX_CINEMAFILTERTONEMAP:
		return m_CinemaFilterToneMap;




	case XML_SFX_CINEMAFILTERBLOOM:
		return m_CinemaFilterBloom;

	case XML_SFX_CINEMAFILTERGRAIN:
		return m_CinemaFilterGrain;

	case XML_SFX_CINEMAFILTERDEPTHOFFIELD:
		return m_CinemaFilterDepthOfField;

	case XML_SFX_MOTION_BLUR:
		return m_MotionBlur;

	case XML_SFX_HEAT_HAZE:
		return m_HeatHaze;

	default:
		ASSERTMSG(false, "Encountered XMLSpecialFX type that is unsupported by the XMLSpecialFXStateManager.");
		static DisplayObjectNULL nullObject;
		return nullObject;
	}
}
// Sets up the display of an effect with its first settings.
void TXMLStateManager::Init(const TXMLSpecialFX* effect) // FUNCTION: SHH 0x10817b90
{
	if (!IsValidXMLSpecialFXType(effect->GetType()))
		return;


	GetDisplayObjectByEffectType(effect->GetType()).Init(effect);
}
// Clears the settings of all effects. The next Tick() switches off those with no channel above 0 in use.
void TXMLStateManager::Reset() // FUNCTION: SHH 0x10817c30
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		GetDisplayObjectByEffectType(static_cast<XMLSpecialFXType>(i)).Reset();
}
// Releases what depth of field, fog, haze and cinema filters draw with. Weather and motion blur keep theirs.
void TXMLStateManager::ReleaseAll() // FUNCTION: SHH 0x10817c80
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		GetDisplayObjectByEffectType(static_cast<XMLSpecialFXType>(i)).Release();
}
// Clears all effects when a level is unloaded, so that they must be set up again.
void TXMLStateManager::HandleMapUnload() // FUNCTION: SHH 0x10817cd0
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		GetDisplayObjectByEffectType(static_cast<XMLSpecialFXType>(i)).OnMapUnload();
}
// Only checks the type of the effect; nothing is loaded ahead of time here.
void TXMLStateManager::PreCache(const TXMLSpecialFX* effect) // FUNCTION: SHH 0x10817d20
{
	if (!IsValidXMLSpecialFXType(effect->GetType()))
		return;
}
// Shows an effect. The highest channel in use decides what is seen, but weather textures ignore the channel.
void TXMLStateManager::Push(const TXMLSpecialFX* effect, int channel) // FUNCTION: SHH 0x10817d90
{
	if (!IsValidXMLSpecialFXType(effect->GetType()))
		return;


	GetDisplayObjectByEffectType(effect->GetType()).PushNewState(effect, channel);
}
// Always returns false, because no display object implements the test.
bool TXMLStateManager::IsCurrentTarget(const TXMLSpecialFX* effect) // FUNCTION: SHH 0x10817e30
{
	if (!IsValidXMLSpecialFXType(effect->GetType()))
		return false;


	return GetDisplayObjectByEffectType(effect->GetType()).IsCurrentTarget(effect);
}
// Stops the effects of all types on one channel.
void TXMLStateManager::ClearChannel(int channel) // FUNCTION: SHH 0x10817ed0
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		ClearChannel(static_cast<XMLSpecialFXType>(i), channel);
}
// Stops one type of effect on a channel. Channel 0 holds the global effect and can't be cleared.
void TXMLStateManager::ClearChannel(XMLSpecialFXType type, int channel) // FUNCTION: SHH 0x10817f10
{
	if (channel == 0)
	{
		Warning(WARNING_LevelDesign, "Attempt was made, and ignored, to clear an effect on channel 0");
		return;
	}

	GetDisplayObjectByEffectType(type).ClearChannel(channel);
}
// Clears channels 1 to 7 for one type of effect, so that the global one shows again. Weather textures stay.
void TXMLStateManager::ClearEffectToGlobal(XMLSpecialFXType type) // FUNCTION: SHH 0x10817fc0
{
	IDisplayObject& displayObj = GetDisplayObjectByEffectType(type);
	for (int i = 1; i < XMLSpecialFXConstants::NUMBER_OF_CHANNELS; ++i)
		displayObj.ClearChannel(i);
}
// Moves the blending of all effects forward.
void TXMLStateManager::Tick(float elapsed) // FUNCTION: SHH 0x10818010
{
	for (int i = XML_SFX_FIRST; i < XML_SFX_COUNT; ++i)
		GetDisplayObjectByEffectType(static_cast<XMLSpecialFXType>(i)).Tick(elapsed);
}

#endif
