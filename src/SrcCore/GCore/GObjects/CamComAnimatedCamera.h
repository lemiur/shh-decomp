#ifndef CAMCOMANIMATEDCAMERA_H
#define CAMCOMANIMATEDCAMERA_H

#include "CameraControlComponents.h"

struct ICharacter;
struct TCameraPlaying;
struct TCamComAnimatedCameraState;








































enum eCamComAnimatedCameraState
{
	STATE_IDLE = 0,
	STATE_TWEENIN = 1,
	STATE_PLAYING = 2,
	STATE_TWEENOUT = 3,
};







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
	const TCamComAnimatedCameraState& GetSharedState() const;
	static const TCamComAnimatedCameraState& StaticGetSharedState();
	bool IsPlaying() const;

	virtual void BlendFinal(bool BlendingIn) { m_bTickThisComponenet = BlendingIn; } // FUNCTION: SHH 0x10471a70

	bool m_bTickThisComponenet;

	static bool AnimatedCameraPlaying(bool bCallFromCameraManager);
	static void AnimatedCamera_ExecuteTransition(int slot, ICharacter* pCharacter);

protected:
	static TCamComAnimatedCameraState sm_sharedState;

public:
	static const TMatrix4& GetAnimatedCameraMatrix();


	static void SetLooping(bool bLooping);
};

#endif
