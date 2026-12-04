#include "ITriggerInteract.h"
#include "InstanceManager.h"
#include "GO.h"
#include "StdArchive.h"
#include "ICharacter.h"
#include "GameCharState.h"
























INSTANCE_IMPLEMENT(ITriggerInteract, ITriggerActivate) // FUNCTION: SHH 0x104f3390 // FUNCTION: SHH 0x104f33a0 // FUNCTION: SHH 0x104f33b0 // FUNCTION: SHH 0x104f33c0 // FUNCTION: SHH 0x104f33d0


ITriggerInteract::ITriggerInteract() // FUNCTION: SHH 0x104f3410
{
	m_SlideTime = 1.0f;
	m_bImediateSequenceTrans = true;
	m_vMeshOffset.Zero();
	m_fSlideTimer = 0.0f;
	m_bPingpongMode = false;
	m_bStartAtPong = false;
	m_pingpongState = STAY_PING;
	m_bHasCollision = true;
	m_pCollisionContainer = 0;




}

ITriggerInteract::~ITriggerInteract() // FUNCTION: SHH 0x104f34e0
{

}

void ITriggerInteract::Event_Delete() // FUNCTION: SHH 0x104f3500
{ if (m_pCollisionContainer) { 	 TGO::Object_Delete(m_pCollisionContainer); 	 m_pCollisionContainer = 0; } ITriggerActivate::Event_Delete();






}

// bool ITriggerInteract::Init() // STUB: SHH 0x104f3540 // Needs the owning type declarations and the retail body.
// {

































// }

void ITriggerInteract::Prop_Serialize() // FUNCTION: SHH 0x104f3790
{
	ITriggerActivate::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Z axies mesh offset", m_vMeshOffset.z, 0, 0.0f, 1.0e38f)->SetHelpText("Mesh Offset in Z direction.");
	GetClassScriptDef()->Prop_AddBool("Ping Pong Mode", m_bPingpongMode, 0);
	GetClassScriptDef()->Prop_AddBool("Start at Pong Mode", m_bStartAtPong, 0);
	GetClassScriptDef()->Prop_AddBool("Has collision", m_bHasCollision, 0);
}

// void ITriggerInteract::Start(ICharacter* pCharacter) // STUB: SHH 0x104f3860 // Needs the owning type declarations and the retail body.
// {
























// }

// void ITriggerInteract::StartAnimation() // STUB: SHH 0x104f39a0 // Needs the owning type declarations and the retail body.
// {









// }

// TMatrix4 ITriggerInteract::GetDesiredCharacterMatrix(ICharacter* pCharacter, float fElapsed) // STUB: SHH 0x104f3a40 // Needs the owning type declarations and the retail body.
// {

























// }

// void ITriggerInteract::SlideCharacter(float elapsed) // STUB: SHH 0x104f3be0 // Needs the owning type declarations and the retail body.
// {
































































// }

TMatrix4 ITriggerInteract::GetMeshMatrix() // FUNCTION: SHH 0x104f46d0
{
	return m_meshToTriggerMat * Mtx_GetWorld();
}

// void ITriggerInteract::RenderSetup(const TGTickParams& params) // STUB: SHH 0x104f4720 // Needs the owning type declarations and the retail body.
// {







































// }

void ITriggerInteract::UnTrigger() // FUNCTION: SHH 0x104f49f0
{














}

bool ITriggerInteract::CanApplyTo(ICharacter* pCharacter) // FUNCTION: SHH 0x104f4a00
{


	if (m_bPingpongMode && m_pingpongState != STAY_PING)
		return false;


	if (!pCharacter->pState->IsCurCategory(12))
		return false;

	return ITriggerActivate::CanApplyTo(pCharacter);
}

bool ITriggerInteract::SerializeSaveGame(TArchive& aArchive) // FUNCTION: SHH 0x104f4a60
{
	if (!ITriggerActivate::SerializeSaveGame(aArchive))
		return false;

	int state = m_pingpongState;
	aArchive << state;
	m_pingpongState = static_cast<PingpongState>(state);
	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104f51e0 ??_EITriggerInteract@@UAEPAXI@Z
// FUNCTION: SHH 0x104f5630 ??_G?$TScriptDefTemplate@VITriggerInteract@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104f5080 ?GetTypeInfo@ITriggerInteract@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f50b0 ?IsTypeOf@ITriggerInteract@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5150 ?GetParentTypeInfo@ITriggerInteract@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5180 ?GetTypeName@ITriggerInteract@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f51a0 ?IsEditorType@ITriggerInteract@@UBE_NXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f51b0 ?InitAnimation@ITriggerInteract@@MAE_NXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f51c0 ?GetAnimationName@ITriggerInteract@@MAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f51d0 ?GetPingPongSwitchTime@ITriggerInteract@@MAEMXZ // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x104f5220 ??0TRotation@@QAE@ABUTQuat@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f52e0 ?CreateInstance@?$TScriptDefTemplate@VITriggerInteract@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5460 ?GetTypeInfo@?$TScriptDefTemplate@VITriggerInteract@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5490 ?CreateDefaultInstance@?$TScriptDefTemplate@VITriggerInteract@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
