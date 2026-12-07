#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "CharScriptImplement.h"
#include "CommandManager.h"
#include "GO.h"
#include "AI.h"
#include "../../GScriptCore/ScriptTimer.h"
#include "IRumbleRecorder.h"
#include "PC/StdMathMatrix_pc.hpp"
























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

void scripting::TScriptCharacter::RotateIntendedFacingDir(float radians) // FUNCTION: SHH 0x105bca90
{
	float cosT = MCos(radians);
	float sinT = MSin(radians);
	TVector v = m_owner->m_intendedFacingDir;
	v.Set(v.x * cosT + v.z * sinT, v.y, v.x * -sinT + v.z * cosT);
	m_owner->m_intendedFacingDir = v;
}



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
const TVector& scripting::TScriptCharacter::grCtrlFacingDir_CharRel(float X, float Z) // FUNCTION: SHH 0x105bcf40
{
	static TVector ctrl;

	ctrl.Set(X, 0.0f, Z);
	if (ctrl.Normalize() == 0.0f)
		ctrl.Set(0.0f, 0.0f, 1.0f);

	ctrl = m_scriptData->charMatrix * ctrl;
	return ctrl;
}

const TVector& scripting::TScriptCharacter::grCtrlFacingDir_CamRel(float X, float Z) // FUNCTION: SHH 0x105bd060
{
	static TVector ctrl;

	ctrl.Set(X, 0.0f, Z);
	if (ctrl.Normalize() == 0.0f)
		ctrl.Set(0.0f, 0.0f, 1.0f);

	ctrl = m_scriptData->omniMatrix * ctrl;
	return ctrl;
}

const TVector& scripting::TScriptCharacter::grCtrlFacingDir(float X, float Z) // FUNCTION: SHH 0x105bd180
{
	static TVector ctrl;

	ctrl.Set(X, 0.0f, Z);
	if (ctrl.Normalize() == 0.0f)
		ctrl.Set(0.0f, 0.0f, 1.0f);

	ctrl = m_scriptData->omniMatrix * ctrl;
	return ctrl;
}

const TVector& scripting::TScriptCharacter::grCtrlFacingDir2(float X, float Y, float Z) // FUNCTION: SHH 0x105bd2a0
{
	static TVector ctrl;

	ctrl.Set(X, Y, Z);
	if (ctrl.Normalize() == 0.0f)
		ctrl.Set(0.0f, 0.0f, 1.0f);

	ctrl = m_scriptData->omniMatrix * ctrl;
	return ctrl;
}


void scripting::TScriptCharacter::Command_FlushStream() // FUNCTION: SHH 0x105bd3b0
{
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream(m_owner->inputId, true);
}



float scripting::TScriptCharacter::grCtrlAngle(float x, float z) // FUNCTION: SHH 0x105bd420
{
	TVector vCtrl(x, 0.0f, z);
	TVector vZ(0.0f, 0.0f, 1.0f);
	float rAngle;

	if (vCtrl.Normalize() == 0.0f)
		vCtrl.Set(0.0f, 0.0f, 1.0f);

	rAngle = MACos(vCtrl ^ vZ);
	if (rAngle != 0.0f)
	{
		TVector vCross = vCtrl % TVector(0.0f, 1.0f, 0.0f);
		if ((vZ ^ vCross) < 0.0f)
			rAngle = -rAngle;
	}

	return rAngle * 57.29578f;
}

















float scripting::TScriptCharacter::AngleBetween2d(const TVector& A, const TVector& B) // STUB: SHH 0x105bd570 // Open: every instruction agrees; retail frame is 40 bytes larger: TVector::ValidNumbers and MValidFloat are declined inline candidates in retail (out-of-line ValidNumbers reserves 3 x 0x14 for MValidFloat); StdMathTrig.h only declares MValidFloat.
{

	ASSERTMSG((A).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", A.x, A.y, A.z, __LINE__, __FILE__));
	ASSERTMSG((B).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", B.x, B.y, B.z, __LINE__, __FILE__));
	float diff = MATan(A.x, A.z) - MATan(B.x, B.z);
	if (diff > 3.1415927f)
		diff -= 6.2831855f;
	else if (diff < -3.1415927f)
		diff += 6.2831855f;
	return diff * 57.29578f;
}

float scripting::TScriptCharacter::grFacingAngle(const TVector& facing) // FUNCTION: SHH 0x105bd830
{
	if (facing.IsZero())
		return 0.0f;

	TVector intended = m_scriptData->charMatrix.rz;
	TVector UnitFacing = facing.Normal();
	intended.Normalize();
	float dot = intended ^ UnitFacing;
	float angle = MACos(dot);
	float sign = intended.x * UnitFacing.z - intended.z * UnitFacing.x;
	if (angle != 0.0f && sign < 0.0f)
		angle = -angle;

	return angle * 57.29578f;
}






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
float scripting::TScriptCharacter::grCharToCtrl_Angle(float x, float z) // STUB: SHH 0x105be0e0 // Open: retail copies the cross product from its return temporary at a fixed frame address; the assignment here copies through eax.
{







	float angle = 0.0f;

	TVector axis(0.0f, 0.0f, 1.0f);

	TVector ctrl;

	L_CharToCtrl(axis, ctrl);
	if (x != 0.0f || z != 0.0f)
	{
		TVector facing(x, 0.0f, z);
		facing.Normalize();
		TVector cross;
		float dot = facing ^ ctrl;
		angle = MACos(dot);
		cross = facing % ctrl;
		if (cross.y > 0.0f)
			angle = -angle;
		angle *= 57.29578f;
	}
	return angle;
}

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


















void scripting::TScriptCharacter::CalculateInput(int backticks) // FUNCTION: SHH 0x105be2e0
{
	ICharacter* pCharacter = m_owner;
	TAI* pAI = pCharacter->GetAI();
	if (!pCharacter->IsAIControlled())
	{
		pAI = NULL;
	}

	TCharScriptData* pScriptData = pCharacter->pScriptData;
	TCharState* pCharState = pCharacter->pState;




	ReplicatedControls last = replicatedControls;



	replicatedControls.uc = false;
	replicatedControls.dc = false;
	replicatedControls.rc = false;
	replicatedControls.lc = false;


	replicatedControls.ctrlX = 0.0f;
	replicatedControls.ctrlZ = 0.0f;
	replicatedControls.ctrlSpeed = 0.0f;
	replicatedControls.ctrlAngle = 0.0f;

	replicatedControls.ctrlCameraX = 0.0f;
	replicatedControls.ctrlCameraY = 0.0f;
	replicatedControls.ctrlCameraSpeed = 0.0f;
	replicatedControls.ctrlCameraAngle = 0.0f;

	if ((!pCharacter->GetAI() || !pCharacter->GetAI()->ExecutingGoto(NULL)) && pScriptData->lCommandLockCount)
	{
		return;
	}


	if (pAI)
	{




















		replicatedControls.ctrlX = pAI->ControlX();
		replicatedControls.ctrlZ = pAI->ControlZ();

		replicatedControls.ctrlCameraX = pAI->RightStickX();
		replicatedControls.ctrlCameraY = pAI->RightStickZ();

		replicatedControls.uc = pAI->IsButton(0);
		replicatedControls.dc = pAI->IsButton(1);
		replicatedControls.rc = pAI->IsButton(3);
		replicatedControls.lc = pAI->IsButton(2);
	}


	else
	{













		TCommandManager* pComMan = static_cast<TCommandManager*>(TCommandManager::GetSingleton());
		unsigned char InputStream = pCharacter->inputId;

		const TCommandState& ComUp = pComMan->GetCommandState(InputStream, 0, true, backticks); // commands 0-3, 0x13, 0x14 and 0xb: the ids are not named in the evidence
		const TCommandState& ComDown = pComMan->GetCommandState(InputStream, 1, true, backticks);
		const TCommandState& ComRight = pComMan->GetCommandState(InputStream, 3, true, backticks);
		const TCommandState& ComLeft = pComMan->GetCommandState(InputStream, 2, true, backticks);
		const TCommandState& CameraX = pComMan->GetCommandState(InputStream, 0x13, true, backticks);
		const TCommandState& CameraY = pComMan->GetCommandState(InputStream, 0x14, true, backticks);
		const TCommandState& ComWalk = pComMan->GetCommandState(InputStream, 0xb, true, backticks);
		replicatedControls.ctrlCameraX = CameraX.m_Info.m_value;
		replicatedControls.ctrlCameraY = CameraY.m_Info.m_value;

		replicatedControls.uc = ComUp.m_Info.m_on != 0;
		replicatedControls.dc = ComDown.m_Info.m_on != 0;
		replicatedControls.rc = ComRight.m_Info.m_on != 0;
		replicatedControls.lc = ComLeft.m_Info.m_on != 0;

		if (replicatedControls.uc)
		{
			replicatedControls.ctrlZ += ComUp.m_Info.m_value;
		}
		else if (replicatedControls.dc)
		{

			if (ComLeft.m_Info.m_value > 0.0f)
			{
				replicatedControls.ctrlZ += -ComDown.m_Info.m_value;
			}
			else
			{
				replicatedControls.ctrlZ += ComDown.m_Info.m_value;
			}
		}

		if (replicatedControls.rc)
		{
			replicatedControls.ctrlX += ComRight.m_Info.m_value;
		}
		else if (replicatedControls.lc)
		{

			if (ComLeft.m_Info.m_value > 0.0f)
			{
				replicatedControls.ctrlX += -ComLeft.m_Info.m_value;
			}
			else
			{
				replicatedControls.ctrlX += ComLeft.m_Info.m_value;
			}
		}

		if (ComWalk.m_Info.m_on)
		{
			replicatedControls.ctrlX *= 0.5f;
			replicatedControls.ctrlZ *= 0.5f;
		}
	}



	if (MAbs(replicatedControls.ctrlX) > 0.000001f || MAbs(replicatedControls.ctrlZ) > 0.000001f)
	{
		replicatedControls.ctrlSpeed = MathMin(1.0f, MSqrt(replicatedControls.ctrlX * replicatedControls.ctrlX + replicatedControls.ctrlZ * replicatedControls.ctrlZ));

		TVector Facing;
		if (pScriptData->m_bUsingCharacterRelativeControls)
		{
			Matrix3Transform(&Facing, &pScriptData->inverse_charMatrix, &pScriptData->charMatrix.rz);
		}
		else
		{
			Matrix3Transform(&Facing, &pScriptData->inverse_omniMatrix, &pScriptData->charMatrix.rz);
		}


		Facing.y = 0.0f;
		Facing.Normalize();

		TVector InputVector(replicatedControls.ctrlX, 0.0f, replicatedControls.ctrlZ);
		InputVector *= 1.0f / replicatedControls.ctrlSpeed;
		float dot = InputVector ^ Facing;
		replicatedControls.ctrlAngle = MACos(dot);
		if (!MValidFloat(replicatedControls.ctrlAngle))
		{
			replicatedControls.ctrlAngle = 0.0f;
		}
		TVector Normal = InputVector % Facing;

		if (Normal.y > 0.0f)
			replicatedControls.ctrlAngle = -replicatedControls.ctrlAngle;

		replicatedControls.ctrlAngle *= 57.29578f;
	}

	replicatedControls.ctrlAveSpeed = replicatedControls.ctrlAveSpeed * 0.75f + replicatedControls.ctrlSpeed * 0.25f;

	if (replicatedControls.ctrlAveSpeed < 0.01f)
		replicatedControls.ctrlAveSpeed = 0.0f;
	dpad = replicatedControls.uc || replicatedControls.dc || replicatedControls.rc || replicatedControls.lc;


	if ((!pAI && MAbs(replicatedControls.ctrlCameraX) > 0.0f) || MAbs(replicatedControls.ctrlCameraY) > 0.0f)
	{
		replicatedControls.ctrlCameraSpeed = MathMin(1.0f, MSqrt(replicatedControls.ctrlCameraX * replicatedControls.ctrlCameraX + replicatedControls.ctrlCameraY * replicatedControls.ctrlCameraY));

		TVector CamFacing;
		if (pScriptData->m_bUsingCharacterRelativeControls)
		{
			Matrix3Transform(&CamFacing, &pScriptData->inverse_charMatrix, &pScriptData->charMatrix.rz);
		}
		else
		{
			Matrix3Transform(&CamFacing, &pScriptData->inverse_omniMatrix, &pScriptData->charMatrix.rz);
		}

		TVector CamInputVector(replicatedControls.ctrlCameraX, 0.0f, replicatedControls.ctrlCameraY);
		CamInputVector *= 1.0f / replicatedControls.ctrlCameraSpeed;





		if (!pScriptData->m_bUsingCharacterRelativeControls && MAbs(CamFacing.y) > 0.01f)
		{
			CamFacing.y = 0.0f;
			CamFacing.Normalize();
		}
		float camDot = CamInputVector ^ CamFacing;
		replicatedControls.ctrlCameraAngle = MACos(camDot);
		TVector CamNormal = CamInputVector % CamFacing;

		if (CamNormal.y > 0.0f)
			replicatedControls.ctrlCameraAngle = -replicatedControls.ctrlCameraAngle;

		replicatedControls.ctrlCameraAngle *= 57.29578f;
	}
}


float scripting::TScriptCharacter::grCtrl_X(int backtick) // FUNCTION: SHH 0x105bf210
{




	if (m_owner->IsAIControlled())
	{
		TVector omniControl(m_owner->GetAI()->ControlX(), 0.0f, m_owner->GetAI()->ControlZ());

		TVector v;
		Matrix3Transform(&v, &m_owner->pScriptData->inverse_omniMatrix, &omniControl);


		return v.x;
	}
	float rValue = 0.0f;
	const TCommandState& cs1 = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(m_owner->inputId, 3, true, backtick); // command 3: the id is not named in the evidence
	if (cs1.m_Info.m_on)
		rValue += cs1.m_Info.m_value;

	const TCommandState& cs2 = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(m_owner->inputId, 2, true, backtick); // command 2: the id is not named in the evidence


	if (cs2.m_Info.m_on)
		if (cs2.m_Info.m_value > 0.0f)
			rValue -= cs2.m_Info.m_value;
		else
			rValue += cs2.m_Info.m_value;

	const TCommandState& cs3 = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(m_owner->inputId, 0x46, true, backtick); // command 0x46: the id is not named in the evidence
	if (cs3.m_Info.m_on)
		rValue = rValue < 0.0f ? -0.5f : (rValue > 0.0f ? 0.5f : 0.0f);












	return rValue;
}

float scripting::TScriptCharacter::grCtrl_Z(int backtick) // FUNCTION: SHH 0x105bf460
{


	if (m_owner->IsAIControlled())
	{
		TVector omniControl(m_owner->GetAI()->ControlX(), 0.0f, m_owner->GetAI()->ControlZ());

		TVector v;
		Matrix3Transform(&v, &m_owner->pScriptData->inverse_omniMatrix, &omniControl);


		return v.z;
	}
	float rValue = 0.0f;
	const TCommandState& cs1 = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(m_owner->inputId, 0, true, backtick); // command 0: the id is not named in the evidence
	if (cs1.m_Info.m_on)
		rValue += cs1.m_Info.m_value;

	const TCommandState& cs2 = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(m_owner->inputId, 1, true, backtick); // command 1: the id is not named in the evidence

	if (cs2.m_Info.m_on)
		if (cs2.m_Info.m_value > 0.0f)
			rValue -= cs2.m_Info.m_value;
		else
			rValue += cs2.m_Info.m_value;

	const TCommandState& cs3 = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(m_owner->inputId, 0x46, true, backtick); // command 0x46: the id is not named in the evidence
	if (cs3.m_Info.m_on)
		rValue = rValue < 0.0f ? -0.5f : (rValue > 0.0f ? 0.5f : 0.0f);











	return rValue;
}



float scripting::TScriptCharacter::grCtrl_CameraX(int backtick) // FUNCTION: SHH 0x105bf6b0
{


	ICharacter* pCharacter = m_owner;

	if (pCharacter->IsAIControlled())
		return 0.0f;

	TCommandManager* pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	unsigned char InputStream = pCharacter->inputId;

	const TCommandState& CommandCamera = pCommandManager->GetCommandState(InputStream, 0x13, true, backtick); // command 0x13: the id is not named in the evidence

	return CommandCamera.m_Info.m_value;
}


float scripting::TScriptCharacter::grCtrl_CameraZ(int backtick) // FUNCTION: SHH 0x105bf710
{


	ICharacter* pCharacter = m_owner;

	if (pCharacter->IsAIControlled())
		return 0.0f;

	TCommandManager* pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	unsigned char InputStream = pCharacter->inputId;

	const TCommandState& CommandCamera = pCommandManager->GetCommandState(InputStream, 0x14, true, backtick); // command 0x14: the id is not named in the evidence

	return CommandCamera.m_Info.m_value;
}
























float scripting::TScriptCharacter::grCtrl_Speed(int backtick) // FUNCTION: SHH 0x105bf770
{




	float rX = grCtrl_X(backtick);
	float rZ = grCtrl_Z(backtick);

	ASSERTMSG(MValidFloat(rX), TErrorString("Ctrl speed compute x: %.2f", rX));
	ASSERTMSG(MValidFloat(rZ), TErrorString("Ctrl speed compute z: %.2f", rZ));

	return MathMin(1.0f, sqrtf(rX * rX + rZ * rZ));




}

float scripting::TScriptCharacter::grCtrl_CameraSpeed(int backtick) // FUNCTION: SHH 0x105bf930
{

	float rLength = 0.0f;
	float rX = 0.0f;
	float rZ = 0.0f;



	const TCommandState& CommandCamX = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(m_owner->inputId, 0x13, true, backtick);
	const TCommandState& CommandCamZ = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(m_owner->inputId, 0x14, true, backtick);
	rX = CommandCamX.m_Info.m_value;
	rZ = CommandCamZ.m_Info.m_value;


	ASSERTMSG(MValidFloat(rX), TErrorString("Ctrl speed compute x: %.2f", rX));
	ASSERTMSG(MValidFloat(rZ), TErrorString("Ctrl speed compute z: %.2f", rZ));
	return MathMin(1.0f, sqrtf(rX * rX + rZ * rZ));

}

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

void scripting::TScriptCharacter::RumbleConstant(float rMagnitude, unsigned int ulDuration, float rAttackLevel, unsigned int ulAttackTime, float rFadeLevel, unsigned int ulFadeTime) // FUNCTION: SHH 0x105bfc30
{
	// Create a constant force effect.

	TRumbleConstant* lpConstant = new TRumbleConstant;
	ASSERT(lpConstant);

	lpConstant->m_rMagnitude = rMagnitude;
	lpConstant->m_ulDuration = ulDuration;
	lpConstant->m_rAttackLevel = rAttackLevel;
	lpConstant->m_ulAttackTime = ulAttackTime;
	lpConstant->m_rFadeLevel = rFadeLevel;
	lpConstant->m_ulFadeTime = ulFadeTime;

	// Hand it to the command manager.
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->PlayRumble(m_owner->inputId, lpConstant);
}

void scripting::TScriptCharacter::RumbleRamp(float rStart, float rEnd, unsigned int ulDuration, unsigned int ulSamplePeriod) // FUNCTION: SHH 0x105bfd50
{
	// Create a ramp force effect.

	TRumbleRamp* lpRamp = new TRumbleRamp;
	ASSERT(lpRamp);

	lpRamp->m_rStart = rStart;
	lpRamp->m_rEnd = rEnd;
	lpRamp->m_ulDuration = ulDuration;
	lpRamp->m_ulSamplePeriod = ulSamplePeriod;


	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->PlayRumble(m_owner->inputId, lpRamp);
}

void scripting::TScriptCharacter::RumblePeriodic(unsigned int ulType, float rMagnitude, unsigned int ulDuration, unsigned int ulPeriod, float rAttackLevel, unsigned int ulAttackTime, float rFadeLevel, unsigned int ulFadeTime) // FUNCTION: SHH 0x105bfe90
{
	TRumblePeriodic* lpPeriodic;

	// Create the periodic effect of the requested wave shape.

	switch (ulType)
	{
	case 0:
		lpPeriodic = new TRumbleSquare;
		break;
	case 1:
		lpPeriodic = new TRumbleTriangle;
		break;
	case 2:
		lpPeriodic = new TRumbleSawToothUp;
		break;
	case 3:
		lpPeriodic = new TRumbleSawToothDown;
		break;
	case 4:
		lpPeriodic = new TRumbleSine;
		break;
	default:
		return;
	}

	ASSERT(lpPeriodic);

	lpPeriodic->m_rMagnitude = rMagnitude;
	lpPeriodic->m_ulDuration = ulDuration;
	lpPeriodic->m_ulPeriod = ulPeriod;
	lpPeriodic->m_rAttackLevel = rAttackLevel;
	lpPeriodic->m_ulAttackTime = ulAttackTime;
	lpPeriodic->m_rFadeLevel = rFadeLevel;
	lpPeriodic->m_ulFadeTime = ulFadeTime;


	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->PlayRumble(m_owner->inputId, lpPeriodic);
}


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


float scripting::TScriptCharacter::SmoothInput(float input, float desiredInput, float& velocity, float smoothing, float maxSpeed) // FUNCTION: SHH 0x105c0190
{
	float omega = 2.0f / smoothing;
	float elapsed = ScriptTimer::GetElapsed();
	float x = omega * elapsed;
	float exponent = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);
	float change = input - desiredInput;
	float maxChange = maxSpeed * smoothing;

	change = MathMin(MathMax(-maxChange, change), maxChange);

	float temp = (velocity + omega * change) * elapsed;

	velocity = (velocity - omega * temp) * exponent;

	return desiredInput + (change + temp) * exponent;
}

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
// FUNCTION: SHH 0x105c1270 ??0TRumbleSquare@@QAE@XZ // Retail body remains to be reconstructed.
// FUNCTION: SHH 0x105c12f0 ??0TRumbleTriangle@@QAE@XZ // Retail body remains to be reconstructed.
// FUNCTION: SHH 0x105c1370 ??0TRumbleSawToothUp@@QAE@XZ // Retail body remains to be reconstructed.
// FUNCTION: SHH 0x105c13f0 ??0TRumbleSawToothDown@@QAE@XZ // Retail body remains to be reconstructed.
// FUNCTION: SHH 0x105c1470 ??0TRumbleSine@@QAE@XZ // Retail body remains to be reconstructed.
