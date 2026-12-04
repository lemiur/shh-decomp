#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "GO.h"
#include "IInfoBound.h"
#include "../../GScriptCore/ScriptTimer.h"
#include "../VariableDefinition.h"
#include <stdlib.h>
#include "GameCharState.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../VariableSystem.h"
#include "ICameraControl.h"
#include "AI.h"
#include "../AIBrain.h"
#include "ICharacterPhysics.h"
#include "CharScriptImplement.h"
#include "CharEventManager.h"
#include "GCharGrappling.h"
#include "TargetFinder.h"




























bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, int& nValue) // FUNCTION: SHH 0x105b7820
{
	return GetVariable(varName, VARTYPE_Int, &nValue);
}
bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, bool& bValue) // FUNCTION: SHH 0x105b7840
{
	return GetVariable(varName, VARTYPE_Bool, &bValue);
}
bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, float& fValue) // FUNCTION: SHH 0x105b7860
{
	return GetVariable(varName, VARTYPE_Float, &fValue);
}
bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, TString& sValue) // FUNCTION: SHH 0x105b7880
{
	return GetVariable(varName, VARTYPE_String, &sValue);
}
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, int nValue) // FUNCTION: SHH 0x105b78a0
{
	return SetVariable(varName, VARTYPE_Int, &nValue);
}
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, bool bValue) // FUNCTION: SHH 0x105b78c0
{
	return SetVariable(varName, VARTYPE_Bool, &bValue);
}
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, float fValue) // FUNCTION: SHH 0x105b78e0
{
	return SetVariable(varName, VARTYPE_Float, &fValue);
}
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, const TString& sValue) // FUNCTION: SHH 0x105b7900
{
	return SetVariable(varName, VARTYPE_String, &sValue);
}

// STUB: SHH 0x105b7920 ?GetVariable@TScriptCharacter@scripting@@QAE_NABUTIDString@@HPAX@Z // Retail body remains to be reconstructed.









































// STUB: SHH 0x105b7db0 ?SetVariable@TScriptCharacter@scripting@@QAE_NABUTIDString@@HPBX@Z // Retail body remains to be reconstructed.











































void scripting::TScriptCharacter::VariableListen(const TIDString& varName, const TIDString& scriptName) // STUB: SHH 0x105b80a0 // The retail frame has eight extra bytes before the registration call.
{
	TVariableSystem::GetInstance()->RegisterVariableScript(varName, scriptName);
}

float scripting::TScriptCharacter::GetElapsed() // FUNCTION: SHH 0x105b80d0
{
	return ScriptTimer::GetElapsed();
}

void scripting::TScriptCharacter::GetFacingToTarget(int id, TVector* pDir) // FUNCTION: SHH 0x105b80f0
{
	TVector vTargetPos;
	TVector vMyPos = m_owner->Mtx_GetPosition();
	IObject* pObject = TGO::GetObject(id, false);
	if (pObject)
	{
		TAITools::GetObjectChestPosition(id, vTargetPos);
		*pDir = (vTargetPos - vMyPos).Normal();
	}
}

// STUB: SHH 0x105b81b0 ?IsCharacterInFrustum@TScriptCharacter@scripting@@QAE_NH@Z // Retail body remains to be reconstructed.






























bool scripting::TScriptCharacter::HasTriggerSequence() // FUNCTION: SHH 0x105b8290
{
	return m_owner->GetTriggerSequence() != 0;
}

bool scripting::TScriptCharacter::Player_InGodMode() // FUNCTION: SHH 0x105b82c0
{
	return TGO::GodMode();
}

int scripting::TScriptCharacter::GetPlayerID() // FUNCTION: SHH 0x105b82d0
{
	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer)
		return pPlayer->GetID();
	return -1;
}



int scripting::TScriptCharacter::GetTargetID() // FUNCTION: SHH 0x105b8300
{
	ICharacter* pCharacter = m_owner;
	if (pCharacter && pCharacter->GetAI())
		return pCharacter->GetAI()->GetBrain()->Get_TargetObject();

	return -1;
}


int scripting::TScriptCharacter::GetID() // FUNCTION: SHH 0x105b8360
{
	return m_owner->GetID();
}

bool scripting::TScriptCharacter::IsInInfoBound(int type, TVector* pvGrabBoundFacing, int* pInfoBoundID, TString* pInfoBoundName) // FUNCTION: SHH 0x105b8390
{
	return IInfoBound::IsInInfoBound(m_owner, type, pvGrabBoundFacing, pInfoBoundID, pInfoBoundName);
}





bool scripting::TScriptCharacter::TargetInInfoBound(int target, int type, TVector* pvGrabBoundFacing, int* pInfoBoundID, TString* pInfoBoundName) // FUNCTION: SHH 0x105b83c0
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(target, false));
	return IInfoBound::IsInInfoBound(pCharacter, type, pvGrabBoundFacing, pInfoBoundID, pInfoBoundName);
}






bool scripting::TScriptCharacter::IsMap(const char* name) // FUNCTION: SHH 0x105b8410
{
	if (TGO::RunningEditor())
		return false;

	TString mapName;
	TGO::Map_QueryName(mapName);
	if (StrICmp(mapName.GetBufPtr(), name) == 0)
		return true;
	return false;
}

bool scripting::TScriptCharacter::Player_Controlled() // FUNCTION: SHH 0x105b84c0
{
	return m_owner->inputId >= 0 && !m_owner->IsAIControlled();
}

// STUB: SHH 0x105b8510 ?GetStalkTarget@TScriptCharacter@scripting@@QAEH_N@Z // Retail body remains to be reconstructed.







































































































bool scripting::TScriptCharacter::IsFirstTickPass(float* pTotalTimeElapsed) // FUNCTION: SHH 0x105b8930
{
	if (pTotalTimeElapsed)
		*pTotalTimeElapsed = m_owner->m_firstFixedTickPassTimeElapse;

	return m_owner->m_firstFixedTickPassTimeElapse > 0.0;
}











void scripting::TScriptCharacter::SendTriggerEvent(int index, bool untrigger) // FUNCTION: SHH 0x105b8990
{
	m_owner->SendTriggerEvent(index, untrigger);
}



int scripting::TScriptCharacter::giRandom(int min, int max) // FUNCTION: SHH 0x105b89c0
{


	float randomFloat = (rand() & RAND_MAX) * (1.0f / RAND_MAX);

	int delta = max - min + 1;
	int randomSlong = (int)(delta * randomFloat) + min;
	if (randomSlong > max)
		randomSlong = max;

	return randomSlong;
}

int scripting::TScriptCharacter::giRawRandom() // FUNCTION: SHH 0x105b8a30
{
	return rand();
}

void scripting::TScriptCharacter::SetGameSpeed(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks) // FUNCTION: SHH 0x105b8a50
{
	if (ScriptFunc_GetStreamMode())
		return;
	TGO::ScaleTime(timeScale, rampUpTicks, holdTicks, rampDownTicks);
}



// STUB: SHH 0x105b8a90 ?GetTargetingBoneIndex@TScriptCharacter@scripting@@QAEHH@Z // Retail body remains to be reconstructed.




















bool scripting::TScriptCharacter::SetTargetingBone(int BoneIndex, int targetID) // FUNCTION: SHH 0x105b8c20
{
	ASSERTMSG(targetID, "Trying to set the targeting bone for an invalid target!");

	ICharacter* pTarget = NULL;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	return pTarget->SetTargetingBone(BoneIndex);
}

bool scripting::TScriptCharacter::SetTargetingBone(const char* name, int targetID) // FUNCTION: SHH 0x105b8d30
{
	ASSERTMSG(targetID, "Trying to set the targeting bone for an invalid target!");

	ICharacter* pTarget = NULL;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	return pTarget->SetTargetingBone(name);
}

void scripting::TScriptCharacter::ResetTargetingBone(int targetID) // FUNCTION: SHH 0x105b8e40
{
	ASSERTMSG(targetID, "Trying to reset the targeting bone for an invalid target!");

	ICharacter* pTarget = NULL;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	pTarget->ResetTargetingBone();
}

// STUB: SHH 0x105b8f50 ?GetBoneIndex@TScriptCharacter@scripting@@QAEHPBDH@Z // Retail body remains to be reconstructed.




















bool scripting::TScriptCharacter::SetLabel(const char* label) // FUNCTION: SHH 0x105b9110
{
	m_scriptData->pState->m_label = TString("(") + TString(label) + TString(")");
	return true;
}





bool scripting::TScriptCharacter::ClearLabel() // FUNCTION: SHH 0x105b9220
{
	m_scriptData->pState->m_label = TString("");
	return true;
}

bool scripting::TScriptCharacter::ObjectValid(int id) // FUNCTION: SHH 0x105b9290
{
	if (TGO::GetObject(id, false))
		return true;
	else
		return false;
}


void scripting::TScriptCharacter::SendMessageToCamera(int MessageId, TScriptMessage* pMessage) // FUNCTION: SHH 0x105b92c0
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->ReceiveMessage(MessageId, pMessage);
}

void scripting::TScriptCharacter::SendMessageFromEnemyToCamera(int MessageId, TScriptMessage* pMessage) // FUNCTION: SHH 0x105b92f0
{
	TGO::GetCameraManager()->ReceiveMessage(MessageId, pMessage);
}

void scripting::TScriptCharacter::ResetCamera(float resetTime) // FUNCTION: SHH 0x105b9320
{
	TGO::ResetCamera(resetTime);
}

bool scripting::TScriptCharacter::IsCameraActive(const char* CameraName) // FUNCTION: SHH 0x105b9340
{
	if (AI_Controlled())
	{
		return false;
	}

	return TGO::GetCameraManager()->IsDefaultCameraActive(CameraName);
}

void scripting::TScriptCharacter::TriggerCamera(const char* CameraName, bool bUntriggerAllOthers, bool bSmoothTransition) // FUNCTION: SHH 0x105b9370
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->TriggerDefaultCamera(CameraName, bUntriggerAllOthers, bSmoothTransition);
}


void scripting::TScriptCharacter::UnTriggerCamera(const char* CameraName) // FUNCTION: SHH 0x105b93b0
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->UnTriggerDefaultCamera(CameraName);
}

void scripting::TScriptCharacter::PushCamera(const char* CameraName) // FUNCTION: SHH 0x105b93e0
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->PushDefaultCamera(CameraName);
}

void scripting::TScriptCharacter::PopCamera() // FUNCTION: SHH 0x105b9410
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->PopDefaultCamera();
}

bool scripting::TScriptCharacter::IsLDCamera() // FUNCTION: SHH 0x105b9440
{
	ASSERT(TGO::Interface_MasterCamera() && TGO::Interface_MasterCamera()->GetPrimaryCamera());
	return TGO::Interface_MasterCamera()->GetPrimaryCamera()->GetPriority() == CAM_PRIO_LD;
}

bool scripting::TScriptCharacter::IsCameraLocked() // FUNCTION: SHH 0x105b94c0
{
	ASSERT(TGO::Interface_MasterCamera());


	return TGO::Interface_MasterCamera()->IsCameraLocked() || TGO::Interface_MasterCamera()->Debug_IsCameraLocked();



}

void scripting::TScriptCharacter::SetCameraLocked(bool bCameraLocked) // FUNCTION: SHH 0x105b9550 ?SetCameraLocked@TScriptCharacter@scripting@@QAEX_N@Z
{
	ASSERT(TGO::Interface_MasterCamera());
	TGO::Interface_MasterCamera()->SetCameraLocked(bCameraLocked);
}




bool scripting::TScriptCharacter::InThreat() // FUNCTION: SHH 0x105b95a0
{
	return false;
}









float scripting::TScriptCharacter::TimeSinceLostEnemy() // FUNCTION: SHH 0x105b95b0 ?TimeSinceLostEnemy@TScriptCharacter@scripting@@QAEMXZ
{
	TAI* unk2 = m_owner->GetAI(); TAIBrain* unk1 = unk2->GetBrain();
	return TAITools::GetElapsedTime() - unk1->Get_TargetLastVisibleTime();
}
void scripting::TScriptCharacter::SendMessageToCharacter(TScriptMessage* pMessage) // FUNCTION: SHH 0x105b9600
{


	ICharacter* pCharacter = m_owner;
	ASSERT(pCharacter);

	pCharacter->Event_ReceivedMessage_Script(pMessage);
}

void scripting::TScriptCharacter::SendMessageToPhysics(TScriptMessage* pMessage) // FUNCTION: SHH 0x105b9660
{


	ICharacter* pCharacter = m_owner;
	if (!pCharacter || !pCharacter->m_pPhysicsControl)
		return;

	pCharacter->m_pPhysicsControl->Event_ReceivedMessage_Script(pMessage);
}

void scripting::TScriptCharacter::Death_Begin(int delayTicks) // FUNCTION: SHH 0x105b96b0
{

	ASSERT(delayTicks>0);

	if (ScriptFunc_GetStreamMode())
		return;

	if (m_owner->m_bInvincible)
		return;

	m_owner->DeathBegin(TTickTime::TicksToTime(delayTicks));
}

int scripting::TScriptCharacter::Self() // FUNCTION: SHH 0x105b9740
{
	return m_owner->GetID();
}

void scripting::TScriptCharacter::ScriptOnHit(const TIDString& pString, int optionalTarget) // FUNCTION: SHH 0x105b9770
{
	m_owner->m_hitScriptExecute = pString;
	m_owner->m_hitScriptTarget = optionalTarget;
}


void scripting::TScriptCharacter::CharEventManager_OverrideSequence(const char* sequenceName, int slot) // FUNCTION: SHH 0x105b97b0
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(sequenceName, m_owner->pState->GetCurrentSequence()->GetAnimName(), slot);
}

void scripting::TScriptCharacter::CharEventManager_OverrideAnimation(const char* animName, int slot) // FUNCTION: SHH 0x105b9840
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(m_owner->pState->GetCurrentSequence()->GetName(), animName, slot);
}

void scripting::TScriptCharacter::CharEventManager_OverrideSequenceAndAnimation(const char* sequenceName, const char* animName, int slot) // FUNCTION: SHH 0x105b98d0
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(sequenceName, animName, slot);
}


void scripting::TScriptCharacter::ScriptDebug_Sphere(const TVector& vPos, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b9940
{
	TRnd3DPrim::Sphere(vPos, fRadius, rgbColor, 6, 6, false, false, -1);
}



void scripting::TScriptCharacter::ScriptDebug_Tube(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b9970
{
	TRnd3DPrim::Tube(vFrom, vTo, fRadius, rgbColor, false, -1);
}



void scripting::TScriptCharacter::ScriptDebug_Line(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b99a0
{
	TRnd3DPrim::Line(vFrom, vTo, fRadius, rgbColor, false, -1);
}



void scripting::TScriptCharacter::ScriptDebug_Barbell(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbFrom, const TRGBA& rgbTo, const TRGBA& rgbLine) // FUNCTION: SHH 0x105b99d0
{
	float fSphereRadius = fRadius * 2.0;
	TRnd3DPrim::Sphere(vFrom, fSphereRadius, rgbFrom, 6, 6, false, false, -1);
	TRnd3DPrim::Sphere(vTo, fSphereRadius, rgbTo, 6, 6, false, false, -1);
	TRnd3DPrim::Line(vFrom, vTo, fRadius, rgbLine, false, -1);
}




void scripting::TScriptCharacter::SetUnlimitedAmmo(bool unlimited) // FUNCTION: SHH 0x105b9a60
{
	if (m_owner)
	{
		m_owner->SetUnlimitedAmmo(unlimited);
	}
}



void scripting::TScriptCharacter::Stun_Setup(float fCurStun, float fMaxStun) // FUNCTION: SHH 0x105b9a90
{
	if (m_owner)
	{
		m_owner->Stun_Setup(fCurStun, fMaxStun);
	}
}
void scripting::TScriptCharacter::Stun_Change(float amount) // FUNCTION: SHH 0x105b9ae0
{
	if (m_owner)
		m_owner->Stun_Change(amount);
}

void scripting::TScriptCharacter::Stun_ChangeTarget(float amount, int optionalTargetID) // FUNCTION: SHH 0x105b9b10
{
	ICharacter* pTarget = NULL;

	if (optionalTargetID <= 0)
	{


		pTarget = m_scriptData->m_grappleManager->GetPartner(0);

		if (!pTarget)
			pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	}
	else
	{

		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalTargetID, false));
		if (!pTarget) return;
	}

	if (pTarget)
		pTarget->Stun_Change(amount);
}

float scripting::TScriptCharacter::Stun_GetCurrent() // FUNCTION: SHH 0x105b9bb0
{
	if (m_owner)
	{
		return m_owner->Stun_GetCurrent();
	}
	return 0.0f;
}
float scripting::TScriptCharacter::Stun_GetTargetCurrent() // FUNCTION: SHH 0x105b9be0
{
	ICharacter* pTarget = NULL;

	pTarget = m_scriptData->m_grappleManager->GetPartner(0);

	if (!pTarget)
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));

	if (!pTarget)
		return HUGE_VAL;
	else

		return pTarget->Stun_GetCurrent();

}



float scripting::TScriptCharacter::Stun_GetPercent() // FUNCTION: SHH 0x105b9c70
{
	if (m_owner)
	{
		return m_owner->Stun_GetPercent();
	}
	return 0.0f;
}
void scripting::TScriptCharacter::Stun_SetRegenRate(float regen) // FUNCTION: SHH 0x105b9cb0
{
	if (m_owner)
	{
		m_owner->Stun_SetRegenRate(regen);
	}
}
float scripting::TScriptCharacter::Stun_GetMaximum() // FUNCTION: SHH 0x105b9cf0
{
	if (m_owner)
	{
		return m_owner->Stun_GetMax();
	}
	return 0.0f;
}
void scripting::TScriptCharacter::Stun_SetBlockDamagePercent(float percent) // FUNCTION: SHH 0x105b9d20
{
	if (m_owner)
	{
		m_owner->Stun_SetBlockDamagePercent(percent);
	}
}
void scripting::TScriptCharacter::Stun_SetDamageMultiplier(float multi) // FUNCTION: SHH 0x105b9d60
{
	if (m_owner)
	{
		m_owner->Stun_SetDamageMultiplier(multi);
	}
}
void scripting::TScriptCharacter::Stun_SetTargetDamageMultiplier(float multi, int optionalTargetID) // FUNCTION: SHH 0x105b9da0
{
	ICharacter* pTarget = NULL;

	if (optionalTargetID <= 0)
	{


		pTarget = m_scriptData->m_grappleManager->GetPartner(0);

		if (!pTarget)
			pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	}
	else
	{

		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalTargetID, false));
		if (!pTarget) return;
	}

	if (pTarget)
		pTarget->Stun_SetDamageMultiplier(multi);
}







































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// STUB: SHH 0x105bbd90 ??$_Push_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.


































































































// STUB: SHH 0x105bbbf0 ??$_Adjust_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.

























































































// STUB: SHH 0x105bb3d0 ??$make_heap@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.

























// STUB: SHH 0x105bb840 ??$_Sort_heap@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.
















































































































































































































































































































































































































































































































































































































































































































































































































































































































// STUB: SHH 0x105bb4d0 ??$_Insertion_sort@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.
























// STUB: SHH 0x105bb980 ??$_Med3@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.











// STUB: SHH 0x105bb700 ??$_Median@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.
















// STUB: SHH 0x105baa70 ??$_Unguarded_partition@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YA?AU?$pair@PAUTGTargetProspect@@PAU1@@0@PAUTGTargetProspect@@0UTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.


























































// STUB: SHH 0x105ba8e0 ??$_Sort@PAUTGTargetProspect@@HUTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0HUTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.



// STUB: SHH 0x105ba7c0 ??$SortProspects@UTSortProspectsStalk@@@TTargetFinder@@IAEXAAU?$TArray@UTGTargetProspect@@@@AAUTSortProspectsStalk@@@Z // Template emission or compiler-generated body remains to be verified.
