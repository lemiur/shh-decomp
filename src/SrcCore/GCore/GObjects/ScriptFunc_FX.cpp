#include "RenderAPI.h"
#include "ScriptCharacter.h"
#include "ICharacter.h"
#include "IFXHandleManager.h"
#include "CharScriptImplement.h"
namespace scripting { TFXHandle* GetFXHandle(unsigned int& fx); }
#include "GameCharState.h"
#include "IStripFX.h"
#include "IFXGroup.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripInstance.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
#undef GetObject
#include "GO.h"
#include "IScreenShake.h"
#include "GObjectBind.h"
#include "GameDecalManager.h"
#include "StdMathTransform.h"
#include "../../GScriptCore/ScriptAPIDefs.h"






































// Shakes the screen without a preferred direction. The type is not used.
void scripting::TScriptCharacter::FX_ScreenShake(int type, float duration, float strength, float radius, float fallOff) // FUNCTION: SHH 0x105b5eb0
{
	TVector zero(0.0f, 0.0f, 0.0f);
	FX_ScreenShake_common(duration, strength, radius, fallOff, false, zero, zero);
}
// Spawns and starts a screen shake at the character. Radius is in feet (0 = any distance), strength in inches.
void scripting::TScriptCharacter::FX_ScreenShake_common(float duration, float strength, float radius, float fallOff, bool useDirectionalBias, const TVector& characterRelativeDirectionalBias, const TVector& characterRelativeDirectionalMagnitude) // FUNCTION: SHH 0x105b5f20
{
	if (ScriptFunc_GetStreamMode())
		return;

	IScreenShake* newShake = static_cast<IScreenShake*>(TGO::Object_Spawn(IScreenShake::GetClassScriptDef(), NULL, m_scriptData->pCharacter->Mtx_GetWorld()));
	if (newShake)
	{
		newShake->m_fDuration = duration;
		newShake->m_fMagnitude = strength;
		newShake->m_bUseDirectionBias = useDirectionalBias;
		newShake->m_directionBias = characterRelativeDirectionalBias;
		newShake->m_directionMagnitude = characterRelativeDirectionalMagnitude;
		newShake->m_directionBiasRotation = *m_scriptData->pCharacter->Mtx_GetWorld().Get_Matrix3();
		newShake->m_fRadius = radius;
		newShake->m_fFallOff = fallOff;
		newShake->m_bSpawnedDynamically = true;

		float rangeToPlayer = 0.0f;
		if (TGO::GetPlayer())
			rangeToPlayer = (m_scriptData->pCharacter->Mtx_GetPosition() - TGO::GetPlayer()->Mtx_GetPosition()).Length();

		newShake->m_bRumble = false;

		IObject::GlobalSendTrigger(newShake, false, m_scriptData->pCharacter, false, NULL, false);
	}
}






// Shakes the screen with a preferred direction, given in the character's own space.
void scripting::TScriptCharacter::FX_ScreenShake_directional(float duration, float strength, float radius, float fallOff, const TVector& characterRelativeDirectionalBias, const TVector& characterRelativeDirectionalMagnitude) // FUNCTION: SHH 0x105b6110
{
	FX_ScreenShake_common(duration, strength, radius, fallOff, true, characterRelativeDirectionalBias, characterRelativeDirectionalMagnitude);
}
// Has no effect: motion blur is not implemented here.
void scripting::TScriptCharacter::FX_ScreenMotionBlur(float mag, bool instant) // FUNCTION: SHH 0x105b6150 ?FX_ScreenMotionBlur@TScriptCharacter@scripting@@QAEXM_N@Z
{
	ScriptFunc_GetStreamMode(); // the retail body only makes this call; mag and instant are unused
}


// Has no effect: focus blur is not implemented here.
void scripting::TScriptCharacter::FX_ScreenFocusBlur(float mag, bool instant) // FUNCTION: SHH 0x105b6170 ?FX_ScreenFocusBlur@TScriptCharacter@scripting@@QAEXM_N@Z
{
	ScriptFunc_GetStreamMode(); // the retail body only makes this call; mag and instant are unused
}


// Has no effect: light bloom is not implemented here, and all settings are ignored.
void scripting::TScriptCharacter::FX_PushScreenLightBloom(float r, float g, float b, bool applyFullScreenBlooming, bool applyHighScaleBlooming, bool applyLuminosityCutoff, float luminosityCutoff, float tweenTime, float lifetime) // FUNCTION: SHH 0x105b6190 ?FX_PushScreenLightBloom@TScriptCharacter@scripting@@QAEXMMM_N00MMM@Z
{
	ScriptFunc_GetStreamMode(); // the retail body only makes this call; the parameters are unused
}


// Has no effect, like FX_PushScreenLightBloom().
void scripting::TScriptCharacter::FX_PopScreenLightBloom(float tweenTime) // FUNCTION: SHH 0x105b61b0 ?FX_PopScreenLightBloom@TScriptCharacter@scripting@@QAEXM@Z
{
	ScriptFunc_GetStreamMode(); // the retail body only makes this call; tweenTime is unused
}



// Looks up a running effect by its ID. Sets the ID to 0 and returns NULL if the effect no longer exists.
TFXHandle* scripting::GetFXHandle(unsigned int& fx) // FUNCTION: SHH 0x105b61d0
{
	if (!fx)
		return 0;
	TFXHandle* pHandle = IFXHandleManager::GetHandle(fx);
	if (pHandle)
		return pHandle;
	fx = 0;
	return 0;
}
bool scripting::TScriptCharacter::FX_PreCache(const TIDString& fxId) // FUNCTION: SHH 0x105b6210
{
	if (!IFXHandleManager::PreCacheEffect(fxId))
	{
		if (!TGO::RunningEditor())
		{
			Warning(WARNING_FXArt, TString("Could not precache FX Event '%s'", fxId.ToCharPtr()));
		}
		return false;
	}
	return true;
}
// Starts an effect that ends by itself, and ends the one fx refers to. Returns false if it cannot start.
bool scripting::TScriptCharacter::FX_SpawnTransient(unsigned int& fx, const TIDString& fxId) // FUNCTION: SHH 0x105b6310
{
	TFXHandle* pOldHandle = GetFXHandle(fx);
	if (pOldHandle)
		IFXHandleManager::ReleaseHandle(pOldHandle, false);
	TFXHandle* pHandle = IFXHandleManager::SpawnTransientEffect(fxId);
	if (pHandle)
	{
		fx = pHandle->GetID();
		return true;
	}
	fx = 0;
	return false;
}

// Starts an effect of the character. Its ID stays valid until it is released or the character is gone. The
// effect that fx refers to is ended first. Returns false if the new one cannot start.
bool scripting::TScriptCharacter::FX_SpawnOwned(unsigned int& fx, const TIDString& fxId) // FUNCTION: SHH 0x105b6380
{
	TFXHandle* pOldHandle = GetFXHandle(fx);
	if (pOldHandle)
		IFXHandleManager::ReleaseHandle(pOldHandle, false);
	TFXHandle* pHandle = IFXHandleManager::SpawnHandle(fxId, m_scriptData->pCharacter);
	if (pHandle)
	{
		fx = pHandle->GetID();
		return true;
	}
	fx = 0;
	return false;
}


// Tells an effect to finish and clears its ID.
void scripting::TScriptCharacter::FX_Destroy(unsigned int& fx) // FUNCTION: SHH 0x105b6400
{
	TFXHandle* pHandle = GetFXHandle(fx);
	if (pHandle)
	{
		IFXHandleManager::ReleaseHandle(pHandle, false);
		fx = 0;
	}
}









// Scales a running effect.
void scripting::TScriptCharacter::FX_Scale(unsigned int& fx, float scale) // FUNCTION: SHH 0x105b6440
{
	if (ScriptFunc_GetStreamMode())
		return;
	if (TFXHandle* handle = GetFXHandle(fx))
		handle->GetFXGroup()->Scale(scale);
}
// Sends an event, such as start or finish, to a running effect.
void scripting::TScriptCharacter::FX_SendEvent(unsigned int& fx, EParticleEventMsg event) // FUNCTION: SHH 0x105b6490
{
	if (ScriptFunc_GetStreamMode())
		return;
	if (TFXHandle* handle = GetFXHandle(fx))
		handle->ProcEvent(TFXEvent(event));
}
// Makes an effect's particles emit from an object's mesh. An object ID of -1 means this character.
void scripting::TScriptCharacter::FX_AttachMesh(unsigned int& fx, int objectId, const TIDString& meshName) // FUNCTION: SHH 0x105b64e0
{

	if (TFXHandle* handle = GetFXHandle(fx))
		if (IFXGroup* group = handle->GetFXGroup())
		{
			if (objectId == -1)
				objectId = m_scriptData->pCharacter->GetID();
			group->Attach_Mesh(objectId, meshName, NULL, false);
		}
}
// Makes an effect follow a bone of this character, or of the character given by relativeChar.
void scripting::TScriptCharacter::FX_AttachBone(unsigned int& fx, const TIDString& boneName, bool boneOrientation, int relativeChar) // FUNCTION: SHH 0x105b6550
{


	if (TFXHandle* handle = GetFXHandle(fx))
	{
		if (IFXGroup* group = handle->GetFXGroup())
		{

			short boneIndex = 0;
			ICharacter* pChar = relativeChar > 0 ? rtti_cast<ICharacter>(TGO::GetObject(relativeChar, false)) : m_owner;

			if (pChar)
			{
				if (!pChar->GetBoneIndex(boneName, boneIndex))
				{

					ASSERTMSG(0, TErrorString("Model is missing the bone \"%s\"", boneName.ToCharPtr()));


					return;
				}
				group->Attach_Bone(pChar->GetID(), boneIndex, boneOrientation);
			}
		}
	}

}
// Makes an effect follow a named attachment point of an object. An object ID of -1 means this character.
void scripting::TScriptCharacter::FX_AttachAttachment(unsigned int& fx, int objectId, const TIDString& attachmentName) // FUNCTION: SHH 0x105b6690
{

	if (TFXHandle* handle = GetFXHandle(fx))
		if (IFXGroup* group = handle->GetFXGroup())
		{
			if (objectId == -1)
				objectId = m_scriptData->pCharacter->GetID();
			group->Attach_Attachment(objectId, attachmentName);
		}
}
// Does nothing.
void scripting::TScriptCharacter::FX_AttachStripAttachment(unsigned int& fx, const char* stripName, const TIDString& attachmentName, const char* bindingName) // FUNCTION: SHH 0x105b6700
{
}


// Does nothing, like FX_AttachStripAttachment().
void scripting::TScriptCharacter::FX_AttachStripBone(unsigned int& fx, const char* stripName, const TIDString& boneName, const char* bindingName) // FUNCTION: SHH 0x105b6710
{
}

// Moves and turns an effect relative to what it is attached to; the angles are in degrees. Because of a mistake
// in the test, every axis except 2 adds a turn of 90 degrees around Z.
void scripting::TScriptCharacter::FX_SetOffset(unsigned int& fx, float offsetX, float offsetY, float offsetZ, float yaw, float pitch, float roll, int axis) // FUNCTION: SHH 0x105b6720
{
	if (TFXHandle* handle = GetFXHandle(fx))
	{
		if (IFXGroup* group = handle->GetFXGroup())
		{
			TMatrix3 orientation;
			orientation.Identity();
			if (yaw != 0.0f)
				orientation = TRotation(TVector::UNITY, yaw).ToMatrix() * orientation;
			if (pitch != 0.0f)
				orientation = TRotation(TVector::UNITX, pitch).ToMatrix() * orientation;
			if (roll != 0.0f)
				orientation = TRotation(TVector::UNITZ, roll).ToMatrix() * orientation;
			if (axis == 2)
				orientation = TRotation(TVector::UNITY, 90.0f).ToMatrix() * orientation;
			else if (3) // Original bug: constant 3 instead of axis == 3.
				orientation = TRotation(TVector::UNITZ, 90.0f).ToMatrix() * orientation;
			group->SetOffset(TMatrix4(orientation, TVector(offsetX, offsetY, offsetZ)));
		}
	}
}





// Removes all living particles of an effect at once.
void scripting::TScriptCharacter::FX_KillParticles(unsigned int& fx) // FUNCTION: SHH 0x105b6cb0
{

	if (TFXHandle* handle = GetFXHandle(fx))
		if (handle->GetFXGroup())
			handle->GetFXGroup()->KillParticles();
}
// Sets the value of one of an effect's programmable modulators.
void scripting::TScriptCharacter::FX_SetProgram(unsigned int& fx, int programIndex, float value) // FUNCTION: SHH 0x105b6d00
{
	TFXHandle* pHandle = GetFXHandle(fx);
	if (pHandle)
		pHandle->SetProgrammableModulator(programIndex, value);
}

// Kills the character unless invincible or dead. The body stays for delayTicks if it has no delay of its own.
void scripting::TScriptCharacter::Death_Play(int delayTicks) // FUNCTION: SHH 0x105b6d40
{
	if (ScriptFunc_GetStreamMode())
		return;






	if (m_scriptData->pCharacter->m_bInvincible)
		return;
	if (m_scriptData->pCharacter->m_health.isDead)
		return;

	if (delayTicks >= 0 && m_scriptData->pCharacter->m_delayDestroy == 0.0f)
		m_scriptData->pCharacter->m_delayDestroy = TTickTime::TicksToTime(delayTicks);





	m_scriptData->pCharacter->InstantKill(NULL);
}
// Has no effect: IStripFX::PreCache() loads nothing and always succeeds.
void scripting::TScriptCharacter::StripFX_PreCache(const char* texture) // FUNCTION: SHH 0x105b6e00
{
	if (!IStripFX::PreCache(texture, 0))
	{
		m_scriptData->pCharacter->ObjWarning(WARNING_Scripting, TString("[TScriptCharacter::StripFX_PreCache] Could not PreCache StripFX texture '%s'", texture));
	}
}
// Starts a strip effect, given the object ID of its IStripFX.
void scripting::TScriptCharacter::StripFX_Trigger(int stripID) // FUNCTION: SHH 0x105b6e90
{
	if (ScriptFunc_GetStreamMode())
		return;


	IStripFX* pStrip = rtti_cast<IStripFX>(TGO::GetObject(stripID, false));
	if (pStrip)
		pStrip->Trigger();
}
// Stops a strip effect, given the object ID of its IStripFX.
void scripting::TScriptCharacter::StripFX_UnTrigger(int stripID) // FUNCTION: SHH 0x105b6ee0
{
	if (ScriptFunc_GetStreamMode())
		return;


	IStripFX* pStrip = rtti_cast<IStripFX>(TGO::GetObject(stripID, false));
	if (pStrip)
		pStrip->UnTrigger();
}
// Fades a strip effect to a new colour over the given time, or changes it at once if the time is 0.
void scripting::TScriptCharacter::StripFX_ShiftColor(int stripID, float a, float r, float g, float b, float time) // FUNCTION: SHH 0x105b6f30
{
	if (ScriptFunc_GetStreamMode())
		return;


	if (IStripFX* pStrip = rtti_cast<IStripFX>(TGO::GetObject(stripID, false)))
	{
		pStrip->GetInstance()->ShiftColor(TRGBA(a, r, g, b), time);
	}
}




















































































































































































// Triggers an object when a sequence reaches a tick or starts, and untriggers it at another tick or at its end.
void scripting::TScriptCharacter::BindTriggerObjectToSequence(int objectID, scripting::TSequence* seq, int triggerAnimTick, int unTriggerAnimTick, bool triggerOnEnter, bool unTriggerOnExit) // FUNCTION: SHH 0x105b6fc0
{
	m_scriptData->pCharacter->BindSequenceTrigger(objectID, seq, triggerAnimTick, unTriggerAnimTick, triggerOnEnter, unTriggerOnExit);
}

// Traces a line from an attachment point and puts a decal on whatever it hits. Returns false if it hits nothing
// or the attachment point is not bound to anything.
bool scripting::TScriptCharacter::FX_CreateDecal(const char* templateName, const TAttachmentInfo& srcInfo, TXYZ projDir, float rayLength) // FUNCTION: SHH 0x105b7000
{
	TGObjectBind src(srcInfo);
	if (src.GetType() == TGObjectBind::BT_None)
		return false;

	TMatrix4 startPointWorldMtx;
	src.GetBindPosition(startPointWorldMtx);

	TVector dir(projDir.x, projDir.y, projDir.z);
	dir.Normalize();

	TCollision collisionInfo;
	IObject* pHitObject = NULL;
	if (TGO::TestCollision_LineTrace(collisionInfo, startPointWorldMtx.rl, startPointWorldMtx.rl + dir * rayLength, 0.0f, 0x6001c, &pHitObject, NULL))
	{
		static_cast<IGameDecalManager*>(IGameDecalManager::GetSingleton())->CreateDecal(TIDStringLiteral(templateName), collisionInfo.contactPoint, collisionInfo.normal, collisionInfo.m_surfaceMaterialId, NULL, TVector(0.0f, 0.0f, 0.0f));
		return true;
	}
	return false;
}



// FUNCTION: SHH 0x105b77b0 ??$rtti_cast@UIStripFX@@@@YAPAUIStripFX@@PAUTRTTI@@@Z
