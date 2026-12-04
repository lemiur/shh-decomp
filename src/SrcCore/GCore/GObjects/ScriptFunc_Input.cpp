#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "CharScriptImplement.h"
#include "CommandManager.h"
#include "GO.h"
#include "AI.h"

#include "IRumbleRecorder.h"

























void scripting::TScriptCharacter::L_CtrlToChar(const TVector& vCtrl, TVector& vChar) // FUNCTION: SHH 0x105bc7d0
{
	TVector vNormCtrl(vCtrl);
	vNormCtrl.Normalize();

	TVector vTemp;
	Matrix3Transform(&vTemp, &m_scriptData->omniMatrix, &vNormCtrl);
	Matrix3Transform(&vChar, &m_scriptData->inverse_charMatrix, &vTemp);
	vChar.Normalize();
}




void scripting::TScriptCharacter::L_CharToCtrl(const TVector& vChar, TVector& vCtrl) // FUNCTION: SHH 0x105bc860
{
	TVector vNormChar(vChar);
	vNormChar.Normalize();

	TVector vTemp;
	Matrix3Transform(&vTemp, &m_scriptData->charMatrix, &vNormChar);
	Matrix3Transform(&vCtrl, &m_scriptData->inverse_omniMatrix, &vTemp);
	vCtrl.Normalize();
}




float scripting::TScriptCharacter::IntendedFacingDirAngle() // FUNCTION: SHH 0x105bc8f0
{


	TVector v = m_owner->m_intendedFacingDir;
	float a = MATan(v.x, v.z) * 57.29578f;
	return a;
}

const TVector& scripting::TScriptCharacter::IntendedFacingDir() // FUNCTION: SHH 0x105bc9d0
{
	return m_owner->m_intendedFacingDir;
}

void scripting::TScriptCharacter::SetIntendedFacingDir(const TVector& v) // FUNCTION: SHH 0x105bc9f0
{
	m_owner->m_intendedFacingDir = v;
	m_owner->m_intendedFacingDir.y = 0.0f;
	m_owner->m_intendedFacingDir.Normalize();
}

void scripting::TScriptCharacter::ResetIntendedFacingDir() // FUNCTION: SHH 0x105bca50
{
	m_owner->m_intendedFacingDir = grCharFacingDir(0);
}

// STUB: SHH 0x105bca90 ?RotateIntendedFacingDir@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.










void scripting::TScriptCharacter::RotateFacing(float rDegrees) // FUNCTION: SHH 0x105bcbd0
{



	TGO::MoveRotatePan(m_owner, rDegrees);


	m_owner->m_intendedFacingDir = m_scriptData->nav.vScriptDir = m_owner->Mtx_GetWorld().rz;
}

float scripting::TScriptCharacter::WorldFacingAngle() // FUNCTION: SHH 0x105bcc60
{


	TVector v = m_scriptData->charMatrix.rz;

	float a = MATan(v.x, v.z) * 57.29578f;

	return a;
}

float scripting::TScriptCharacter::VectorWorldFacingAngle(const TVector& v) // FUNCTION: SHH 0x105bcd40
{


	float a = MATan(v.x, v.z) * 57.29578f;

	return a;
}

float scripting::TScriptCharacter::AngleDifference(float a, float b) // FUNCTION: SHH 0x105bcdd0
{
	while (a > 180.0f) a -= 360.0f;
	while (a < -180.0f) a += 360.0f;
	while (b > 180.0f) b -= 360.0f;
	while (b < -180.0f) b += 360.0f;
	float diff = b - a;
	while (diff > 180.0f) diff -= 360.0f;
	while (diff < -180.0f) diff += 360.0f;
	return diff;
}

const TVector& scripting::TScriptCharacter::grCharFacingDir(int* pOptionalID) // FUNCTION: SHH 0x105bcef0
{
	ICharacter* pOwner = m_owner;
	if (pOptionalID)
	{
		pOwner = rtti_cast<ICharacter>(TGO::GetObject(*pOptionalID, false));
	}
	return pOwner->Mtx_GetWorld().rz;
}
// STUB: SHH 0x105bcf40 ?grCtrlFacingDir_CharRel@TScriptCharacter@scripting@@QAEABUTVector@@MM@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105bd060 ?grCtrlFacingDir_CamRel@TScriptCharacter@scripting@@QAEABUTVector@@MM@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105bd180 ?grCtrlFacingDir@TScriptCharacter@scripting@@QAEABUTVector@@MM@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105bd2a0 ?grCtrlFacingDir2@TScriptCharacter@scripting@@QAEABUTVector@@MMM@Z // Retail body remains to be reconstructed.












void scripting::TScriptCharacter::Command_FlushStream() // FUNCTION: SHH 0x105bd3b0
{
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream(m_owner->inputId, true);
}



// STUB: SHH 0x105bd420 ?grCtrlAngle@TScriptCharacter@scripting@@QAEMMM@Z // Retail body remains to be reconstructed.




















// STUB: SHH 0x105bd570 ?AngleBetween2d@TScriptCharacter@scripting@@QAEMABUTVector@@0@Z // Retail body remains to be reconstructed.
















// STUB: SHH 0x105bd830 ?grFacingAngle@TScriptCharacter@scripting@@QAEMABUTVector@@@Z // Retail body remains to be reconstructed.
































int scripting::TScriptCharacter::giCommand_On(unsigned int ulCommand, unsigned int ulBackTicks) // FUNCTION: SHH 0x105bd9a0
{
	if (m_owner->AI())
		return m_owner->GetAI()->IsButton(ulCommand);
	if (m_scriptData->lCommandLockCount != 0)
		return 0;
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandOn(m_owner->inputId, ulCommand, true, ulBackTicks);
}



void scripting::TScriptCharacter::Command_IgnoreUntilReleased(unsigned int Command) // FUNCTION: SHH 0x105bda30
{
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(m_owner->inputId, Command, true);
}

int scripting::TScriptCharacter::giCommand_OnUnfiltered(unsigned int ulCommand, unsigned int ulBackTicks) // FUNCTION: SHH 0x105bda60
{
	if (m_owner->AI())
		return m_owner->GetAI()->IsButton(ulCommand);
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandOn(m_owner->inputId, ulCommand, true, ulBackTicks);
}



int scripting::TScriptCharacter::giCommand_Off(unsigned int ulCommand, unsigned int ulBackTicks) // FUNCTION: SHH 0x105bdad0
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandOff(m_owner->inputId, ulCommand, true, ulBackTicks);
}






bool scripting::TScriptCharacter::gbCommand_IsHeld(int cmd, int heldTicks) // FUNCTION: SHH 0x105bdb00
{
	for (int i = 0; i < heldTicks; ++i)
	{
		if (!giCommand_On(cmd, i))
			return false;
	}
	return true;
}

bool scripting::TScriptCharacter::gbCommand_WasTapped(int cmd, int backTicks) // FUNCTION: SHH 0x105bdb50
{
	if (!giCommand_On(cmd, 0))
	{
		for (int i = 1; i < backTicks; ++i)
		{
			if (giCommand_On(cmd, i))
				return true;
		}
	}
	return false;
}
void scripting::TScriptCharacter::PressButton(int cmd) // FUNCTION: SHH 0x105bdbb0
{
	ICharacter* pOwner = m_owner;
	if (pOwner->IsInputDebugMode())
		return;
	if (pOwner->AI())
		pOwner->GetAI()->PressButton(cmd);
}




bool scripting::TScriptCharacter::gbCommand_WasOn(int cmd, int lBackTicks, int lLow, int lHigh) // FUNCTION: SHH 0x105bdc10
{
	ICharacter* pOwner = m_owner;
	if (pOwner->IsInputDebugMode())
		return false;
	if (pOwner->AI())
		return pOwner->GetAI()->IsButton(cmd);
	if (m_scriptData->lCommandLockCount != 0)
		return false;
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(pOwner->inputId, cmd, true, lBackTicks);
}









bool scripting::TScriptCharacter::gbCommand_WasOnUnfiltered(int cmd, int lBackTicks, int lLow, int lHigh) // FUNCTION: SHH 0x105bdca0
{
	ICharacter* pOwner = m_owner;
	if (pOwner->IsInputDebugMode())
		return false;
	if (pOwner->AI())
		return pOwner->GetAI()->IsButton(cmd);
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(pOwner->inputId, cmd, true, lBackTicks);
}






int scripting::TScriptCharacter::giCommand_Taps(unsigned int ulCommand, unsigned int ulTapTicks, unsigned int ulTickBegin, unsigned int ulTickEnd) // FUNCTION: SHH 0x105bdd20
{

	if (m_scriptData->lCommandLockCount != 0)
		return 0;

	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandTaps(m_owner->inputId, ulCommand, ulTapTicks, ulTickBegin, ulTickEnd);
}

















int scripting::TScriptCharacter::giCommand_Taps(int Command, int HoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset) // FUNCTION: SHH 0x105bdd70
{

	if (m_scriptData->lCommandLockCount != 0)
		return 0;

	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandTaps(m_owner->inputId, Command, HoldTicks, ReleaseTicks, TickBegin, CountHeldButton, FrameOffset);
}


















int scripting::TScriptCharacter::giStick_Taps(float Angle, float AngleSlop, int HoldTicks, int MaxHoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset) // FUNCTION: SHH 0x105bddd0
{

	if (m_scriptData->lCommandLockCount != 0)
		return 0;

	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StickTaps(m_owner->inputId, Angle, AngleSlop, HoldTicks, MaxHoldTicks, ReleaseTicks, TickBegin, true, CountHeldButton, FrameOffset);
}


bool scripting::TScriptCharacter::giStick_Taps(int TapAmount, float Angle, float AngleSlop, int HoldTicks, int MaxHoldTicks, int ReleaseTicks, int BackTicks, bool CountHeldButtonAtBegin, bool CountHeldButtonAtEnd, int FrameOffset) // FUNCTION: SHH 0x105bde40
{

	if (m_scriptData->lCommandLockCount != 0)
		return false;

	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StickTaps(m_owner->inputId, TapAmount, Angle, AngleSlop, HoldTicks, MaxHoldTicks, ReleaseTicks, BackTicks, CountHeldButtonAtBegin, CountHeldButtonAtEnd, FrameOffset);
}



bool scripting::TScriptCharacter::Command_FirstPressed(unsigned int Command) // FUNCTION: SHH 0x105bdeb0
{

	if (m_scriptData->lCommandLockCount != 0)
		return false;

	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandStateDirect(m_owner->inputId, Command, true, 0).m_Info.m_FirstOn == 1;
}



float scripting::TScriptCharacter::grCommand_Amount(unsigned int ulCommand, unsigned int ulBackTicks) // FUNCTION: SHH 0x105bdf10
{
	if (m_scriptData->lCommandLockCount != 0)
		return 0.0f;
	if (m_owner->AI())
		return static_cast<float>(m_owner->GetAI()->IsButton(ulCommand));
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandAmount(m_owner->inputId, ulCommand, true, ulBackTicks);
}





float scripting::TScriptCharacter::grCtrlToChar_X(float x, float z) // FUNCTION: SHH 0x105bdfa0
{
	TVector vCtrl(x, 0.0f, z);
	TVector vChar;
	L_CtrlToChar(vCtrl, vChar);
	return vChar.x;
}
float scripting::TScriptCharacter::grCtrlToChar_Z(float x, float z) // FUNCTION: SHH 0x105bdff0
{
	TVector vCtrl(x, 0.0f, z);
	TVector vChar;
	L_CtrlToChar(vCtrl, vChar);
	return vChar.z;
}
float scripting::TScriptCharacter::grCharToCtrl_X(float x, float z) // FUNCTION: SHH 0x105be040
{
	TVector vChar(x, 0.0f, z);
	TVector vCtrl;
	L_CharToCtrl(vChar, vCtrl);
	return vCtrl.x;
}

float scripting::TScriptCharacter::grCharToCtrl_Z(float x, float z) // FUNCTION: SHH 0x105be090
{
	TVector vChar(x, 0.0f, z);
	TVector vCtrl;
	L_CharToCtrl(vChar, vCtrl);
	return vCtrl.z;
}
// STUB: SHH 0x105be0e0 ?grCharToCtrl_Angle@TScriptCharacter@scripting@@QAEMMM@Z // Retail body remains to be reconstructed.






























void scripting::TScriptCharacter::StartUsingCharacterRelativeControls() // FUNCTION: SHH 0x105be230
{
	m_scriptData->m_bUsingCharacterRelativeControls = true;
}



void scripting::TScriptCharacter::StopUsingCharacterRelativeControls() // FUNCTION: SHH 0x105be250
{
	m_scriptData->m_bUsingCharacterRelativeControls = false;
}



bool scripting::TScriptCharacter::IsUsingCharacterRelativeControls() // FUNCTION: SHH 0x105be270
{
	return m_scriptData->m_bUsingCharacterRelativeControls;
}










void scripting::TScriptCharacter::UpdateInput(int backticks) // FUNCTION: SHH 0x105be290
{
	ICharacter* pOwner = m_owner;
	CalculateInput(backticks);
	if (backticks != 0 && !pOwner->AI())
		CalculateInput(0);
}


















// STUB: SHH 0x105be2e0 ?CalculateInput@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.






































































































































































































































// STUB: SHH 0x105bf210 ?grCtrl_X@TScriptCharacter@scripting@@QAEMH@Z // Retail body remains to be reconstructed.















































// STUB: SHH 0x105bf460 ?grCtrl_Z@TScriptCharacter@scripting@@QAEMH@Z // Retail body remains to be reconstructed.













































// STUB: SHH 0x105bf6b0 ?grCtrl_CameraX@TScriptCharacter@scripting@@QAEMH@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x105bf710 ?grCtrl_CameraZ@TScriptCharacter@scripting@@QAEMH@Z // Retail body remains to be reconstructed.



















// STUB: SHH 0x105bf770 ?grCtrl_Speed@TScriptCharacter@scripting@@QAEMH@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x105bf930 ?grCtrl_CameraSpeed@TScriptCharacter@scripting@@QAEMH@Z // Retail body remains to be reconstructed.




















void scripting::TScriptCharacter::PlayRumble(const char* name, float time, float fadeUpTime, float fadeDownTime, bool bLoop, float range) // FUNCTION: SHH 0x105bfb50
{



	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (!pPlayer)
		pPlayer = m_owner;
	if (pPlayer)
		static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->PlayRumble(pPlayer->inputId, name, time, fadeUpTime, fadeDownTime, bLoop, m_owner->GetID(), range);
}

void scripting::TScriptCharacter::StopRumble(const char* name) // FUNCTION: SHH 0x105bfbe0
{



	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (!pPlayer)
		pPlayer = m_owner;
	static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->StopRumble(pPlayer->inputId, name);
}

// STUB: SHH 0x105bfc30 ?RumbleConstant@TScriptCharacter@scripting@@QAEXMIMIMI@Z // Retail body remains to be reconstructed.

















// STUB: SHH 0x105bfd50 ?RumbleRamp@TScriptCharacter@scripting@@QAEXMMII@Z // Retail body remains to be reconstructed.















// STUB: SHH 0x105bfe90 ?RumblePeriodic@TScriptCharacter@scripting@@QAEXIMIIMIMI@Z // Retail body remains to be reconstructed.









































void scripting::TScriptCharacter::SetRumbleDirect(float motor1, float motor2) // FUNCTION: SHH 0x105c0110
{
	if (m_owner)
	{
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->SetRumbleDirect(m_owner->inputId, motor1, motor2);
	}
}

void scripting::TScriptCharacter::EatButtonInput(int buttonToEat) // FUNCTION: SHH 0x105c0150
{
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(m_owner->QueryInputStreamId(), buttonToEat, true);
}


// STUB: SHH 0x105c0190 ?SmoothInput@TScriptCharacter@scripting@@QAEMMMAAMMM@Z // Retail body remains to be reconstructed.

















bool scripting::TScriptCharacter::IsExecutingGoto() // FUNCTION: SHH 0x105c0340
{
	return m_owner->ExecutingGoto(0);
}

bool scripting::TScriptCharacter::IsCinePlaying() // FUNCTION: SHH 0x105c0360
{
	return m_owner->Cine_IsPlaying();
}
bool scripting::TScriptCharacter::Command_MouseMovingLeft() // FUNCTION: SHH 0x105bd3e0
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsMouseMovingLeft();
}
bool scripting::TScriptCharacter::Command_MouseMovingRight() // FUNCTION: SHH 0x105bd400
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsMouseMovingRight();
}
// STUB: SHH 0x105c1270 ??0TRumbleSquare@@QAE@XZ // Retail body remains to be reconstructed.
// STUB: SHH 0x105c12f0 ??0TRumbleTriangle@@QAE@XZ // Retail body remains to be reconstructed.
// STUB: SHH 0x105c1370 ??0TRumbleSawToothUp@@QAE@XZ // Retail body remains to be reconstructed.
// STUB: SHH 0x105c13f0 ??0TRumbleSawToothDown@@QAE@XZ // Retail body remains to be reconstructed.
// STUB: SHH 0x105c1470 ??0TRumbleSine@@QAE@XZ // Retail body remains to be reconstructed.
