#include "Slayer\standard\TXMLPropertyFormatter.h"
// include: c:\slayer\PC
#include "SHV_CamComNavigationSHV.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "GO.h"
#include <limits.h>
#include "StdMathTrig.h"
#include "IObject.h"
static const double RADIANS_TO_DEGREES = (float)(180.0 / 3.14159265358979323846);
#include "CamComAnimatedCamera.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
#include "StdMathPlane.h"
static const double DEGREES_TO_RADIANS = (float)(3.14159265358979323846 / 180.0);
#include "ICameraControl.h"
#include "SHV_CamComAnim.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/MouseCursor.h"
static float s_fMousePitchSensitivity = 1400.0f;




















































TCamComNavigationSHV::TCamComNavigationSHV() // FUNCTION: SHH 0x10d2a810
	: m_InitialOffset(0.0f, 0.0f, 0.0f), m_CollisionOffset(0.0f, 0.0f, 0.0f), m_CameraFocus(0.0f, 0.0f, 1.0f), m_CameraFocusSmoothing(0.0f, 0.0f, 0.0f), m_CameraPosition(0.0f, 0.0f, 0.0f), m_CameraPositionSmoothing(0.0f, 0.0f, 0.0f), m_CameraFocusWorking(0.0f, 0.0f, 1.0f), m_CameraPositionWorking(0.0f, 0.0f, 0.0f), m_Pitch(-10.0f), m_TargetPitch(-10.0f), m_PitchMin(89.0f), m_PitchMax(-89.0f), m_PitchRate(1.0f), m_PitchSmoothing(0.0f), m_YawRate(0.0f), m_Yaw(0.0f), m_YawSmoothing(0.0f), m_CameraDistance(130.0f), m_CameraDistanceSmoothing(0.0f), m_TargetCameraDistance(0.0f), m_CameraDistanceSmoothingVelocity(0.0f), m_resetTimer(0.0f), m_resetTime(0.0f), m_eReturningFromAnimatedCameraState(DO_NOTHING), m_returningFromAnimCamDistance(0.0f), m_animCamInitialOffset(TVector::ZERO), m_animCamInitialFocusOffset(TVector::ZERO), m_t(0.0f), m_interpToDaveVModeTime(0.0f), m_lastPlayerPosition(TVector::ZERO), m_interpTimePerApplication(0.0f)
{
}




TCamComNavigationSHV::~TCamComNavigationSHV() // FUNCTION: SHH 0x10d2ac80
{
}





void TCamComNavigationSHV::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d2acf0
{
	f.XML_Element("Offset", m_InitialOffset, 0, "id");
	f.XML_Element("CollisionOffset", m_CollisionOffset, 0, "id");
	f.XML_Attr("YawRate", m_YawRate);
	f.XML_Attr("PitchRate", m_PitchRate);
	f.XML_Attr("PitchMin", m_PitchMin);
	f.XML_Attr("PitchMax", m_PitchMax);
	f.XML_Attr("Distance", m_CameraDistance);
	f.XML_Attr("ReturnFromAnimCamInterTime", m_interpToDaveVModeTime);
	f.XML_Attr("CameraDistanceSmoothing", m_CameraDistanceSmoothing);
	f.XML_ElementList("CameraMode", m_dCameraModes, INT_MAX);
	TCameraControlComponentBase::XML_Serialize(f);
}






void TCamComNavigationSHV::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // STUB: SHH 0x10d2adf0 // MMax(distanceDelta, 0.0f) (strict form, retail writes the result straight back) gives retail's frame. Left: line 229 m_Pitch blend, where retail converts t, then loads -10.0 into a register and multiplies (right operand first, as in an inline's return value); every operand order of the expression compiles the same here.
{

	float Elapsed = TGO::Time_GetModifiedElapsed();
	IObject* pPlayer = TGO::GetPlayer();
	if (!pPlayer)
		return;
	const TMatrix4& PlayerMatrix = pPlayer->Mtx_GetWorld();



	m_CameraDistance = Smooth(m_CameraDistance, m_TargetCameraDistance, m_CameraDistanceSmoothingVelocity, m_CameraDistanceSmoothing, modified.m_elapsed);


	if (m_eReturningFromAnimatedCameraState == GO_TO_DAVEVMODE_CAMERA && !TCamComAnimatedCamera::AnimatedCameraPlaying(false))
	{
		ICameraControlManager* pCamera = TGO::GetCameraManager();
		ASSERT(pCamera);




		m_Pitch = MASin(TCamComAnimatedCamera::sm_sharedState.m_animatedCameraMatrix.rz.y) * RADIANS_TO_DEGREES;
		m_TargetPitch = m_Pitch;


		m_returningFromAnimCamDistance = (TCamComAnimatedCamera::sm_sharedState.m_animatedCameraMatrix.rl - PlayerMatrix * m_InitialOffset).Length();




		if (m_returningFromAnimCamDistance < m_CameraDistance)
		{
			m_eReturningFromAnimatedCameraState = SMOOTING_TO_DAVEVMODE_CAMERA;
			TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = true;
			TMatrix4 invPlayerMat;
			Matrix4Inverse(&invPlayerMat, &PlayerMatrix);
			Matrix4Mul(&m_initialAnimCameraMatrixOffset, &TCamComAnimatedCamera::sm_sharedState.m_animatedCameraMatrix, &invPlayerMat);

			m_t = 0.0f;
			m_lastPlayerPosition = PlayerMatrix.rl;
			ICameraControlManager* pManager = TGO::GetCameraManager();
			ASSERT(pManager);
			TCamComConstrainFOV* pCamera = rtti_cast<TCamComConstrainFOV>(pManager->GetPrimaryCamera()->FindComponent(6));
			if (pCamera)
			{
				pCamera->m_max.Reset(TCamComAnimatedCamera::sm_sharedState.m_lastFOV);
				pCamera->m_min.Reset(TCamComAnimatedCamera::sm_sharedState.m_lastFOV);
				pCamera->SetNewFOVLimits(pCamera->m_MinFOV, pCamera->m_MaxFOV);
			}
		}
		else
		{
			m_eReturningFromAnimatedCameraState = DO_NOTHING;
			TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = false;
		}
	}

	if (m_eReturningFromAnimatedCameraState == IN_DAVEVMODE_CAMERA)
	{
		float distanceDelta = (PlayerMatrix.rl - m_lastPlayerPosition) ^ PlayerMatrix.rz;
		distanceDelta = MMax(distanceDelta, 0.0f);
		m_returningFromAnimCamDistance += distanceDelta;
	}


	if (m_eReturningFromAnimatedCameraState == IN_DAVEVMODE_CAMERA || m_eReturningFromAnimatedCameraState == SMOOTING_TO_DAVEVMODE_CAMERA)
	{
		m_lastPlayerPosition = PlayerMatrix.rl;

		if (m_returningFromAnimCamDistance >= m_CameraDistance ||
			TCamComAnimatedCamera::sm_sharedState.m_cameraPlaying.m_isRunning || TGO::Cine_IsCutsceneRunning())
		{
			m_eReturningFromAnimatedCameraState = DO_NOTHING;
			TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = false;
		}
	}


	if (m_resetTimer >= m_resetTime)
	{

		if (MAbs(input.m_rotInput.y) > 0.2f || (!IStandard->base.pIF->pDynamicParams->inputstream ||
			static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()))
		{

			float VertScale;
			if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
				VertScale = MAbs(input.m_rotInput.y * s_fMousePitchSensitivity * Elapsed);
			else
				VertScale = input.m_rotInput.y * input.m_rotInput.y * 60.0 * Elapsed;

			if (IStandard->base.pIF->pDynamicParams->cameraInvertFirstVert)
				VertScale *= -1.0;


			if (input.m_rotInput.y > 0.0)
				m_TargetPitch = TCameraTools::AddRate(m_TargetPitch, m_PitchMax, VertScale);
			if (input.m_rotInput.y < 0.0)
				m_TargetPitch = TCameraTools::AddRate(m_TargetPitch, m_PitchMin, VertScale);

			m_TargetPitch = MClamp(m_TargetPitch, m_PitchMin, m_PitchMax);
		}

		if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
			m_Pitch = m_TargetPitch;
		else
			m_Pitch = Smooth(m_Pitch, m_TargetPitch, m_PitchSmoothing, 0.1f, Elapsed);
	}




	else
	{

		float t = m_resetTimer / m_resetTime;
		t = MClamp(t, 0.0f, 1.0f);
		m_Pitch = -10.0 * t + (1.0 - t) * m_TargetPitch;

		m_resetTimer += modified.m_elapsed;
		if (m_resetTimer >= m_resetTime)
			m_TargetPitch = m_Pitch;
	}



	float PlayerYaw = MATan(PlayerMatrix.rz.x, PlayerMatrix.rz.z);
	float YawDiff = PlayerYaw - m_Yaw;
	if (MAbs(YawDiff) > 3.14159265358979323846f)
	{
		if (m_Yaw > 3.14159265358979323846f)
			m_Yaw -= 6.28318530717958647692f;
		else
			m_Yaw += 6.28318530717958647692f;
	}
	m_Yaw = Smooth(m_Yaw, PlayerYaw, m_YawSmoothing, 0.1f, Elapsed);




	{

		float PitchRadians = m_Pitch * DEGREES_TO_RADIANS;
		float Scale = MAbs(MCos(PitchRadians));

		TVector Direction;
		Direction.x = MCos(m_Yaw) * Scale;
		Direction.y = MSin(PitchRadians);
		Direction.z = MSin(m_Yaw) * Scale;

		float Length = Direction.Length();
		Direction *= 1.0 / Length;



		if (m_eReturningFromAnimatedCameraState == IN_DAVEVMODE_CAMERA || m_eReturningFromAnimatedCameraState == SMOOTING_TO_DAVEVMODE_CAMERA)
		{


			m_CameraFocus = PlayerMatrix * (m_CollisionOffset + (m_InitialOffset - m_CollisionOffset) * m_returningFromAnimCamDistance / m_CameraDistance);



			m_CameraPosition = m_CameraFocus + Direction * -m_returningFromAnimCamDistance;
		}






		else
		{
			m_CameraFocus = PlayerMatrix * m_InitialOffset;
			m_CameraPosition = m_CameraFocus + Direction * -m_CameraDistance;
		}









		TVector CeilingPoint(PlayerMatrix.rl);
		CeilingPoint.y += 90.0;

		TPlane CeilingPlane(TVector(0.0f, -1.0f, 0.0f), CeilingPoint);


		if (!CeilingPlane.IntersectLineSegment(&m_CameraPosition, m_CameraFocus, m_CameraPosition))
		{




			TVector LowestPoint(PlayerMatrix.rl);
			LowestPoint.y += 24.0;

			TPlane LowestPlane(TVector(0.0f, 1.0f, 0.0f), LowestPoint);

			LowestPlane.IntersectLineSegment(&m_CameraPosition, m_CameraFocus, m_CameraPosition);
		}
	}


	if (TGO::TestCollision_LineTrace(m_CollisionInfo, m_CameraFocus, m_CameraPosition, 8.0f, 0x2081c, 0, 0))
	{

		m_CollisionInfo.t = MClamp(m_CollisionInfo.t, 0.01f, 1.0f);

		m_CameraDistance *= m_CollisionInfo.t;
		TVector TargetOffset = m_CollisionOffset + (m_InitialOffset - m_CollisionOffset) * m_CollisionInfo.t;


		TVector CollisionFocus(PlayerMatrix * TargetOffset);


		m_CameraFocusWorking = Smooth(m_CameraFocusWorking, CollisionFocus, m_CameraFocusSmoothing, 0.1f, Elapsed);


		TVector CollisionPos = CollisionFocus + (m_CameraPosition - m_CameraFocus) * m_CollisionInfo.t;
		m_CameraPositionWorking = Smooth(m_CameraPositionWorking, CollisionPos, m_CameraPositionSmoothing, 0.1f, Elapsed);
	}




	else
	{



		m_CollisionInfo.Reset();
		m_CameraFocusWorking = Smooth(m_CameraFocusWorking, m_CameraFocus, m_CameraFocusSmoothing, 0.1f, Elapsed);
		m_CameraPositionWorking = Smooth(m_CameraPositionWorking, m_CameraPosition, m_CameraPositionSmoothing, 0.1f, Elapsed);
	}

	if (m_eReturningFromAnimatedCameraState == SMOOTING_TO_DAVEVMODE_CAMERA)
	{

		modified.m_roll = 0.0f;
		TVector focusDirection = m_CameraFocusWorking - m_CameraPositionWorking;
		focusDirection.Normalize();
		modified.m_foc = m_CameraPositionWorking + focusDirection;
		modified.m_pos = m_CameraPositionWorking;

		TMatrix4 navCameraMat;
		modified.GetMat(navCameraMat);
		TMatrix4 animCamMat;
		Matrix4Mul(&animCamMat, &m_initialAnimCameraMatrixOffset, &PlayerMatrix);
		TCameraUtility::InterpolateCameraMatrix(m_t, animCamMat, navCameraMat);



		TCamComAnimatedCamera::sm_sharedState.m_animatedCameraMatrix = navCameraMat;

		modified.m_pos = navCameraMat.rl;

		modified.m_foc = navCameraMat.rl + navCameraMat.rz;

		if (m_interpTimePerApplication > 0.0)
			m_t += modified.m_elapsed / m_interpTimePerApplication;



		if (m_interpTimePerApplication <= 0.0 || m_t >= 1.0)
		{

			m_eReturningFromAnimatedCameraState = IN_DAVEVMODE_CAMERA;
			TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = false;


			ICameraControlManager* pCameraManager = TGO::GetCameraManager();
			ASSERT(pCameraManager);
			ICameraControl* pCamera = pCameraManager->GetPrimaryCamera();
			ASSERT(pCamera);
			TCamComAnim* pAnimCom = rtti_cast<TCamComAnim>(pCamera->FindComponent(0x1c));
			if (pAnimCom)
				pAnimCom->Reset(modified, 0.0f);
		}
	}
	else
	{
		modified.m_roll *= 0.5;
		modified.m_foc = m_CameraFocusWorking;
		modified.m_pos = m_CameraPositionWorking;
	}
}
void TCamComNavigationSHV::Trigger() // FUNCTION: SHH 0x10d2c8e0
{
	m_Pitch = MASin(TGO::GetCamera()->Mtx_GetWorld().rz.y) * RADIANS_TO_DEGREES;
	ResetVariables();
}






void TCamComNavigationSHV::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10d2c920
{
	if (resetTime > 0.0f)
	{
		m_resetTime = resetTime;
		m_resetTimer = 0.0f;
		m_TargetPitch = m_Pitch;
	}
	else
		m_Pitch = -10.0f;
	ResetVariables();
	camData.m_foc = m_CameraFocusWorking;
	camData.m_pos = m_CameraPositionWorking;
}










void TCamComNavigationSHV::ResetVariables() // FUNCTION: SHH 0x10d2c9e0
{
	IObject* pPlayer = TGO::GetPlayer();
	if (!pPlayer)
		return;
	const TMatrix4& PlayerMatrix = pPlayer->Mtx_GetWorld();

	m_TargetPitch = MClamp(m_Pitch, m_PitchMin, m_PitchMax);


	m_Yaw = MATan(PlayerMatrix.rz.x, PlayerMatrix.rz.z);
	m_PitchSmoothing = 0.0f;
	m_YawSmoothing = 0.0f;

	m_CameraPositionSmoothing.Zero();
	m_CameraFocusSmoothing.Zero();




	float PitchRadians = m_Pitch * DEGREES_TO_RADIANS;
	float Scale = MAbs(MCos(PitchRadians));
	TVector Direction;
	Direction.x = MCos(m_Yaw) * Scale;
	Direction.y = MSin(PitchRadians);
	Direction.z = MSin(m_Yaw) * Scale;
	float Length = Direction.Length();
	Direction *= 1.0 / Length;
	m_CameraFocus = PlayerMatrix * m_InitialOffset;
	m_CameraPosition = m_CameraFocus + Direction * -m_CameraDistance;













	TVector CeilingPoint(PlayerMatrix.rl);
	CeilingPoint.y += 90.0;

	TPlane CeilingPlane(TVector(0.0f, -1.0f, 0.0f), CeilingPoint);



	if (!CeilingPlane.IntersectLineSegment(&m_CameraPosition, m_CameraFocus, m_CameraPosition))
	{
		TVector LowestPoint(PlayerMatrix.rl);
		LowestPoint.y += 24.0;

		TPlane LowestPlane(TVector(0.0f, 1.0f, 0.0f), LowestPoint);
		LowestPlane.IntersectLineSegment(&m_CameraPosition, m_CameraFocus, m_CameraPosition);
	}






	if (TGO::TestCollision_LineTrace(m_CollisionInfo, m_CameraFocus, m_CameraPosition, 8.0f, 0x2081c, 0, 0))
	{
		m_CollisionInfo.t = MClamp(m_CollisionInfo.t, 0.01f, 1.0f);



		TVector TargetOffset = m_CollisionOffset + (m_InitialOffset - m_CollisionOffset) * m_CollisionInfo.t;
		TVector CollisionFocus(PlayerMatrix * TargetOffset);
		m_CameraFocusWorking = CollisionFocus;

		TVector CollisionPos = CollisionFocus + (m_CameraPosition - m_CameraFocus) * m_CollisionInfo.t;
		m_CameraPositionWorking = CollisionPos;
	}
	else
	{
		m_CollisionInfo.Reset();
		m_CameraFocusWorking = m_CameraFocus;
		m_CameraPositionWorking = m_CameraPosition;
	}


	m_CameraDistance = m_TargetCameraDistance;
	m_eReturningFromAnimatedCameraState = DO_NOTHING;
	TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = false;
	m_returningFromAnimCamDistance = 0.0f;

	m_animCamInitialOffset = TVector::ZERO;
	m_animCamInitialFocusOffset = TVector::ZERO;



	m_lastPlayerPosition = TVector::ZERO;


	m_t = 0.0f;
}




#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
void TCamComNavigationSHV::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d2d4f0
{
	IObject* pPlayer = TGO::GetPlayer();
	if (!pPlayer)
		return;

	const TMatrix4& playerMtx = pPlayer->Mtx_GetWorld();
	TVector CollisionOffset = playerMtx.rl + (*playerMtx.Get_Matrix3() * m_CollisionOffset);

	dStrings.Add(TColorString(g_colorCyan, "    << NAVIGATION >>"));

	TVector CurrentOffset = m_InitialOffset;
	if (m_CollisionInfo.detected)
	{
		CurrentOffset = m_CollisionOffset + (m_InitialOffset - m_CollisionOffset) * m_CollisionInfo.t;
	}

	dStrings.Add(TColorString(g_colorWhite, TString("      current offset: <%.3f %.3f %.3f>", CurrentOffset.x, CurrentOffset.y, CurrentOffset.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      target offset:  <%.3f %.3f %.3f>", m_InitialOffset.x, m_InitialOffset.y, m_InitialOffset.z)));
	dStrings.Add(TColorString(g_colorWhite, TString("      pitch:  %.3f deg min %.3f max %.3f rate %.3f", m_Pitch, m_PitchMin, m_PitchMax, m_PitchRate)));
	dStrings.Add(TColorString(g_colorWhite, TString("      yaw:  %.3f deg rate %.3f", m_Yaw, m_YawRate)));

	if (!m_CameraMode.ToString().IsEmpty())
	{
		dStrings.Add(TColorString(g_colorWhite, TString("      mode: %s ", *m_CameraMode.ToString())));
	}

	if (m_CollisionInfo.detected)
	{
		dStrings.Add(TColorString(g_colorRed, TString("      Collision:  YES")));
		dStrings.Add(TColorString(g_colorRed, TString("      Collision Normal: <%.3f %.3f %.3f>", m_CollisionInfo.normal.x, m_CollisionInfo.normal.y, m_CollisionInfo.normal.z)));
		dStrings.Add(TColorString(g_colorRed, TString("      Collision Point: <%.3f %.3f %.3f>", m_CollisionInfo.contactPoint.x, m_CollisionInfo.contactPoint.y, m_CollisionInfo.contactPoint.z)));
		TRnd3DPrim::Sphere(m_CameraFocusWorking, 1.0f, TRGBA(1.0f, 0.5f, 0.5f, 0.2f), 6, 6, true, false, -1);
		TRnd3DPrim::Sphere(m_CameraPositionWorking, 1.0f, TRGBA(1.0f, 0.4f, 0.4f, 0.2f), 6, 6, true, false, -1);
	}
	else
	{
		dStrings.Add(TColorString(g_colorWhite, TString("      Collision:  NO")));
	}

	TRnd3DPrim::Sphere(m_CameraFocus, 1.0f, TRGBA(1.0f, 0.9f, 0.9f, 0.9f), 3, 3, false, false, -1);
	TRnd3DPrim::Sphere(m_CameraPosition, 1.0f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 3, 3, false, false, -1);
}








void TCamComNavigationSHV::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10d2e680
{
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;

	switch (MessageId)
	{
	case SCRIPT_MESSAGE_CHANGE_NAV_CAM_SETTING:
	{
		TNavCamMessage* pNavCamMessage = static_cast<TNavCamMessage*>(pScriptMessage);
		SwitchCameraSettings(pNavCamMessage->m_SettingsName);
		break;
	}
	case SCRIPT_MESSAGE_NAV_CAM_LOCK_TO_ANIM_CAM_POSITION:
		if (pScriptMessage)
			m_interpTimePerApplication = static_cast<TFloatMessage*>(pScriptMessage)->m_Value;
		else
			m_interpTimePerApplication = m_interpToDaveVModeTime;
		m_eReturningFromAnimatedCameraState = GO_TO_DAVEVMODE_CAMERA;
		TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = false;
		m_returningFromAnimCamDistance = 0.0f;
		m_animCamInitialOffset = TVector::ZERO;
		m_animCamInitialFocusOffset = TVector::ZERO;
		m_lastPlayerPosition = TVector::ZERO;
		m_t = 0.0f;
		break;
	}
}










void TCamComNavigationSHV::SwitchCameraSettings(const TIDString& SettingsName) // FUNCTION: SHH 0x10d2e7b0
{
	for (int i = 0, Count = m_dCameraModes.Length(); i < Count; ++i)
	{
		TCameraMode& mode = m_dCameraModes[i];
		if (SettingsName == mode.m_Name)
		{
			m_InitialOffset = mode.m_InitialOffset;
			m_CollisionOffset = mode.m_CollisionOffset;
			m_YawRate = mode.m_YawRate;
			m_PitchRate = mode.m_PitchRate;
			m_PitchMin = mode.m_PitchMin;
			m_PitchMax = mode.m_PitchMax;
			m_TargetCameraDistance = mode.m_CameraDistance;
			m_CameraMode = SettingsName;
		}
	}
}


void TCamComNavigationSHV::UnTrigger() // FUNCTION: SHH 0x10d2e8c0
{
	TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = false;
}


void TCamComNavigationSHV::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d2e8e0
{
	TCameraControlComponentBase::Init(pOwner);

	SwitchCameraSettings(TIDString("Idle"));
}

















TCamComNavigationSHV::TCameraMode::TCameraMode() : m_InitialOffset(0.0f, 0.0f, 0.0f), m_CollisionOffset(0.0f, 0.0f, 0.0f), m_PitchMin(89.0f), m_PitchMax(-89.0f), m_PitchRate(60.0f), m_YawRate(0.0f), m_CameraDistance(130.0f) // FUNCTION: SHH 0x10d2e960
{
}





void TCamComNavigationSHV::TCameraMode::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d2ea40
{
	f.XML_Attr("Name", m_Name);
	f.XML_Element("Offset", m_InitialOffset);
	f.XML_Element("CollisionOffset", m_CollisionOffset);
	f.XML_Attr("YawRate", m_YawRate);
	f.XML_Attr("PitchRate", m_PitchRate);
	f.XML_Attr("PitchMin", m_PitchMin);
	f.XML_Attr("PitchMax", m_PitchMax);
	f.XML_Attr("Distance", m_CameraDistance);
}



// FUNCTION: SHH 0x10d2fe70 ??_GTCamComNavigationSHV@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d303b0 ??_E?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d30a40 ??1TCameraMode@TCamComNavigationSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d30ba0 ??0TCameraMode@TCamComNavigationSHV@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d311f0 ??4TCameraMode@TCamComNavigationSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d2feb0 ??0?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAE@XZ
template TArray<TCamComNavigationSHV::TCameraMode>::TArray();
// FUNCTION: SHH 0x10d2ff30 ??1?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAE@XZ
template TArray<TCamComNavigationSHV::TCameraMode>::~TArray();
// FUNCTION: SHH 0x10d30030 ?OnHeapSwitch@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::OnHeapSwitch();
// FUNCTION: SHH 0x10d30070 ?OnHeapReset@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::OnHeapReset();
// FUNCTION: SHH 0x10d303f0 ?At@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEAAUTCameraMode@TCamComNavigationSHV@@H@Z
template TCamComNavigationSHV::TCameraMode& TArray<TCamComNavigationSHV::TCameraMode>::At(int);
// FUNCTION: SHH 0x10d30a60 ?SetLength@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXHABUTCameraMode@TCamComNavigationSHV@@@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::SetLength(int, TCamComNavigationSHV::TCameraMode const&);
// FUNCTION: SHH 0x10d30ca0 ?Add@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEHABUTCameraMode@TCamComNavigationSHV@@@Z
template int TArray<TCamComNavigationSHV::TCameraMode>::Add(TCamComNavigationSHV::TCameraMode const&);
// FUNCTION: SHH 0x10d30ef0 ?Erase@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXPAUTCameraMode@TCamComNavigationSHV@@0@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::Erase(TCamComNavigationSHV::TCameraMode*, TCamComNavigationSHV::TCameraMode*);
// FUNCTION: SHH 0x10d30fe0 ?SetAllocLength@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail.
template void TArray<TCamComNavigationSHV::TCameraMode>::SetAllocLength(int);
// FUNCTION: SHH 0x10d31150 ?Expand@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@AAEXH@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::Expand(int);
// FUNCTION: SHH 0x10d312c0 ?Allocate@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@CAPAUTCameraMode@TCamComNavigationSHV@@H@Z
template TCamComNavigationSHV::TCameraMode* TArray<TCamComNavigationSHV::TCameraMode>::Allocate(int);
// FUNCTION: SHH 0x10d31310 ?MoveToNewBuffer@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@AAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::MoveToNewBuffer();

// FUNCTION: SHH 0x10d30140 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Formatter dispatch reserves 160 fewer frame bytes than retail.
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TCamComNavigationSHV::TCameraMode>(char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d30340 ??$rtti_cast@UTCamComConstrainFOV@@@@YAPAUTCamComConstrainFOV@@PAUTRTTI@@@Z
template TCamComConstrainFOV* rtti_cast<TCamComConstrainFOV>(TRTTI*);
// FUNCTION: SHH 0x10d304e0 ??$Destroy@PAUTCameraMode@TCamComNavigationSHV@@@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d30540 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Formatter dispatch reserves 160 fewer frame bytes than retail.
template void TXMLPropertyTextStreamReader::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d30720 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Formatter dispatch reserves 160 fewer frame bytes than retail.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d30870 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Formatter dispatch reserves 160 fewer frame bytes than retail.
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d31390 ??$UninitializedCopy@PAUTCameraMode@TCamComNavigationSHV@@PAU12@@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d31450 ??$MoveOpt@PAUTCameraMode@TCamComNavigationSHV@@PAU12@@detail@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.

// FUNCTION: SHH 0x10d2eb00 static ValidateName
