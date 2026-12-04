#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "IFXHandleManager.h"
#include "CharScriptImplement.h"
namespace scripting { TFXHandle* GetFXHandle(unsigned int& fx); }
#include "GameCharState.h"



















































// STUB: SHH 0x105b5eb0 ?FX_ScreenShake@TScriptCharacter@scripting@@QAEXHMMMM@Z // Retail body remains to be reconstructed.





// STUB: SHH 0x105b5f20 ?FX_ScreenShake_common@TScriptCharacter@scripting@@AAEXMMMM_NABUTVector@@1@Z // Retail body remains to be reconstructed.

































void scripting::TScriptCharacter::FX_ScreenShake_directional(float duration, float strength, float radius, float fallOff, const TVector& characterRelativeDirectionalBias, const TVector& characterRelativeDirectionalMagnitude) // FUNCTION: SHH 0x105b6110
{
	FX_ScreenShake_common(duration, strength, radius, fallOff, true, characterRelativeDirectionalBias, characterRelativeDirectionalMagnitude);
}

void scripting::TScriptCharacter::FX_ScreenMotionBlur(float mag, bool instant) // FUNCTION: SHH 0x105b6150 ?FX_ScreenMotionBlur@TScriptCharacter@scripting@@QAEXM_N@Z
{
	ScriptFunc_GetStreamMode(); // the retail body only makes this call; mag and instant are unused
}



void scripting::TScriptCharacter::FX_ScreenFocusBlur(float mag, bool instant) // FUNCTION: SHH 0x105b6170 ?FX_ScreenFocusBlur@TScriptCharacter@scripting@@QAEXM_N@Z
{
	ScriptFunc_GetStreamMode(); // the retail body only makes this call; mag and instant are unused
}



void scripting::TScriptCharacter::FX_PushScreenLightBloom(float r, float g, float b, bool applyFullScreenBlooming, bool applyHighScaleBlooming, bool applyLuminosityCutoff, float luminosityCutoff, float tweenTime, float lifetime) // FUNCTION: SHH 0x105b6190 ?FX_PushScreenLightBloom@TScriptCharacter@scripting@@QAEXMMM_N00MMM@Z
{
	ScriptFunc_GetStreamMode(); // the retail body only makes this call; the parameters are unused
}



void scripting::TScriptCharacter::FX_PopScreenLightBloom(float tweenTime) // FUNCTION: SHH 0x105b61b0 ?FX_PopScreenLightBloom@TScriptCharacter@scripting@@QAEXM@Z
{
	ScriptFunc_GetStreamMode(); // the retail body only makes this call; tweenTime is unused
}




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
// STUB: SHH 0x105b6210 ?FX_PreCache@TScriptCharacter@scripting@@QAE_NABUTIDString@@@Z // Retail body remains to be reconstructed.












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



void scripting::TScriptCharacter::FX_Destroy(unsigned int& fx) // FUNCTION: SHH 0x105b6400
{
	TFXHandle* pHandle = GetFXHandle(fx);
	if (pHandle)
	{
		IFXHandleManager::ReleaseHandle(pHandle, false);
		fx = 0;
	}
}










// STUB: SHH 0x105b6440 ?FX_Scale@TScriptCharacter@scripting@@QAEXAAIM@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105b6490 ?FX_SendEvent@TScriptCharacter@scripting@@QAEXAAIW4EParticleEventMsg@@@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105b64e0 ?FX_AttachMesh@TScriptCharacter@scripting@@QAEXAAIHABUTIDString@@@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105b6550 ?FX_AttachBone@TScriptCharacter@scripting@@QAEXAAIABUTIDString@@_NH@Z // Retail body remains to be reconstructed.




























// STUB: SHH 0x105b6690 ?FX_AttachAttachment@TScriptCharacter@scripting@@QAEXAAIHABUTIDString@@@Z // Retail body remains to be reconstructed.











void scripting::TScriptCharacter::FX_AttachStripAttachment(unsigned int& fx, const char* stripName, const TIDString& attachmentName, const char* bindingName) // FUNCTION: SHH 0x105b6700
{
}



void scripting::TScriptCharacter::FX_AttachStripBone(unsigned int& fx, const char* stripName, const TIDString& boneName, const char* bindingName) // FUNCTION: SHH 0x105b6710
{
}



// STUB: SHH 0x105b6720 ?FX_SetOffset@TScriptCharacter@scripting@@QAEXAAIMMMMMMH@Z // Retail body remains to be reconstructed.



























// STUB: SHH 0x105b6cb0 ?FX_KillParticles@TScriptCharacter@scripting@@QAEXAAI@Z // Retail body remains to be reconstructed.







void scripting::TScriptCharacter::FX_SetProgram(unsigned int& fx, int programIndex, float value) // FUNCTION: SHH 0x105b6d00
{
	TFXHandle* pHandle = GetFXHandle(fx);
	if (pHandle)
		pHandle->SetProgrammableModulator(programIndex, value);
}


// STUB: SHH 0x105b6d40 ?Death_Play@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.
























// STUB: SHH 0x105b6e00 ?StripFX_PreCache@TScriptCharacter@scripting@@QAEXPBD@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105b6e90 ?StripFX_Trigger@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x105b6ee0 ?StripFX_UnTrigger@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x105b6f30 ?StripFX_ShiftColor@TScriptCharacter@scripting@@QAEXHMMMMM@Z // Retail body remains to be reconstructed.































































































































































































void scripting::TScriptCharacter::BindTriggerObjectToSequence(int objectID, scripting::TSequence* seq, int triggerAnimTick, int unTriggerAnimTick, bool triggerOnEnter, bool unTriggerOnExit) // FUNCTION: SHH 0x105b6fc0
{
	m_scriptData->pCharacter->BindSequenceTrigger(objectID, seq, triggerAnimTick, unTriggerAnimTick, triggerOnEnter, unTriggerOnExit);
}



// STUB: SHH 0x105b7000 ?FX_CreateDecal@TScriptCharacter@scripting@@QAE_NPBDABUTAttachmentInfo@@UTXYZ@@M@Z // Retail body remains to be reconstructed.



// STUB: SHH 0x105b77b0 ??$rtti_cast@UIStripFX@@@@YAPAUIStripFX@@PAUTRTTI@@@Z // Template emission or compiler-generated body remains to be verified.
