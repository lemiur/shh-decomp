#include "TLightFan.h"
#include "InstanceManager.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.hpp"












TLightFanProjector::TLightFanProjector() : m_rgbColor(1.0f, 1.0f, 1.0f), m_fFOV(45.0f), m_fNearClip(1.0f), m_fFarClip(400.0f), m_intensity(1.0f), m_bCastShadows(true), m_attenuationType(RND_LIGHT_ATTENUATION_NONE), m_pProjectorLight(0) // FUNCTION: SHH 0x107c9b70
{
}

TLightFanProjector::~TLightFanProjector() // FUNCTION: SHH 0x107c9c30
{
	Clear();
}

void TLightFanProjector::Init() // STUB: SHH 0x107c9c80 // Needs the projector/flare setup or render geometry.
{




















}

void TLightFanProjector::PreCache() // STUB: SHH 0x107c9f90 // Needs the projector/flare setup or render geometry.
{




}

void TLightFanProjector::Clear() // FUNCTION: SHH 0x107ca040
{
	if (m_pProjectorLight)
	{

		m_pProjectorLight->MarkForDeletion();
		m_pProjectorLight = 0;
	}
}














void TLightFanProjector::Prop_Serialize(TScriptDef* pDef) // STUB: SHH 0x107ca080 // Needs the projector/flare setup or render geometry.
{







}










TLightFan::TLightFan() // STUB: SHH 0x107ca1e0 // Needs the projector/flare setup or render geometry.
{



}

TLightFan::~TLightFan() // FUNCTION: SHH 0x107ca340
{
	Clear();
}

void TLightFan::Clear() // FUNCTION: SHH 0x107ca3a0
{
	m_aProjector.Clear();
}

void TLightFan::Prop_Serialize(TScriptDef* pDef) // STUB: SHH 0x107ca3c0 // Needs the projector/flare setup or render geometry.
{











}

void TLightFan::Init() // STUB: SHH 0x107ca630 // Needs the projector/flare setup or render geometry.
{













}

void TLightFan::PreCache() // STUB: SHH 0x107ca6f0 // Needs the projector/flare setup or render geometry.
{






}


// macro expansion (lines 160-251): TLightFan::Render, `TLightFan::Render'::`2'::TInline::Lerp // STUB: SHH 0x107ca7a0 // STUB: SHH 0x107caeb0 // Needs the projector/flare setup or render geometry.




























































































void TLightFan::Tick(float fTimeElapsed) // FUNCTION: SHH 0x107caed0
{

}





TLightFanFlare::TLightFanFlare() : m_bEnableFan(true), m_bEnableFlare(false), m_bTurnedOn(true) // FUNCTION: SHH 0x107caee0
{
}

TLightFanFlare::~TLightFanFlare() // FUNCTION: SHH 0x107caf50
{
}

void TLightFanFlare::Prop_Serialize(TScriptDef* pDef) // STUB: SHH 0x107cafa0 // Needs the projector/flare setup or render geometry.
{




}

void TLightFanFlare::Init() // FUNCTION: SHH 0x107cb080
{
	m_aFan.Init();
	m_aLensflare.Init();
}

void TLightFanFlare::PreCache() // FUNCTION: SHH 0x107cb0a0
{
	m_aFan.PreCache();
	m_aLensflare.PreCache();
}

void TLightFanFlare::Render(const TGTickParams& params, const TMatrix4& tmWorld) // STUB: SHH 0x107cb0c0 // Needs the projector/flare setup or render geometry.
{















}

void TLightFanFlare::Tick(float fTimeElapsed) // FUNCTION: SHH 0x107cb160
{
}

// STUB: SHH 0x107cb6f0 ??$Prop_AddGrp__@UTLensFlare@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTLensFlare@@G0H@Z // Needs the projector/flare setup or render geometry.
