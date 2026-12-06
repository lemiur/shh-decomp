#include "CamComAnimatedCamera.h"

// GLOBAL: SHH 0x11a989f0
TCamComAnimatedCameraState TCamComAnimatedCamera::sm_sharedState;

#include "ICameraControl.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "CameraTools.h"
#include "GO.h"
#include "StdAssert.h"






TCamComAnimatedCamera::TCamComAnimatedCamera() : m_bTickThisComponenet(false) // FUNCTION: SHH 0x1046ffd0
{
}

TCamComAnimatedCamera::~TCamComAnimatedCamera() // FUNCTION: SHH 0x10470000
{
}

void TCamComAnimatedCamera::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10470020
{

}

void TCamComAnimatedCamera::Trigger() // FUNCTION: SHH 0x10470030
{
	m_bTickThisComponenet = true;
}

void TCamComAnimatedCamera::UnTrigger() // FUNCTION: SHH 0x10470050
{
	m_bTickThisComponenet = false;
}

// void TCamComAnimatedCamera::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // STUB: SHH 0x10470070 // Needs the retail control flow and member operations.
// {










































































































































































































































// }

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

void TCamComAnimatedCamera::GotoState(eCamComAnimatedCameraState newState) // FUNCTION: SHH 0x10470ab0
{
}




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


// void TCamComAnimatedCamera::GetDebugStrings(TArray<TColorString>& dStrings) // STUB: SHH 0x10470cd0 // Needs the retail control flow and member operations.
// {














































// }

bool TCamComAnimatedCamera::AnimatedCameraPlaying(bool bCallFromCameraManager) // FUNCTION: SHH 0x104712c0
{
	return sm_sharedState.m_cameraPlaying.m_isRunning || sm_sharedState.m_bKeepHackingTillThisWorks;










}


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














// STUB: SHH 0x10471ad0 ??1TInterpTime@@QAE@XZ
// STUB: SHH 0x10471ae0 ?Interpolate@TGO@@SA?AUTVector@@ABU2@0M@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10471b50 ??0TCamComAnimatedCameraState@@QAE@XZ
// FUNCTION: SHH 0x10471cc0 ??0TCameraPlaying@@QAE@XZ
