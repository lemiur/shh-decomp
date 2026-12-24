#include "RenderAPI.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "CamComAnimatedCamera.h"
#include "VariableOperationNames.h"
// GLOBAL: SHH 0x11a989f0
TCamComAnimatedCameraState TCamComAnimatedCamera::sm_sharedState;
#include "ICameraControl.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "CameraTools.h"
#include "GO.h"
#include "StdAssert.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "ScriptCharacter.h"
#include "StdTimer.h"
TCamComAnimatedCamera::TCamComAnimatedCamera() : m_bTickThisComponenet(false) // FUNCTION: SHH 0x1046ffd0
{
}
// Nothing to release beyond the members. The playing animation is shared and carries on.
TCamComAnimatedCamera::~TCamComAnimatedCamera() // FUNCTION: SHH 0x10470000
{
}
// Has no settings to read.
void TCamComAnimatedCamera::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10470020
{

}
// Marks the component as active. Nothing reads this flag.
void TCamComAnimatedCamera::Trigger() // FUNCTION: SHH 0x10470030
{
	m_bTickThisComponenet = true;
}
// Marks the component as inactive. Nothing reads this flag.
void TCamComAnimatedCamera::UnTrigger() // FUNCTION: SHH 0x10470050
{
	m_bTickThisComponenet = false;
}
// Computes the running animated camera's view, tweened in but never out. Of modified, only m_fov changes.
void TCamComAnimatedCamera::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10470070
{

	if (!sm_sharedState.m_cameraPlaying.m_isRunning)
	{


		sm_sharedState.m_bTweenFromAnimCam = false;
		return;
	}




	TTimerManager::PushTimer(__FILE__, __LINE__, "CAMCOM_ANIMATEDCAMERA_MODIFYCAMERADATA");


	ICharacter* pChar = sm_sharedState.m_cameraPlaying.GetCharacterYouAreRelativeTo();


	float elapsed = TGO::Time_GetModifiedElapsed();



	TCameraPlaying& cam = sm_sharedState.m_cameraPlaying;

	if (pChar)
	{
		sm_sharedState.m_previousTime = sm_sharedState.m_animElapsed;
		scripting::TScriptCharacter* pScript = pChar->m_script; sm_sharedState.m_animElapsed = pScript->GetSeqPtrAtSlot(0)->GetRemappedAnimationTime(pScript->GetSequenceTime(0));
		sm_sharedState.m_animElapsed = MClamp(sm_sharedState.m_animElapsed, 0.0f, cam.m_totalDuration);
	}






















	sm_sharedState.m_lastPos = modified.m_pos;
	sm_sharedState.m_lastFoc = modified.m_foc;
	float animCamFOV = sm_sharedState.m_lastFOV;

	sm_sharedState.m_animTotal = cam.m_animEndAt - cam.m_animStartAt;
	sm_sharedState.m_animToDurRatio = sm_sharedState.m_animTotal / cam.m_totalDuration;


	TInterpTime interpolator;
	interpolator.Set(cam.m_interpType, 1.0f);




	sm_sharedState.m_animTime = sm_sharedState.m_animUnit * (cam.m_animEndAt - cam.m_animStartAt);
	if (sm_sharedState.m_animUnit < 0.0f) sm_sharedState.m_animUnit = 0.0f;
	if (sm_sharedState.m_animUnit > 1.0f) sm_sharedState.m_animUnit = 1.0f;


	TMatrix4 animCamMat;
	DoGetCameraModMatrix(0.0f, animCamMat, animCamFOV, sm_sharedState.m_animElapsed, pChar, cam.m_camAnim, cam.m_path, sm_sharedState.m_animElapsed);

	float fovDiff = animCamFOV - sm_sharedState.m_lastFOV;
	sm_sharedState.m_tweenUnit = 0.0f;
	if (!sm_sharedState.m_bLooping)
	{
		if (cam.m_elapsedTime >= cam.m_tweenOutStartAt && cam.m_tweenInEndAt < cam.m_tweenInStartAt)
		{
			sm_sharedState.m_tweenUnit = (cam.m_elapsedTime - cam.m_tweenOutStartAt) / (cam.m_tweenOutEndAt - cam.m_tweenOutStartAt);
			if (sm_sharedState.m_tweenUnit < 0.0f) sm_sharedState.m_tweenUnit = 1.0f;
			if (sm_sharedState.m_tweenUnit > 1.0f) sm_sharedState.m_tweenUnit = 0.0f;
			sm_sharedState.m_tweenUnit = interpolator.Get(1.0f - sm_sharedState.m_tweenUnit);
		}
		else
		{
			sm_sharedState.m_tweenUnit = interpolator.Get((cam.m_tweenInEndAt != 0.0f) ? ((cam.m_elapsedTime - cam.m_tweenInStartAt) / cam.m_tweenInEndAt) : 1.0f);
			if (sm_sharedState.m_tweenUnit < 0.0f) sm_sharedState.m_tweenUnit = 0.0f;
			if (sm_sharedState.m_tweenUnit > 1.0f) sm_sharedState.m_tweenUnit = 1.0f;
		}
	}
	else if (sm_sharedState.m_bLooping && sm_sharedState.m_bFirstTime)
	{
		sm_sharedState.m_tweenUnit = interpolator.Get((cam.m_tweenInEndAt != 0.0f) ? ((cam.m_elapsedTime - cam.m_tweenInStartAt) / cam.m_tweenInEndAt) : 1.0f);
		if (sm_sharedState.m_tweenUnit < 0.0f) sm_sharedState.m_tweenUnit = 0.0f;
		if (sm_sharedState.m_tweenUnit > 1.0f) sm_sharedState.m_tweenUnit = 1.0f;
	}
	else
	{
		sm_sharedState.m_tweenUnit = 1.0f;
	}


	TMatrix4 fromMat;
	if (sm_sharedState.m_bTweenFromAnimCam)
		fromMat = sm_sharedState.m_tweenFromAnimCamMat;
	else
		fromMat = ConstructLookatMatrix(sm_sharedState.m_lastPos, sm_sharedState.m_lastFoc, TGO::GetCamera()->Mtx_GetWorld(), false);

	modified.m_fov = sm_sharedState.m_lastFOV + fovDiff * sm_sharedState.m_tweenUnit;
	sm_sharedState.m_lastFOV = modified.m_fov;






	if (true)
	{
		TCameraUtility::InterpolateCameraMatrix(sm_sharedState.m_tweenUnit, fromMat, animCamMat);
		sm_sharedState.m_animatedCameraMatrix = animCamMat;
	}
	else
	{
		TVector newPos = TGO::Interpolate(sm_sharedState.m_lastPos, animCamMat.rl, sm_sharedState.m_tweenUnit);
		TVector newFoc = TGO::Interpolate(sm_sharedState.m_lastFoc, animCamMat.rl + animCamMat.rz, sm_sharedState.m_tweenUnit);
		modified.m_pos = newPos;
		modified.m_foc = newFoc;
	}














	if (sm_sharedState.m_previousTime > sm_sharedState.m_animElapsed)
		sm_sharedState.m_bFirstTime = false;
	sm_sharedState.m_cameraPlaying.m_elapsedTime += elapsed;






















































































	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Starts an animated camera. It tweens on from the animated camera that is running, if there is one.
void TCamComAnimatedCamera::Play(const TCameraPlaying& newCam) // FUNCTION: SHH 0x10470950
{




	sm_sharedState.m_bLooping = false;
	sm_sharedState.m_bFirstTime = true;
	if (AnimatedCameraPlaying(false))
	{
		sm_sharedState.m_tweenFromAnimCamMat = sm_sharedState.m_animatedCameraMatrix;
		sm_sharedState.m_bTweenFromAnimCam = true;
	} else {
		sm_sharedState.m_bTweenFromAnimCam = false;
		ICameraControlManager* pCamManager = TGO::Interface_MasterCamera();
		ASSERT(pCamManager);
		sm_sharedState.m_lastFOV = pCamManager->GetFOV();
	}
	sm_sharedState.m_cameraPlaying = newCam;
	sm_sharedState.m_cameraPlaying.m_isRunning = true;
	sm_sharedState.m_animElapsed = 0.0f;
	GotoState(STATE_TWEENIN);
}
// Ends the animated camera at once. With bTweenOut it goes on running: the tween-out set up here never starts.
void TCamComAnimatedCamera::Stop(bool bTweenOut) // FUNCTION: SHH 0x10470a20
{
	sm_sharedState.m_bLooping = false;
	sm_sharedState.m_bFirstTime = true;
	if (bTweenOut)
	{
		float tweenOutDuration = sm_sharedState.m_cameraPlaying.m_tweenOutEndAt -
			sm_sharedState.m_cameraPlaying.m_tweenOutStartAt;
		sm_sharedState.m_cameraPlaying.m_tweenOutStartAt = sm_sharedState.m_cameraPlaying.m_elapsedTime;
		sm_sharedState.m_cameraPlaying.m_tweenOutEndAt = sm_sharedState.m_cameraPlaying.m_elapsedTime + tweenOutDuration;
	}
	else
	{
		sm_sharedState.m_cameraPlaying.m_isRunning = false;
		sm_sharedState.m_tweenFromAnimCamMat = sm_sharedState.m_animatedCameraMatrix;
	}
}
// Does nothing. The state only appears in the debug text and always stays "IDLE".
void TCamComAnimatedCamera::GotoState(eCamComAnimatedCameraState newState) // FUNCTION: SHH 0x10470ab0
{
}

// Computes the world transform and the field of view of a camera animation, placed relative to a character and
// scaled with it. p_time receives the time that was used: timeOverride or, if that is -1, the time of the
// character's current animation.
void TCamComAnimatedCamera::DoGetCameraModMatrix(float elapsed, TMatrix4& newMat, float& fov, float& p_time, ICharacter* pCharacter, int p_camAnim, int forcePath, float timeOverride) // FUNCTION: SHH 0x10470ac0
{
	if (timeOverride != -1.0)
	{
		p_time = timeOverride;
	}
	else
	{
		float animTime = 0.0f;
		pCharacter->pState->GetSequenceTime(animTime);
		p_time = animTime;
	}

	TMatrix4 m(pCharacter->Mtx_GetWorld());
	m.rl += pCharacter->Render_GetOffset();

	IAnimCamManager* pAnimCam = static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton());
	bool succeeded = pAnimCam->GetTimeData(p_camAnim, p_time, newMat, fov, forcePath);

	ASSERT(succeeded);
	ASSERT(pCharacter);

	float scale = pCharacter->Render_GetScale();
	newMat.rl *= scale;

	TMatrix4 m1(m);
	TMatrix4 m2(newMat);
	Matrix4Mul(&newMat, &m2, &m1);

	TVector focus = newMat.rl - newMat.rz * 100.0f;
	newMat = ConstructLookatMatrix(newMat.rl, focus, newMat, true);







}

// Adds the component's state to the debug text and draws the path of the running animation in green.
void TCamComAnimatedCamera::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10470cd0
{
	dStrings.Add(TColorString(g_colorCyan, "    << ANIMATED CAMERA >>"));

	const char* pState = "";
	switch (sm_sharedState.m_state)
	{
	case STATE_IDLE: pState = "IDLE"; break;
	case STATE_PLAYING: pState = "PLAYING"; break;
	case STATE_TWEENIN: pState = "TWEEN IN"; break;
	case STATE_TWEENOUT: pState = "TWEEN OUT"; break;
	}
	dStrings.Add(TColorString(g_colorWhite, TString("      current state: %s", pState)));
	dStrings.Add(TColorString(g_colorWhite, TString("      (hit Ctrl+G for more info)")));

	if (sm_sharedState.m_cameraPlaying.m_isRunning)
	{
		TRnd3DPrim::Sphere(sm_sharedState.m_animatedCameraMatrix.rl, 0.3f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 6, 3, false, false, -1);

		float dummy_time = 0.0f;





		float dt = 0.03f;
		TCameraPlaying& cam = sm_sharedState.m_cameraPlaying;
		IAnimCamManager* pAnimCam = static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton());
		float duration = pAnimCam->GetDuration(cam.m_camAnim);
		TMatrix4 PrevAnimCamMat;
		TMatrix4 animCamMat;
		float Fov;
		for (float t = 0.0f; t < duration; t += dt)
		{
			DoGetCameraModMatrix(0.0f, animCamMat, Fov, dummy_time, sm_sharedState.m_cameraPlaying.GetCharacterYouAreRelativeTo(), cam.m_camAnim, cam.m_path, t);
			TRnd3DPrim::Sphere(animCamMat.rl, 0.2f, TRGBA(1.0f, 0.5f, 1.0f, 0.5f), 6, 3, false, false, -1);

			if (t != 0.0f)
				TRnd3DPrim::Line(PrevAnimCamMat.rl, animCamMat.rl, 0.1f, TRGBA(1.0f, 0.3f, 0.8f, 0.3f), false, -1);

			PrevAnimCamMat = animCamMat;
		}



	}


}
// Returns true while an animated camera runs or the navigation camera still takes over from one.
bool TCamComAnimatedCamera::AnimatedCameraPlaying(bool bCallFromCameraManager) // FUNCTION: SHH 0x104712c0
{
	return sm_sharedState.m_cameraPlaying.m_isRunning || sm_sharedState.m_bKeepHackingTillThisWorks;










}

// Ends the animated camera when the character it belongs to starts another animation in slot 0.
void TCamComAnimatedCamera::AnimatedCamera_ExecuteTransition(int slot, ICharacter* pCharacter) // FUNCTION: SHH 0x10471300
{
	if (slot == 0 && sm_sharedState.m_cameraPlaying.m_isRunning && pCharacter == sm_sharedState.m_cameraPlaying.GetCharacterYouAreRelativeTo())
	{




		sm_sharedState.m_cameraPlaying.m_isRunning = false;
		sm_sharedState.m_bTweenFromAnimCam = true;
		sm_sharedState.m_tweenFromAnimCamMat = sm_sharedState.m_animatedCameraMatrix;









	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10471a90 ??_ETCamComAnimatedCamera@@UAEPAXI@Z














// FUNCTION: SHH 0x10471ad0 ??1TInterpTime@@QAE@XZ
// FUNCTION: SHH 0x10471ae0 ?Interpolate@TGO@@SA?AUTVector@@ABU2@0M@Z
// FUNCTION: SHH 0x10471b50 ??0TCamComAnimatedCameraState@@QAE@XZ
// FUNCTION: SHH 0x10471cc0 ??0TCameraPlaying@@QAE@XZ
