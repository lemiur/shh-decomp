#include "XMLSpecialFXDisplayObject.h"
#include "../../../Slayer/Engine/eGraphics/Components/rndWeatherMgr.h"
#include "StdMemory.h"








void TXML_SFX_WeatherTexture_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10807ee0
{
	if (m_Initialised)
		return;

	m_Initialised = true;
	PushNewState(pInitialState, 0);
}

void TXML_SFX_WeatherTexture_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10807f20
{
	ASSERT(pNewState->IsType( XML_SFX_WEATHER_TEXTURES ));
	if (!pNewState->IsType( XML_SFX_WEATHER_TEXTURES ))
	{
		return;
	}

	const TWeatherFXTextures* pState = static_cast<const TWeatherFXTextures*>(pNewState);
	g_pRndWeatherMgr->SetSnowTextures(pState->m_SnowTexture);
	g_pRndWeatherMgr->SetRainTextures(pState->m_RainDiffuseTexture, pState->m_RainNormalTexture, pState->m_RainSplashTexture);






	m_CurrentState = *pNewState;
}



void TXML_SFX_WeatherFog_DisplayObj::CopyParametersToFogManager(const TWeatherFogFX& data) // FUNCTION: SHH 0x10807fd0
{
	TRndWeatherFog& fog = g_pRndWeatherMgr->GetFogManager();

	TRndWeatherFog::Settings settings(data.m_Settings);
	settings.m_Color.r /= 255.0;
	settings.m_Color.g /= 255.0;
	settings.m_Color.b /= 255.0;
	settings.m_Color.a /= 255.0;

	fog.ReplaceSettings(settings);
}


void TXML_SFX_WeatherFog_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10808090
{
	if (m_Initialised)
		return;
	m_Initialised = true;


	Mem_PushCategory("Weather Fog", MEMORYGROUP_FX_UI);


	m_CurrentState = *pInitialState;

	CopyParametersToFogManager(m_CurrentState);
	g_pRndWeatherMgr->Enable(0, false, m_CurrentState.m_enable, true);



	Mem_PopCategory("Weather Fog");
}

void TXML_SFX_WeatherFog_DisplayObj::UpdateEffect() // FUNCTION: SHH 0x10808120
{
	g_pRndWeatherMgr->GetFogManager().SetEnabled(m_CurrentState.m_enable);
	CopyParametersToFogManager(m_CurrentState);
}




void TXML_SFX_WeatherParticleFog_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10808170
{
	if (m_Initialised)
		return;
	m_Initialised = true;


	Mem_PushCategory("Weather Particle Fog", MEMORYGROUP_FX_UI);


	m_CurrentState = *pInitialState;

	g_pRndWeatherMgr->GetParticleFogManager().ApplyParams(m_CurrentState.m_farFogParams);

	g_pRndWeatherMgr->EnableParticleFog(m_CurrentState.m_enable);


	Mem_PopCategory("Weather Particle Fog");
}

void TXML_SFX_WeatherParticleFog_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10808250
{
	DisplayObjectBase<TWeatherParticleFogFX>::PushNewState(pNewState, channel);
	if (pNewState != &m_ZeroState)
	{
		InitOnce();
	}
}



void TXML_SFX_WeatherParticleFog_DisplayObj::UpdateEffect() // FUNCTION: SHH 0x10808290
{

	g_pRndWeatherMgr->EnableParticleFog(m_CurrentState.m_enable);
	g_pRndWeatherMgr->GetParticleFogManager().ApplyParams(m_CurrentState.m_farFogParams);
	if (m_CurrentState.m_particleFogTexture != TResource<TRndTexture>::Null)
		TRndWeatherParticleFog::SetTexture(m_CurrentState.m_particleFogTexture);


}


void TXML_SFX_WeatherParticleFog_DisplayObj::InitOnce() // FUNCTION: SHH 0x10808350
{
}
































void TXML_SFX_WeatherRain_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10808620
{
	DisplayObjectBase<TWeatherRainFX>::PushNewState(pNewState, channel);
	if (pNewState != &m_ZeroState)
	{
		InitOnce();
	}
}

void TXML_SFX_WeatherRain_DisplayObj::LoadResources() // FUNCTION: SHH 0x10808660
{
}






























































































void TXML_SFX_WeatherSnow_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10808d40
{
	DisplayObjectBase<TWeatherSnowFX>::PushNewState(pNewState, channel);
	if (pNewState != &m_ZeroState)
	{
		InitOnce();
	}
}





































void TXML_SFX_MotionBlur_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x108091b0
{
	if (m_Initialised)
		return;

	m_Initialised = true;
	m_CurrentState = *pInitialState;
}

bool TXML_SFX_MotionBlur_DisplayObj::Tick(float elapsed) // FUNCTION: SHH 0x108091f0
{
	if (DisplayObjectBase<TMotionBlurFX>::Tick(elapsed))
	{
		m_CurrentState.SetRnDEffect(0);
	}
	return true;
}



void TXML_SFX_HeatHaze_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10809230
{
	if (m_Initialised)
		return;

	m_Initialised = true;
	m_CurrentState = *pInitialState;
}

bool TXML_SFX_HeatHaze_DisplayObj::Tick(float elapsed) // FUNCTION: SHH 0x10809270
{
	if (DisplayObjectBase<THeatHazeFX>::Tick(elapsed))
	{
		m_CurrentState.SetRnDEffect(0);
	}
	return true;
}

// FUNCTION: SHH 0x10809d50 ?PushNewState@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
template void DisplayObjectBase<TWeatherParticleFogFX>::PushNewState(TXMLSpecialFX const*, int);
// FUNCTION: SHH 0x10809f10 ?PushNewState@?$DisplayObjectBase@UTWeatherRainFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
template void DisplayObjectBase<TWeatherRainFX>::PushNewState(TXMLSpecialFX const*, int);
// FUNCTION: SHH 0x1080a0c0 ?PushNewState@?$DisplayObjectBase@UTWeatherSnowFX@@@@UAEXPBUTXMLSpecialFX@@H@Z
template void DisplayObjectBase<TWeatherSnowFX>::PushNewState(TXMLSpecialFX const*, int);
// FUNCTION: SHH 0x1080a270 ?Tick@?$DisplayObjectBase@UTMotionBlurFX@@@@UAE_NM@Z
template bool DisplayObjectBase<TMotionBlurFX>::Tick(float);
// FUNCTION: SHH 0x1080a3c0 ?Tick@?$DisplayObjectBase@UTHeatHazeFX@@@@UAE_NM@Z
template bool DisplayObjectBase<THeatHazeFX>::Tick(float);
// FUNCTION: SHH 0x1080a510 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEHXZ
template int DisplayObjectBase<TWeatherParticleFogFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080a5c0 ?EnableChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEXH@Z
template void DisplayObjectBase<TWeatherParticleFogFX>::EnableChannel(int);
// FUNCTION: SHH 0x1080a650 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherParticleFogFX@@@@IAEXH@Z
template void DisplayObjectBase<TWeatherParticleFogFX>::SetupTransitionToChannel(int);
// FUNCTION: SHH 0x1080a760 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEHXZ
template int DisplayObjectBase<TWeatherRainFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080a810 ?EnableChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEXH@Z
template void DisplayObjectBase<TWeatherRainFX>::EnableChannel(int);
// FUNCTION: SHH 0x1080a8a0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherRainFX@@@@IAEXH@Z
template void DisplayObjectBase<TWeatherRainFX>::SetupTransitionToChannel(int);
// FUNCTION: SHH 0x1080a9a0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEHXZ
template int DisplayObjectBase<TWeatherSnowFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080aa50 ?EnableChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEXH@Z
template void DisplayObjectBase<TWeatherSnowFX>::EnableChannel(int);
// FUNCTION: SHH 0x1080aae0 ?SetupTransitionToChannel@?$DisplayObjectBase@UTWeatherSnowFX@@@@IAEXH@Z
template void DisplayObjectBase<TWeatherSnowFX>::SetupTransitionToChannel(int);
// FUNCTION: SHH 0x1080abe0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEHXZ
template int DisplayObjectBase<TMotionBlurFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080ac90 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTMotionBlurFX@@@@IAEMXZ
template float DisplayObjectBase<TMotionBlurFX>::CalculateNormalizedInterpolant();
// FUNCTION: SHH 0x1080adc0 ?GetHightestEnabledChannel@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEHXZ
template int DisplayObjectBase<THeatHazeFX>::GetHightestEnabledChannel();
// FUNCTION: SHH 0x1080ae70 ?CalculateNormalizedInterpolant@?$DisplayObjectBase@UTHeatHazeFX@@@@IAEMXZ
template float DisplayObjectBase<THeatHazeFX>::CalculateNormalizedInterpolant();

// FUNCTION: SHH 0x108097a0 ??0Settings@TRndWeatherFog@@QAE@ABU01@@Z
