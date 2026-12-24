#include "RenderAPI.h"
#include <standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "SHV_ILightFlickerController.h"
#include "InstanceManager.h"
#include "TProperty.h"
#include "StdSequenceOptimizers.hpp"
#include "../../SrcCore/GCore/GObjects/GOTypes.h"
#include "IDynamicLight.h"
#include "Scene/RndLight.hpp"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdAssert.h"
// include: c:\slayer\PC\Slayer
static const char* s_flagNames[] = { "Trigger On Startup", "Loop", 0 }; // no retail code reads it
#include "SHV_CharClassNames.h"
static const char* s_flickerPhaseTypes[] =
{
	"Strobe", "On", "Off", "Ramp Up", "Ramp Down", 0
};


INSTANCE_IMPLEMENT(ILightFlickerController, IEntity) // FUNCTION: SHH 0x10e29240 // FUNCTION: SHH 0x10e29250 // FUNCTION: SHH 0x10e29260 // FUNCTION: SHH 0x10e29270 // FUNCTION: SHH 0x10e29280
// Starts without any lights.
ILightFlickerController::ILightFlickerController() // FUNCTION: SHH 0x10e292c0
{
}

// Nothing to release beyond the members.
ILightFlickerController::~ILightFlickerController() // FUNCTION: SHH 0x10e29320
{
}

// Fails with a warning if no lights are attached.
bool ILightFlickerController::Init() // FUNCTION: SHH 0x10e29380
{
	if (m_dFlickeringLights.Length() == 0)
	{
		Warning(WARNING_LevelDesign, *TString("ILightFlickerController %d has no attached lights.", GetID()));
		return false;
	}

	return IObject::Init();
}

// Prepares the attached lights. Lights set to trigger on startup begin their first phase here, but the phases
// only advance once the controller itself is triggered.
void ILightFlickerController::InitInLevel() // FUNCTION: SHH 0x10e29470
{
	if (m_dFlickeringLights.Length() == 0)
	{
		Warning(WARNING_LevelDesign, *TString("ILightFlickerController %d has no valid attached light.", GetID()));
		return;
	}

	for (unsigned int iLight = 0; iLight < static_cast<unsigned int>(m_dFlickeringLights.Length()); ++iLight)
	{
		m_dFlickeringLights.At(iLight).InitInLevel(this);
	}
}


// Turns on ticking and starts the lights that are not already in a phase.
void ILightFlickerController::Trigger() // FUNCTION: SHH 0x10e295a0
{
	IEntity::Trigger();
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	for (unsigned int i = 0; i < static_cast<unsigned int>(m_dFlickeringLights.Length()); ++i)
		m_dFlickeringLights.At(i).Trigger();
}




// Stops ticking and untriggers the lights. Only a looping light built into the level can stay on.
void ILightFlickerController::UnTrigger() // FUNCTION: SHH 0x10e29610
{
	IEntity::UnTrigger();
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);

	for (unsigned int i = 0; i < static_cast<unsigned int>(m_dFlickeringLights.Length()); ++i)
		m_dFlickeringLights.At(i).UnTrigger();
}




// Advances the flicker of every attached light.
void ILightFlickerController::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10e29680
{
	for (unsigned int iLight = 0; iLight < static_cast<unsigned int>(m_dFlickeringLights.Length()); ++iLight)
	{
		m_dFlickeringLights[iLight].Tick(params.elapsed);
	}
}
void ILightFlickerController::Prop_Serialize() // FUNCTION: SHH 0x10e296e0
{
	IObject::Prop_Serialize();

	TProperty* pProperty = GetClassScriptDef()->Prop_AddGrpList_("Flickering Lights", m_dFlickeringLights, 16, 0, __FILE__, __LINE__);
	pProperty->SetHelpText("Lights controlled by this ILightFlickerController.");
	pProperty->nSlayEdPropType = 2;
}
// Draws a link or line to every controlled light in the editor.
void ILightFlickerController::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& renderList) // FUNCTION: SHH 0x10e29750
{
	IEntity::SlayEd_QueryDrawInfo(renderList);

	for (int i = 0; i < m_dFlickeringLights.Length(); i++)
		m_dFlickeringLights.At(i).SlayEd_QueryDrawInfo(renderList, this);
}
// Looks the light up and draws a green link to a light object, or a line for a light built into the level.
void ILightFlickerController::TFlickeringLight::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& renderList, ILightFlickerController* pOwner) // FUNCTION: SHH 0x10e297c0
{
	ILightControl::LinkSectors(m_light, pOwner);
	ILightControl::LinkResources(m_light, pOwner, false);

	if (m_light.m_LightInstance)
	{
		renderList.Add(new TInstRenderDataLink(pOwner, m_light.m_LightInstance, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
	else if (m_light.m_pRndLight)
	{
		TVector vLightPos = TVector::ZERO;

		switch (m_light.m_pRndLight->GetTechnique())
		{
		case RND_LIGHT_TECHNIQUE_PERVERTEX:
			{
				TRndVertexLight* pVertLight = reinterpret_cast<TRndVertexLight*>(m_light.m_pRndLight);
				vLightPos = pVertLight->GetPosition();
			}
			break;
		case RND_LIGHT_TECHNIQUE_PERPIXEL:
			{
				TRndPixelLight* pPixelLight = reinterpret_cast<TRndPixelLight*>(m_light.m_pRndLight);
				vLightPos = pPixelLight->GetPosition();
			}
			break;
		default:
			{
				// NOTE: Original bug — casts TRndLight* directly to TRndCamera* instead of TRndProjectorLight*.
				TRndCamera* pProjLight = reinterpret_cast<TRndCamera*>(m_light.m_pRndLight);
				vLightPos = pProjLight->GetViewMatrix().rl;
			}
			break;
		}
		renderList.Add(new TInstRenderDataLine(TVector::ZERO, vLightPos));
	}
}

// Exposes the length and type of the phase and, for a strobe, the range of its on and off times.
void ILightFlickerController::TFlickerPhase::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e29b50
{
	pScriptDef->Prop_AddFlt("Phase Duration", fDuration, 0, -1.0e38f, 1.0e38f)->SetHelpText("How long the phase is active before continuing to the next (in seconds).");

	if (pScriptDef->Prop_AddFltrGrpBegin_("Type", reinterpret_cast<int&>(eType), 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddFltrGrp_Label(s_flickerPhaseTypes[PHASETYPE_Strobe]);

		pScriptDef->Prop_AddFlt("Light On Min", fStrobe_LightOnMin, 0, -1.0e38f, 1.0e38f)->SetHelpText("The minimum time the light is on (in seconds).");
		pScriptDef->Prop_AddFlt("Light On Max", fStrobe_LightOnMax, 0, -1.0e38f, 1.0e38f)->SetHelpText("The maximum time the light is on (in seconds).");
		pScriptDef->Prop_AddFlt("Light Off Min", fStrobe_LightOffMin, 0, -1.0e38f, 1.0e38f)->SetHelpText("The minimum time the light is off (in seconds).");
		pScriptDef->Prop_AddFlt("Light Off Max", fStrobe_LightOffMax, 0, -1.0e38f, 1.0e38f)->SetHelpText("The maximum time the light is off (in seconds).");


		pScriptDef->Prop_AddFltrGrp_Label(s_flickerPhaseTypes[PHASETYPE_On]);
		pScriptDef->Prop_AddFltrGrp_Label(s_flickerPhaseTypes[PHASETYPE_Off]);
		pScriptDef->Prop_AddFltrGrp_Label(s_flickerPhaseTypes[PHASETYPE_RampUp]);
		pScriptDef->Prop_AddFltrGrp_Label(s_flickerPhaseTypes[PHASETYPE_RampDown]);

		pScriptDef->Prop_AddFltrGrp_End();
	}
}



// Defaults to a five-second strobe that switches the light every 0.01 to 0.1 seconds.
ILightFlickerController::TFlickerPhase::TFlickerPhase() // FUNCTION: SHH 0x10e29d40
	: eType(PHASETYPE_Strobe), fStrobe_LightOnMin(0.01f), fStrobe_LightOnMax(0.1f),
	  fStrobe_LightOffMin(0.01f), fStrobe_LightOffMax(0.1f), fDuration(5.0f)
{
}





// Starts outside of any phase. By default the light starts on level load and loops.
ILightFlickerController::TFlickeringLight::TFlickeringLight() // FUNCTION: SHH 0x10e29db0
	: m_iCurrentPhase(-1), m_fTimeInPhase(0.0f), m_flags(FLAG_TriggerOnStartup | FLAG_Loop),
	  m_fStrobeInSubphaseTime(0.0f), m_fStrobeSubphaseDuration(0.0f), m_eStrobeSubphase(None)
{
}
// Finds the light, remembers its color as full brightness, and starts it if it is set to start by itself.
void ILightFlickerController::TFlickeringLight::InitInLevel(ILightFlickerController* pOwner) // FUNCTION: SHH 0x10e29ea0
{
	m_pOwner = pOwner;
	if (m_dPhases.Length() == 0)
	{
		Warning(WARNING_LevelDesign, *TString("ILightFlickerController %d has no flicker phases.", m_pOwner->GetID()));
		return;
	}

	ILightControl::LinkSectors(m_light, m_pOwner);
	ILightControl::LinkResources(m_light, m_pOwner, false);


	if (m_light.m_LightInstance)
	{
		const TRndColor& c = m_light.m_LightInstance->GetLight()->GetColor();
		m_initialColor.Set(c.r, c.g, c.b);
	}
	else if (m_light.m_pRndLight)
	{
		const TRndColor& c = m_light.m_pRndLight->GetColor();
		m_initialColor.Set(c.r, c.g, c.b);
	}


	if (m_flags & FLAG_TriggerOnStartup)
	{
		Trigger();
	}
}

// Triggers the light and starts its first phase, unless a phase is already running.
void ILightFlickerController::TFlickeringLight::Trigger() // FUNCTION: SHH 0x10e2a0f0
{
	if (m_dPhases.Length() == 0)
		return;

	ILightControl::LinkResources(m_light, m_pOwner, false);
	if (m_light.m_LightInstance)
	{
		m_light.m_LightInstance->Trigger();
	}
	if (m_iCurrentPhase < 0)
	{
		StartPhase(0);
	}
}




// Untriggers the light and ends the flicker with the light off. A looping light built into the level does not
// go off: it returns to the start of its first phase and stays at that brightness.
void ILightFlickerController::TFlickeringLight::UnTrigger() // FUNCTION: SHH 0x10e2a180
{
	if (m_dPhases.Length() == 0)
		return;

	if (m_light.m_LightInstance)
	{
		m_light.m_LightInstance->UnTrigger();
	}
	StartPhase(static_cast<unsigned int>(-1));
}

// Starts the given phase and sets the brightness it begins with. Past the last phase it goes back to the first,
// or turns the light off if it does not loop.
void ILightFlickerController::TFlickeringLight::StartPhase(unsigned int iPhase) // FUNCTION: SHH 0x10e2a1e0
{


	if (iPhase >= static_cast<unsigned int>(m_dPhases.Length()))
	{
		if (m_flags & FLAG_Loop)
			iPhase = 0;
		else
			iPhase = static_cast<unsigned int>(-1);
	}



	if (iPhase == static_cast<unsigned int>(-1))
	{
		m_fTimeInPhase = 0.0f;
		m_iCurrentPhase = -1;
		m_fCurrentIntensity = 0.0f;
		SetLightIntensity(0.0f);
		return;
	}

	ASSERT(iPhase >= 0 && iPhase < m_dPhases.Length());

	m_fTimeInPhase = 0.0f;
	m_iCurrentPhase = iPhase;



	TFlickerPhase& phase = m_dPhases.At(iPhase);
	switch (phase.eType)
	{



	case PHASETYPE_On:
	case PHASETYPE_RampDown:
		m_fCurrentIntensity = 1.0f;
		break;


	case PHASETYPE_Strobe:
		m_fCurrentIntensity = 1.0f;
		m_fStrobeInSubphaseTime = 0.0f;
		m_eStrobeSubphase = On;
		break;

	case PHASETYPE_Off:
	case PHASETYPE_RampUp:
		m_fCurrentIntensity = 0.0f;
		break;
	}



	SetLightIntensity(m_fCurrentIntensity);
}

// Advances the phase. Without looping, a ramp down as the last phase leaves the light fully on, not off.
void ILightFlickerController::TFlickeringLight::Tick(float fElapsed) // FUNCTION: SHH 0x10e2a370
{
	if (m_iCurrentPhase < 0)
		return;
	TFlickerPhase& phase = m_dPhases[m_iCurrentPhase];

	if (m_fTimeInPhase > phase.fDuration)
	{
		StartPhase(m_iCurrentPhase + 1);
	}

	switch (phase.eType)
	{
	case PHASETYPE_On:
	case PHASETYPE_Off:
		break;




	case PHASETYPE_RampUp:
	case PHASETYPE_RampDown:
		if (phase.eType == PHASETYPE_RampUp)
		{
			m_fCurrentIntensity = m_fTimeInPhase / phase.fDuration;
		}
		else
		{
			m_fCurrentIntensity = 1.0f - (m_fTimeInPhase / phase.fDuration);
		}
		break;





	case PHASETYPE_Strobe:
		if (m_eStrobeSubphase == None || m_fStrobeInSubphaseTime > m_fStrobeSubphaseDuration)
		{
			m_fStrobeInSubphaseTime = 0.0f;
			if (m_eStrobeSubphase == On)
				m_eStrobeSubphase = Off;
			else
				m_eStrobeSubphase = On;

			if (m_eStrobeSubphase == On)
			{
				m_fStrobeSubphaseDuration = TGO::RandInRange(phase.fStrobe_LightOnMin, phase.fStrobe_LightOnMax);
				m_fCurrentIntensity = 1.0f;
			}
			else
			{
				m_fStrobeSubphaseDuration = TGO::RandInRange(phase.fStrobe_LightOffMin, phase.fStrobe_LightOffMax);
				m_fCurrentIntensity = 0.0f;
			}
		}

		m_fStrobeInSubphaseTime += fElapsed;
		break;
	}


	m_fTimeInPhase += fElapsed;


	SetLightIntensity(m_fCurrentIntensity);
}

// Scales the light's original color: 0 turns it dark, 1 gives its full brightness.
void ILightFlickerController::TFlickeringLight::SetLightIntensity(float fZeroToOne) // FUNCTION: SHH 0x10e2a5a0
{
	TRndLight* pRndLight = 0;
	if (m_light.m_LightInstance)
		pRndLight = m_light.m_LightInstance->GetLight();
	else
		pRndLight = m_light.m_pRndLight;

	if (pRndLight)
	{
		TRGB newColor = m_initialColor * fZeroToOne;
		pRndLight->SetColor(newColor);
	}
}

// Exposes the light, whether it starts by itself, whether it loops, and its list of phases.
void ILightFlickerController::TFlickeringLight::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e2a680
{
	pScriptDef->Prop_AddGrp_("Light", m_light, 0, __FILE__, __LINE__)->SetHelpText("The light to control.");

	pScriptDef->Prop_AddFlg_Begin_("Flags", m_flags, 0, __FILE__, __LINE__);

	pScriptDef->Prop_AddFlgBit("Trigger On Startup", m_flags, 0, FLAG_TriggerOnStartup)->SetHelpText("If TRUE, flicker controller starts on level init.");
	pScriptDef->Prop_AddFlgBit("Loop on Completion", m_flags, 0, FLAG_Loop)->SetHelpText("If TRUE, controller starts over when all phases are complete.");

	pScriptDef->Prop_AddFlg_End();

	pScriptDef->Prop_AddGrpList_("Phases", m_dPhases, 256, 0, __FILE__, __LINE__)->SetHelpText("The flicker phases");
}
// Exposes the light to control, either one built into the level or a light object.
void ILightFlickerController::TFlickeringLight::TControlledLightSimple::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e2a7f0
{
	TProperty* pProperty = 0; // The original initializes and then overwrites this local.
	pProperty = pScriptDef->Prop_AddComp("Light", m_LightName, 0, esctLight)->SetHelpText("Environmental light to control.");
	pProperty = pScriptDef->Prop_AddInstPtr("Instanced Light", m_LightInstance, 0)->SetHelpText("Light instance to control.");
	pProperty->nSlayEdPropType = 2;
}

// FUNCTION: SHH 0x10e2af10
// FUNCTION: SHH 0x10e2bd90

// FUNCTION: SHH 0x10e2af50 ??0?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAE@XZ

// FUNCTION: SHH 0x10e2afd0 ??1?$TArray@UTFlickerPhase@ILightFlickerController@@@@UAE@XZ

// FUNCTION: SHH 0x10e2b0e0 ?OnHeapSwitch@?$TArray@UTFlickerPhase@ILightFlickerController@@@@UAEXXZ

// FUNCTION: SHH 0x10e2b120 ?OnHeapReset@?$TArray@UTFlickerPhase@ILightFlickerController@@@@UAEXXZ

// FUNCTION: SHH 0x10e2b200 ??0?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAE@XZ

// FUNCTION: SHH 0x10e2b280 ??1?$TArray@UTFlickeringLight@ILightFlickerController@@@@UAE@XZ

// FUNCTION: SHH 0x10e2b380 ?OnHeapSwitch@?$TArray@UTFlickeringLight@ILightFlickerController@@@@UAEXXZ

// FUNCTION: SHH 0x10e2b3c0 ?OnHeapReset@?$TArray@UTFlickeringLight@ILightFlickerController@@@@UAEXXZ

// FUNCTION: SHH 0x10e2b490 ??_G?$TArray@UTFlickerPhase@ILightFlickerController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2b4d0 ??_G?$TArray@UTFlickeringLight@ILightFlickerController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2b510 ?At@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEAAUTFlickerPhase@ILightFlickerController@@H@Z

// FUNCTION: SHH 0x10e2b600 ?At@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEAAUTFlickeringLight@ILightFlickerController@@H@Z

// FUNCTION: SHH 0x10e2b700 ??$Destroy@PAUTFlickeringLight@ILightFlickerController@@@opt@@YAXPAUTFlickeringLight@ILightFlickerController@@0@Z

// FUNCTION: SHH 0x10e2bd70 ??1?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UAE@XZ

// FUNCTION: SHH 0x10e2be20 ??1?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UAE@XZ

// FUNCTION: SHH 0x10e2be40 ?GetTypeInfo@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e2be70 ?IsTypeOf@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x10e2bef0 ?GetParentTypeInfo@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e2bf20 ?GetTypeName@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UAEPBDXZ

// FUNCTION: SHH 0x10e2bf40 ?NewProperty@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10e2c020 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x10e2c050 ?GetValue@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UBEPAUTFlickeringLight@ILightFlickerController@@QAXF@Z

// FUNCTION: SHH 0x10e2c0f0 ?SetValue@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UAEXPAXABQAUTFlickeringLight@ILightFlickerController@@F@Z

// FUNCTION: SHH 0x10e2c220 ?SerializeList@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x10e2c380 ?SerializeItem@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10e2c3e0 ?ConstrainItem@?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x10e2c420 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10e2c4d0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z

// FUNCTION: SHH 0x10e2c5c0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z

// FUNCTION: SHH 0x10e2c600 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z

// FUNCTION: SHH 0x10e2c640 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x10e2c6a0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10e2c720 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z

// FUNCTION: SHH 0x10e2c7d0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAX@Z

// FUNCTION: SHH 0x10e2c830 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTFlickeringLight@ILightFlickerController@@QAXF@Z

// FUNCTION: SHH 0x10e2c8f0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x10e2c970 ?GetTypeInfo@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e2c9a0 ?IsTypeOf@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x10e2ca20 ?GetParentTypeInfo@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e2ca50 ?GetTypeName@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UAEPBDXZ

// FUNCTION: SHH 0x10e2ca70 ?NewProperty@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10e2cb50 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x10e2cb80 ?GetValue@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UBEPAUTFlickerPhase@ILightFlickerController@@QAXF@Z

// FUNCTION: SHH 0x10e2cc20 ?SetValue@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UAEXPAXABQAUTFlickerPhase@ILightFlickerController@@F@Z

// FUNCTION: SHH 0x10e2ccb0 ?SerializeList@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x10e2cd90 ?SerializeItem@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10e2cdf0 ?ConstrainItem@?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x10e2ce30 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10e2cee0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z

// FUNCTION: SHH 0x10e2cf50 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z

// FUNCTION: SHH 0x10e2cf90 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z

// FUNCTION: SHH 0x10e2cfd0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x10e2d030 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10e2d0b0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z

// FUNCTION: SHH 0x10e2d160 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAX@Z

// FUNCTION: SHH 0x10e2d1c0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTFlickerPhase@ILightFlickerController@@QAXF@Z

// FUNCTION: SHH 0x10e2d280 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x10e2d300 ??_E?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UAEPAXI@Z// FUNCTION: SHH 0x10e2d530 ??4?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10e2d610 ?SetLength@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXHABUTFlickerPhase@ILightFlickerController@@@Z

// FUNCTION: SHH 0x10e2d740 ?Add@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEHABUTFlickerPhase@ILightFlickerController@@@Z

// FUNCTION: SHH 0x10e2d8f0 ?Remove@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAE_NH@Z

// FUNCTION: SHH 0x10e2d960 ?SetLength@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEXHABUTFlickeringLight@ILightFlickerController@@@Z

// FUNCTION: SHH 0x10e2dab0 ?Add@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEHABUTFlickeringLight@ILightFlickerController@@@Z

// FUNCTION: SHH 0x10e2dd20 ?Remove@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAE_NH@Z

// FUNCTION: SHH 0x10e2dd90 ??$rtti_cast@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@@@YAPAU?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10e2de00 ??$rtti_cast@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@@@YAPAU?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10e2dff0 ??0?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x10e2e0c0 ?Reset@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXXZ

// FUNCTION: SHH 0x10e2e190 ?Add@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x10e2e220 ?Erase@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXPAUTFlickerPhase@ILightFlickerController@@0@Z

// FUNCTION: SHH 0x10e2e340 ?Expand@?$TArray@UTFlickerPhase@ILightFlickerController@@@@AAEXH@Z

// FUNCTION: SHH 0x10e2e3e0 ?MoveToNewBuffer@?$TArray@UTFlickerPhase@ILightFlickerController@@@@AAEXXZ

// FUNCTION: SHH 0x10e2e4e0 ?Erase@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEXPAUTFlickeringLight@ILightFlickerController@@0@Z

// FUNCTION: SHH 0x10e2e5e0 ?Expand@?$TArray@UTFlickeringLight@ILightFlickerController@@@@AAEXH@Z

// FUNCTION: SHH 0x10e2e680 ?MoveToNewBuffer@?$TArray@UTFlickeringLight@ILightFlickerController@@@@AAEXXZ

// FUNCTION: SHH 0x10e2e700 ?SetAllocLength@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXH@Z

// FUNCTION: SHH 0x10e2e970 ?Allocate@?$TArray@UTFlickerPhase@ILightFlickerController@@@@CAPAUTFlickerPhase@ILightFlickerController@@H@Z

// FUNCTION: SHH 0x10e2e9c0 ??$Add@PBUTFlickerPhase@ILightFlickerController@@@?$TArray@UTFlickerPhase@ILightFlickerController@@@@QAEXPBUTFlickerPhase@ILightFlickerController@@0@Z

// FUNCTION: SHH 0x10e2ea00 ?SetAllocLength@?$TArray@UTFlickeringLight@ILightFlickerController@@@@QAEXH@Z

// FUNCTION: SHH 0x10e2eb80 ?Allocate@?$TArray@UTFlickeringLight@ILightFlickerController@@@@CAPAUTFlickeringLight@ILightFlickerController@@H@Z

// FUNCTION: SHH 0x10e2ed70 ?CreateInstance@?$TScriptDefTemplate@UILightFlickerController@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10e2eef0 ?GetTypeInfo@?$TScriptDefTemplate@UILightFlickerController@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e2ef20 ?CreateDefaultInstance@?$TScriptDefTemplate@UILightFlickerController@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x10e2b760 ??$Prop_AddGrpList__@UTFlickeringLight@ILightFlickerController@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTFlickeringLight@ILightFlickerController@@@@FG0H@Z
// FUNCTION: SHH 0x10e2ba80 ??$Prop_AddGrpList__@UTFlickerPhase@ILightFlickerController@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTFlickerPhase@ILightFlickerController@@@@FG0H@Z
// FUNCTION: SHH 0x10e2d340 ??4TFlickeringLight@ILightFlickerController@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10e2d470 ??_G?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2d4b0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickeringLight@ILightFlickerController@@@@UTFlickeringLight@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2d4f0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTFlickerPhase@ILightFlickerController@@@@UTFlickerPhase@ILightFlickerController@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e2de70 ??0TFlickeringLight@ILightFlickerController@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10e2ebd0 ??$UninitializedCopy@PAUTFlickeringLight@ILightFlickerController@@PAU12@@opt@@YAXPAUTFlickeringLight@ILightFlickerController@@00@Z
// FUNCTION: SHH 0x10e2eca0 ??$MoveOpt@PAUTFlickeringLight@ILightFlickerController@@PAU12@@detail@opt@@YAXPAUTFlickeringLight@ILightFlickerController@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e2f0c0 ??_G?$TScriptDefTemplate@UILightFlickerController@@@@UAEPAXI@Z
