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
