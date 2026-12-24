#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_AISilentHill.h"
#include "SHV_AIEnumValues.h"
#include "InstanceManager.h"
#include "SHV_IAlex.h"
#include "GO.h"
#include "ICharacter.h"






























// Uses this game's own brain and attributes, and connects the brain and the events to this AI.
TAISilentHill::TAISilentHill() // FUNCTION: SHH 0x10e067a0
{
	m_pBrain = &m_AIBrain;
	m_pAttributes = &m_AIAttributes;
	m_pEvents = &m_AIEvents;

	m_AIBrain.Initialize(this);
	m_AIEvents.Initialize(this);

}
// Sets up the base AI, and starts with no breakable destroyed and not at a retreat position.
bool TAISilentHill::Initialize(ICharacter* pCharacter) // FUNCTION: SHH 0x10e06890
{
	if (!TAI::Initialize(pCharacter))

		return false;


	m_pWorldState->SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed), GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_AtRetreatPosition), GetHOBJECT(), WST_Bool, 0);

	return true;
}
// Logs a noise and tells the character's script about it. The script gets no details. Nothing calls this.
void TAISilentHill::NotifyScript_NoiseHeard(const TVector& pos, int severity, float fVolume) // FUNCTION: SHH 0x10e06900
{

	Log(TString("Noise: (%2.f,%2.f,%2.f), s=%d, v=%2.f", pos.x, pos.y, pos.z, severity, fVolume));

	m_pCharacter->ExecuteScript(TIDStringLiteral("Notify_NearbyNoise"), 0.0f, 0);
}


// Tells the character's script that a bullet hit nearby. The position is not passed on. Nothing calls this, and
// no script reacts to it.
void TAISilentHill::NotifyScript_NearMiss(const TVector& pos) // FUNCTION: SHH 0x10e06a40
{
	m_pCharacter->ExecuteScript(TIDStringLiteral("Notify_NearbyBulletHit"), 0.0f, 0);
}



// Tells the character's script about the first enemy in sight. Nothing calls this, and no script reacts to it.
void TAISilentHill::NotifyScript_FirstEnemySighted() // FUNCTION: SHH 0x10e06ac0
{
	m_pCharacter->ExecuteScript(TIDStringLiteral("Notify_FirstEnemySighted"), 0.0f, 0);
}
// Exposes the AI attributes and the AI events as groups in the editor.
void TAISilentHill::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e06b40
{
	pScriptDef->Prop_AddGrp_("AI Attributes", m_AIAttributes, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddGrp_("AI Events", m_AIEvents, 0, __FILE__, __LINE__);
}

// Returns the sight range. While Alex's flashlight is off, an AI that isn't alert uses its "unaware" radius.
float TAISilentHill::GetSightRange() const // FUNCTION: SHH 0x10e06b90
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	bool flashlightOff = pAlex && !pAlex->m_LightFlashlight.m_bOn;
	float range = (GetBrain()->Get_Awareness() < AWARE_Alert && flashlightOff) ? m_AIAttributes.Get_UnawareSightRadius() : TAI::GetSightRange();

	return range;
}

// Returns the hearing range. While Alex's flashlight is off, an AI that isn't alert uses its "unaware" radius.
float TAISilentHill::GetHearingRange() const // FUNCTION: SHH 0x10e06c30
{
	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());
	bool flashlightOff = pAlex && !pAlex->m_LightFlashlight.m_bOn;
	float range = (GetBrain()->Get_Awareness() < AWARE_Alert && flashlightOff) ? m_AIAttributes.Get_UnawareHearingRadius() : TAI::GetHearingRange();

	return range;
}





// Does nothing: this AI registers no script functions or variables.
void TAISilentHill::Script_Setup() // FUNCTION: SHH 0x10e06cd0
{






























}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e06e30 ??_ETAIBrainSHV@@UAEPAXI@Z
// FUNCTION: SHH 0x10e06e70
// FUNCTION: SHH 0x10e06f10
