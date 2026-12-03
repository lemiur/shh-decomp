#include "XMLSpecialFXDisplayObject.h"










void TXML_SFX_WeatherTexture_DisplayObj::Init(const TXMLSpecialFX* pInitialState) // FUNCTION: SHH 0x10807ee0
{
	if (m_Initialised)
		return;

	m_Initialised = true;
	PushNewState(pInitialState, 0);
}






















































































void TXML_SFX_WeatherParticleFog_DisplayObj::PushNewState(const TXMLSpecialFX* pNewState, int channel) // FUNCTION: SHH 0x10808250
{
	DisplayObjectBase<TWeatherParticleFogFX>::PushNewState(pNewState, channel);
	if (pNewState != &m_ZeroState)
	{
		InitOnce();
	}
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

bool TXML_SFX_MotionBlur_DisplayObj::Tick(float elapsed) // STUB: SHH 0x108091f0 // The motion-blur state-tick call arguments still differ.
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

bool TXML_SFX_HeatHaze_DisplayObj::Tick(float elapsed) // STUB: SHH 0x10809270 // The heat-haze state-tick call arguments still differ.
{
	if (DisplayObjectBase<THeatHazeFX>::Tick(elapsed))
	{
		m_CurrentState.SetRnDEffect(0);
	}
	return true;
}
