#include "RenderAPI.h"
#include "XMLHeader.h"
#include "ScriptCharacter.h"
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
#include "AIBrain.h"
#include "ICharacterPhysics.h"
#include "CharScriptImplement.h"
#include "CharEventManager.h"
#include "GCharGrappling.h"
#include "TargetFinder.h"
#include "TargetProspect.h"
#include "Scene/RndCamera.hpp"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"




















// Reads a script variable of type int. The overloads below do the same for bool, float and string variables.
// All return false if the variable is unknown or has another type.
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
// Reads a global variable or this character's own copy. An unknown name or a wrong type gives a warning.
bool scripting::TScriptCharacter::GetVariable(const TIDString& varName, int eVarType, void* pDest) // FUNCTION: SHH 0x105b7920
{
	unsigned int id = m_owner->GetID();
	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(varName, varDef))
	{
		if (!varDef.m_bGlobal)
		{
			if (!TVariableSystem::GetInstance()->GetCharacterVariable(id, varName, varDef))
			{
				Warning(WARNING_Scripting, TString("GetVariable() failed. Unable to locate character variable \"%s\".", varName.ToCharPtr()));
				return false;
			}
		}

		if (varDef.m_eType != eVarType)
		{
			Warning(WARNING_Scripting, TString("GetVariable() failed.  Attempted to retrieve variable \"%s\" as wrong type.  Type should be %s", varName.ToCharPtr(), s_varTypeNames[varDef.m_eType]));
			return false;
		}

		switch (eVarType)
		{
		case VARTYPE_Bool:
			*(bool*)pDest = varDef.m_bValue;
			return true;
		case VARTYPE_Int:
			*(int*)pDest = varDef.m_nValue;
			return true;
		case VARTYPE_Float:
			*(float*)pDest = varDef.m_fValue;
			return true;
		case VARTYPE_String:
			*(TString*)pDest = varDef.m_sValue;
			return true;
		}
	}

	Warning(WARNING_Scripting, TString("GetVariable() failed. Unable to locate variable \"%s\".", varName.ToCharPtr()));
	return false;
}
// Sets a global variable or this character's own copy. An unknown name or a wrong type gives a warning.
bool scripting::TScriptCharacter::SetVariable(const TIDString& varName, int eVarType, const void* pSrc) // FUNCTION: SHH 0x105b7db0
{
	unsigned int id = m_owner->GetID();
	TVariableDefinition varDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(varName, varDef))
	{
		if (varDef.m_eType != eVarType)
		{
			Warning(WARNING_Scripting, TString("SetVariable() failed.  Attempted to update variable \"%s\" as wrong type.  Type should be %s", varName.ToCharPtr(), s_varTypeNames[varDef.m_eType]));
			return false;
		}

		switch (eVarType)
		{
		case VARTYPE_Bool:
			varDef.m_bValue = *(const bool*)pSrc;
			break;
		case VARTYPE_Int:
			varDef.m_nValue = *(const int*)pSrc;
			break;
		case VARTYPE_Float:
			varDef.m_fValue = *(const float*)pSrc;
			break;
		case VARTYPE_String:
			varDef.m_sValue = *(const TString*)pSrc;
			break;
		}

		if (varDef.m_bGlobal)
			TVariableSystem::GetInstance()->UpdateGlobalVariable(varDef);
		else
			TVariableSystem::GetInstance()->UpdateCharacterVariable(id, varDef);

		return true;
	}

	Warning(WARNING_Scripting, TString("GetVariable() failed. Unable to locate variable \"%s\".", varName.ToCharPtr()));
	return false;
}


// Registers a script for a variable with the variable system. Each variable has one script, so a new one
// replaces the old.
void scripting::TScriptCharacter::VariableListen(const TIDString& varName, const TIDString& scriptName) // FUNCTION: SHH 0x105b80a0
{
	TVariableSystem::GetInstance()->RegisterVariableScript(varName, scriptName);
}
// Returns the time step of the current script update in seconds.
float scripting::TScriptCharacter::GetElapsed() // FUNCTION: SHH 0x105b80d0
{
	return ScriptTimer::GetElapsed();
}
// Outputs the direction to an object's chest. Leaves it unchanged if the object does not exist.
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
// Returns true if the character is at least partly inside the view of the game camera.
bool scripting::TScriptCharacter::IsCharacterInFrustum(int id) // FUNCTION: SHH 0x105b81b0
{
	ICameraControlManager* pCamManager = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	TRndCamera* pCamera = pCamManager ? pCamManager->GetRenderCamera() : NULL;
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(id, false));
	if (pCamera && pCharacter)
	{
		TBoundSphere boundSphere(pCharacter->Mtx_GetPosition(), pCharacter->GetPrimaryBoundRadius());
		ePlaneClipTest test = pCamera->GetSphereVisibility(boundSphere);
		if (test == VISIBILITY_FULL || test == VISIBILITY_PARTIAL)
			return true;
	}
	return false;
}
















// Returns true if the character has a trigger sequence assigned to it.
bool scripting::TScriptCharacter::HasTriggerSequence() // FUNCTION: SHH 0x105b8290
{
	return m_owner->GetTriggerSequence() != 0;
}
// Returns true if god mode is switched on.
bool scripting::TScriptCharacter::Player_InGodMode() // FUNCTION: SHH 0x105b82c0
{
	return TGO::GodMode();
}
// Returns the object ID of the player, or -1 if there is no player.
int scripting::TScriptCharacter::GetPlayerID() // FUNCTION: SHH 0x105b82d0
{
	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer)
		return pPlayer->GetID();
	return -1;
}


// Returns the ID of the object the character's AI is targeting, or -1 if the character has no AI.
int scripting::TScriptCharacter::GetTargetID() // FUNCTION: SHH 0x105b8300
{
	ICharacter* pCharacter = m_owner;
	if (pCharacter && pCharacter->GetAI())
		return pCharacter->GetAI()->GetBrain()->Get_TargetObject();

	return -1;
}

// Returns the character's object ID.
int scripting::TScriptCharacter::GetID() // FUNCTION: SHH 0x105b8360
{
	return m_owner->GetID();
}
// Returns true if the character is touching an info bound of this type, and outputs the bound's details.
bool scripting::TScriptCharacter::IsInInfoBound(int type, TVector* pvGrabBoundFacing, int* pInfoBoundID, TString* pInfoBoundName) // FUNCTION: SHH 0x105b8390
{
	return IInfoBound::IsInInfoBound(m_owner, type, pvGrabBoundFacing, pInfoBoundID, pInfoBoundName);
}



// Returns true if another character is touching an info bound of this type, and outputs the bound's facing, ID
// and name.
bool scripting::TScriptCharacter::TargetInInfoBound(int target, int type, TVector* pvGrabBoundFacing, int* pInfoBoundID, TString* pInfoBoundName) // FUNCTION: SHH 0x105b83c0
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(target, false));
	return IInfoBound::IsInInfoBound(pCharacter, type, pvGrabBoundFacing, pInfoBoundID, pInfoBoundName);
}





// Returns true if the current map has this name. Always false in the editor.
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
// Returns true if the character has an input stream and is not controlled by its AI.
bool scripting::TScriptCharacter::Player_Controlled() // FUNCTION: SHH 0x105b84c0
{
	return m_owner->inputId >= 0 && !m_owner->IsAIControlled();
}
// Returns the target to lock on to, or 0. With indexNext, each call by the player gives another one.
int scripting::TScriptCharacter::GetStalkTarget(bool indexNext) // FUNCTION: SHH 0x105b8510
{
	static TArray<int> s_dPreviousSelections;


	bool bPlayer = (m_owner == TGO::GetPlayer());
	if (bPlayer && !indexNext)
		s_dPreviousSelections.Clear();

	TAI* pAI = m_owner->AI();
	if (pAI)
	{
		if (!TAITools::CanAttackMelee(pAI))
			return 0;
		return pAI->GetBrain()->Get_TargetObject();
	}
	else
	{
		TTargetFinder* pFinder = m_scriptData->m_pTargetFinder;
		pFinder->FindProspects(0, 1);

		TSortProspectsStalk sorter(m_owner);
		pFinder->SortProspects(0, sorter);

		int nProspects = pFinder->NumProspects(0);
		if (indexNext && bPlayer)
		{
			static int s_listIndex = 0;
			for (int n = 0; n < nProspects; ++n)
			{
				const TGTargetProspect* pProspect = pFinder->GetProspect(0, n);
				if (!pProspect || s_dPreviousSelections.Contains(pProspect->id))
					continue;

				if (bPlayer && !s_dPreviousSelections.Contains(pProspect->id))
					s_dPreviousSelections.Add(pProspect->id);
				return pProspect->id;
			}

			for (int n = s_dPreviousSelections.Length() - 1; n > 0; --n)
			{
				bool bValid = false;
				for (int p = 0; p < nProspects; ++p)
				{
					const TGTargetProspect* pProspect = pFinder->GetProspect(0, n); // Original bug: passes n instead of p.
					if (pProspect && pProspect->id == s_dPreviousSelections[n])
						bValid = true;
				}
				if (!bValid)
					s_dPreviousSelections.Remove(n);
			}

			if (s_listIndex >= s_dPreviousSelections.Length())
				s_listIndex = 0;

			if (nProspects && s_listIndex < s_dPreviousSelections.Length())
				return s_dPreviousSelections[s_listIndex++];
			else
				s_dPreviousSelections.Clear();
		}

		if (pFinder->NumProspects(0) > 0)
		{
			const TGTargetProspect* pProspect = pFinder->GetProspect(0, 0);
			if (pProspect)
			{
				if (bPlayer && !s_dPreviousSelections.Contains(pProspect->id))
					s_dPreviousSelections.Add(pProspect->id);
				return pProspect->id;
			}
		}

		return 0;
	}
}




























// Returns true if time has passed for the character in its latest tick, and optionally outputs that time.
bool scripting::TScriptCharacter::IsFirstTickPass(float* pTotalTimeElapsed) // FUNCTION: SHH 0x105b8930
{
	if (pTotalTimeElapsed)
		*pTotalTimeElapsed = m_owner->m_firstFixedTickPassTimeElapse;

	return m_owner->m_firstFixedTickPassTimeElapse > 0.0;
}









// Triggers or untriggers all objects in one of the character's five script trigger lists. Any other index is
// ignored.
void scripting::TScriptCharacter::SendTriggerEvent(int index, bool untrigger) // FUNCTION: SHH 0x105b8990
{
	m_owner->SendTriggerEvent(index, untrigger);
}


// Returns a random whole number from min to max, both included.
int scripting::TScriptCharacter::giRandom(int min, int max) // FUNCTION: SHH 0x105b89c0
{


	float randomFloat = (rand() & RAND_MAX) * (1.0f / RAND_MAX);

	int delta = max - min + 1;
	int randomSlong = (int)(delta * randomFloat) + min;
	if (randomSlong > max)
		randomSlong = max;

	return randomSlong;
}
// Returns the next raw number of the C random generator.
int scripting::TScriptCharacter::giRawRandom() // FUNCTION: SHH 0x105b8a30
{
	return rand();
}
// Changes the speed of the game: ramps to timeScale, holds it and ramps back. Times are in ticks.
void scripting::TScriptCharacter::SetGameSpeed(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks) // FUNCTION: SHH 0x105b8a50
{
	if (ScriptFunc_GetStreamMode())
		return;
	TGO::ScaleTime(timeScale, rampUpTicks, holdTicks, rampDownTicks);
}


// Returns the index of the bone that attackers aim at, for the given character, or for this one if the ID is
// negative.
int scripting::TScriptCharacter::GetTargetingBoneIndex(int targetID) // FUNCTION: SHH 0x105b8a90
{
	ASSERTMSG(targetID, "Trying to get a bone index for an invalid target.");
	ICharacter* pTarget;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	ASSERTMSG(pTarget->GetTargetingBoneIndex() != -1, "Targeting Bone Index not set in xml file.");
	return pTarget->GetTargetingBoneIndex();
}

// Sets by index the bone that attackers aim at, for a character or, with a negative ID, for this one.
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
// Sets by name the bone that attackers aim at. Returns false and changes nothing if it does not exist.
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
// Restores the targeting bone from the character's bone info, for this character if the ID is negative.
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
// Looks up a bone by name on the given character, or on this one if the ID is negative. It has to exist.
int scripting::TScriptCharacter::GetBoneIndex(const char* name, int targetID) // FUNCTION: SHH 0x105b8f50
{
	ASSERTMSG(targetID, "Trying to get a bone index for an invalid target.");
	ICharacter* pTarget;

	if (targetID > 0)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

		ASSERT(pTarget);
	}
	else
	{
		pTarget = m_owner;
	}

	short index;
	pTarget->GetBoneIndex(TIDStringLiteral(name), index);


	ASSERTMSG(index != -1, TErrorString("Bone %s is not on %s character's skeleton!", name, *pTarget->m_className));
	return index;
}
bool scripting::TScriptCharacter::SetLabel(const char* label) // FUNCTION: SHH 0x105b9110
{
	m_scriptData->pState->m_label = TString("(") + TString(label) + TString(")");
	return true;
}


// Removes the debug label that SetLabel() gave the character. Always returns true.
bool scripting::TScriptCharacter::ClearLabel() // FUNCTION: SHH 0x105b9220
{
	m_scriptData->pState->m_label = TString("");
	return true;
}
// Returns true if an object with this ID exists.
bool scripting::TScriptCharacter::ObjectValid(int id) // FUNCTION: SHH 0x105b9290
{
	if (TGO::GetObject(id, false))
		return true;
	else
		return false;
}

// Sends a script message to the camera manager, unless the character is controlled by its AI.
void scripting::TScriptCharacter::SendMessageToCamera(int MessageId, TScriptMessage* pMessage) // FUNCTION: SHH 0x105b92c0
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->ReceiveMessage(MessageId, pMessage);
}
// Sends a script message to the camera manager. Works for AI-controlled characters as well.
void scripting::TScriptCharacter::SendMessageFromEnemyToCamera(int MessageId, TScriptMessage* pMessage) // FUNCTION: SHH 0x105b92f0
{
	TGO::GetCameraManager()->ReceiveMessage(MessageId, pMessage);
}
// Resets the game camera over the given time.
void scripting::TScriptCharacter::ResetCamera(float resetTime) // FUNCTION: SHH 0x105b9320
{
	TGO::ResetCamera(resetTime);
}
// Returns true if the named default camera is active. Always false for an AI-controlled character.
bool scripting::TScriptCharacter::IsCameraActive(const char* CameraName) // FUNCTION: SHH 0x105b9340
{
	if (AI_Controlled())
	{
		return false;
	}

	return TGO::GetCameraManager()->IsDefaultCameraActive(CameraName);
}
// Switches to a named default camera. Ignored for AI-controlled characters.
void scripting::TScriptCharacter::TriggerCamera(const char* CameraName, bool bUntriggerAllOthers, bool bSmoothTransition) // FUNCTION: SHH 0x105b9370
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->TriggerDefaultCamera(CameraName, bUntriggerAllOthers, bSmoothTransition);
}

// Switches a named default camera off. Ignored for AI-controlled characters.
void scripting::TScriptCharacter::UnTriggerCamera(const char* CameraName) // FUNCTION: SHH 0x105b93b0
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->UnTriggerDefaultCamera(CameraName);
}
// Switches to a named default camera and remembers the active one. Ignored for AI-controlled characters.
void scripting::TScriptCharacter::PushCamera(const char* CameraName) // FUNCTION: SHH 0x105b93e0
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->PushDefaultCamera(CameraName);
}
// Goes back from the camera set by PushCamera(). Ignored for AI-controlled characters.
void scripting::TScriptCharacter::PopCamera() // FUNCTION: SHH 0x105b9410
{
	if (!AI_Controlled())
		TGO::GetCameraManager()->PopDefaultCamera();
}
// Returns true if the primary camera has the priority of cameras placed by level designers.
bool scripting::TScriptCharacter::IsLDCamera() // FUNCTION: SHH 0x105b9440
{
	ASSERT(TGO::Interface_MasterCamera() && TGO::Interface_MasterCamera()->GetPrimaryCamera());
	return TGO::Interface_MasterCamera()->GetPrimaryCamera()->GetPriority() == CAM_PRIO_LD;
}
// Returns true if the camera is locked, by the game or for debugging.
bool scripting::TScriptCharacter::IsCameraLocked() // FUNCTION: SHH 0x105b94c0
{
	ASSERT(TGO::Interface_MasterCamera());


	return TGO::Interface_MasterCamera()->IsCameraLocked() || TGO::Interface_MasterCamera()->Debug_IsCameraLocked();



}
// Locks the camera in place or releases it.
void scripting::TScriptCharacter::SetCameraLocked(bool bCameraLocked) // FUNCTION: SHH 0x105b9550 ?SetCameraLocked@TScriptCharacter@scripting@@QAEX_N@Z
{
	ASSERT(TGO::Interface_MasterCamera());
	TGO::Interface_MasterCamera()->SetCameraLocked(bCameraLocked);
}



// Always returns false.
bool scripting::TScriptCharacter::InThreat() // FUNCTION: SHH 0x105b95a0
{
	return false;
}








// Returns the seconds that have passed since the AI last saw its target.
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
// Sends a script message to the physics controller that moves the character, if there is one.
void scripting::TScriptCharacter::SendMessageToPhysics(TScriptMessage* pMessage) // FUNCTION: SHH 0x105b9660
{


	ICharacter* pCharacter = m_owner;
	if (!pCharacter || !pCharacter->m_pPhysicsControl)
		return;

	pCharacter->m_pPhysicsControl->Event_ReceivedMessage_Script(pMessage);
}
// Sets the health to 0, so that the character dies, unless it is invincible. The ticks do not delay this.
void scripting::TScriptCharacter::Death_Begin(int delayTicks) // FUNCTION: SHH 0x105b96b0
{

	ASSERT(delayTicks>0);

	if (ScriptFunc_GetStreamMode())
		return;

	if (m_owner->m_bInvincible)
		return;

	m_owner->DeathBegin(TTickTime::TicksToTime(delayTicks));
}
// Returns the character's object ID. Same as GetID().
int scripting::TScriptCharacter::Self() // FUNCTION: SHH 0x105b9740
{
	return m_owner->GetID();
}
// Sets a script to run when this sequence hits an enemy, or only the given one if a target is passed.
void scripting::TScriptCharacter::ScriptOnHit(const TIDString& pString, int optionalTarget) // FUNCTION: SHH 0x105b9770
{
	m_owner->m_hitScriptExecute = pString;
	m_owner->m_hitScriptTarget = optionalTarget;
}

// Plays the timed events of another sequence in a slot, with those of the current animation.
void scripting::TScriptCharacter::CharEventManager_OverrideSequence(const char* sequenceName, int slot) // FUNCTION: SHH 0x105b97b0
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(sequenceName, m_owner->pState->GetCurrentSequence()->GetAnimName(), slot);
}
// Plays the timed events of another animation in a slot, with those of the current sequence.
void scripting::TScriptCharacter::CharEventManager_OverrideAnimation(const char* animName, int slot) // FUNCTION: SHH 0x105b9840
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(m_owner->pState->GetCurrentSequence()->GetName(), animName, slot);
}
// Plays the timed events of the given sequence and animation in a slot instead of the current ones.
void scripting::TScriptCharacter::CharEventManager_OverrideSequenceAndAnimation(const char* sequenceName, const char* animName, int slot) // FUNCTION: SHH 0x105b98d0
{
	for (int i = 0; i < m_owner->m_eventManagers.Length(); i++)
		m_owner->m_eventManagers[i]->EnterSequence(sequenceName, animName, slot);
}

// Draws a debug sphere in the world.
void scripting::TScriptCharacter::ScriptDebug_Sphere(const TVector& vPos, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b9940
{
	TRnd3DPrim::Sphere(vPos, fRadius, rgbColor, 6, 6, false, false, -1);
}


// Draws a debug tube between two points in the world.
void scripting::TScriptCharacter::ScriptDebug_Tube(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b9970
{
	TRnd3DPrim::Tube(vFrom, vTo, fRadius, rgbColor, false, -1);
}


// Draws a debug line between two points in the world.
void scripting::TScriptCharacter::ScriptDebug_Line(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbColor) // FUNCTION: SHH 0x105b99a0
{
	TRnd3DPrim::Line(vFrom, vTo, fRadius, rgbColor, false, -1);
}


// Draws a debug line with a sphere at each end. The spheres have twice the line's radius.
void scripting::TScriptCharacter::ScriptDebug_Barbell(const TVector& vFrom, const TVector& vTo, float fRadius, const TRGBA& rgbFrom, const TRGBA& rgbTo, const TRGBA& rgbLine) // FUNCTION: SHH 0x105b99d0
{
	float fSphereRadius = fRadius * 2.0;
	TRnd3DPrim::Sphere(vFrom, fSphereRadius, rgbFrom, 6, 6, false, false, -1);
	TRnd3DPrim::Sphere(vTo, fSphereRadius, rgbTo, 6, 6, false, false, -1);
	TRnd3DPrim::Line(vFrom, vTo, fRadius, rgbLine, false, -1);
}



// Sets whether the character can reload without using up ammunition.
void scripting::TScriptCharacter::SetUnlimitedAmmo(bool unlimited) // FUNCTION: SHH 0x105b9a60
{
	if (m_owner)
	{
		m_owner->SetUnlimitedAmmo(unlimited);
	}
}


// Sets the character's current and maximum stun points.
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
// Changes the stun points of the given character, or else of the grapple partner or current target.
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
// Returns the character's current stun points.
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

// Returns the current stun points as a fraction of the maximum, despite the name. 1 is full, and hits can take
// it below 0.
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







































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// FUNCTION: SHH 0x105bbd90 ??$_Push_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalk@@@Z


































































































// FUNCTION: SHH 0x105bbbf0 ??$_Adjust_heap@PAUTGTargetProspect@@HU1@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsStalk@@@Z

























































































// FUNCTION: SHH 0x105bb3d0 ??$make_heap@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z

























// FUNCTION: SHH 0x105bb840 ??$_Sort_heap@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z
















































































































































































































































































































































































































































































































































































































































































































































































































































































































// FUNCTION: SHH 0x105bb4d0 ??$_Insertion_sort@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsStalk@@@Z
























// FUNCTION: SHH 0x105bb980 ??$_Med3@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalk@@@Z











// FUNCTION: SHH 0x105bb700 ??$_Median@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsStalk@@@Z
















// FUNCTION: SHH 0x105baa70 ??$_Unguarded_partition@PAUTGTargetProspect@@UTSortProspectsStalk@@@std@@YA?AU?$pair@PAUTGTargetProspect@@PAU1@@0@PAUTGTargetProspect@@0UTSortProspectsStalk@@@Z


























































// FUNCTION: SHH 0x105ba8e0 ??$_Sort@PAUTGTargetProspect@@HUTSortProspectsStalk@@@std@@YAXPAUTGTargetProspect@@0HUTSortProspectsStalk@@@Z



// FUNCTION: SHH 0x105ba7c0 ??$SortProspects@UTSortProspectsStalk@@@TTargetFinder@@IAEXAAU?$TArray@UTGTargetProspect@@@@AAUTSortProspectsStalk@@@Z
