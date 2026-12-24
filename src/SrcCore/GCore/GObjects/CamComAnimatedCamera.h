#ifndef CAMCOMANIMATEDCAMERA_H
#define CAMCOMANIMATEDCAMERA_H
#include "CameraPriorityNames.h"
#include "CameraControlComponents.h"
#include "ICameraAnim.h"
struct ICharacter;
struct TCameraPlaying;
struct TCamComAnimatedCameraState;
#include "CameraDebugModes.h"







































enum eCamComAnimatedCameraState
{
	STATE_IDLE = 0,
	STATE_TWEENIN = 1,
	STATE_PLAYING = 2,
	STATE_TWEENOUT = 3,
};






// Camera component that moves the view along a camera animation, relative to a character.
struct TCamComAnimatedCamera : public TCameraControlComponentBase, public TControllerItemInterface<TCamComAnimatedCamera>
{
	TCamComAnimatedCamera();
	virtual ~TCamComAnimatedCamera();

	RTTI_DECLARE(TCamComAnimatedCamera, TCameraControlComponentBase) // FUNCTION: SHH 0x10471890 // FUNCTION: SHH 0x104718c0 // FUNCTION: SHH 0x104719e0 // FUNCTION: SHH 0x10471a10
	CAMERA_COMPONENT_XML_DECLARE("ComponentAnimatedCamera") // FUNCTION: SHH 0x10471a30

	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime);
	virtual void GetDebugStrings(TArray<TColorString>& dStrings);
	virtual int GetComponentId() const { return 0x10; } // FUNCTION: SHH 0x10471a50
	virtual void Trigger();
	virtual void UnTrigger();

	static void DoGetCameraModMatrix(float elapsed, TMatrix4& newMat, float& fov, float& p_time, ICharacter* pCharacter, int p_camAnim, int forcePath, float timeOverride);
	void GotoState(eCamComAnimatedCameraState newState);
	eCamComAnimatedCameraState GetState() const;

	void Play(const TCameraPlaying& newCam);
	void Stop(bool bTweenOut);

	static TCameraPlaying StaticGetCurrentCameraPlaying();






	TCameraPlaying GetCurrentCameraPlaying() const;
	const TCamComAnimatedCameraState& GetSharedState() const { return sm_sharedState; }
	static const TCamComAnimatedCameraState& StaticGetSharedState();
	bool IsPlaying() const;
	// Marks the component as active or inactive when a blend between two cameras ends. Nothing reads the flag.
	virtual void BlendFinal(bool BlendingIn) { m_bTickThisComponenet = BlendingIn; } // FUNCTION: SHH 0x10471a70

	bool m_bTickThisComponenet;

	static bool AnimatedCameraPlaying(bool bCallFromCameraManager);
	static void AnimatedCamera_ExecuteTransition(int slot, ICharacter* pCharacter);

protected: friend struct TCamComNavigationSHV;
	static TCamComAnimatedCameraState sm_sharedState;

public:
	static const TMatrix4& GetAnimatedCameraMatrix();


	static void SetLooping(bool bLooping);
};
// The animated camera that is running and its progress. All cameras share a single one of these.
struct TCamComAnimatedCameraState
{
	TCamComAnimatedCameraState()
		: m_state(STATE_IDLE), m_lastPos(0.0f, 0.0f, 0.0f), m_lastFoc(0.0f, 0.0f, 0.0f),
		  m_lastFOV(60.0f), m_animTotal(0.0f), m_animToDurRatio(0.0f), m_animElapsed(0.0f),
		  m_animUnit(0.0f), m_animTime(0.0f), m_bLooping(false), m_bFirstTime(true),
		  m_bDoExtraFrame(false), m_previousTime(0.0f), m_bKeepHackingTillThisWorks(false)
	{
	}

	TCameraPlaying m_cameraPlaying;
	eCamComAnimatedCameraState m_state;
	TVector m_lastPos;
	TVector m_lastFoc;
	float m_lastFOV;
	float m_animTotal;
	float m_animToDurRatio;
	float m_animElapsed;
	float m_animUnit;
	float m_tweenUnit;
	float m_animTime;
	bool m_bLooping;
	bool m_bFirstTime;
	TMatrix4 m_animatedCameraMatrix;
	bool m_bTweenFromAnimCam;
	TMatrix4 m_tweenFromAnimCamMat;
	bool m_bDoExtraFrame;
	float m_previousTime;
	bool m_bKeepHackingTillThisWorks;
};
// Returns a copy of the data of the current animated camera, whether it is still running or not.
inline TCameraPlaying TCamComAnimatedCamera::GetCurrentCameraPlaying() const
{
	return sm_sharedState.m_cameraPlaying;
}
// Turns looping on or off; Play() turns it off again. A looping camera ends its tween-in when it starts over.
inline void TCamComAnimatedCamera::SetLooping(bool bLooping)
{
	sm_sharedState.m_bLooping = bLooping;
}
// Returns true while an animated camera runs.
inline bool TCamComAnimatedCamera::IsPlaying() const
{
	return sm_sharedState.m_cameraPlaying.m_isRunning;
}
// Returns the view of the animated camera, tweens included, or its blend into the navigation camera.
inline const TMatrix4& TCamComAnimatedCamera::GetAnimatedCameraMatrix()
{
	return sm_sharedState.m_animatedCameraMatrix;
}

#endif
