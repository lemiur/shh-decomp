#include "StdDynArray.hpp"
#include "StdFileName.h"
#include "../IInstancePtr.hpp"
#include "CamComAnimatedCamera.h"
#include "ICameraControl.h"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "CameraControlComponents.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "CamComOmniNavigation.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
// include: c:\slayer\PC
#include "InstanceManager.h"
// FUNCTION: SHH 0x104a1bf0 ?Clear@?$TArray@PAUICameraControl@@@@QAEXXZ
// FUNCTION: SHH 0x104a1c70 ?OnHeapSwitch@?$TArray@PAUICameraControl@@@@UAEXXZ
// FUNCTION: SHH 0x104a1cb0 ?OnHeapReset@?$TArray@PAUICameraControl@@@@UAEXXZ
// FUNCTION: SHH 0x104a1d70 ?Add@?$TArray@PAUICameraControl@@@@QAEHABQAUICameraControl@@@Z
// FUNCTION: SHH 0x104a2650 ?Add@?$TArray@PAUTCameraControlComponentBase@@@@QAEHABQAUTCameraControlComponentBase@@@Z
// FUNCTION: SHH 0x104a3bb0 ??_E?$TArray@PAUICameraControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104a4b20 ?At@?$TArray@PAUICameraControl@@@@QAEAAPAUICameraControl@@H@Z
// FUNCTION: SHH 0x104a4c10 ?Remove@?$TArray@PAUICameraControl@@@@QAE_NH@Z
// FUNCTION: SHH 0x104a4c80 ?Idx@?$TArray@PAUICameraControl@@@@QBEHABQAUICameraControl@@@Z
// FUNCTION: SHH 0x104a4ce0 ?Expand@?$TArray@PAUICameraControl@@@@AAEXH@Z
// FUNCTION: SHH 0x104a4d80 ?MoveToNewBuffer@?$TArray@PAUICameraControl@@@@AAEXXZ
// FUNCTION: SHH 0x104a5260 ?Clear@?$TArray@PAUTCameraControlComponentBase@@@@QAEXXZ
// FUNCTION: SHH 0x104a52e0 ?Expand@?$TArray@PAUTCameraControlComponentBase@@@@AAEXH@Z
// FUNCTION: SHH 0x104a5380 ?MoveToNewBuffer@?$TArray@PAUTCameraControlComponentBase@@@@AAEXXZ
// FUNCTION: SHH 0x104a58a0 ?Expand@?$TArray@UTFileName@@@@AAEXH@Z
// FUNCTION: SHH 0x104a71e0 ?Erase@?$TArray@PAUICameraControl@@@@QAEXPAPAUICameraControl@@0@Z
// FUNCTION: SHH 0x104a72c0 ?SetAllocLength@?$TArray@PAUICameraControl@@@@QAEXH@Z
// FUNCTION: SHH 0x104a7470 ?Allocate@?$TArray@PAUICameraControl@@@@CAPAPAUICameraControl@@H@Z
// FUNCTION: SHH 0x104a7900 ?SetAllocLength@?$TArray@PAUTCameraControlComponentBase@@@@QAEXH@Z
// FUNCTION: SHH 0x104a7ab0 ?Allocate@?$TArray@PAUTCameraControlComponentBase@@@@CAPAPAUTCameraControlComponentBase@@H@Z
// FUNCTION: SHH 0x104a7dc0 ?Allocate@?$TArray@UTFileName@@@@CAPAUTFileName@@H@Z
// FUNCTION: SHH 0x104a9570 ?Reset@?$TArray@PAUTCameraControlComponentBase@@@@QAEXXZ
// FUNCTION: SHH 0x104a96b0 ?Erase@?$TArray@PAUTCameraControlComponentBase@@@@QAEXPAPAUTCameraControlComponentBase@@0@Z
// FUNCTION: SHH 0x104a9a00 ?Erase@?$TArray@UTFileName@@@@QAEXPAUTFileName@@0@Z
// FUNCTION: SHH 0x104a9f30 ??$Add@PBQAUTCameraControlComponentBase@@@?$TArray@PAUTCameraControlComponentBase@@@@QAEXPBQAUTCameraControlComponentBase@@0@Z
#include "IScreenShake.h"
template TArray<ICameraControl*>::TArray();
template TArray<ICameraControl*>::~TArray();
template void TArray<ICameraControl*>::Clear();
template void TArray<ICameraControl*>::OnHeapSwitch();
template void TArray<ICameraControl*>::OnHeapReset();
template int TArray<ICameraControl*>::Add(ICameraControl* const&);
template int TArray<TCameraControlComponentBase*>::Add(TCameraControlComponentBase* const&);
template ICameraControl*& TArray<ICameraControl*>::At(int);
template bool TArray<ICameraControl*>::Remove(int);
template int TArray<ICameraControl*>::Idx(ICameraControl* const&)const ;
template void TArray<ICameraControl*>::Expand(int);
template void TArray<ICameraControl*>::MoveToNewBuffer();
template void TArray<TCameraControlComponentBase*>::Clear();
template void TArray<TCameraControlComponentBase*>::Expand(int);
template void TArray<TCameraControlComponentBase*>::MoveToNewBuffer();
template void TArray<TFileName>::Expand(int);
template void TArray<ICameraControl*>::Erase(ICameraControl**, ICameraControl**);
template void TArray<ICameraControl*>::SetAllocLength(int);
template ICameraControl** TArray<ICameraControl*>::Allocate(int);
template void TArray<TCameraControlComponentBase*>::SetAllocLength(int);
template TCameraControlComponentBase** TArray<TCameraControlComponentBase*>::Allocate(int);
template TFileName* TArray<TFileName>::Allocate(int);
template void TArray<TCameraControlComponentBase*>::Reset();
template void TArray<TCameraControlComponentBase*>::Erase(TCameraControlComponentBase**, TCameraControlComponentBase**);
template void TArray<TFileName>::Erase(TFileName*, TFileName*);
template void TArray<TCameraControlComponentBase*>::Add<TCameraControlComponentBase* const*>(TCameraControlComponentBase* const*, TCameraControlComponentBase* const*);
// FUNCTION: SHH 0x104a0bb0 ??0?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAE@XZ
template TArray<IInstancePtr<IScreenShake> >::TArray();
// FUNCTION: SHH 0x104a0c30 ??1?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAE@XZ
template TArray<IInstancePtr<IScreenShake> >::~TArray();
// FUNCTION: SHH 0x104a0d60 ?Reset@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXXZ
template void TArray<IInstancePtr<IScreenShake> >::Reset();
// FUNCTION: SHH 0x104a0e50 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEXXZ
template void TArray<IInstancePtr<IScreenShake> >::OnHeapSwitch();
// FUNCTION: SHH 0x104a0e90 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEXXZ
template void TArray<IInstancePtr<IScreenShake> >::OnHeapReset();
// FUNCTION: SHH 0x104a2890 ??1?$IInstancePtr@UIScreenShake@@@@QAE@XZ
template IInstancePtr<IScreenShake>::~IInstancePtr();
// FUNCTION: SHH 0x104a41f0 ?At@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEAAU?$IInstancePtr@UIScreenShake@@@@H@Z
template IInstancePtr<IScreenShake>& TArray<IInstancePtr<IScreenShake> >::At(int);
// FUNCTION: SHH 0x104a42e0 ?Remove@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAE_NH@Z
template bool TArray<IInstancePtr<IScreenShake> >::Remove(int);
// FUNCTION: SHH 0x104a43e0 ?Expand@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IScreenShake> >::Expand(int);
// FUNCTION: SHH 0x104a6c30 ?Erase@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXPAU?$IInstancePtr@UIScreenShake@@@@0@Z
template void TArray<IInstancePtr<IScreenShake> >::Erase(IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*);
// FUNCTION: SHH 0x104a6f20 ?Allocate@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@CAPAU?$IInstancePtr@UIScreenShake@@@@H@Z
template IInstancePtr<IScreenShake>* TArray<IInstancePtr<IScreenShake> >::Allocate(int);
// FUNCTION: SHH 0x104a3b30 ??_G?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104a9620 ?Add@?$TArray@PAUTCameraControlComponentBase@@@@QAEXABU1@@Z
template void TArray<TCameraControlComponentBase*>::Add(TArray<TCameraControlComponentBase*> const&);
// FUNCTION: SHH 0x104a7820 ??4?$TArray@PAUTCameraControlComponentBase@@@@QAEAAU0@ABU0@@Z
template TArray<TCameraControlComponentBase*>& TArray<TCameraControlComponentBase*>::operator=(TArray<TCameraControlComponentBase*> const&);
// FUNCTION: SHH 0x104a4e30 ??0?$TArray@PBD@@QAE@H@Z
template TArray<const char*>::TArray(int);

#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdMathInclude.h"
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"






















// GLOBAL: SHH 0x11a98d78
ICameraControlManager* ICameraControlManager::m_pSingleton = 0;
INSTANCE_IMPLEMENT(ICameraControlManager, IEntity) // FUNCTION: SHH 0x1048d9d0 // FUNCTION: SHH 0x1048d9e0 // FUNCTION: SHH 0x1048d9f0 // FUNCTION: SHH 0x1048da00 // FUNCTION: SHH 0x1048da10
#include "XMLDataLoader.h"
#include "TInstRenderData.h"
// GLOBAL: SHH 0x118e4d00
const char* g_pPresetDesc[10] =
{
	"<Custom>",
	"Point",
	"Point Tracking",
	"Horizon Tracking",
	"Orientation Tracking",
	"Rail",
	"Rail Tracking",
	"Rail Anim",
	"Rail Anim Tracking",
	0
};
// GLOBAL: SHH 0x118e4d28
const char* ICameraControlManager::s_MASTERCAMERA_MODE_NAMES[4] =
{
	0,
	"Slayed Camera",
	"Object Camera",
	0
};
#include "GOTypes.h"
#include "CommandManager.h"
ICameraControlManager::ICameraControlManager() // FUNCTION: SHH 0x1048da50
	: m_CameraMode(0), m_SlayEdCameraSlowMode(false), m_Debug_IsCameraLocked(false),
	  m_Debug_LockedInObjectCamera(false), m_DebugKeyHeld(false), m_LockDebugCameraChange(false),
	  m_InputStreamWasLocked(false), m_Debug_LockedCameraMatrix(true), m_Debug_ObjectCameraFocusId(0),
	  m_Debug_Zoom(10.0f), m_Debug_Pitch(0.0f), m_Debug_Yaw(0.0f),
	  m_MovementScale(1.0f), m_RotationScale(1.0f), m_pDefaultCamera(0),
	  m_bEnableTraceLineFading(true), m_IsCameraCached(false),
	  m_LockedCameraFOV(45.0f), m_IsCameraLocked(false), m_IsCameraInputLocked(false)
{

	managerFlags |= MANAGERFLAG_UNK8;

	managerSortOrder = 3;
	m_timerGroup = 25;
	m_inputSmoothing = 0.1f;
	Sleep_Allow(false);
	mPendingUnTrigger = false;
	m_pRenderCamera = new TRndCamera;
	m_pRenderCamera->SetNearClip(3.0f);

	m_pRenderCamera->SetClearFunction(0x71, TColor(255, 0, 0, 0), 1.0f, 0);

	m_dActiveCameras.SetManagedFlags(TStdContainerManaged::MANAGED_Ignore);
}


ICameraControlManager::~ICameraControlManager() // FUNCTION: SHH 0x1048ddc0
{
	m_dActiveCameras.Clear();
	m_dDefaultCameras.Clear();
	if (m_pSingleton == this)
		m_pSingleton = 0;
	m_pRenderCamera->MarkForDeletion();
	m_pRenderCamera = 0;
}







bool ICameraControlManager::Init() // FUNCTION: SHH 0x1048df40
{

	if (!Mem_IsInLevelHeap())

		AddDefaultCameras();


	return IEntity::Init();
}

void ICameraControlManager::PreCache() // FUNCTION: SHH 0x1048df70
{

	PrecacheDefaultCameras();
}



static inline TEInterface* IEngine() { return IStandard->base.pIF; }

void ICameraControlManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1048df90
{
	if (mPendingUnTrigger)
	{
		if (mPendingUnTriggerCamera)
			SendTrigger(mPendingUnTriggerCamera, true);
		mPendingUnTrigger = false;
	}
	GetCameraControlData(m_camData);














	static TMatrix4 camMat;

	if (TCamComAnimatedCamera::AnimatedCameraPlaying(true) && m_maxPriority < CAM_PRIO_LD)
	{
		camMat = TCamComAnimatedCamera::GetAnimatedCameraMatrix();


		m_camData.m_pos = camMat.rl;

		m_camData.m_foc = camMat.rl + camMat.rz;
	}
	else
	{
		m_camData.GetMat(camMat);
	}

	unsigned int nShakes = m_activeScreenShakes.Length();
	for (unsigned int i = 0; i < nShakes; ++i)
	{


		m_activeScreenShakes.At(i)->UpdateCamera(camMat);
	}



	Debug_CameraCheck(TGO::Time_GetTrueElapsed());

	if (m_Debug_IsCameraLocked)
	{
		if (m_Debug_LockedInObjectCamera)
		{
			IObject* pObj = TGO::GetObject(m_Debug_ObjectCameraFocusId, false);
			if (pObj)
			{
				Mtx_SetWorld(m_Debug_LockedCameraMatrix * pObj->Mtx_GetWorld(), true);
			}
			else
				m_Debug_LockedInObjectCamera = false;
		}
		else
			Mtx_SetWorld(m_Debug_LockedCameraMatrix, true);
	}
	else if (m_CameraMode == 2)
	{
		TMatrix4 DebugCamera(Mtx_GetWorld());
		Debug_ObjectCameraUpdate(TGO::Time_GetTrueElapsed(), DebugCamera);
		Mtx_SetWorld(DebugCamera, true);
	}
	else if (m_CameraMode == 1)
	{
		TMatrix4 DebugCamera(Mtx_GetWorld());
		Debug_CameraUpdate(TGO::Time_GetTrueElapsed(), DebugCamera);
		Mtx_SetWorld(DebugCamera, true);
	}
	else
	{
		if (m_IsCameraLocked)
		{
		}
		else
		{
			Mtx_SetWorld(camMat, true);
		}
	}
	if (!m_IsCameraCached)
		m_CachedCameraMatrix = Mtx_GetWorld();

	if (m_blender.IsActive() && (!TGO::InTimeFreezeMode() || TGO::IsFrozenTimeStepped()))
	{
		m_blender.Tick(params.elapsed);
		if (!m_blender.IsActive())
		{
			m_blender.m_from->Event_BlendFinal(false);
			m_blender.m_to->Event_BlendFinal(true);
		}
	}

	if (m_effect.IsActive())
		m_effect.Tick(params.elapsed);






}

















void ICameraControlManager::Debug_AdjustFrozenCamera(float time, TMatrix4& mat) // FUNCTION: SHH 0x1048e5a0
{
	float fScale = time * 150.0;
	ICameraControlManager* pManager = TGO::GetCameraManager();
	bool isMouse;
	TVector moveInput;
	TVector2 rotInput;
	TVector2 fovZoom;
	pManager->GetCameraInput(isMouse, moveInput, rotInput, fovZoom, false, false, 4);
	if (IEngine()->Input()->DebugKeyState(0x2a))
		moveInput *= 10.0f;
	if (IEngine()->Input()->DebugKeyState(0x1d))
	{
		moveInput /= 10.0f;
		rotInput /= 10.0f;
	}
	static bool bSlowMode = false;
	static bool bCapsDown = false;
	if (IEngine()->Input()->DebugKeyState(0x3a))
	{
		if (!bCapsDown)
			bSlowMode = !bSlowMode;
		bCapsDown = true;
	}
	else
		bCapsDown = false;

	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
	if (TGO::GetButton(8, inputStream, false))
	{
		moveInput *= 0.5f;
		rotInput *= 0.5f;

	}
	if (bSlowMode)
	{
		moveInput /= 10.0f;
		rotInput /= 10.0f;
	}

	TVector pos(mat.rl);

	mat.rl.Zero();
	ApplyRotation(mat, mat.rx, rotInput.y * -0.02f * fScale);





	ApplyRotation(mat, TVector(0.0f, 1.0f, 0.0f), rotInput.x * -0.02f * fScale);
	mat.Normalize();

	mat.rl = pos;

	mat.rl += mat.rx * moveInput.x * fScale;
	mat.rl += mat.ry * moveInput.y * fScale;
	mat.rl += mat.rz * moveInput.z * fScale;
}



#include "../GameInfoManager.h"


void ICameraControlManager::Debug_CameraCheck(float elapsed) // FUNCTION: SHH 0x1048eb40
{
	m_MovementScale = MClamp(m_MovementScale, 0.0f, 10.0f);
	m_RotationScale = MClamp(m_RotationScale, 0.0f, 10.0f);

	if (elapsed <= 0.0f)
		return;

	unsigned char nInputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	TCommandManager* pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	if (pGameInfoManager->m_DEBUG_CameraCommand_MoveUp != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_MoveUp, false, 0).m_Info.m_on &&
		pGameInfoManager->m_DEBUG_CameraCommand_MoveDown != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_MoveDown, false, 0).m_Info.m_on &&
		pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp, false, 0).m_Info.m_on &&
		pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown, false, 0).m_Info.m_on)
	{
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pPlayer && !static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsInputStreamLocked(pPlayer->inputId))
		{
			m_InputStreamWasLocked = true;
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(pPlayer->inputId, true, true);
		}
		m_LockDebugCameraChange = true;

		if (pGameInfoManager->m_DEBUG_CameraCommand_LightToggle != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_LightToggle, false, 0).m_Info.m_FirstOn)
		{
			Debug_SetCameraLocked(!Debug_IsCameraLocked());
		}
		else if (pGameInfoManager->m_DEBUG_CameraCommand_ShowCollision != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_ShowCollision, false, 0).m_Info.m_FirstOn)
		{
			if (m_CameraMode == 1)
				Debug_SetCameraMode(0);
			else
				Debug_SetCameraMode(1);
		}
		else if (pGameInfoManager->m_DEBUG_CameraCommand_WiredOrShaded != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_WiredOrShaded, false, 0).m_Info.m_FirstOn)
		{
			if (m_CameraMode == 2)
				Debug_SetCameraMode(0);
			else
				Debug_SetCameraMode(2);
		}
	}
	else if (!((pGameInfoManager->m_DEBUG_CameraCommand_MoveUp != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_MoveUp, false, 0).m_Info.m_on) ||
		(pGameInfoManager->m_DEBUG_CameraCommand_MoveDown != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_MoveDown, false, 0).m_Info.m_on) ||
		(pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp, false, 0).m_Info.m_on) ||
		(pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown != COMMAND_COUNT && pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown, false, 0).m_Info.m_on)))
	{
		m_LockDebugCameraChange = false;
		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (pPlayer && m_CameraMode == 0 && m_InputStreamWasLocked)
		{
			m_InputStreamWasLocked = false;
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(pPlayer->inputId, false, false);
		}
	}
}
























#include "PC/StdMathMatrix_pc.hpp"


void ICameraControlManager::Debug_SetCameraLocked(bool Enable) // FUNCTION: SHH 0x1048efe0
{
	if (!m_Debug_IsCameraLocked && Enable)
	{
		m_Debug_LockedCameraMatrix = Mtx_GetWorld();
	}


	m_Debug_IsCameraLocked = Enable;
	m_Debug_LockedInObjectCamera = false;
	if (m_Debug_IsCameraLocked && m_CameraMode == 2)
	{
		m_Debug_LockedInObjectCamera = true;

		IObject* pObject = TGO::GetObject(m_Debug_ObjectCameraFocusId, false);
		if (pObject)
		{
			TMatrix4 Inverse;
			Matrix4Inverse(&Inverse, &pObject->Mtx_GetWorld());
			m_Debug_LockedCameraMatrix *= Inverse;
		}
		else
		{
			m_Debug_LockedInObjectCamera = false;
		}
	}
}






void ICameraControlManager::Debug_ObjectCameraUpdate(float elapsed, TMatrix4& CameraMatrix) // FUNCTION: SHH 0x1048f120
{
	if (elapsed <= 0.0f)
		return;

	if (m_LockDebugCameraChange)
		return;

	m_MovementScale = 1.0f;
	m_RotationScale = 1.0f;

	if (IEngine()->Input()->DebugKeyState(0x3a))
	{
		if (!m_DebugKeyHeld)
			m_SlayEdCameraSlowMode = !m_SlayEdCameraSlowMode;
		m_DebugKeyHeld = true;
	}
	else
		m_DebugKeyHeld = false;

	if (IEngine()->Input()->DebugKeyState(0x2a))
		m_MovementScale = 10.0f;

	if (IEngine()->Input()->DebugKeyState(0x1d) || m_SlayEdCameraSlowMode)
	{
		m_MovementScale = 0.1f;
		m_RotationScale = 0.1f;
	}

	TVector move(0.0f, 0.0f, 0.0f);
	TVector2 rot(0.0f, 0.0f);

	unsigned char nInputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	TCommandManager* pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	if (pGameInfoManager->m_DEBUG_CameraCommand_Forward != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_Back != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_Left != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_Right != COMMAND_COUNT)
	{
		const TCommandState& ComForward = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_Forward, false, 0);
		const TCommandState& ComBack = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_Back, false, 0);
		const TCommandState& ComLeft = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_Left, false, 0);
		const TCommandState& ComRight = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_Right, false, 0);

		if (MAbs(ComForward.m_Info.m_value) > 0.1f)
			move.z = (ComForward.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComForward.m_Info.m_value * ComForward.m_Info.m_value);
		else if (MAbs(ComBack.m_Info.m_value) > 0.1f)
			move.z = (ComBack.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComBack.m_Info.m_value * ComBack.m_Info.m_value);

		if (MAbs(ComLeft.m_Info.m_value) > 0.1f)
			move.x = (ComLeft.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComLeft.m_Info.m_value * ComLeft.m_Info.m_value);
		else if (MAbs(ComRight.m_Info.m_value) > 0.1f)
			move.x = (ComRight.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComRight.m_Info.m_value * ComRight.m_Info.m_value);
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_Forward, CameraCommand_Back, CameraCommand_Left, CameraCommand_Right."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_CameraX != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_CameraY != COMMAND_COUNT)
	{
		const TCommandState& ComCameraX = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_CameraX, false, 0);
		const TCommandState& ComCameraY = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_CameraY, false, 0);

		if (MAbs(ComCameraX.m_Info.m_value) > 0.1f)
			rot.x = -((ComCameraX.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComCameraX.m_Info.m_value * ComCameraX.m_Info.m_value));

		if (MAbs(ComCameraY.m_Info.m_value) > 0.1f)
			rot.y = -((ComCameraY.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComCameraY.m_Info.m_value * ComCameraY.m_Info.m_value));
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_CameraX, CameraCommand_CameraY."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_MoveUp != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_MoveDown != COMMAND_COUNT)
	{
		const TCommandState& ComMoveUp = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_MoveUp, false, 0);
		const TCommandState& ComMoveDown = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_MoveDown, false, 0);

		if (MAbs(ComMoveUp.m_Info.m_value) > 0.1f)
			move.y = (ComMoveUp.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComMoveUp.m_Info.m_value * ComMoveUp.m_Info.m_value);
		else if (MAbs(ComMoveDown.m_Info.m_value) > 0.1f)
			move.y = -((ComMoveDown.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComMoveDown.m_Info.m_value * ComMoveDown.m_Info.m_value));
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_MoveUp, CameraCommand_MoveDown."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp, false, 0).m_Info.m_on)
		m_MovementScale = 10.0f;

	if (pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown, false, 0).m_Info.m_on)
	{
		m_RotationScale = 0.1f;
		m_MovementScale = 0.1f;
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_WiredOrShaded != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_WiredOrShaded, false, 0).m_Info.m_FirstOn)
		IEngine()->pDynamicParams->conRenderOptions.wire = !IEngine()->pDynamicParams->conRenderOptions.wire;

	if (pGameInfoManager->m_DEBUG_CameraCommand_LightToggle != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_LightToggle, false, 0).m_Info.m_FirstOn)
		IEngine()->pDynamicParams->conRenderOptions.lighting = !IEngine()->pDynamicParams->conRenderOptions.lighting;

	if (pGameInfoManager->m_DEBUG_CameraCommand_ShowSectors != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_ShowSectors, false, 0).m_Info.m_FirstOn)
		IEngine()->pDynamicParams->conRenderOptions.sectorBounds = !IEngine()->pDynamicParams->conRenderOptions.sectorBounds;

	if (pGameInfoManager->m_DEBUG_CameraCommand_ShowLightSplitting != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_ShowLightSplitting, false, 0).m_Info.m_FirstOn)
		Debug_UpdateObjectCameraTarget(true);

	if (pGameInfoManager->m_DEBUG_CameraCommand_ShowRealTimeLights != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_ShowRealTimeLights, false, 0).m_Info.m_FirstOn)
		Debug_UpdateObjectCameraTarget(false);

	move *= 40.0f;
	rot *= 90.0f;



	move *= m_MovementScale;
	rot *= m_RotationScale;

	float pitchRad = m_Debug_Pitch * 0.017453292f;
	float yawRad = m_Debug_Yaw * 0.017453292f;
	float cosPitch = MAbs(cosf(pitchRad));
	TVector dir;
	dir.x = cosf(yawRad) * cosPitch;
	dir.y = sinf(pitchRad);
	dir.z = sinf(yawRad) * cosPitch;
	float len = dir.Length();
	float invLen = 1.0f / len;
	dir.x *= invLen;
	dir.y *= invLen;
	dir.z *= invLen;

	CameraMatrix.rz = -dir;
	if (MAbs(CameraMatrix.rz.y) >= 0.99f)
		CameraMatrix.ry.Set(0.0f, 0.0f, 1.0f);
	else
		CameraMatrix.ry.Set(0.0f, 1.0f, 0.0f);

	TVector rx = CameraMatrix.ry % CameraMatrix.rz;
	CameraMatrix.rx = rx;
	CameraMatrix.rx.Normalize();
	TVector ry = CameraMatrix.rz % CameraMatrix.rx;
	CameraMatrix.ry = ry;
	CameraMatrix.Normalize();

	TVector right(CameraMatrix.rx);
	right.y = 0.0f;
	m_Debug_Focus += right * (move.x * elapsed);
	m_Debug_Focus.y += move.y * elapsed;
	m_Debug_Yaw += rot.x * elapsed;
	m_Debug_Pitch += rot.y * elapsed;
	if (m_Debug_Pitch >= 89.0f)
		m_Debug_Pitch = 89.0f;
	else if (m_Debug_Pitch <= -89.0f)
		m_Debug_Pitch = -89.0f;
	m_Debug_Zoom -= move.z * elapsed;
	if (m_Debug_Zoom < 0.0f)
		m_Debug_Zoom = 0.0f;
	CameraMatrix.rl = m_Debug_Focus + CameraMatrix.rz * (-m_Debug_Zoom);
}





















const char* ICameraControlManager::Debug_ObjectCameraUpdate_GetFocusMeshName() // FUNCTION: SHH 0x10490ce0
{
	if (!m_Debug_ObjectCameraFocusId)
		return 0;

	IObject* pObject = TGO::GetObject(m_Debug_ObjectCameraFocusId, false);
	if (!pObject)
		return 0;

	TGMMesh* pMesh = pObject->Mesh();
	if (!pMesh)
		return 0;

	if (!pMesh->m_pModel.IsPtrValid())
		return 0;

	return pMesh->m_pModel->GetName();
}








bool ICameraControlManager::Debug_ObjectCameraUpdate_UpdateFocus() // FUNCTION: SHH 0x10490da0
{
	if (!m_Debug_ObjectCameraFocusId)
		return false;

	IObject* pObject = TGO::GetObject(m_Debug_ObjectCameraFocusId, false);
	if (!pObject)
		return false;

	TGMMesh* pMesh = pObject->Mesh();
	if (!pMesh)
		return false;

	if (!pMesh->m_pModel.IsPtrValid())
		return false;

	TRndModel* pModel = pMesh->m_pModel.GetPtr();

	m_Debug_Focus = pObject->Mtx_GetWorld() * TVector(pModel->GetTemplateBoundSphere().m_center);
	m_Debug_Zoom = pModel->GetTemplateBoundSphere().GetRadius();

	m_Debug_Pitch = 0.0f;
	m_Debug_Yaw = MATan(pObject->Mtx_GetWorld().rz.x, pObject->Mtx_GetWorld().rz.z) * (double)57.29577951308232f;

	return true;
}







void ICameraControlManager::Debug_CameraUpdate(float elapsed, TMatrix4& CameraMatrix) // FUNCTION: SHH 0x104910c0
{
	if (elapsed <= 0.0f)
		return;

	if (m_LockDebugCameraChange)
		return;

	m_MovementScale = 1.0f;
	m_RotationScale = 1.0f;

	if (IEngine()->Input()->DebugKeyState(0x3a))
	{
		if (!m_DebugKeyHeld)
			m_SlayEdCameraSlowMode = !m_SlayEdCameraSlowMode;
		m_DebugKeyHeld = true;
	}
	else
		m_DebugKeyHeld = false;

	if (IEngine()->Input()->DebugKeyState(0x2a))
		m_MovementScale = 10.0f;

	if (IEngine()->Input()->DebugKeyState(0x1d) || m_SlayEdCameraSlowMode)
	{
		m_MovementScale = 0.1f;
		m_RotationScale = 0.1f;
	}

	TVector move(0.0f, 0.0f, 0.0f);
	TVector2 rot(0.0f, 0.0f);

	unsigned char nInputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
	TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();
	TCommandManager* pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	if (pGameInfoManager->m_DEBUG_CameraCommand_Forward != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_Back != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_Left != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_Right != COMMAND_COUNT)
	{
		const TCommandState& ComForward = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_Forward, false, 0);
		const TCommandState& ComBack = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_Back, false, 0);
		const TCommandState& ComLeft = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_Left, false, 0);
		const TCommandState& ComRight = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_Right, false, 0);

		if (MAbs(ComForward.m_Info.m_value) > 0.1f)
			move.z = (ComForward.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComForward.m_Info.m_value * ComForward.m_Info.m_value);
		else if (MAbs(ComBack.m_Info.m_value) > 0.1f)
			move.z = (ComBack.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComBack.m_Info.m_value * ComBack.m_Info.m_value);

		if (MAbs(ComLeft.m_Info.m_value) > 0.1f)
			move.x = (ComLeft.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComLeft.m_Info.m_value * ComLeft.m_Info.m_value);
		else if (MAbs(ComRight.m_Info.m_value) > 0.1f)
			move.x = (ComRight.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComRight.m_Info.m_value * ComRight.m_Info.m_value);
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_Forward, CameraCommand_Back, CameraCommand_Left, CameraCommand_Right."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_CameraX != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_CameraY != COMMAND_COUNT)
	{
		const TCommandState& ComCameraX = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_CameraX, false, 0);
		const TCommandState& ComCameraY = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_CameraY, false, 0);

		if (MAbs(ComCameraX.m_Info.m_value) > 0.1f)
			rot.x = -((ComCameraX.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComCameraX.m_Info.m_value * ComCameraX.m_Info.m_value));

		if (MAbs(ComCameraY.m_Info.m_value) > 0.1f)
			rot.y = -((ComCameraY.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComCameraY.m_Info.m_value * ComCameraY.m_Info.m_value));
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_CameraX, CameraCommand_CameraY."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_MoveUp != COMMAND_COUNT &&
		pGameInfoManager->m_DEBUG_CameraCommand_MoveDown != COMMAND_COUNT)
	{
		const TCommandState& ComMoveUp = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_MoveUp, false, 0);
		const TCommandState& ComMoveDown = pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_MoveDown, false, 0);

		if (MAbs(ComMoveUp.m_Info.m_value) > 0.1f)
			move.y = (ComMoveUp.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComMoveUp.m_Info.m_value * ComMoveUp.m_Info.m_value);
		else if (MAbs(ComMoveDown.m_Info.m_value) > 0.1f)
			move.y = -((ComMoveDown.m_Info.m_value > 0.0f ? 1.0f : -1.0f) * (ComMoveDown.m_Info.m_value * ComMoveDown.m_Info.m_value));
	}
	else
	{
		Warning(WARNING_Scripting, TString("Commands in engine\\gameinfo\\GameInfo.xml are missing. Commands: CameraCommand_MoveUp, CameraCommand_MoveDown."));
	}

	if (pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_SpeedUp, false, 0).m_Info.m_on)
		m_MovementScale = 10.0f;

	if (pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown != COMMAND_COUNT &&
		pCommandManager->GetCommandState(nInputStream, pGameInfoManager->m_DEBUG_CameraCommand_SpeedDown, false, 0).m_Info.m_on)
	{
		m_RotationScale = 0.1f;
		m_MovementScale = 0.1f;
	}

	move *= pGameInfoManager->m_DEBUG_Camera_MoveSpeed;
	rot *= pGameInfoManager->m_DEBUG_Camera_RotateSpeed;
	move *= m_MovementScale;
	rot *= m_RotationScale;

	TVector pos(CameraMatrix.rl);
	CameraMatrix.rl.Zero();
	ApplyRotation(CameraMatrix, CameraMatrix.rx, rot.y * elapsed);
	ApplyRotation(CameraMatrix, TVector(0.0f, 1.0f, 0.0f), rot.x * elapsed);
	CameraMatrix.Normalize();
	CameraMatrix.rl = pos;

	CameraMatrix.rl += CameraMatrix.rx * move.x * elapsed;
	CameraMatrix.rl += CameraMatrix.ry * move.y * elapsed;
	CameraMatrix.rl += CameraMatrix.rz * move.z * elapsed;
}












































const char* ICameraControlManager::Debug_GetCameraModeName() // FUNCTION: SHH 0x10492880
{
	static TString CameraModeName;

	switch (m_CameraMode)
	{
	case 2: // Object Camera
	{
		const char* pMeshName = Debug_ObjectCameraUpdate_GetFocusMeshName();
		if (pMeshName)
		{
			CameraModeName.Set("%s Focus \"%s\"", s_MASTERCAMERA_MODE_NAMES[m_CameraMode], pMeshName);
			return *CameraModeName;
		}
		break;
	}
	}
	return s_MASTERCAMERA_MODE_NAMES[m_CameraMode];
}








void ICameraControlManager::Debug_SetCameraMode(int mode) // FUNCTION: SHH 0x10492950
{
	if (mode == m_CameraMode)
		return;

	if (mode < 0 || mode >= 3)
		return;

	int PreviousMode = m_CameraMode;
	m_CameraMode = mode;

	m_SlayEdCameraSlowMode = false;

	switch (m_CameraMode)
	{
	case 0: break;
	case 2:
		{
			m_Debug_ObjectCameraFocusId = TGO::GetPlayer()->GetID();

			m_dDebug_FocusObjects.Clear();
			TGO::List_GetNearObject(m_dDebug_FocusObjects, TProximity(Mtx_GetPosition(), 500.0f), IObject::GetClassScriptDef(), true, -1, false);
			for (int i = m_dDebug_FocusObjects.Length() - 1; i >= 0; --i)
			{
				IObject* pObject = m_dDebug_FocusObjects[i];
				if (!pObject->Mesh() || !pObject->Mesh()->m_pModel.IsPtrValid())
				{ m_dDebug_FocusObjects.Remove(i); continue; }
			}

			if (!m_dDebug_FocusObjects.IsEmpty())
			{
				TGO::List_SortByDistance(m_dDebug_FocusObjects, Mtx_GetPosition());
				m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[0]->GetID();
			}

			Debug_ObjectCameraUpdate_UpdateFocus();
		}
		break;
	}

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pCharacter)
	{
		if (m_CameraMode == 0)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(pCharacter->inputId, false, false);
		else if (PreviousMode == 0)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(pCharacter->inputId, true, true);
	}
}

















void ICameraControlManager::Debug_SetLockDebugCameraChange(bool LockDebugCameraChange) // FUNCTION: SHH 0x10492c20
{
	m_LockDebugCameraChange = LockDebugCameraChange;
}






void ICameraControlManager::Debug_UpdateObjectCameraTarget(bool Increment) // FUNCTION: SHH 0x10492c40
{
	if (Increment)
	{
		for (int i = 0, nObjects = m_dDebug_FocusObjects.Length(); i < nObjects; i++)
		{
			if (m_Debug_ObjectCameraFocusId == m_dDebug_FocusObjects[i]->GetID())
			{
				if (i == nObjects - 1)
					m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[0]->GetID();
				else
					m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[i + 1]->GetID();

				Debug_ObjectCameraUpdate_UpdateFocus();
				break;
			}
		}
	}

	else
	{
		for (int i = 0, nObjects = m_dDebug_FocusObjects.Length(); i < nObjects; i++)
		{
			if (m_Debug_ObjectCameraFocusId == m_dDebug_FocusObjects[i]->GetID())
			{
				if (i == 0)
					m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[nObjects - 1]->GetID();
				else
					m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[i - 1]->GetID();

				Debug_ObjectCameraUpdate_UpdateFocus();
				break;
			}
		}
	}

}







void ICameraControlManager::Debug_UpdateObjectCameraTarget(int& Index) // FUNCTION: SHH 0x10492e40
{	if (!m_dDebug_FocusObjects.Length())
	{
		Index = 0;
		return;
	}

	Index = MathRange(Index, 0, m_dDebug_FocusObjects.Length() - 1);
	m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[Index]->GetID();
	Debug_ObjectCameraUpdate_UpdateFocus();
}





int ICameraControlManager::Debug_GetObjectCameraTarget() const // FUNCTION: SHH 0x10492f10
{
	for (int i = 0, nFocusObjects = m_dDebug_FocusObjects.Length(); i < nFocusObjects; ++i)
	{
		if (m_Debug_ObjectCameraFocusId == m_dDebug_FocusObjects[i]->GetID())
		{
			return i;
		}
	}
	return 0;
}











void ICameraControlManager::SetCameraLocked(bool value) // FUNCTION: SHH 0x10492f90
{
	if (value && value != m_IsCameraLocked)
	{
		m_LockedCameraMatrix = Mtx_GetWorld();
		m_LockedCameraFOV = m_camData.GetFov();
	}
	else
	{
		TMatrix4 cameraMatrix;

		if (TCamComAnimatedCamera::AnimatedCameraPlaying(true) && m_maxPriority < CAM_PRIO_LD)
		{
			cameraMatrix = TCamComAnimatedCamera::GetAnimatedCameraMatrix();
			m_camData.m_pos = cameraMatrix.rl;

			m_camData.m_foc = cameraMatrix.rl + cameraMatrix.rz;
		}
		else
		{
			m_camData.GetMat(cameraMatrix);
		}
		Mtx_SetWorld(cameraMatrix, true);
	}

	m_IsCameraLocked = value;
}




void ICameraControlManager::SetLockedCameraMatrix(const TMatrix4& LockedMatrix) // FUNCTION: SHH 0x104930d0
{

	m_LockedCameraMatrix = LockedMatrix;

	if (!TGO::Interface_MasterCamera()->Debug_IsCameraLocked() &&
		!TGO::Interface_MasterCamera()->Debug_IsDebugMode())
	{
		if (m_IsCameraLocked)
			Mtx_SetWorld(LockedMatrix, true);
	}
}




float ICameraControlManager::GetFOVForRenderer() // FUNCTION: SHH 0x10493160
{
	if (m_IsFOVTemp)
	{
		m_IsFOVTemp = false;
		return m_LockedCameraFOV;
	}

	if (m_IsCameraLocked)
		return m_LockedCameraFOV;


	if (TGO::Cine_IsCutsceneRunning() && TGO::InTimeFreezeMode())
		return m_LockedCameraFOV;


	return m_camData.GetFov();
}




float ICameraControlManager::GetFOV() // FUNCTION: SHH 0x104931e0
{
	if (m_IsFOVTemp)
		return m_LockedCameraFOV;

	if (m_IsCameraLocked)
		return m_LockedCameraFOV;

	return m_camData.GetFov();
}




void ICameraControlManager::AddScreenShake(IScreenShake* pShake) // FUNCTION: SHH 0x10493240
{

	if (pShake)
	{
		m_activeScreenShakes.Add(pShake);
	}
}




void ICameraControlManager::RemoveScreenShake(IScreenShake* pShake) // FUNCTION: SHH 0x104932d0
{

	if (pShake)
	{
		if (m_activeScreenShakes.Contains(pShake))
		{
			m_activeScreenShakes.RemoveItem(pShake);
		}
	}
}



void ICameraControlManager::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x104933c0
{
	if (IStandard->base.pIF->pDynamicParams->debugTest)
	{
		Log(TString("Changing camera matrix x from %.2f to %.2f (0x%08X)", Mtx_GetWorld().rl.x, input.rl.x, *(unsigned int*)&input.rl.x));
	}








	ASSERTMSG(input.ValidNumbers(), TErrorString("Mtx_SetWorld on object of type %s, id 0x%08x [<%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f>]", GetScriptName(), id, input.rx.x, input.rx.y, input.rx.z, input.ry.x, input.ry.y, input.ry.z, input.rz.x, input.rz.y, input.rz.z, input.rl.x, input.rl.y, input.rl.z));

	const TVector* pVec = &input.rx;
	for (int i = 0; i < 3; ++i)
	{
		float lenSq = pVec->LengthSquared();
		// NOTE: Original uses && instead of || here (R36).
		if (lenSq < 0.96f && lenSq > 1.04f)
		{
			ASSERTMSG(FALSE, "Camera has abnormal scale present");
			TMatrix4 NewInput(input);
			NewInput.Normalize();
			IObject::Mtx_SetWorld(NewInput, bUpdateRigidBodies);
			return;
		}
		++pVec;
	}

	IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
}






void ICameraControlManager::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x104937b0
{

	if (IStandard->base.pIF->pDynamicParams->drawCameras)
	{
		int nCameras = m_dActiveCameras.Length();
		if (nCameras > 0)
		{
			for (int i = 0; i < nCameras; ++i)
				m_dActiveCameras[i].m_camera->RenderCameraDebug();
		}
		else if (m_pDefaultCamera)
			m_pDefaultCamera->RenderCameraDebug();
	}

}





void ICameraControlManager::GetControlInput() // FUNCTION: SHH 0x10493860
{	if (m_IsCameraLocked || m_IsCameraInputLocked)
	{

		m_controlInput.m_bUsingMouse = false;
		m_controlInput.m_moveInput.Zero();
		m_controlInput.m_rotInput.Set(0.0f, 0.0f);
		m_controlInput.m_fovZoom.Set(0.0f, 0.0f);
	}
	else
		m_controlInput.GetInput(m_inputSmoothing);
}





void ICameraControlManager::GetCameraControlData(TCamData& newData) // FUNCTION: SHH 0x10493950
{
	GetControlInput();
	ICameraControl* pPrimary = GetPrimaryCamera();
	m_maxPriority = (ECameraPriority)0;
	if (m_dActiveCameras.Length())
	{
		for (int i = m_dActiveCameras.Length() - 1; i >= 0; --i)
		{
			m_dActiveCameras[i].m_camera->GetCameraData(m_controlInput);
			if (m_maxPriority < m_dActiveCameras[i].m_camera->GetPriority())
				m_maxPriority = m_dActiveCameras[i].m_camera->GetPriority();
		}
	}
	else
	{
		m_pDefaultCamera->GetCameraData(m_controlInput);
		m_maxPriority = m_pDefaultCamera->GetPriority();
	}

	if (m_blender.IsActive() && m_blender.m_from && !m_blender.m_from->m_bTriggered)
	{
		m_blender.m_from->GetCameraData(m_controlInput);
		m_blender.m_from->SetCameraData(m_blender.m_from->GetCameraData());
	}

	ApplyBlending();

	if (m_dActiveCameras.Length())
	{
		for (int i = m_dActiveCameras.Length() - 1; i >= 0; --i)
		{
			m_dActiveCameras[i].m_camera->Event_PostBlendCamera(m_camData);
		}
	}
	else
	{
		m_pDefaultCamera->Event_PostBlendCamera(m_camData);
	}

	if (m_blender.IsActive() && m_blender.m_from && !m_blender.m_from->m_bTriggered)
	{
		m_blender.m_from->Event_PostBlendCamera(m_camData);
	}

	newData = m_camData;

	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer && m_bEnableTraceLineFading)
	{
		TVector focus = TGO::GetChestLocation(pPlayer);
		TCameraUtility::TraceLineFadeObjects(TGO::GetElapsedTimeThisFrame(), focus, newData.m_pos, 12.0f);
	}
}

























void ICameraControlManager::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10493d20
{
	if (m_dActiveCameras.Length())
	{
		for (int i = m_dActiveCameras.Length() - 1; i >= 0; --i)
		{
			m_dActiveCameras[i].m_camera->ReceiveMessage(MessageId, pScriptMessage);
		}
	}
	else
	{
		m_pDefaultCamera->ReceiveMessage(MessageId, pScriptMessage);
	}
}




void ICameraControlManager::SetBlending(ICameraControl* oldPrimary) // FUNCTION: SHH 0x10493db0
{
	ICameraControl* newPrimary = GetPrimaryCamera();

	if (oldPrimary != newPrimary)
	{
		int bestScore = 0;
		TCameraControlBlenderData* bestBlender = 0;

		oldPrimary->FindBestBlender(oldPrimary, newPrimary, bestScore, &bestBlender);
		newPrimary->FindBestBlender(oldPrimary, newPrimary, bestScore, &bestBlender);


		bool bInstant = true;
		if (bestBlender) {
			if (m_blender.IsActive() && m_blender.StillTicking()) {

				m_blender.m_from->Event_BlendFinal(false);
				m_blender.m_to->Event_BlendFinal(true);
			}


			m_blender.Set(bestBlender->m_interpTime, oldPrimary, newPrimary, m_camData);

			bestBlender->m_effectData.m_duration = bestBlender->m_interpTime.GetDuration();


			m_effect.Set(bestBlender->m_effectData);

			bInstant = bestBlender->m_interpTime.GetType() == ITP_NONE;
		} if (bInstant) {
			m_blender.m_from->Event_BlendFinal(false);
			m_blender.m_to->Event_BlendFinal(true);
		}
	}



}



void ICameraControlManager::ApplyBlending() // FUNCTION: SHH 0x10493f80
{

	ICameraControl* pCamera = GetPrimaryCamera();
	m_camData = pCamera->GetCameraData();

	if (m_blender.IsActive())
	{
		m_blender.GetData(m_camData);
	}
}



ICameraControl* ICameraControlManager::GetPrimaryCamera() // FUNCTION: SHH 0x10493fe0
{

	if (m_dActiveCameras.Length())
		return m_dActiveCameras.Back().m_camera;
	else
		return m_pDefaultCamera;

}





bool ICameraControlManager::AddCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x10494040
{





	if (pCamera == m_pDefaultCamera)
	{
		ICameraControl* pPrimary = GetPrimaryCamera();
		if (s_bBlendToNewCamera)
			SetBlending(pPrimary);
		else if (pPrimary != pCamera)
		{
			pPrimary->Event_BlendFinal(false);
			pCamera->Event_BlendFinal(true);
		}

		return true;
	}

	ICameraControl* pPrimary = GetPrimaryCamera();








	ECameraPriority priority = pCamera->GetPriority();
	TArray<TActiveCameraControl>::iterator it = m_dActiveCameras.Begin(), end = m_dActiveCameras.End();



	for (; it != end; ++it) {
		TActiveCameraControl& active = *it;
		if (priority < active.m_camera->GetPriority()) break;
	}



	m_dActiveCameras.Insert(it, TActiveCameraControl(pCamera));


	if (s_bBlendToNewCamera)
		SetBlending(pPrimary);
	else if (pPrimary != pCamera)
	{
		pPrimary->Event_BlendFinal(false);
		pCamera->Event_BlendFinal(true);
	}

	return true;
}



int ICameraControlManager::FindCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x10494280
{

	int index = -1;
	for (int i = 0, nCameras = m_dActiveCameras.Length(); i < nCameras; ++i)
	{
		if (m_dActiveCameras[i].m_camera == pCamera)
		{
			index = i;
			break;
		}
	}
	return index;
}


void ICameraControlManager::RemoveCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x104942f0
{
	int i = FindCamera(pCamera);
	if (i >= 0)
	{
		ICameraControl* pPrimary = GetPrimaryCamera();

		m_dActiveCameras.Remove(i);

		if (s_bBlendToNewCamera)
		{
			SetBlending(pPrimary);
		}
		else
		{
			pPrimary->Event_BlendFinal(false);
			pCamera->Event_BlendFinal(true);
		}
		GetPrimaryCamera()->Reset(0.0f);
	}
}


void ICameraControlManager::Reset(float resetTime) // FUNCTION: SHH 0x10494390
{

	for (int i = 0, num = m_dActiveCameras.Length(); i < num; ++i)
		m_dActiveCameras[i].m_camera->Reset(resetTime);

	m_pDefaultCamera->Reset(resetTime);

	if (m_blender.IsActive())
	{
		m_blender.m_bActive = false;
		m_blender.m_from->Event_BlendFinal(false);
		m_blender.m_to->Event_BlendFinal(true);
	}

	m_activeScreenShakes.Reset();
}




void ICameraControlManager::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10494490
{
	if (!m_dActiveCameras.IsEmpty())
	{
		for (int i = 0, nCameras = m_dActiveCameras.Length(); i < nCameras; ++i)
			m_dActiveCameras[i].m_camera->GetDebugStrings(dStrings);
	}
	else
	{
		m_pDefaultCamera->GetDebugStrings(dStrings);
	}
}




void ICameraControlManager::GetCameraInput(bool& isMouse, TVector& move, TVector2& rot, TVector2& fovZoom, bool bFirstPerson, bool bBuffered, unsigned char eIS) // FUNCTION: SHH 0x10494540
{
	isMouse = false;

	unsigned char CameraInputStream;
	if (eIS < 4)
		CameraInputStream = eIS;
	else
		CameraInputStream = (unsigned char)IStandard->base.pIF->pDynamicParams->inputstream;

	move.x = 0.0f; move.y = 0.0f; move.z = 0.0f;
	rot.x = 0.0f; rot.y = 0.0f;
	fovZoom.x = 0.0f; fovZoom.y = 0.0f;

	TCommandManager* pComMan = static_cast<TCommandManager*>(TCommandManager::GetSingleton());

	const TCommandState& ComUp = pComMan->GetCommandState(CameraInputStream, 0, bBuffered, 0);
	const TCommandState& ComDown = pComMan->GetCommandState(CameraInputStream, 1, bBuffered, 0);
	const TCommandState& ComRight = pComMan->GetCommandState(CameraInputStream, 3, bBuffered, 0);
	const TCommandState& ComLeft = pComMan->GetCommandState(CameraInputStream, 2, bBuffered, 0);
	const TCommandState& CameraX = pComMan->GetCommandState(CameraInputStream, 0x13, bBuffered, 0);
	const TCommandState& CameraY = pComMan->GetCommandState(CameraInputStream, 0x14, bBuffered, 0);

	if (CameraX.m_Info.m_device == 1 || CameraY.m_Info.m_device == 1)
		isMouse = true;

	if (MAbs(ComUp.m_Info.m_value) > 0.0)
		move.z = ComUp.m_Info.m_value;
	else if (MAbs(ComDown.m_Info.m_value) > 0.0)
		move.z = ComDown.m_Info.m_value;

	if (MAbs(ComRight.m_Info.m_value) > 0.0)
		move.x = ComRight.m_Info.m_value;
	else if (MAbs(ComLeft.m_Info.m_value) > 0.0)
		move.x = ComLeft.m_Info.m_value;

	rot.x = CameraX.m_Info.m_value;
	rot.y = CameraY.m_Info.m_value;

	if (IStandard->base.pIF->pDynamicParams->cameraInvertThirdVert)
		rot.y *= -1.0;

	if (IStandard->base.pIF->pDynamicParams->cameraInvertThirdHoriz)
		rot.x *= -1.0;
}




void ICameraControlManager::PrecacheDefaultCameras() // STUB: SHH 0x10494870 -- TArray<TFileName> dSearchBinary ctor not inlined by VC8 /Ob1 with pRes
{
	TArray<TFileName> dSearchBinary;
	TFileName PathFilename("gameinfo\\camera\\*.*", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x29, dSearchBinary))
		{
			for (int i = 0; i < dSearchBinary.Length(); ++i)
			{
				IStandard->base.pIF->pRes->PreCache(dSearchBinary[i], 0x29, 0);
				ICameraControl tempCamera;
				TXMLDataLoader::XML_Deserialize("Camera", tempCamera, dSearchBinary.At(i), true);

				tempCamera.PreCache();
			}
		}
	}

	TArray<TFileName> dSearchText;
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x15, dSearchText))
	{
		for (int i = 0; i < dSearchText.Length(); ++i)
		{
			bool bFound = false;
			for (int j = 0; j < dSearchBinary.Length(); ++j)
			{
				if (StrICmp(dSearchBinary[j].GetFile(REMOVE_EXT), dSearchText[i].GetFile(REMOVE_EXT)) == 0)
					bFound = true;
			}
			if (!bFound)
			{
				IStandard->base.pIF->pRes->PreCache(dSearchText[i], 0x15, 0);
				ICameraControl tempCamera;
				TXMLDataLoader::XML_Deserialize("Camera", tempCamera, dSearchText.At(i), true);
				tempCamera.PreCache();
			}
		}
	}
}



void ICameraControlManager::Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags) // FUNCTION: SHH 0x10494c50
{
	switch (eEvent)
	{
	case MAPEVENT_Unload:
		SetCameraLocked(false);
		m_dActiveCameras.Reset();
		break;
	}
}










void ICameraControlManager::AddDefaultCameras() // STUB: SHH 0x10494c90 -- 1176/1174, 1-register rotation starting at +0xbe after dSearchText ctor
{
	bool bDefaultCameraFound = false;

	m_dActiveCameras.Clear();
	m_dDefaultCameras.Clear();


	TArray<TFileName> dSearch;
	TFileName PathFilename("gameinfo\\camera\\*.*", LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x29, dSearch);
	}

	TArray<TFileName> dSearchText;
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x15, dSearchText))
	{
		for (int i = 0; i < dSearchText.Length(); ++i)
		{
			bool bFound = false;
			for (int j = 0; j < dSearch.Length(); ++j)
			{
				if (StrICmp(dSearch[j].GetFile(REMOVE_EXT), dSearchText[i].GetFile(REMOVE_EXT)) == 0)
					bFound = true;
			}

			if (!bFound)
			{
				dSearch.Add(dSearchText.At(i));
			}
		}
	}

	for (int i = 0; i < dSearch.Length(); ++i)
	{


		ICameraControl* pNewCamera = static_cast<ICameraControl*>(TGO::Object_SpawnBegin(ICameraControl::GetClassScriptDef()));
		ASSERT(pNewCamera);


		TXMLDataLoader::XML_Deserialize("Camera", *pNewCamera, dSearch.At(i), true);

		if (!TGO::Object_SpawnEnd(pNewCamera, NULL, m4Identity, true))
			continue;


		AddDefaultCamera(pNewCamera);


		if (StrICmp("default", pNewCamera->m_name.GetBufPtr()) == 0)
		{
			m_pDefaultCamera = pNewCamera;
			bDefaultCameraFound = true;
		}
	}



	if (!bDefaultCameraFound)
	{


		m_pDefaultCamera = static_cast<ICameraControl*>(TGO::Object_SpawnBegin(ICameraControl::GetClassScriptDef()));
		ASSERT(m_pDefaultCamera);
		m_pDefaultCamera->m_name.Set("default");
		m_pDefaultCamera->AddDefaultPrimaryFocus();
		m_pDefaultCamera->AddComponent(3);
		m_pDefaultCamera->AddComponent(7);

		m_pDefaultCamera->AddComponent(9);

		if (TGO::Object_SpawnEnd(m_pDefaultCamera, NULL, m4Identity, true))
			AddDefaultCamera(m_pDefaultCamera);
		else
			m_pDefaultCamera = NULL;
	}




	InitCombatEffectCamera();
}



void ICameraControlManager::ReloadDefaultCameras() // FUNCTION: SHH 0x10495130
{
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
		return;

	IEngine()->Res()->BeginDebugLock();

	int activeCameraNdx = -1;
	for (int i = 0; i < m_dDefaultCameras.Length(); ++i)
	{
		ICameraControl* pCamera = m_dDefaultCameras[i];
		if (pCamera->m_bTriggered)
		{
			activeCameraNdx = i;
			break;
		}
	}

	for (int i = 0; i < m_dDefaultCameras.Length(); ++i)
	{
		ICameraControl* pCamera = m_dDefaultCameras[i];
		TFileName PathFilename(TString("gameinfo\\camera\\%s.xml", pCamera->m_name.GetBufPtr()), LOWERCASE);
		if (!IEngine()->Res()->QueryResourceExists(PathFilename, 0x15))
			continue;

		pCamera->m_dComponentList.Reset();
		TXMLDataLoader::XML_Deserialize("Camera", *pCamera, PathFilename, false);

		for (int ii = pCamera->m_dComponentList.Length() - 1; ii >= 0; --ii)
		{
			if (pCamera->m_dComponentList[ii].GetData())
				pCamera->m_dComponentList[ii].GetData()->Init(pCamera);
			else
				pCamera->m_dComponentList.Remove(ii);
		}
	}

	for (int i = 0; i < m_dDefaultCameras.Length(); ++i)
	{
		ICameraControl* pCamera = m_dDefaultCameras[i];
		if (i == activeCameraNdx)
		{
			pCamera->UnTrigger();
			pCamera->Trigger();
		}
		else
		{
			pCamera->UnTrigger();
		}
	}

	IEngine()->Res()->EndDebugLock();
}
















void ICameraControlManager::AddDefaultCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x104954a0
{
	m_dDefaultCameras.Add(pCamera);
}




void ICameraControlManager::SetDefaultCamera(ICameraControl* newDefault) // FUNCTION: SHH 0x104954c0
{

	if (!newDefault)
		return;


	if (m_pDefaultCamera)
	{
		m_dDefaultCameras.RemoveItem(m_pDefaultCamera);

		if (m_pDefaultCamera == m_blender.m_from)
		{
			m_blender.m_from = 0;
			m_blender.m_bActive = false;
		}

		TGO::Object_Destroy(m_pDefaultCamera, 0, TGDamage(), false);
		m_pDefaultCamera = 0;
	}


	m_pDefaultCamera = newDefault;
	m_pDefaultCamera->m_priority = CAM_PRIO_NAV;
}



ICameraControl* ICameraControlManager::FindDefaultCamera(const char* queryName) // FUNCTION: SHH 0x104955a0
{
	for (int i = 0, nCameras = m_dDefaultCameras.Length(); i < nCameras; ++i)
	{
		if (StrICmp(m_dDefaultCameras[i]->m_name.GetBufPtr(), queryName) == 0)
		{
			return m_dDefaultCameras[i];
		}
	}

	return 0;
}




void ICameraControlManager::TriggerDefaultCamera(const char* queryName, bool shouldUntriggerAllOthers, bool bSmoothTransition) // FUNCTION: SHH 0x10495630
{
	if (mPendingUnTrigger && StrICmp(queryName, mPendingUnTriggerName) == 0)
	{
		mPendingUnTrigger = false;
		return;
	}





	ICameraControl* pCamera = FindDefaultCamera(queryName);

	s_bBlendToNewCamera = bSmoothTransition;

	if (pCamera)
		SendTrigger(pCamera, false);

	if (shouldUntriggerAllOthers)
	{
		for (int i = 0, num = m_dDefaultCameras.Length(); i < num; ++i)
		{
			if (m_dDefaultCameras[i]->m_bTriggered && m_dDefaultCameras[i] != pCamera)
			{
				SendTrigger(m_dDefaultCameras[i], true);
			}
		}
	}
	else if (mPendingUnTrigger)
	{

		if (mPendingUnTriggerCamera)
		{
			SendTrigger(mPendingUnTriggerCamera, true);
		}
		mPendingUnTrigger = false;
	}



	s_bBlendToNewCamera = true;
}






void ICameraControlManager::UnTriggerDefaultCamera(const char* queryName) // FUNCTION: SHH 0x104957a0
{





	mPendingUnTrigger = true;
	mPendingUnTriggerName = const_cast<char*>(queryName);
	mPendingUnTriggerCamera = FindDefaultCamera(queryName);


}



void ICameraControlManager::PushDefaultCamera(const char* queryName) // FUNCTION: SHH 0x104957e0
{
	int numActive = 0;
	for (int i = 0, num = m_dDefaultCameras.Length(); i < num; ++i)
	{
		if (m_dDefaultCameras[i]->m_bTriggered)
		{
			++numActive;
			if (numActive == 1)
			{
				const char* cameraName = m_dDefaultCameras[i]->GetName();
				m_cameraStack.Push(cameraName);
			}
		}
	}

	ASSERT(numActive == 1);
	TriggerDefaultCamera(queryName, true, true);
}



void ICameraControlManager::PopDefaultCamera() // FUNCTION: SHH 0x104958f0
{
	ASSERT(!m_cameraStack.IsEmpty());
	if (m_cameraStack.Top())
	{
		TriggerDefaultCamera(m_cameraStack.Top(), true, true);
		m_cameraStack.Pop();
	}
}


bool ICameraControlManager::IsDefaultCameraActive(const char* queryName) // FUNCTION: SHH 0x10495980
{
	ICameraControl* pCamera = FindDefaultCamera(queryName);
	return pCamera && pCamera->m_bTriggered;
}



void ICameraControlManager::Prop_SerializeControllerItems(TScriptDef* pScriptDef) // FUNCTION: SHH 0x104959d0
{
	pScriptDef->Prop_Controller_AddNull("None");
	TCamComPrimaryFocusList tCamComPrimaryFocusList;
	TCamComPositioning tCamComPositioning;
	TCamComConstrainDistance tCamComConstrainDistance;
	TCamComConstrainPosition tCamComConstrainPosition;
	TCamComConstrainRotation tCamComConstrainRotation;
	TCamComConstrainFOV tCamComConstrainFOV;
	TCamComControlOrientation tCamComControlOrientation;
	TCamComControlPivot tCamComControlPivot;
	TCamComCollideGeometry tCamComCollideGeometry;
	TCamComSmoothing tCamComSmoothing;
	TCamComFraming tCamComFraming;
	TCamComLookAhead tCamComLookAhead;
	TCamComBlending tCamComBlending;
	TCamComFirstPerson tCamComFirstPerson;
	TCamComAnimatedCamera tCamComAnimatedCamera;
	TCamComOmniNavigation tCamComOmniNavigation;

	pScriptDef->Prop_Controller_Add_("Focus Primary", tCamComPrimaryFocusList, __FILE__, __LINE__)->SetHelpText("List of primary focus objects");
	pScriptDef->Prop_Controller_Add_("Positioning", tCamComPositioning, __FILE__, __LINE__)->SetHelpText("The type of positioning method to use. Most camera controls will use one of these.");
	pScriptDef->Prop_Controller_Add_("Constrain Distance", tCamComConstrainDistance, __FILE__, __LINE__)->SetHelpText("Constrain the distance between the camera and the primary focal point");
	pScriptDef->Prop_Controller_Add_("Constrain Position", tCamComConstrainPosition, __FILE__, __LINE__)->SetHelpText("Constrain the position to any bound type or keyframed rail");
	pScriptDef->Prop_Controller_Add_("Constrain Rotation", tCamComConstrainRotation, __FILE__, __LINE__)->SetHelpText("Constrain the rotation using the orientation of the camera control object or a helper object");
	pScriptDef->Prop_Controller_Add_("Constrain FOV", tCamComConstrainFOV, __FILE__, __LINE__)->SetHelpText("Constrain the FOV");
	pScriptDef->Prop_Controller_Add_("Control Orientation", tCamComControlOrientation, __FILE__, __LINE__)->SetHelpText("Control the orientation using the right stick");
	pScriptDef->Prop_Controller_Add_("Control Pivot", tCamComControlPivot, __FILE__, __LINE__)->SetHelpText("Control the camera pivot using the right stick");
	pScriptDef->Prop_Controller_Add_("Collide Geometry", tCamComCollideGeometry, __FILE__, __LINE__)->SetHelpText("Trace a line from focus to position to check for collision with geometry");
	pScriptDef->Prop_Controller_Add_("Smoothing", tCamComSmoothing, __FILE__, __LINE__)->SetHelpText("Apply smoothing latency to camera motion and fov");
	pScriptDef->Prop_Controller_Add_("Framing", tCamComFraming, __FILE__, __LINE__)->SetHelpText("Frame Focal objects by dollying or fov zooming the camera");
	pScriptDef->Prop_Controller_Add_("Look Ahead", tCamComLookAhead, __FILE__, __LINE__)->SetHelpText("Look ahead of player to reveal more screen space");
	pScriptDef->Prop_Controller_Add_("Blending", tCamComBlending, __FILE__, __LINE__)->SetHelpText("Set blending behavior between two camera control objects");
	pScriptDef->Prop_Controller_Add_("FirstPerson", tCamComFirstPerson, __FILE__, __LINE__)->SetHelpText("First person component");
	pScriptDef->Prop_Controller_Add_("[ignore]", tCamComPrimaryFocusList, __FILE__, __LINE__)->SetHelpText("Do not use.");
	pScriptDef->Prop_Controller_Add_("[AnimatedCamera-ignore]", tCamComAnimatedCamera, __FILE__, __LINE__)->SetHelpText("Component to support camera animations. Do not use.");
	pScriptDef->Prop_Controller_Add_("[OmniNavigation-ignore]", tCamComOmniNavigation, __FILE__, __LINE__)->SetHelpText("Component to support omni navigation camera. Do not use.");
}




#define DESTROY_CAMERA_TRAIT(Id, Component) case Id: if (TraitDestroy.GetData()) Component::Destructor(TraitDestroy.GetData()); TraitDestroy.SetData(0, 0); break;
#define CONSTRUCT_CAMERA_TRAIT(Id, Component) case Id: TraitConstruct.SetData(Id, Component::Constructor()); ASSERT(TraitConstruct.GetData()); break;
void ICameraControlManager::SetTrait(unsigned int nTrait, TCameraControlComponentController& Dst) // FUNCTION: SHH 0x10496030
{
	TCameraControlComponentController& TraitDestroy = Dst;
	switch (TraitDestroy.GetTrait()) {
	case 0: TraitDestroy.SetData(0, 0); break;
		DESTROY_CAMERA_TRAIT(1, TCamComPrimaryFocusList)
		DESTROY_CAMERA_TRAIT(2, TCamComPositioning)
		DESTROY_CAMERA_TRAIT(3, TCamComConstrainDistance)
		DESTROY_CAMERA_TRAIT(4, TCamComConstrainPosition)
		DESTROY_CAMERA_TRAIT(5, TCamComConstrainRotation)
		DESTROY_CAMERA_TRAIT(6, TCamComConstrainFOV)
		DESTROY_CAMERA_TRAIT(7, TCamComControlOrientation)
		DESTROY_CAMERA_TRAIT(8, TCamComControlPivot)
		DESTROY_CAMERA_TRAIT(9, TCamComCollideGeometry)
		DESTROY_CAMERA_TRAIT(10, TCamComSmoothing)
		DESTROY_CAMERA_TRAIT(11, TCamComFraming)
		DESTROY_CAMERA_TRAIT(12, TCamComLookAhead)
		DESTROY_CAMERA_TRAIT(13, TCamComBlending)
		DESTROY_CAMERA_TRAIT(14, TCamComFirstPerson)
		DESTROY_CAMERA_TRAIT(16, TCamComAnimatedCamera)
		DESTROY_CAMERA_TRAIT(17, TCamComOmniNavigation)
	default: TraitDestroy.SetData(0, 0); break;
	}
	TCameraControlComponentController& TraitConstruct = Dst;

	TraitConstruct.SetData(nTrait, 0);

	switch (TraitConstruct.GetTrait()) {
	case 0: TraitConstruct.SetData(0, 0); break;
		CONSTRUCT_CAMERA_TRAIT(1, TCamComPrimaryFocusList)
		CONSTRUCT_CAMERA_TRAIT(2, TCamComPositioning)
		CONSTRUCT_CAMERA_TRAIT(3, TCamComConstrainDistance)
		CONSTRUCT_CAMERA_TRAIT(4, TCamComConstrainPosition)
		CONSTRUCT_CAMERA_TRAIT(5, TCamComConstrainRotation)
		CONSTRUCT_CAMERA_TRAIT(6, TCamComConstrainFOV)
		CONSTRUCT_CAMERA_TRAIT(7, TCamComControlOrientation)
		CONSTRUCT_CAMERA_TRAIT(8, TCamComControlPivot)
		CONSTRUCT_CAMERA_TRAIT(9, TCamComCollideGeometry)
		CONSTRUCT_CAMERA_TRAIT(10, TCamComSmoothing)
		CONSTRUCT_CAMERA_TRAIT(11, TCamComFraming)
		CONSTRUCT_CAMERA_TRAIT(12, TCamComLookAhead)
		CONSTRUCT_CAMERA_TRAIT(13, TCamComBlending)
		CONSTRUCT_CAMERA_TRAIT(14, TCamComFirstPerson)
		CONSTRUCT_CAMERA_TRAIT(16, TCamComAnimatedCamera)
		CONSTRUCT_CAMERA_TRAIT(17, TCamComOmniNavigation)

	default: TraitConstruct.SetData(-1, 0); break;
	} }
#undef CONSTRUCT_CAMERA_TRAIT
#undef DESTROY_CAMERA_TRAIT
// The copy cases repeat the same assertion and typed assignment.
#define COPY_CAMERA_TRAIT(Id, Component) case Id: ASSERT(CopyTraitDst.GetData()); *static_cast<Component*>(CopyTraitDst.GetData()) = static_cast<const Component&>(CopyTraitSrc); break;
void ICameraControlManager::CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst) // STUB: SHH 0x10496d80 // Retail calls TCamComFirstPerson::operator= out of line in case 14; ours expands it (frame 0xa4 vs 0x9c). The other 15 cases match.
{
	const TCameraControlComponentBase& CopyTraitSrc = Src;
	TCameraControlComponentController& CopyTraitDst = Dst;


	SetTrait(Trait, CopyTraitDst); switch (Trait) { default: break;

		COPY_CAMERA_TRAIT(1, TCamComPrimaryFocusList)
		COPY_CAMERA_TRAIT(2, TCamComPositioning)
		COPY_CAMERA_TRAIT(3, TCamComConstrainDistance)
		COPY_CAMERA_TRAIT(4, TCamComConstrainPosition)
		COPY_CAMERA_TRAIT(5, TCamComConstrainRotation)
		COPY_CAMERA_TRAIT(6, TCamComConstrainFOV)
		COPY_CAMERA_TRAIT(7, TCamComControlOrientation)
		COPY_CAMERA_TRAIT(8, TCamComControlPivot)
		COPY_CAMERA_TRAIT(9, TCamComCollideGeometry)
		COPY_CAMERA_TRAIT(10, TCamComSmoothing)
		COPY_CAMERA_TRAIT(11, TCamComFraming)
		COPY_CAMERA_TRAIT(12, TCamComLookAhead)
		COPY_CAMERA_TRAIT(13, TCamComBlending)
		COPY_CAMERA_TRAIT(14, TCamComFirstPerson)
		COPY_CAMERA_TRAIT(16, TCamComAnimatedCamera)
		COPY_CAMERA_TRAIT(17, TCamComOmniNavigation)
	}

}
#undef COPY_CAMERA_TRAIT

void ICameraControlManager::SortCameras() // FUNCTION: SHH 0x10497500
{
	struct TInline
	{
		static int SortCameras(TActiveCameraControl* pCamera1, TActiveCameraControl* pCamera2) // FUNCTION: SHH 0x10497550
		{
			return pCamera1->m_camera->m_priority > pCamera2->m_camera->m_priority;
		}
	};

	ICameraControl* pOldPrimary = GetPrimaryCamera();

	if (m_dActiveCameras.Length())
	{
		typedef int (*TCompare)(const TActiveCameraControl*, const TActiveCameraControl*);
		m_dActiveCameras.Sort(reinterpret_cast<TCompare>(TInline::SortCameras));
	}
	SetBlending(pOldPrimary);
}







void ICameraControlManager::InitCombatEffectCamera() // FUNCTION: SHH 0x10497580
{
	ICameraControl* pCamera = FindDefaultCamera("combateffect");
	if (pCamera)
		pCamera->m_priority = CAM_PRIO_SPECIAL;
}





void ICameraControlManager::SetCombatEffectCamera(bool bOn, float zoomLevel, float distVsFOV, float interpTime, bool bIncludePlayer, float playerYOff, ICharacter* pEnemy, float enemyYOff, float maxRelDegrees) // STUB: SHH 0x104975b0 // Matches with a converting `template <class U> IInstancePtr<T>& operator=(U* rhs) { m_data = rhs ? rhs->GetID() : -1; return *this; }` (no IInstance* local) beside operator=(T*) in IInstancePtr.hpp; that template breaks TObjectPoint::InitObjects 0x10479110.
{
	ICameraControl* pCamera = FindDefaultCamera("combateffect");

	if (pCamera && bOn != pCamera->m_bTriggered)
	{



	if (bOn)
	{

		TCameraControlComponentBase* pComp = pCamera->FindComponent(1);

		TCamComPrimaryFocusList* pFocusList = static_cast<TCamComPrimaryFocusList*>(pComp);
		pFocusList->m_dFocusList.Clear();
		if (bIncludePlayer)
		{
			TPrimaryFocus pf;
			IObject* pPlayer = TGO::GetPlayer();
			pf.m_point.m_pObject = pPlayer;
			pf.m_point.m_objId = pPlayer->GetID();
			pf.m_point.m_offset.Get().y = playerYOff;
			pFocusList->m_dFocusList.Add(pf);
		}

		if (pEnemy)
		{
			TPrimaryFocus pf;
			pf.m_point.m_pObject = pEnemy;
			pf.m_point.m_objId = pEnemy->GetID();
			pf.m_point.m_offset.Get().y = enemyYOff;
			pFocusList->m_dFocusList.Add(pf);
		}
		if (bIncludePlayer && pEnemy)
		{
			TPrimaryFocus& pf0 = pFocusList->m_dFocusList[0];
			TPrimaryFocus& pf1 = pFocusList->m_dFocusList[1];
			pf0.m_point.Update();
			pf1.m_point.Update();




			TVector p0; pf0.m_point.GetPoint(p0);
			TVector p1; pf1.m_point.GetPoint(p1);
			TVector camPos = m_camData.m_pos;
			p0.y = p1.y = camPos.y = 0.0f;

			TVector mid = (p0 + p1) * 0.5f;
			TVector toCam = mid - camPos; toCam.Normalize();
			TVector between = p1 - p0; between.Normalize();
			float dot = between.x * toCam.x + between.y * toCam.y + between.z * toCam.z;
			float angle = 90.0f - (acosf(MClamp(MAbs(dot), -1.0f, 1.0f)) * 57.29578f);

			if (angle > maxRelDegrees)
				return;
		}


		pComp = pCamera->FindComponent(11);
		TCamComFraming* pFraming = static_cast<TCamComFraming*>(pComp);
		pFraming->m_distVsFov = distVsFOV;
		pFraming->m_frameSize = zoomLevel;
		pComp = pCamera->FindComponent(13);
		TCamComBlending* pBlending = static_cast<TCamComBlending*>(pComp);
		TCameraControlBlenderData& blendData = pBlending->m_dBlenderList[0];
		blendData.m_interpTime.Set(ITP_FASTSLOW, interpTime);
	}
	SendTrigger(pCamera, !bOn); } }




void ICameraControlManager::TickCombatEffectCamera(float elapsed) // FUNCTION: SHH 0x10497d60
{
}























// The macro expands one component type per line in the controller.
#define CAMERA_COMPONENT(Name) \
	if (!StrICmp(name, TCamCom##Name::XML_GetName())) \
	{ \
		TCameraControlComponentBase* p = new TCamCom##Name; \
		p->XML_Serialize(f); \
		return p; \
	}
TCameraControlComponentBase* ICameraControlManager::SetupInstanceController(TXMLPropertyFormatter& f, const char* name) // FUNCTION: SHH 0x10497d70
{
	CAMERA_COMPONENT(PrimaryFocusList)
	CAMERA_COMPONENT(Positioning)
	CAMERA_COMPONENT(ConstrainDistance)
	CAMERA_COMPONENT(ConstrainPosition)
	CAMERA_COMPONENT(ConstrainRotation)
	CAMERA_COMPONENT(ConstrainFOV)
	CAMERA_COMPONENT(ControlOrientation)
	CAMERA_COMPONENT(ControlPivot)
	CAMERA_COMPONENT(CollideGeometry)
	CAMERA_COMPONENT(Smoothing)
	CAMERA_COMPONENT(Framing)
	CAMERA_COMPONENT(LookAhead)
	CAMERA_COMPONENT(Blending)
	CAMERA_COMPONENT(FirstPerson)
	CAMERA_COMPONENT(AnimatedCamera)
	CAMERA_COMPONENT(OmniNavigation)
	return 0;
}






INSTANCE_IMPLEMENT(ICameraControl, IEntity) // FUNCTION: SHH 0x10498650 // FUNCTION: SHH 0x10498660 // FUNCTION: SHH 0x10498670 // FUNCTION: SHH 0x10498680 // FUNCTION: SHH 0x10498690




ICameraControl::ICameraControl() // FUNCTION: SHH 0x104986d0
{
	managerFlags |= MANAGERFLAG_UNK80 | 0x80000;
	m_bTriggered = false;
	m_controlledTriggerCount = 0;
	m_preset = 0;
	m_oldPreset = -1;
	m_bFirstTime = true;
	m_priority = CAM_PRIO_LD;

	m_timerGroup = 25;
}

ICameraControl::~ICameraControl() // FUNCTION: SHH 0x104987e0
{
	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		if (m_dComponentList[i].GetData())
		{
			ICameraControlManager::GetCameraControlManager()->SetTrait(-1, m_dComponentList[i]);
		}
	}

	m_dComponentList.Clear();




	ClearAndDelete(dComponentList);

}

bool ICameraControl::Init() // FUNCTION: SHH 0x10498930
{




	bool bAddAnimatedCamera = true;

	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		TCamComAnimatedCamera* pAnimatedCamera = rtti_cast<TCamComAnimatedCamera>(m_dComponentList[i].GetData());

		if (pAnimatedCamera)
		{
			bAddAnimatedCamera = false;
			break;
		}
	}
	if (bAddAnimatedCamera)

		AddComponent(0x10); // TCamComAnimatedCamera::GetComponentId



	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->Init(this);
		else
			m_dComponentList.Remove(i);
	}
	return IEntity::Init();
}

// FUNCTION: SHH 0x1049f830 ??_EICameraControl@@UAEPAXI@Z

void ICameraControl::PreCache() // FUNCTION: SHH 0x10498a60
{


	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->PreCache(this);
	}
}



void ICameraControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10498af0
{
	if (m_bTriggered)
		m_elapsed += params.elapsed;
}








int ICameraControl::SlayEd_Tick(float elapsed) // FUNCTION: SHH 0x10498b30
{
	int flags = 0;
	if (CheckForPresetSwitch())
		flags |= 2;
	return IInstance::SlayEd_Tick(elapsed) | flags;
}
bool ICameraControl::ValidTouch(IObject* pObject) // FUNCTION: SHH 0x10498b80
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	return pCharacter == TGO::GetPlayer();
}


void ICameraControl::Trigger() // FUNCTION: SHH 0x10498bb0
{
	if (!m_bTriggered)
	{



		bool bAdded = TGO::GetCameraManager()->AddCamera(this);
		if (bAdded)
		{
			TriggerComponents();

			m_bFirstTime = true;
			m_bTriggered = true;
			m_elapsed = 0.0f;
		}
	}
}


void ICameraControl::TriggerComponents() // FUNCTION: SHH 0x10498c20
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		m_dComponentList[i].GetData()->Trigger();
	}
}



void ICameraControl::UnTrigger() // FUNCTION: SHH 0x10498c90
{
	if (m_bTriggered)
	{



		TGO::GetCameraManager()->RemoveCamera(this);
		UnTriggerComponents();
		m_bTriggered = false;
	}
}



void ICameraControl::UnTriggerComponents() // FUNCTION: SHH 0x10498ce0
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		m_dComponentList[i].GetData()->UnTrigger();
	}
}



void ICameraControl::ControlledTrigger(ICameraControlTriggerBound* pCameraControlTriggerBound) // FUNCTION: SHH 0x10498d50
{
	++m_controlledTriggerCount;
	if (m_controlledTriggerCount == 1)
		Trigger();
}


void ICameraControl::ControlledUnTrigger(ICameraControlTriggerBound* pCameraControlTriggerBound) // FUNCTION: SHH 0x10498d90
{
	--m_controlledTriggerCount;
	if (m_controlledTriggerCount == 0)
		UnTrigger();
}


void ICameraControl::Prop_Serialize() // FUNCTION: SHH 0x10498dd0
{

	GetClassScriptDef()->Prop_AddDrp("Preset", reinterpret_cast<unsigned int&>(m_preset), 0, g_pPresetDesc, 9)->SetHelpText("Switch to a preset (all current settings will be lost when you switch this)")->nSlayEdPropType = 0x102;


	GetClassScriptDef()->Prop_ControllerList_Begin_("Component", reinterpret_cast<TArray<TControllerInterface<int, void> >&>(m_dComponentList), ICameraControlManager::GetCameraControlManager()->Prop_SerializeNumberOfControllerItems(), 0, __FILE__, __LINE__);
	ICameraControlManager::GetCameraControlManager()->Prop_SerializeControllerItems(GetClassScriptDef());
	GetClassScriptDef()->Prop_Controller_End();

	IObject::Prop_Serialize();















}


struct TCameraControlController
{
	TCameraControlComponentBase* operator()(TXMLPropertyFormatter& f, const char* name) const { return ICameraControlManager::GetCameraControlManager()->SetupInstanceController(f, name); }
};





void ICameraControl::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10498eb0
{








	formatter.XML_Attr("Name", m_name);
	formatter.XML_Attr("Priority", priority);


	formatter.XML_ElementInstanceList(TCameraControlController(), dComponentList, INT_MAX);

	if (formatter.XML_IsReading())
	{
		m_priority = GetPriorityByString(priority.GetBufPtr());

		for (int i = 0; i < dComponentList.Length(); ++i)
		{
			m_dComponentList.Add(TCameraControlComponentController());
			ICameraControlManager::GetCameraControlManager()->CopyTrait(dComponentList[i]->GetComponentId(), *dComponentList[i], m_dComponentList.Back());
		}
	}






}




void ICameraControl::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10499070
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->ReceiveMessage(MessageId, pScriptMessage);
	}
}





void ICameraControl::AddDefaultPrimaryFocus() // FUNCTION: SHH 0x10499110
{
	TCamComPrimaryFocusList* pFocusList = rtti_cast<TCamComPrimaryFocusList>(AddComponent(1));
	TPrimaryFocus foc;
	foc.m_point.m_offset.m_v.y = 60.0f;
	pFocusList->m_dFocusList.Add(foc);
}




void ICameraControl::AddDefaultPositioning(int type) // FUNCTION: SHH 0x104991b0
{
	TCamComPositioning* pPositioning = rtti_cast<TCamComPositioning>(AddComponent(2));
	pPositioning->m_type = type;
}




bool ICameraControl::CheckForPresetSwitch() // FUNCTION: SHH 0x104991f0
{
	bool bSwitched = false;
	if (m_preset != m_oldPreset && (m_dComponentList.IsEmpty() || m_oldPreset != -1))
	{


		m_dComponentList.Clear();

		switch (m_preset) {
		case 0: break; // <Custom>
		case 1: // Point
			AddDefaultPositioning(m_preset);
			break;

		case 2: // Point Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			break;








		case 3: // Horizon Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			AddComponent(3);
			break;

		case 4: // Orientation Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			AddComponent(3);
			break;

		case 5: // Rail
			AddDefaultPositioning(m_preset);
			break;

		case 6: // Rail Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			break;

		case 7: // Rail Anim
			AddDefaultPositioning(m_preset);
			break;






		case 8: // Rail Anim Tracking
			AddDefaultPrimaryFocus();
			AddDefaultPositioning(m_preset);
			break;
		}

		bSwitched = true;
	}
	m_oldPreset = m_preset;
	return bSwitched;
}

void ICameraControl::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10499420
{
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_all));
	dList.Add(new TInstRenderDataSprite("Camera", 32.0f));
	for (int i = 0, len = m_dComponentList.Length(); i < len; ++i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->SlayEd_QueryDrawInfo(dList, this);
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
}





bool ICameraControl::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10499700
{
	bool bResult = IEntity::GetDebugWatchInfo(dList, mode, worldOrigin);
	return bResult;
}














void ICameraControl::GetCameraData(TControlInput& input) // FUNCTION: SHH 0x10499730
{ ASSERT(m_camData.m_foc.ValidNumbers() && m_camData.m_pos.ValidNumbers());

	static bool s_bDebugLog = false;
	if (s_bDebugLog)
	{


		Log(TString("ICameraControl::GetCameraData: original camData: pos=<%.3f %.3f %.3f> fov=%.3f", m_camData.m_pos.x, m_camData.m_pos.y, m_camData.m_pos.z, m_camData.m_fov));
	}

	m_camData.m_elapsed = TGO::InTimeFreezeMode() ? TGO::Time_GetModifiedElapsed() : TGO::GetElapsedTimeThisFrame();
	if (TGO::IsGameFrozen() && !TGO::IsFrozenTimeStepped())
	{
		input.m_moveInput.Zero();
		input.m_rotInput.Set(0.0f, 0.0f);
		input.m_fovZoom.Set(0.0f, 0.0f);
		input.m_bUsingMouse = false;

		m_camData.m_elapsed = 0.0f;
	}

	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
		{
			m_dComponentList[i].GetData()->ModifyCameraData(m_camData, input, m_bFirstTime);
			ASSERT(m_camData.m_foc.ValidNumbers() && m_camData.m_pos.ValidNumbers());


			if (s_bDebugLog)
			{




				Log(TString("  ICameraControl::GetCameraData: after %s: pos=<%.3f %.3f %.3f> foc=<%.3f %.3f %.3f> fov=%.3f", m_dComponentList[i].GetData()->XML_GetInstName(), m_camData.m_pos.x, m_camData.m_pos.y, m_camData.m_pos.z, m_camData.m_foc.x, m_camData.m_foc.y, m_camData.m_foc.z, m_camData.m_fov));
			}
		}
	}


	if (s_bDebugLog)
	{


		Log(TString("ICameraControl::GetCameraData: final camData: pos=<%.3f %.3f %.3f> fov=%.3f", m_camData.m_pos.x, m_camData.m_pos.y, m_camData.m_pos.z, m_camData.m_fov));
	}


	ASSERT(m_camData.m_foc.ValidNumbers() && m_camData.m_pos.ValidNumbers());



	NormalizeCameraData();

















	m_bFirstTime = false;
}


void ICameraControl::Event_PostBlendCamera(const TCamData& camData) // FUNCTION: SHH 0x10499d90
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
		{
			m_dComponentList[i].GetData()->PostBlendCameraData(camData);
		}
	}
}



void ICameraControl::Event_BlendFinal(bool BlendingIn) // FUNCTION: SHH 0x10499e20
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
		{
			m_dComponentList[i].GetData()->BlendFinal(BlendingIn);
		}
	}
}



TCameraControlComponentBase* ICameraControl::AddComponent(unsigned int trait) // FUNCTION: SHH 0x10499eb0
{

	m_dComponentList.Add(TCameraControlComponentController());
	ICameraControlManager::GetCameraControlManager()->SetTrait(trait, m_dComponentList.Back());
	return m_dComponentList.Back().GetData();
}


void ICameraControl::AddComponent(unsigned int Trait, TCameraControlComponentBase* pComponent) // FUNCTION: SHH 0x10499fa0
{
	m_dComponentList.Add(TCameraControlComponentController());
	m_dComponentList.Back().SetData(Trait, pComponent);
}



bool ICameraControl::GetComponents(unsigned int trait, TArray<TCameraControlComponentBase*>& dList) // FUNCTION: SHH 0x1049a040
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		if (m_dComponentList[i].GetTrait() == trait)
			dList.Add(m_dComponentList[i].GetData());
	return !dList.IsEmpty();
}



void ICameraControl::Reset(float resetTime) // FUNCTION: SHH 0x1049a0f0
{
	m_bFirstTime = true;

	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		m_dComponentList[i].GetData()->Reset(m_camData, resetTime);
}


void ICameraControl::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x1049a180
{



	TString str("  %s - '%s'", GetName(), g_pPresetDesc[m_preset]);
	dStrings.Add(TColorString(g_colorYellow, str));

	{
		TVector camPos = TGO::GetCamera()->Mtx_GetWorld().rl;
		TMatrix4 mtxPlayer = TGO::GetPlayer()->Mtx_GetWorld();


		TMatrix4 mtxInverse; Matrix4Inverse(&mtxInverse, &mtxPlayer);
		TVector dist; Matrix4Transform(&dist, &mtxInverse, &camPos);

		TString TempString("  Distance from player: <%.3f %.3f %.3f>", dist.x, dist.y, dist.z);
		dStrings.Add(TColorString(g_colorGreen, TempString));
	}

	str.Set("  %s", *m_camData.GetDebugString());
	dStrings.Add(TColorString(g_colorYellow, str));
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		m_dComponentList[i].GetData()->GetDebugStrings(dStrings);

}



void ICameraControl::RenderCameraDebug() // FUNCTION: SHH 0x1049a5c0
{

	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		m_dComponentList[i].GetData()->RenderCameraDebug();

}




void ICameraControl::FindBestBlender(ICameraControl* from, ICameraControl* to, int& bestScore, TCameraControlBlenderData** bestBlender) // FUNCTION: SHH 0x1049a630
{
	TArray<TCameraControlComponentBase*> dList;
	GetComponents(13, dList);
	for (int i = 0, nComponents = dList.Length(); i < nComponents; ++i)
	{
		TCamComBlending* pBlender = rtti_cast<TCamComBlending>(dList[i]);
		pBlender->FindBestBlender(from, to, bestScore, bestBlender);
	}
}



TCameraControlComponentBase* ICameraControl::FindComponent(int CameraId) // FUNCTION: SHH 0x1049a6f0
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (CameraId == m_dComponentList[i].GetData()->GetComponentId())
			return m_dComponentList[i].GetData();
	}

	return 0;
}



const char* ICameraControl::GetName() // FUNCTION: SHH 0x1049a790
{

	if (m_name.IsEmpty())
	{
		return m_instanceName.ToCharPtr();
	}
	else
	{
		return m_name.GetBufPtr();
	}


}

ECameraPriority ICameraControl::GetPriorityByString(const char* priority) // FUNCTION: SHH 0x1049a800
{
	static const char* const priorityNames[] = { "Default", "Navigation", "Level Designer", "Special", 0 }; // Name reconstructed from the table's use.
	for (int i = 0; priorityNames[i]; ++i)
	{
		if (StrICmp(priority, priorityNames[i]) == 0)
			return static_cast<ECameraPriority>(i);
	}

	return CAM_PRIO_NAV;
}
void ICameraControl::NormalizeCameraData() // FUNCTION: SHH 0x1049a850
{
	TVector direction = m_camData.m_foc - m_camData.m_pos; // Local name reconstructed from its use.
	direction.Normalize();
	m_camData.m_foc = m_camData.m_pos + direction;
}







INSTANCE_IMPLEMENT(ICameraControlHelper, IEntity) // FUNCTION: SHH 0x1049a8d0 // FUNCTION: SHH 0x1049a8e0 // FUNCTION: SHH 0x1049a8f0 // FUNCTION: SHH 0x1049a900 // FUNCTION: SHH 0x1049a910




ICameraControlHelper::ICameraControlHelper() // FUNCTION: SHH 0x1049a950
{
	m_pCameraControl = 0;
	m_timerGroup = 25;
}



ICameraControlHelper::~ICameraControlHelper() // FUNCTION: SHH 0x1049a9d0
{
}


bool ICameraControlHelper::Init() // FUNCTION: SHH 0x1049a9f0
{
    m_helperBound.Init(this);
    return IObject::Init();
}

void ICameraControlHelper::Prop_Serialize() // FUNCTION: SHH 0x1049aa20
{
	GetClassScriptDef()->Prop_AddGrp_("Helper Bound", m_helperBound, 0, __FILE__, __LINE__);

	IObject::Prop_Serialize();
}



bool ICameraControlHelper::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1049aab0
{
    return IObject::GetDebugWatchInfo(dList, mode, worldOrigin);
}


















TString ICameraControlHelper::GetDebugString() // FUNCTION: SHH 0x1049ac10
{
    return m_helperBound.GetDebugString();
}

#include "TProperty.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"

// FUNCTION: SHH 0x104a0930 ??4?$TArray@UTPrimaryFocus@@@@QAEAAU0@ABU0@@Z
template TArray<TPrimaryFocus>& TArray<TPrimaryFocus>::operator=(TArray<TPrimaryFocus> const&);
// FUNCTION: SHH 0x104a0a10 ?Clear@?$TArray@UTPrimaryFocus@@@@QAEXXZ
template void TArray<TPrimaryFocus>::Clear();
// FUNCTION: SHH 0x104a0ad0 ??4?$TArray@UTCameraControlBlenderData@@@@QAEAAU0@ABU0@@Z
template TArray<TCameraControlBlenderData>& TArray<TCameraControlBlenderData>::operator=(TArray<TCameraControlBlenderData> const&);
// FUNCTION: SHH 0x104a0f90 ?Add@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEHABU?$IInstancePtr@UIScreenShake@@@@@Z
template int TArray<IInstancePtr<IScreenShake> >::Add(IInstancePtr<IScreenShake> const&);
// FUNCTION: SHH 0x104a1130 ?Contains@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QBE_NABU?$IInstancePtr@UIScreenShake@@@@@Z // The IInstancePtr array equality path differs.
template bool TArray<IInstancePtr<IScreenShake> >::Contains(IInstancePtr<IScreenShake> const&)const ;
// FUNCTION: SHH 0x104a2040 ??0?$TArray@UTCameraControlComponentController@@@@QAE@XZ
template TArray<TCameraControlComponentController>::TArray();
// FUNCTION: SHH 0x104a20c0 ??1?$TArray@UTCameraControlComponentController@@@@UAE@XZ
template TArray<TCameraControlComponentController>::~TArray();
// FUNCTION: SHH 0x104a21c0 ?Clear@?$TArray@UTCameraControlComponentController@@@@QAEXXZ
template void TArray<TCameraControlComponentController>::Clear();
// FUNCTION: SHH 0x104a2250 ?Reset@?$TArray@UTCameraControlComponentController@@@@QAEXXZ
template void TArray<TCameraControlComponentController>::Reset();
// FUNCTION: SHH 0x104a2310 ?OnHeapSwitch@?$TArray@UTCameraControlComponentController@@@@UAEXXZ
template void TArray<TCameraControlComponentController>::OnHeapSwitch();
// FUNCTION: SHH 0x104a2350 ?OnHeapReset@?$TArray@UTCameraControlComponentController@@@@UAEXXZ
template void TArray<TCameraControlComponentController>::OnHeapReset();
// FUNCTION: SHH 0x104a2420 ?Add@?$TArray@UTCameraControlComponentController@@@@QAEHABUTCameraControlComponentController@@@Z
template int TArray<TCameraControlComponentController>::Add(TCameraControlComponentController const&);
// FUNCTION: SHH 0x104a25e0 ?Remove@?$TArray@UTCameraControlComponentController@@@@QAE_NH@Z
template bool TArray<TCameraControlComponentController>::Remove(int);
// FUNCTION: SHH 0x104a28a0 ?Add@?$TArray@UTFileName@@@@QAEHABUTFileName@@@Z // The retail TFileName insertion move and unwind path differs.
template int TArray<TFileName>::Add(TFileName const&);
// FUNCTION: SHH 0x104a3830 ??$ClearAndDelete@U?$TArray@PAUTCameraControlComponentBase@@@@@@YAXAAU?$TArray@PAUTCameraControlComponentBase@@@@@Z
template void ClearAndDelete<TArray<TCameraControlComponentBase*> >(TArray<TCameraControlComponentBase*>&);
// FUNCTION: SHH 0x104a3a50 ??$rtti_cast@UTCamComPositioning@@@@YAPAUTCamComPositioning@@PAUTRTTI@@@Z
template TCamComPositioning* rtti_cast<TCamComPositioning>(TRTTI*);
// FUNCTION: SHH 0x104a3ac0 ??$rtti_cast@UTCamComBlending@@@@YAPAUTCamComBlending@@PAUTRTTI@@@Z
template TCamComBlending* rtti_cast<TCamComBlending>(TRTTI*);
// FUNCTION: SHH 0x104a3f20 ?Reset@?$TArray@UTPrimaryFocus@@@@QAEXXZ
template void TArray<TPrimaryFocus>::Reset();
// FUNCTION: SHH 0x104a4010 ?Add@?$TArray@UTPrimaryFocus@@@@QAEXABU1@@Z
template void TArray<TPrimaryFocus>::Add(TArray<TPrimaryFocus> const&);
// FUNCTION: SHH 0x104a40a0 ?Reset@?$TArray@UTCameraControlBlenderData@@@@QAEXXZ
template void TArray<TCameraControlBlenderData>::Reset();
// FUNCTION: SHH 0x104a4160 ?Add@?$TArray@UTCameraControlBlenderData@@@@QAEXABU1@@Z
template void TArray<TCameraControlBlenderData>::Add(TArray<TCameraControlBlenderData> const&);
// FUNCTION: SHH 0x104a4350 ?Idx@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QBEHABU?$IInstancePtr@UIScreenShake@@@@@Z // The IInstancePtr array lookup comparison differs.
template int TArray<IInstancePtr<IScreenShake> >::Idx(IInstancePtr<IScreenShake> const&)const ;
// FUNCTION: SHH 0x104a4480 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@AAEXXZ
template void TArray<IInstancePtr<IScreenShake> >::MoveToNewBuffer();
// FUNCTION: SHH 0x104a4f10 ?At@?$TArray@UTCameraControlComponentController@@@@QAEAAUTCameraControlComponentController@@H@Z
template TCameraControlComponentController& TArray<TCameraControlComponentController>::At(int);
// FUNCTION: SHH 0x104a5000 ?Erase@?$TArray@UTCameraControlComponentController@@@@QAEXPAUTCameraControlComponentController@@0@Z
template void TArray<TCameraControlComponentController>::Erase(TCameraControlComponentController*, TCameraControlComponentController*);
// FUNCTION: SHH 0x104a50e0 ?Expand@?$TArray@UTCameraControlComponentController@@@@AAEXH@Z
template void TArray<TCameraControlComponentController>::Expand(int);
// FUNCTION: SHH 0x104a5180 ?MoveToNewBuffer@?$TArray@UTCameraControlComponentController@@@@AAEXXZ
template void TArray<TCameraControlComponentController>::MoveToNewBuffer();
// FUNCTION: SHH 0x104a5200 ??$Destroy@PAUTCameraControlComponentController@@@opt@@YAXPAUTCameraControlComponentController@@0@Z
template void opt::Destroy<TCameraControlComponentController*>(TCameraControlComponentController*, TCameraControlComponentController*);
// FUNCTION: SHH 0x104a5940 ?MoveToNewBuffer@?$TArray@UTFileName@@@@AAEXXZ // The retail TFileName element movement path differs.
template void TArray<TFileName>::MoveToNewBuffer();
// FUNCTION: SHH 0x104a6bb0 ??$Add@PBUTPrimaryFocus@@@?$TArray@UTPrimaryFocus@@@@QAEXPBUTPrimaryFocus@@0@Z
template void TArray<TPrimaryFocus>::Add<TPrimaryFocus const*>(TPrimaryFocus const*, TPrimaryFocus const*);
// FUNCTION: SHH 0x104a6bf0 ??$Add@PBUTCameraControlBlenderData@@@?$TArray@UTCameraControlBlenderData@@@@QAEXPBUTCameraControlBlenderData@@0@Z
template void TArray<TCameraControlBlenderData>::Add<TCameraControlBlenderData const*>(TCameraControlBlenderData const*, TCameraControlBlenderData const*);
// FUNCTION: SHH 0x104a6d50 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IScreenShake> >::SetAllocLength(int);
// FUNCTION: SHH 0x104a74c0 ??4?$TArray@UTCameraControlComponentController@@@@QAEAAU0@ABU0@@Z
template TArray<TCameraControlComponentController>& TArray<TCameraControlComponentController>::operator=(TArray<TCameraControlComponentController> const&);
// FUNCTION: SHH 0x104a75a0 ?SetAllocLength@?$TArray@UTCameraControlComponentController@@@@QAEXH@Z
template void TArray<TCameraControlComponentController>::SetAllocLength(int);
// FUNCTION: SHH 0x104a7710 ?Allocate@?$TArray@UTCameraControlComponentController@@@@CAPAUTCameraControlComponentController@@H@Z
template TCameraControlComponentController* TArray<TCameraControlComponentController>::Allocate(int);
// FUNCTION: SHH 0x104a7c60 ?SetAllocLength@?$TArray@UTFileName@@@@QAEXH@Z // The retail TFileName element construction path differs.
template void TArray<TFileName>::SetAllocLength(int);
// FUNCTION: SHH 0x104a9360 ??$Move@PAU?$IInstancePtr@UIScreenShake@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIScreenShake@@@@00@Z
template void opt::Move<IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*>(IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*, IInstancePtr<IScreenShake>*);
// FUNCTION: SHH 0x104a94e0 ?Add@?$TArray@UTCameraControlComponentController@@@@QAEXABU1@@Z
template void TArray<TCameraControlComponentController>::Add(TArray<TCameraControlComponentController> const&);
// FUNCTION: SHH 0x104a9e30 ??$Add@PBUTCameraControlComponentController@@@?$TArray@UTCameraControlComponentController@@@@QAEXPBUTCameraControlComponentController@@0@Z
template void TArray<TCameraControlComponentController>::Add<TCameraControlComponentController const*>(TCameraControlComponentController const*, TCameraControlComponentController const*);
// FUNCTION: SHH 0x104aa710 ?CreateInstance@?$TScriptDefTemplate@UICameraControl@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICameraControl>::CreateInstance();
// FUNCTION: SHH 0x104aa890 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControl@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ICameraControl>::GetTypeInfo();
// FUNCTION: SHH 0x104aa8c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControl@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICameraControl>::CreateDefaultInstance();
// FUNCTION: SHH 0x104a3c40 ??_G?$TArray@UTCameraControlComponentController@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104a11c0 ??0?$TArray@UTActiveCameraControl@@@@QAE@XZ
template TArray<TActiveCameraControl>::TArray();
// FUNCTION: SHH 0x104a1240 ??1?$TArray@UTActiveCameraControl@@@@UAE@XZ
template TArray<TActiveCameraControl>::~TArray();
// FUNCTION: SHH 0x104a1340 ?Clear@?$TArray@UTActiveCameraControl@@@@QAEXXZ
template void TArray<TActiveCameraControl>::Clear();
// FUNCTION: SHH 0x104a13d0 ?Reset@?$TArray@UTActiveCameraControl@@@@QAEXXZ
template void TArray<TActiveCameraControl>::Reset();
// FUNCTION: SHH 0x104a1490 ?OnHeapSwitch@?$TArray@UTActiveCameraControl@@@@UAEXXZ
template void TArray<TActiveCameraControl>::OnHeapSwitch();
// FUNCTION: SHH 0x104a14d0 ?OnHeapReset@?$TArray@UTActiveCameraControl@@@@UAEXXZ
template void TArray<TActiveCameraControl>::OnHeapReset();
// FUNCTION: SHH 0x104a19e0 ?Remove@?$TArray@UTActiveCameraControl@@@@QAE_NH@Z
template bool TArray<TActiveCameraControl>::Remove(int);
// FUNCTION: SHH 0x104a1a50 ?Sort@?$TArray@UTActiveCameraControl@@@@QAEXP6AHPBUTActiveCameraControl@@0@Z@Z
template void TArray<TActiveCameraControl>::Sort(int (__cdecl*)(TActiveCameraControl const*, TActiveCameraControl const*));
// FUNCTION: SHH 0x104a4560 ?At@?$TArray@UTActiveCameraControl@@@@QAEAAUTActiveCameraControl@@H@Z
template TActiveCameraControl& TArray<TActiveCameraControl>::At(int);
// FUNCTION: SHH 0x104a4650 ?Erase@?$TArray@UTActiveCameraControl@@@@QAEXPAUTActiveCameraControl@@0@Z
template void TArray<TActiveCameraControl>::Erase(TActiveCameraControl*, TActiveCameraControl*);
// FUNCTION: SHH 0x104a4740 ?Sort@?$TArray@UTActiveCameraControl@@@@QAEXHHP6AHPBUTActiveCameraControl@@0@Z@Z
template void TArray<TActiveCameraControl>::Sort(int, int, int (__cdecl*)(TActiveCameraControl const*, TActiveCameraControl const*));
// FUNCTION: SHH 0x104a4850 ?Expand@?$TArray@UTActiveCameraControl@@@@AAEXH@Z
template void TArray<TActiveCameraControl>::Expand(int);
// FUNCTION: SHH 0x104a48f0 ?MoveToNewBuffer@?$TArray@UTActiveCameraControl@@@@AAEXXZ
template void TArray<TActiveCameraControl>::MoveToNewBuffer();
// FUNCTION: SHH 0x104a4970 ??$Destroy@PAUTActiveCameraControl@@@opt@@YAXPAUTActiveCameraControl@@0@Z
template void opt::Destroy<TActiveCameraControl*>(TActiveCameraControl*, TActiveCameraControl*);
// FUNCTION: SHH 0x104a49d0 ??$MoveBackwards@PAUTActiveCameraControl@@PAU1@@opt@@YAXPAUTActiveCameraControl@@00@Z
// FUNCTION: SHH 0x104a6f70 ?SetAllocLength@?$TArray@UTActiveCameraControl@@@@QAEXH@Z
template void TArray<TActiveCameraControl>::SetAllocLength(int);
// FUNCTION: SHH 0x104a70d0 ?Allocate@?$TArray@UTActiveCameraControl@@@@CAPAUTActiveCameraControl@@H@Z
template TActiveCameraControl* TArray<TActiveCameraControl>::Allocate(int);
// FUNCTION: SHH 0x104aaab0 ?CreateInstance@?$TScriptDefTemplate@UICameraControlHelper@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICameraControlHelper>::CreateInstance();
// FUNCTION: SHH 0x104aac30 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlHelper@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ICameraControlHelper>::GetTypeInfo();
// FUNCTION: SHH 0x104aac60 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlHelper@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICameraControlHelper>::CreateDefaultInstance();
// FUNCTION: SHH 0x104a3b70 ??_E?$TArray@UTActiveCameraControl@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1049ecf0 ??_EICameraControlManager@@UAEPAXI@Z

// FUNCTION: SHH 0x104a27b0 ??4?$TArray@UTEnemyFocus@@@@QAEAAU0@ABU0@@Z
template TArray<TEnemyFocus>& TArray<TEnemyFocus>::operator=(TArray<TEnemyFocus> const&);
// FUNCTION: SHH 0x104a5430 ?Reset@?$TArray@UTEnemyFocus@@@@QAEXXZ
template void TArray<TEnemyFocus>::Reset();
// FUNCTION: SHH 0x104a5500 ?Add@?$TArray@UTEnemyFocus@@@@QAEXABU1@@Z
template void TArray<TEnemyFocus>::Add(TArray<TEnemyFocus> const&);
// FUNCTION: SHH 0x104a5590 ?Add@?$TArray@UTEnemyFocus@@@@QAEHABUTEnemyFocus@@@Z
template int TArray<TEnemyFocus>::Add(TEnemyFocus const&);
// FUNCTION: SHH 0x104a57a0 ?Erase@?$TArray@UTEnemyFocus@@@@QAEXPAUTEnemyFocus@@0@Z
template void TArray<TEnemyFocus>::Erase(TEnemyFocus*, TEnemyFocus*);
// FUNCTION: SHH 0x104a7b00 ?Expand@?$TArray@UTEnemyFocus@@@@AAEXH@Z
template void TArray<TEnemyFocus>::Expand(int);
// FUNCTION: SHH 0x104a7ba0 ?MoveToNewBuffer@?$TArray@UTEnemyFocus@@@@AAEXXZ
template void TArray<TEnemyFocus>::MoveToNewBuffer();
// FUNCTION: SHH 0x104a7c20 ??$Add@PBUTEnemyFocus@@@?$TArray@UTEnemyFocus@@@@QAEXPBUTEnemyFocus@@0@Z
template void TArray<TEnemyFocus>::Add<TEnemyFocus const*>(TEnemyFocus const*, TEnemyFocus const*);
// FUNCTION: SHH 0x104a9790 ?SetAllocLength@?$TArray@UTEnemyFocus@@@@QAEXH@Z // The TEnemyFocus allocation cleanup path differs.
template void TArray<TEnemyFocus>::SetAllocLength(int);
// FUNCTION: SHH 0x104a98f0 ?Allocate@?$TArray@UTEnemyFocus@@@@CAPAUTEnemyFocus@@H@Z
template TEnemyFocus* TArray<TEnemyFocus>::Allocate(int);
// FUNCTION: SHH 0x104aa370 ?CreateInstance@?$TScriptDefTemplate@UICameraControlManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICameraControlManager>::CreateInstance();
// FUNCTION: SHH 0x104aa4f0 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ICameraControlManager>::GetTypeInfo();
// FUNCTION: SHH 0x104aa520 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICameraControlManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x104a6970 ??0TEnemyFocus@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104aa6c0 ??_G?$TScriptDefTemplate@UICameraControlManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104a15a0 ?Insert@?$TArray@UTActiveCameraControl@@@@QAEPAUTActiveCameraControl@@PAU2@ABU2@@Z
template TActiveCameraControl* TArray<TActiveCameraControl>::Insert(TActiveCameraControl*, const TActiveCameraControl&);
// FUNCTION: SHH 0x104a4ab0 ??0TActiveCameraControl@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104a1ed0 ??1?$TStack@PBD@@UAE@XZ
template TStack<const char*>::~TStack();
// FUNCTION: SHH 0x104a1f00 ?Pop@?$TStack@PBD@@QAEXXZ
template void TStack<const char*>::Pop();
// FUNCTION: SHH 0x104a1fc0 ?Top@?$TStack@PBD@@QBEABQBDXZ
template const char* const& TStack<const char*>::Top() const;
// FUNCTION: SHH 0x104a3bf0 ??_G?$TStack@PBD@@UAEPAXI@Z

INSTANCE_IMPLEMENT(ICameraControlTriggerBound, IEntity) // FUNCTION: SHH 0x1049ac50 // FUNCTION: SHH 0x1049ac60 // FUNCTION: SHH 0x1049ac70 // FUNCTION: SHH 0x1049ac80 // FUNCTION: SHH 0x1049ac90

ICameraControlTriggerBound::ICameraControlTriggerBound() // FUNCTION: SHH 0x1049acd0
{
	managerFlags |= MANAGERFLAG_UNK40;
	m_timerGroup = 25;
	m_pCameraControl = static_cast<ICameraControl*>(0);
	m_bTriggerOnceOnly = false;
	m_triggerCount = 0;
}

ICameraControlTriggerBound::~ICameraControlTriggerBound() // FUNCTION: SHH 0x1049adc0
{
}

bool ICameraControlTriggerBound::Init() // FUNCTION: SHH 0x1049ade0
{
	m_bound.Init(this, PHYSICS_CLASS_PLAYER, TVector(0.0f, 0.0f, 0.0f));
	return IEntity::Init();
}

bool ICameraControlTriggerBound::ValidTouch(IObject* pObject) // FUNCTION: SHH 0x1049ae40
{
	if (m_pCameraControl)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
		if (pCharacter == TGO::GetPlayer())
			return true;
	}
	return false;
}

void ICameraControlTriggerBound::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x1049ae90
{
	static bool bBlockReentry = false;
	if (!bBlockReentry && (!m_bTriggerOnceOnly || m_triggerCount == 0) && ValidTouch(params.m_pObject))
	{
		bBlockReentry = true;
		++m_triggerCount;
		m_pCameraControl->ControlledTrigger(this);
		Resize(40.0f);
		bBlockReentry = false;
	}
}

void ICameraControlTriggerBound::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x1049af50
{
	static bool bBlockReentry = false;
	if (!bBlockReentry && ValidTouch(params.m_pObject))
	{
		bBlockReentry = true;
		m_pCameraControl->ControlledUnTrigger(this);
		Resize(-40.0f);
		bBlockReentry = false;
	}
}

void ICameraControlTriggerBound::Prop_Serialize() // FUNCTION: SHH 0x1049afe0
{
	GetClassScriptDef()->Prop_AddInstPtr("Camera Control Object", m_pCameraControl, 0)->SetHelpText("Link this to a Camera Control Object");
	GetClassScriptDef()->Prop_AddBool("Trigger Once Only?", m_bTriggerOnceOnly, 0)->SetHelpText("Whether this trigger bound can only be triggered once.");
	m_bound.Prop_Serialize(GetClassScriptDef());
	IObject::Prop_Serialize();
}

bool ICameraControlTriggerBound::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1049b070
{
	return IEntity::GetDebugWatchInfo(dList, mode, worldOrigin);
}

void ICameraControlTriggerBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1049b0a0
{
	dList.Add(new TInstRenderDataSprite("triggercamera", 32.0f));
	m_bound.SlayEd_QueryDrawInfo(dList, 0);
	if (m_pCameraControl)
		dList.Add(new TInstRenderDataLink(this, m_pCameraControl, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	IEntity::SlayEd_QueryDrawInfo(dList);
}

void ICameraControlTriggerBound::Resize(float units) // FUNCTION: SHH 0x1049b300
{
	m_bound.Resize(units);
}

// FUNCTION: SHH 0x1049faf0 ??_GICameraControlTriggerBound@@UAEPAXI@Z
// FUNCTION: SHH 0x104aae50 ?CreateInstance@?$TScriptDefTemplate@UICameraControlTriggerBound@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104aafd0 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlTriggerBound@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104ab000 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlTriggerBound@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104ab1a0 ??_E?$TScriptDefTemplate@UICameraControlTriggerBound@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104aaa60 ??_E?$TScriptDefTemplate@UICameraControl@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104aae00 ??_E?$TScriptDefTemplate@UICameraControlHelper@@@@UAEPAXI@Z


// FUNCTION: SHH 0x1049fb30 ?Constructor@?$TControllerItemInterface@UTCamComPrimaryFocusList@@@@SAPAUTCamComPrimaryFocusList@@XZ
template TCamComPrimaryFocusList* TControllerItemInterface<TCamComPrimaryFocusList>::Constructor();
// FUNCTION: SHH 0x1049fbc0 ?Destructor@?$TControllerItemInterface@UTCamComPrimaryFocusList@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComPrimaryFocusList>::Destructor(void*);
// FUNCTION: SHH 0x1049fc10 ?Constructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAPAUTCamComPositioning@@XZ
template TCamComPositioning* TControllerItemInterface<TCamComPositioning>::Constructor();
// FUNCTION: SHH 0x1049fca0 ?Destructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComPositioning>::Destructor(void*);
// FUNCTION: SHH 0x1049fcf0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAPAUTCamComConstrainDistance@@XZ
template TCamComConstrainDistance* TControllerItemInterface<TCamComConstrainDistance>::Constructor();
// FUNCTION: SHH 0x1049fd80 ?Destructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComConstrainDistance>::Destructor(void*);
// FUNCTION: SHH 0x1049fdd0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAPAUTCamComConstrainPosition@@XZ
template TCamComConstrainPosition* TControllerItemInterface<TCamComConstrainPosition>::Constructor();
// FUNCTION: SHH 0x1049fe60 ?Destructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComConstrainPosition>::Destructor(void*);
// FUNCTION: SHH 0x1049feb0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAPAUTCamComConstrainRotation@@XZ
template TCamComConstrainRotation* TControllerItemInterface<TCamComConstrainRotation>::Constructor();
// FUNCTION: SHH 0x1049ff40 ?Destructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComConstrainRotation>::Destructor(void*);
// FUNCTION: SHH 0x1049ff90 ?Constructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAPAUTCamComConstrainFOV@@XZ
template TCamComConstrainFOV* TControllerItemInterface<TCamComConstrainFOV>::Constructor();
// FUNCTION: SHH 0x104a0020 ?Destructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComConstrainFOV>::Destructor(void*);
// FUNCTION: SHH 0x104a0070 ?Constructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAPAUTCamComControlOrientation@@XZ
template TCamComControlOrientation* TControllerItemInterface<TCamComControlOrientation>::Constructor();
// FUNCTION: SHH 0x104a0100 ?Destructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComControlOrientation>::Destructor(void*);
// FUNCTION: SHH 0x104a0150 ?Constructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAPAUTCamComControlPivot@@XZ
template TCamComControlPivot* TControllerItemInterface<TCamComControlPivot>::Constructor();
// FUNCTION: SHH 0x104a01e0 ?Destructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComControlPivot>::Destructor(void*);
// FUNCTION: SHH 0x104a0230 ?Constructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAPAUTCamComCollideGeometry@@XZ
template TCamComCollideGeometry* TControllerItemInterface<TCamComCollideGeometry>::Constructor();
// FUNCTION: SHH 0x104a02c0 ?Destructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComCollideGeometry>::Destructor(void*);
// FUNCTION: SHH 0x104a0310 ?Constructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAPAUTCamComSmoothing@@XZ
template TCamComSmoothing* TControllerItemInterface<TCamComSmoothing>::Constructor();
// FUNCTION: SHH 0x104a03a0 ?Destructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComSmoothing>::Destructor(void*);
// FUNCTION: SHH 0x104a03f0 ?Constructor@?$TControllerItemInterface@UTCamComFraming@@@@SAPAUTCamComFraming@@XZ
template TCamComFraming* TControllerItemInterface<TCamComFraming>::Constructor();
// FUNCTION: SHH 0x104a0480 ?Destructor@?$TControllerItemInterface@UTCamComFraming@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComFraming>::Destructor(void*);
// FUNCTION: SHH 0x104a04d0 ?Constructor@?$TControllerItemInterface@UTCamComBlending@@@@SAPAUTCamComBlending@@XZ
template TCamComBlending* TControllerItemInterface<TCamComBlending>::Constructor();
// FUNCTION: SHH 0x104a0560 ?Destructor@?$TControllerItemInterface@UTCamComBlending@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComBlending>::Destructor(void*);
// FUNCTION: SHH 0x104a05b0 ?Constructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAPAUTCamComLookAhead@@XZ
template TCamComLookAhead* TControllerItemInterface<TCamComLookAhead>::Constructor();
// FUNCTION: SHH 0x104a0640 ?Destructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComLookAhead>::Destructor(void*);
// FUNCTION: SHH 0x104a0690 ?Constructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAPAUTCamComFirstPerson@@XZ
template TCamComFirstPerson* TControllerItemInterface<TCamComFirstPerson>::Constructor();
// FUNCTION: SHH 0x104a0720 ?Destructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComFirstPerson>::Destructor(void*);
// FUNCTION: SHH 0x104a0770 ?Constructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAPAUTCamComAnimatedCamera@@XZ
template TCamComAnimatedCamera* TControllerItemInterface<TCamComAnimatedCamera>::Constructor();
// FUNCTION: SHH 0x104a0800 ?Destructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComAnimatedCamera>::Destructor(void*);
// FUNCTION: SHH 0x104a0850 ?Constructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAPAUTCamComOmniNavigation@@XZ
template TCamComOmniNavigation* TControllerItemInterface<TCamComOmniNavigation>::Constructor();
// FUNCTION: SHH 0x104a08e0 ?Destructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAXPAX@Z
template void TControllerItemInterface<TCamComOmniNavigation>::Destructor(void*);
// FUNCTION: SHH 0x104a3d20 ?PropConstructor@?$TControllerItemInterface@UTCamComPrimaryFocusList@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComPrimaryFocusList>::PropConstructor();
// FUNCTION: SHH 0x104a3d40 ?PropConstructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComPositioning>::PropConstructor();
// FUNCTION: SHH 0x104a3d60 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComConstrainDistance>::PropConstructor();
// FUNCTION: SHH 0x104a3d80 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComConstrainPosition>::PropConstructor();
// FUNCTION: SHH 0x104a3da0 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComConstrainRotation>::PropConstructor();
// FUNCTION: SHH 0x104a3dc0 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComConstrainFOV>::PropConstructor();
// FUNCTION: SHH 0x104a3de0 ?PropConstructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComControlOrientation>::PropConstructor();
// FUNCTION: SHH 0x104a3e00 ?PropConstructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComControlPivot>::PropConstructor();
// FUNCTION: SHH 0x104a3e20 ?PropConstructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComCollideGeometry>::PropConstructor();
// FUNCTION: SHH 0x104a3e40 ?PropConstructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComSmoothing>::PropConstructor();
// FUNCTION: SHH 0x104a3e60 ?PropConstructor@?$TControllerItemInterface@UTCamComFraming@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComFraming>::PropConstructor();
// FUNCTION: SHH 0x104a3e80 ?PropConstructor@?$TControllerItemInterface@UTCamComBlending@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComBlending>::PropConstructor();
// FUNCTION: SHH 0x104a3ea0 ?PropConstructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComLookAhead>::PropConstructor();
// FUNCTION: SHH 0x104a3ec0 ?PropConstructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComFirstPerson>::PropConstructor();
// FUNCTION: SHH 0x104a3ee0 ?PropConstructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComAnimatedCamera>::PropConstructor();
// FUNCTION: SHH 0x104a3f00 ?PropConstructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAPAXXZ
template void* TControllerItemInterface<TCamComOmniNavigation>::PropConstructor();

// Template instances and compiler-generated functions emitted by the recovered code.
// FUNCTION: SHH 0x1049ed30 ??1TCameraControlBlender@@QAE@XZ
// FUNCTION: SHH 0x1049ed50 ??1TFullscreenEffect@@QAE@XZ
// FUNCTION: SHH 0x104a3c80 ??0TCameraPFFR@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104a7120 ??$UninitializedCopy@PAUTActiveCameraControl@@PAU1@@opt@@YAXPAUTActiveCameraControl@@00@Z
// FUNCTION: SHH 0x104a7760 ??$UninitializedCopy@PAUTCameraControlComponentController@@PAU1@@opt@@YAXPAUTCameraControlComponentController@@00@Z
// FUNCTION: SHH 0x104a9400 ??$Move@PAUTActiveCameraControl@@PAU1@@opt@@YAXPAUTActiveCameraControl@@00@Z
// FUNCTION: SHH 0x104a9940 ??$UninitializedCopy@PAUTEnemyFocus@@PAU1@@opt@@YAXPAUTEnemyFocus@@00@Z
// FUNCTION: SHH 0x104a9b30 ??$Move@PAUTFileName@@PAU1@@opt@@YAXPAUTFileName@@00@Z // The emitted function needs a retail comparison.
// FUNCTION: SHH 0x104a9e70 ??$MoveOpt@PAUTCameraControlComponentController@@PAU1@@detail@opt@@YAXPAUTCameraControlComponentController@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x104a9f70 ??$Move@PAUTEnemyFocus@@PAU1@@opt@@YAXPAUTEnemyFocus@@00@Z
// FUNCTION: SHH 0x104aa030 ??$Serialize@UICameraControl@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUICameraControl@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<ICameraControl>(TXMLPropertyFormatter&, const char*, ICameraControl&, TArchive&);


#include "TInstRenderData.h"

void ICameraControlHelper::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1049aae0
{
	dList.Add(new TInstRenderDataSprite("target", 32.0f));
	m_helperBound.SlayEd_QueryDrawInfo(dList, 0);
	IEntity::SlayEd_QueryDrawInfo(dList);
}

// FUNCTION: SHH 0x104a8360 ??$Prop_Controller_Add__@UTCamComPrimaryFocusList@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComPrimaryFocusList@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComPrimaryFocusList, TScriptDef>(const char*, TCamComPrimaryFocusList&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8460 ??$Prop_Controller_Add__@UTCamComPositioning@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComPositioning@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComPositioning, TScriptDef>(const char*, TCamComPositioning&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8560 ??$Prop_Controller_Add__@UTCamComConstrainDistance@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainDistance@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComConstrainDistance, TScriptDef>(const char*, TCamComConstrainDistance&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8660 ??$Prop_Controller_Add__@UTCamComConstrainPosition@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainPosition@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComConstrainPosition, TScriptDef>(const char*, TCamComConstrainPosition&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8760 ??$Prop_Controller_Add__@UTCamComConstrainRotation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainRotation@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComConstrainRotation, TScriptDef>(const char*, TCamComConstrainRotation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8860 ??$Prop_Controller_Add__@UTCamComConstrainFOV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainFOV@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComConstrainFOV, TScriptDef>(const char*, TCamComConstrainFOV&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8960 ??$Prop_Controller_Add__@UTCamComControlOrientation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComControlOrientation@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComControlOrientation, TScriptDef>(const char*, TCamComControlOrientation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8a60 ??$Prop_Controller_Add__@UTCamComControlPivot@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComControlPivot@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComControlPivot, TScriptDef>(const char*, TCamComControlPivot&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8b60 ??$Prop_Controller_Add__@UTCamComCollideGeometry@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComCollideGeometry@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComCollideGeometry, TScriptDef>(const char*, TCamComCollideGeometry&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8c60 ??$Prop_Controller_Add__@UTCamComSmoothing@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComSmoothing@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComSmoothing, TScriptDef>(const char*, TCamComSmoothing&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8d60 ??$Prop_Controller_Add__@UTCamComFraming@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComFraming@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComFraming, TScriptDef>(const char*, TCamComFraming&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8e60 ??$Prop_Controller_Add__@UTCamComLookAhead@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComLookAhead@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComLookAhead, TScriptDef>(const char*, TCamComLookAhead&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a8f60 ??$Prop_Controller_Add__@UTCamComBlending@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComBlending@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComBlending, TScriptDef>(const char*, TCamComBlending&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a9060 ??$Prop_Controller_Add__@UTCamComFirstPerson@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComFirstPerson@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComFirstPerson, TScriptDef>(const char*, TCamComFirstPerson&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a9160 ??$Prop_Controller_Add__@UTCamComAnimatedCamera@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAnimatedCamera@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComAnimatedCamera, TScriptDef>(const char*, TCamComAnimatedCamera&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a9260 ??$Prop_Controller_Add__@UTCamComOmniNavigation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComOmniNavigation@@P6APAXXZP6AXPAX@Z0H@Z
template TProperty* TPropertySystem::Prop_Controller_Add__<TCamComOmniNavigation, TScriptDef>(const char*, TCamComOmniNavigation&, void* (*)(), void (*)(void*), const char*, int);
// FUNCTION: SHH 0x104a38f0 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyFormatter@@QAEXABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z
#include "XMLDataLoader.hpp"
// FUNCTION: SHH 0x104a59c0 ??$Res_DeserializeBinary@UICameraControl@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<ICameraControl>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x104a5ed0 ??$Res_DeserializeText@UICameraControl@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<ICameraControl>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x104a7ee0 ??$XML_DeserializeBinary@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NAAUICameraControl@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<ICameraControl>(ICameraControl&, TArchive&);
// FUNCTION: SHH 0x104a8130 ??$XML_DeserializeText@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUICameraControl@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<ICameraControl>(char const*, ICameraControl&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x104a8260 ??$XML_SerializeBinary@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NAAUICameraControl@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<ICameraControl>(ICameraControl&, TArchive&);
// FUNCTION: SHH 0x104a9c10 ??$Serialize@UICameraControl@@@TXMLPropertyFormatter@@AAEXPBDAAUICameraControl@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<ICameraControl>(char const*, ICameraControl&, TArchive&);
// FUNCTION: SHH 0x104a9d40 ??$XML_DeserializeText@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUICameraControl@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<ICameraControl>(char const*, ICameraControl&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x104aa190 ??$Deserialize@UICameraControl@@@TXMLPropertyFormatter@@AAEXPBDAAUICameraControl@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<ICameraControl>(char const*, ICameraControl&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1049ee20 ??4TCamComConstrainRotation@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049ee90 ??4TCamComConstrainFOV@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049ef50 ??4TCamComControlPivot@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049f020 ??4TCamComLookAhead@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049f140 ??4TCamComOmniNavigation@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049f660 ??4TEnemyArray@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104a2a70 ??$XML_Deserialize@UICameraControl@@@TXMLDataLoader@@SA_NPBDAAUICameraControl@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<ICameraControl>(const char*, ICameraControl&, const TFileName&, bool);
// FUNCTION: SHH 0x104a5b60 ??$XML_DeserializeDelegate@UICameraControl@@@TXMLDataLoader@@SA_NPBDAAUICameraControl@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<ICameraControl>(const char*, ICameraControl&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x104a6090 ??$XML_SerializeBinaryOnlyIfNeeded@UICameraControl@@@TXMLDataLoader@@SAXAAUICameraControl@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<ICameraControl>(ICameraControl&, const TFileName&, unsigned int);
// FUNCTION: SHH 0x104a6400 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z
// FUNCTION: SHH 0x104a6510 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z
// FUNCTION: SHH 0x104a6640 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z
// FUNCTION: SHH 0x104a6840 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z
// FUNCTION: SHH 0x104a6a50 ??4ICameraControl@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104a7e10 ??$UninitializedCopy@PAUTFileName@@PAU1@@opt@@YAXPAUTFileName@@00@Z

// FUNCTION: SHH 0x1049ed80 ??_0TVector2@@QAEAAU0@M@Z
// FUNCTION: SHH 0x104a1a80 ??0?$TArray@PAUICameraControl@@@@QAE@XZ
// FUNCTION: SHH 0x104a1b00 ??1?$TArray@PAUICameraControl@@@@UAE@XZ
// FUNCTION: SHH 0x1049b330 static ValidateName
