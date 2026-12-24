#include "RenderAPI.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "CamComAnimatedCamera.h"
#include "ICameraControl.h"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "CameraControlComponents.h"
// include: c:\slayer\PC\SrcCore\GCore\GObjects
#include "CamComOmniNavigation.h"
#include "Scene/RndCamera.hpp"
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























// FUNCTION: SHH 0x104a0bb0 ??0?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAE@XZ

// FUNCTION: SHH 0x104a0c30 ??1?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAE@XZ

// FUNCTION: SHH 0x104a0d60 ?Reset@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXXZ

// FUNCTION: SHH 0x104a0e50 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEXXZ

// FUNCTION: SHH 0x104a0e90 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEXXZ

// FUNCTION: SHH 0x104a2890 ??1?$IInstancePtr@UIScreenShake@@@@QAE@XZ

// FUNCTION: SHH 0x104a41f0 ?At@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEAAU?$IInstancePtr@UIScreenShake@@@@H@Z

// FUNCTION: SHH 0x104a42e0 ?Remove@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAE_NH@Z

// FUNCTION: SHH 0x104a43e0 ?Expand@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@AAEXH@Z

// FUNCTION: SHH 0x104a6c30 ?Erase@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXPAU?$IInstancePtr@UIScreenShake@@@@0@Z

// FUNCTION: SHH 0x104a6f20 ?Allocate@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@CAPAU?$IInstancePtr@UIScreenShake@@@@H@Z

// FUNCTION: SHH 0x104a3b30 ??_G?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104a9620 ?Add@?$TArray@PAUTCameraControlComponentBase@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x104a7820 ??4?$TArray@PAUTCameraControlComponentBase@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x104a4e30 ??0?$TArray@PBD@@QAE@H@Z
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdMathInclude.h"
#include "ICharacter.h"
#include "XMLSpecialFXObjects.h"

#undef GetObject
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "Geometry/rndModel.h"

bool ICameraControlManager::s_bBlendToNewCamera = true;




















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

// Empties the camera lists and marks the render camera for deletion. Leaves the default cameras alive.
ICameraControlManager::~ICameraControlManager() // FUNCTION: SHH 0x1048ddc0
{
	m_dActiveCameras.Clear();
	m_dDefaultCameras.Clear();
	if (m_pSingleton == this)
		m_pSingleton = 0;
	m_pRenderCamera->MarkForDeletion();
	m_pRenderCamera = 0;
}






// Loads the default cameras from their XML files, unless the manager is being created in the level heap.
bool ICameraControlManager::Init() // FUNCTION: SHH 0x1048df40
{

	if (!Mem_IsInLevelHeap())

		AddDefaultCameras();


	return IEntity::Init();
}
// Precaches every default camera file and what those cameras need.
void ICameraControlManager::PreCache() // FUNCTION: SHH 0x1048df70
{

	PrecacheDefaultCameras();
}


// Returns the engine interface.
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
// Works out the camera matrix for this frame from the active cameras, a camera animation and screen shakes.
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















// Flies a free camera matrix with the normal movement and look input. The game renders with it while no valid
// map is loaded. Shift moves 10 times faster, Ctrl 10 times slower, and Caps Lock toggles a lasting slow mode.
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

// While move up, move down, speed up and speed down are held, other commands switch or lock the debug camera.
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
























#include "./PC/StdMathMatrix_pc.hpp"

// Freezes or releases the view for debugging. In object camera mode it stays relative to the focus object.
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



// Runs the debug camera that orbits one object: moves the focus point, turns, zooms, and steps to the next or
// previous nearby object. Also toggles wireframe, lighting and sector bounds. Does nothing while debug camera
// changes are locked or no time has passed.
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



















// Returns the name of the model that the debug object camera is focused on, or 0 if the object is gone or has
// no model.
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






// Frames the focus object of the debug object camera: centres on its model's bounding sphere from a distance of
// one radius, level with it and looking at its front. Returns false if the object is gone or has no model.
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





// Runs the free-flying "SlayEd" debug camera with the speeds from the game info file. Does nothing while debug
// camera changes are locked or no time has passed.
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










































// Returns the name of the current debug camera mode for the screen overlay, with the focused model in object
// camera mode. Returns 0 for the normal game camera.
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





// Switches between the game camera (0), the free SlayEd camera (1) and the object camera (2). The object camera
// starts on the nearest object with a model within 500 units. The player's input is locked while a debug camera
// is on.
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














// Blocks or allows movement of the debug cameras. The camera cheat menu blocks it when it opens and allows it
// when a camera mode is chosen. Debug_CameraCheck also lifts the block, in any frame in which none of its four
// hold commands is pressed.
void ICameraControlManager::Debug_SetLockDebugCameraChange(bool LockDebugCameraChange) // FUNCTION: SHH 0x10492c20
{
	m_LockDebugCameraChange = LockDebugCameraChange;
}




// Moves the debug object camera to the next (Increment) or previous object in the list, wrapping at the ends.
// Does nothing if the current focus object is not in the list.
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





// Moves the debug object camera to the object at Index in the focus list. Index is clamped to the list, and set
// to 0 if the list is empty.
void ICameraControlManager::Debug_UpdateObjectCameraTarget(int& Index) // FUNCTION: SHH 0x10492e40
{	if (!m_dDebug_FocusObjects.Length())
	{
		Index = 0;
		return;
	}

	Index = MClamp(Index, 0, m_dDebug_FocusObjects.Length() - 1);
	m_Debug_ObjectCameraFocusId = m_dDebug_FocusObjects[Index]->GetID();
	Debug_ObjectCameraUpdate_UpdateFocus();
}




// Returns the position of the debug object camera's focus in the list of focus objects, or 0 if it isn't there.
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









// Locks the game camera where it is now, together with its field of view, or releases it. Any call that doesn't
// start a new lock first moves the camera to where the active cameras or a camera animation want it.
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


// Stores the matrix for the locked camera. The view moves there at once only if the camera is locked and no
// debug camera or debug lock is in use.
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


// Returns the field of view to render with, in degrees. A temporary one is used up by this call. The locked one
// also applies in a cutscene while time is frozen.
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


// Returns the current field of view in degrees: the temporary or locked one if set, otherwise that of the
// active cameras. Unlike GetFOVForRenderer, it leaves a temporary value in place.
float ICameraControlManager::GetFOV() // FUNCTION: SHH 0x104931e0
{
	if (m_IsFOVTemp)
		return m_LockedCameraFOV;

	if (m_IsCameraLocked)
		return m_LockedCameraFOV;

	return m_camData.GetFov();
}



// Adds a screen shake that moves the camera every frame until it is removed. Ignores a null pointer.
void ICameraControlManager::AddScreenShake(IScreenShake* pShake) // FUNCTION: SHH 0x10493240
{

	if (pShake)
	{
		m_activeScreenShakes.Add(pShake);
	}
}



// Stops a screen shake from moving the camera. Ignores a null pointer and a shake that isn't in the list.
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

// Sets the camera's world matrix, and asserts that it holds valid numbers. The check for abnormal scale can
// never succeed, because it wants a squared length both below 0.96 and above 1.04.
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




// Draws the debug shapes of the active cameras, or of the default camera if none is active, when the
// drawCameras option is on.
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



// Reads the player's camera input for this frame, smoothed. It is all zero while the camera or its input is
// locked.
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


// Updates every active camera, or the default one if none is active, and blends them into one result. A camera
// that was turned off but is still being blended out is updated too. Also fades out characters and marked
// meshes between the camera and the player, if that is enabled.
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
























// Passes a script message on to every active camera, or to the default camera if none is active.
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

// Blends from oldPrimary to the new primary camera, if they differ. Both are asked for the best matching
// settings; an instant blend ends at once. The fullscreen effect in the settings is not implemented. Without a
// match no blend starts, and the final blend events go to the two cameras of the previous blend.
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


// Takes the camera data of the primary camera, and mixes in the previous camera while a blend is running.
void ICameraControlManager::ApplyBlending() // FUNCTION: SHH 0x10493f80
{

	ICameraControl* pCamera = GetPrimaryCamera();
	m_camData = pCamera->GetCameraData();

	if (m_blender.IsActive())
	{
		m_blender.GetData(m_camData);
	}
}


// Returns the active camera with the highest priority, or the default camera if none is active.
ICameraControl* ICameraControlManager::GetPrimaryCamera() // FUNCTION: SHH 0x10493fe0
{

	if (m_dActiveCameras.Length())
		return m_dActiveCameras.Back().m_camera;
	else
		return m_pDefaultCamera;

}


// Adds a camera to the active list, sorted by priority; among equals the newest comes last and wins. The
// default camera is never put in the list. Blends to the new primary camera, or cuts to it when blending is
// off. Always returns true.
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


// Returns the position of a camera in the list of active cameras, or -1 if it isn't active.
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

// Takes a camera off the active list, blends or cuts to the one that takes over, and resets that one.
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

// Resets the active cameras and the default camera, ends a running blend at once and drops all screen shakes.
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



// Collects the debug text of every active camera, or of the default camera if none is active.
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

// Reads the movement and look axes of one input stream; an eIS of 4 or more means the default stream. Applies
// the player's options to invert the look axes. isMouse tells if the look input comes from the mouse.
// bFirstPerson is ignored, and fovZoom is always zero.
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


// Precaches every camera file in gameinfo\camera. Binary files are used if they are enabled, and text XML files
// only where there is no binary one of the same name.
void ICameraControlManager::PrecacheDefaultCameras() // FUNCTION: SHH 0x10494870 -- TArray<TFileName> dSearchBinary ctor not inlined by VC8 /Ob1 with pRes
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


// Unlocks the camera and forgets all active cameras when a map is unloaded.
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







// Creates a camera for every file in gameinfo\camera; a binary file is preferred to a text one of the same
// name. The one called "default" becomes the default camera. If there is none, builds a simple one that keeps
// its distance, turns with the right stick and avoids geometry.
void ICameraControlManager::AddDefaultCameras() // FUNCTION: SHH 0x10494c90 // MATCH-PENDING: R17, the code-free `if (0) {}` stands where X360 _d lines 1741-1743 have no code; without it the registers from the dSearchText query on rotate one step off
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
	if (0) {}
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

// Reads the default cameras again from their text XML files, for the reloadcameras console command. Does
// nothing when binary XML is enabled. Afterwards only the first camera that was active is on again.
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















// Adds a camera to the list of cameras that can be triggered by name.
void ICameraControlManager::AddDefaultCamera(ICameraControl* pCamera) // FUNCTION: SHH 0x104954a0
{
	m_dDefaultCameras.Add(pCamera);
}


// Destroys the old default camera and puts another in its place, with navigation priority. The old one must not
// be newDefault itself. Ignores a null pointer.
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


// Returns the default camera with this name, ignoring case, or 0 if there is none.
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


// Turns on a default camera by name, with a smooth blend or a cut, and turns the others off if asked to. If the
// same camera was only waiting to be turned off, cancels that and does nothing else.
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




// Marks a default camera to be turned off at the next tick. Until then TriggerDefaultCamera can still cancel
// it. Only one camera can wait at a time; a second call replaces the first.
void ICameraControlManager::UnTriggerDefaultCamera(const char* queryName) // FUNCTION: SHH 0x104957a0
{





	mPendingUnTrigger = true;
	mPendingUnTriggerName = const_cast<char*>(queryName);
	mPendingUnTriggerCamera = FindDefaultCamera(queryName);


}


// Remembers the default camera that is on now and changes to another. Asserts that exactly one is on.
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


// Returns to the default camera that was on before the last PushDefaultCamera. Asserts that there is one.
void ICameraControlManager::PopDefaultCamera() // FUNCTION: SHH 0x104958f0
{
	ASSERT(!m_cameraStack.IsEmpty());
	if (m_cameraStack.Top())
	{
		TriggerDefaultCamera(m_cameraStack.Top(), true, true);
		m_cameraStack.Pop();
	}
}

// Returns true if there is a default camera with this name and it is turned on.
bool ICameraControlManager::IsDefaultCameraActive(const char* queryName) // FUNCTION: SHH 0x10495980
{
	ICameraControl* pCamera = FindDefaultCamera(queryName);
	return pCamera && pCamera->m_bTriggered;
}

// Offers the camera components to the editor, each with a help text: focus, positioning, constraints, controls,
// collision, smoothing, framing and blending. Those marked "ignore" are not meant for designers.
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
#define COPY_CAMERA_TRAIT(Id, Component) case Id: { ASSERT(CopyTraitDst.GetData()); *static_cast<Component*>(CopyTraitDst.GetData()) = static_cast<const Component&>(CopyTraitSrc); } break;
void ICameraControlManager::CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst) // FUNCTION: SHH 0x10496d80
{
	const TCameraControlComponentBase& CopyTraitSrc = Src;
	TCameraControlComponentController& CopyTraitDst = Dst;

	// R36: the original has a lone break before the first case (X360 _d line 2148 holds its one branch).
	SetTrait(Trait, CopyTraitDst); switch (Trait) { break;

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
// Sorts the active cameras again by priority, highest last, and starts a blend if the primary camera changes.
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





// Gives the "combateffect" camera special priority, above the navigation and level-design cameras. Does nothing
// if no such camera was loaded.
void ICameraControlManager::InitCombatEffectCamera() // FUNCTION: SHH 0x10497580
{
	ICameraControl* pCamera = FindDefaultCamera("combateffect");
	if (pCamera)
		pCamera->m_priority = CAM_PRIO_SPECIAL;
}


// Turns the "combateffect" camera on or off. It frames the player, an enemy, or both. With both, it does not
// start if the current view is more than maxRelDegrees away from a side-on view of the pair. Does nothing if
// the camera is missing or already in the wanted state.
void ICameraControlManager::SetCombatEffectCamera(bool bOn, float zoomLevel, float distVsFOV, float interpTime, bool bIncludePlayer, float playerYOff, ICharacter* pEnemy, float enemyYOff, float maxRelDegrees) // FUNCTION: SHH 0x104975b0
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



// Does nothing.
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



// Starts untriggered, with level-design priority and the custom preset.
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
// Frees all camera components, those in use and those read from XML.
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
// Adds the component that supports camera animations if it is missing, and initializes all components.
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
// Precaches what each camera component needs.
void ICameraControl::PreCache() // FUNCTION: SHH 0x10498a60
{


	for (int i = m_dComponentList.Length() - 1; i >= 0; --i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->PreCache(this);
	}
}


// Counts how long the camera has been on. The view itself is worked out in GetCameraData.
void ICameraControl::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10498af0
{
	if (m_bTriggered)
		m_elapsed += params.elapsed;
}






// Applies a newly chosen preset in the editor. If there was one, the result includes the flag (2) that tells
// the editor to update how it draws the camera.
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

// Turns the camera on: adds it to the camera manager's active list and starts its components.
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

// Tells every component that the camera was turned on.
void ICameraControl::TriggerComponents() // FUNCTION: SHH 0x10498c20
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		m_dComponentList[i].GetData()->Trigger();
	}
}


// Turns the camera off: takes it off the camera manager's active list and stops its components.
void ICameraControl::UnTrigger() // FUNCTION: SHH 0x10498c90
{
	if (m_bTriggered)
	{



		TGO::GetCameraManager()->RemoveCamera(this);
		UnTriggerComponents();
		m_bTriggered = false;
	}
}


// Tells every component that the camera was turned off.
void ICameraControl::UnTriggerComponents() // FUNCTION: SHH 0x10498ce0
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		m_dComponentList[i].GetData()->UnTrigger();
	}
}


// Counts one more trigger bound that wants this camera, and turns the camera on for the first one.
void ICameraControl::ControlledTrigger(ICameraControlTriggerBound* pCameraControlTriggerBound) // FUNCTION: SHH 0x10498d50
{
	++m_controlledTriggerCount;
	if (m_controlledTriggerCount == 1)
		Trigger();
}

// Counts one trigger bound less, and turns the camera off when none is left.
void ICameraControl::ControlledUnTrigger(ICameraControlTriggerBound* pCameraControlTriggerBound) // FUNCTION: SHH 0x10498d90
{
	--m_controlledTriggerCount;
	if (m_controlledTriggerCount == 0)
		UnTrigger();
}

// Exposes the preset and the list of camera components to the editor.
void ICameraControl::Prop_Serialize() // FUNCTION: SHH 0x10498dd0
{

	GetClassScriptDef()->Prop_AddDrp("Preset", reinterpret_cast<unsigned int&>(m_preset), 0, g_pPresetDesc, 9)->SetHelpText("Switch to a preset (all current settings will be lost when you switch this)")->nSlayEdPropType = 0x102;


	GetClassScriptDef()->Prop_ControllerList_Begin_("Component", reinterpret_cast<TArray<TControllerInterface<int, void> >&>(m_dComponentList), ICameraControlManager::GetCameraControlManager()->Prop_SerializeNumberOfControllerItems(), 0, __FILE__, __LINE__);
	ICameraControlManager::GetCameraControlManager()->Prop_SerializeControllerItems(GetClassScriptDef());
	GetClassScriptDef()->Prop_Controller_End();

	IObject::Prop_Serialize();















}

// Creates the camera component for an XML element from the element's name.
struct TCameraControlController
{
	TCameraControlComponentBase* operator()(TXMLPropertyFormatter& f, const char* name) const { return ICameraControlManager::GetCameraControlManager()->SetupInstanceController(f, name); }
};



// Transfers the camera's name, priority and components to or from XML. After reading, it copies each component
// into the list that the camera works with.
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



// Passes a script message on to every component.
void ICameraControl::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10499070
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (m_dComponentList[i].GetData())
			m_dComponentList[i].GetData()->ReceiveMessage(MessageId, pScriptMessage);
	}
}




// Adds a focus component that looks at a point with a height offset of 60 units.
void ICameraControl::AddDefaultPrimaryFocus() // FUNCTION: SHH 0x10499110
{
	TCamComPrimaryFocusList* pFocusList = rtti_cast<TCamComPrimaryFocusList>(AddComponent(1));
	TPrimaryFocus foc;
	foc.m_point.m_offset.m_v.y = 60.0f;
	pFocusList->m_dFocusList.Add(foc);
}



// Adds a positioning component of the given type. The type numbers are the same as those of the presets.
void ICameraControl::AddDefaultPositioning(int type) // FUNCTION: SHH 0x104991b0
{
	TCamComPositioning* pPositioning = rtti_cast<TCamComPositioning>(AddComponent(2));
	pPositioning->m_type = type;
}


// Replaces the components with the defaults of the chosen preset when the preset has changed. A camera that
// comes with components keeps them the first time. Returns true if they were replaced.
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
// Draws the camera in the editor as an icon with direction arrows, plus what its components want to show.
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




// Adds nothing of its own to the debug text of the base class.
bool ICameraControl::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x10499700
{
	bool bResult = IEntity::GetDebugWatchInfo(dList, mode, worldOrigin);
	return bResult;
}











// Works out the camera's position, focus and field of view for this frame by running its components in order.
// While the game is frozen, player input is cleared and no time passes. The focus ends up one unit from the
// camera.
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

// Shows every component the final camera data after blending.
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


// Tells every component that a blend to (BlendingIn) or away from this camera has finished.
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


// Creates a component of the given type, adds it at the end of the list and returns it.
TCameraControlComponentBase* ICameraControl::AddComponent(unsigned int trait) // FUNCTION: SHH 0x10499eb0
{

	m_dComponentList.Add(TCameraControlComponentController());
	ICameraControlManager::GetCameraControlManager()->SetTrait(trait, m_dComponentList.Back());
	return m_dComponentList.Back().GetData();
}

// Adds an existing component to the end of the list; the camera then owns it.
void ICameraControl::AddComponent(unsigned int Trait, TCameraControlComponentBase* pComponent) // FUNCTION: SHH 0x10499fa0
{
	m_dComponentList.Add(TCameraControlComponentController());
	m_dComponentList.Back().SetData(Trait, pComponent);
}


// Adds all components of one type to dList. Returns false if dList is still empty afterwards.
bool ICameraControl::GetComponents(unsigned int trait, TArray<TCameraControlComponentBase*>& dList) // FUNCTION: SHH 0x1049a040
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		if (m_dComponentList[i].GetTrait() == trait)
			dList.Add(m_dComponentList[i].GetData());
	return !dList.IsEmpty();
}


// Makes the camera start afresh, as if just turned on, and resets every component.
void ICameraControl::Reset(float resetTime) // FUNCTION: SHH 0x1049a0f0
{
	m_bFirstTime = true;

	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		m_dComponentList[i].GetData()->Reset(m_camData, resetTime);
}

// Adds debug text: camera name, preset, offset from the player, camera data and component details.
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


// Draws the debug shapes of every component.
void ICameraControl::RenderCameraDebug() // FUNCTION: SHH 0x1049a5c0
{

	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
		m_dComponentList[i].GetData()->RenderCameraDebug();

}


// Lets the blending components of this camera compete to provide the settings for a blend between two cameras.
// A blend that scores at least bestScore replaces the best one so far.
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


// Returns the first component of the given type, or 0 if the camera has none.
TCameraControlComponentBase* ICameraControl::FindComponent(int CameraId) // FUNCTION: SHH 0x1049a6f0
{
	for (int i = 0, nComponents = m_dComponentList.Length(); i < nComponents; ++i)
	{
		if (CameraId == m_dComponentList[i].GetData()->GetComponentId())
			return m_dComponentList[i].GetData();
	}

	return 0;
}


// Returns the camera's own name, or the name of the object if it has none.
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
// Converts a priority name from the XML file to its value, ignoring case. Unknown names mean navigation.
ECameraPriority ICameraControl::GetPriorityByString(const char* priority) // FUNCTION: SHH 0x1049a800
{

	for (int i = 0; g_pCameraPriorityStrings[i]; ++i)
	{
		if (StrICmp(priority, g_pCameraPriorityStrings[i]) == 0)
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



// Starts without a linked camera.
ICameraControlHelper::ICameraControlHelper() // FUNCTION: SHH 0x1049a950
{
	m_pCameraControl = 0;
	m_timerGroup = 25;
}


// Has nothing to release beyond the members.
ICameraControlHelper::~ICameraControlHelper() // FUNCTION: SHH 0x1049a9d0
{
}

// Makes this object the owner of its helper bound.
bool ICameraControlHelper::Init() // FUNCTION: SHH 0x1049a9f0
{
    m_helperBound.Init(this);
    return IObject::Init();
}
// Exposes the helper bound, which can limit where a camera moves, to the editor.
void ICameraControlHelper::Prop_Serialize() // FUNCTION: SHH 0x1049aa20
{
	GetClassScriptDef()->Prop_AddGrp_("Helper Bound", m_helperBound, 0, __FILE__, __LINE__);

	IObject::Prop_Serialize();
}


// Adds nothing to the debug text of the base class.
bool ICameraControlHelper::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1049aab0
{
    return IObject::GetDebugWatchInfo(dList, mode, worldOrigin);
}
// Draws the helper in the editor as a target icon with its bound.
void ICameraControlHelper::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1049aae0
{
	dList.Add(new TInstRenderDataSprite("target", 32.0f));
	m_helperBound.SlayEd_QueryDrawInfo(dList, 0);
	IEntity::SlayEd_QueryDrawInfo(dList);
}










// Returns a debug description of the helper bound.
TString ICameraControlHelper::GetDebugString() // FUNCTION: SHH 0x1049ac10
{
    return m_helperBound.GetDebugString();
}

#include "TProperty.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdSequenceOptimizers.hpp"

// FUNCTION: SHH 0x104a0930 ??4?$TArray@UTPrimaryFocus@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x104a0a10 ?Clear@?$TArray@UTPrimaryFocus@@@@QAEXXZ

// FUNCTION: SHH 0x104a0ad0 ??4?$TArray@UTCameraControlBlenderData@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x104a0f90 ?Add@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEHABU?$IInstancePtr@UIScreenShake@@@@@Z

// FUNCTION: SHH 0x104a1130 ?Contains@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QBE_NABU?$IInstancePtr@UIScreenShake@@@@@Z // The IInstancePtr array equality path differs.

// FUNCTION: SHH 0x104a2040 ??0?$TArray@UTCameraControlComponentController@@@@QAE@XZ

// FUNCTION: SHH 0x104a20c0 ??1?$TArray@UTCameraControlComponentController@@@@UAE@XZ

// FUNCTION: SHH 0x104a21c0 ?Clear@?$TArray@UTCameraControlComponentController@@@@QAEXXZ

// FUNCTION: SHH 0x104a2250 ?Reset@?$TArray@UTCameraControlComponentController@@@@QAEXXZ

// FUNCTION: SHH 0x104a2310 ?OnHeapSwitch@?$TArray@UTCameraControlComponentController@@@@UAEXXZ

// FUNCTION: SHH 0x104a2350 ?OnHeapReset@?$TArray@UTCameraControlComponentController@@@@UAEXXZ

// FUNCTION: SHH 0x104a2420 ?Add@?$TArray@UTCameraControlComponentController@@@@QAEHABUTCameraControlComponentController@@@Z

// FUNCTION: SHH 0x104a25e0 ?Remove@?$TArray@UTCameraControlComponentController@@@@QAE_NH@Z

// FUNCTION: SHH 0x104a28a0 ?Add@?$TArray@UTFileName@@@@QAEHABUTFileName@@@Z // The retail TFileName insertion move and unwind path differs.

// FUNCTION: SHH 0x104a3830 ??$ClearAndDelete@U?$TArray@PAUTCameraControlComponentBase@@@@@@YAXAAU?$TArray@PAUTCameraControlComponentBase@@@@@Z

// FUNCTION: SHH 0x104a3a50 ??$rtti_cast@UTCamComPositioning@@@@YAPAUTCamComPositioning@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x104a3ac0 ??$rtti_cast@UTCamComBlending@@@@YAPAUTCamComBlending@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x104a3f20 ?Reset@?$TArray@UTPrimaryFocus@@@@QAEXXZ

// FUNCTION: SHH 0x104a4010 ?Add@?$TArray@UTPrimaryFocus@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x104a40a0 ?Reset@?$TArray@UTCameraControlBlenderData@@@@QAEXXZ

// FUNCTION: SHH 0x104a4160 ?Add@?$TArray@UTCameraControlBlenderData@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x104a4350 ?Idx@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QBEHABU?$IInstancePtr@UIScreenShake@@@@@Z // The IInstancePtr array lookup comparison differs.

// FUNCTION: SHH 0x104a4480 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@AAEXXZ

// FUNCTION: SHH 0x104a4f10 ?At@?$TArray@UTCameraControlComponentController@@@@QAEAAUTCameraControlComponentController@@H@Z

// FUNCTION: SHH 0x104a5000 ?Erase@?$TArray@UTCameraControlComponentController@@@@QAEXPAUTCameraControlComponentController@@0@Z

// FUNCTION: SHH 0x104a50e0 ?Expand@?$TArray@UTCameraControlComponentController@@@@AAEXH@Z

// FUNCTION: SHH 0x104a5180 ?MoveToNewBuffer@?$TArray@UTCameraControlComponentController@@@@AAEXXZ

// FUNCTION: SHH 0x104a5200 ??$Destroy@PAUTCameraControlComponentController@@@opt@@YAXPAUTCameraControlComponentController@@0@Z

// FUNCTION: SHH 0x104a5940 ?MoveToNewBuffer@?$TArray@UTFileName@@@@AAEXXZ // The retail TFileName element movement path differs.

// FUNCTION: SHH 0x104a6bb0 ??$Add@PBUTPrimaryFocus@@@?$TArray@UTPrimaryFocus@@@@QAEXPBUTPrimaryFocus@@0@Z

// FUNCTION: SHH 0x104a6bf0 ??$Add@PBUTCameraControlBlenderData@@@?$TArray@UTCameraControlBlenderData@@@@QAEXPBUTCameraControlBlenderData@@0@Z

// FUNCTION: SHH 0x104a6d50 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIScreenShake@@@@@@QAEXH@Z

// FUNCTION: SHH 0x104a74c0 ??4?$TArray@UTCameraControlComponentController@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x104a75a0 ?SetAllocLength@?$TArray@UTCameraControlComponentController@@@@QAEXH@Z

// FUNCTION: SHH 0x104a7710 ?Allocate@?$TArray@UTCameraControlComponentController@@@@CAPAUTCameraControlComponentController@@H@Z

// FUNCTION: SHH 0x104a7c60 ?SetAllocLength@?$TArray@UTFileName@@@@QAEXH@Z // The retail TFileName element construction path differs.

// FUNCTION: SHH 0x104a9360 ??$Move@PAU?$IInstancePtr@UIScreenShake@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIScreenShake@@@@00@Z

// FUNCTION: SHH 0x104a94e0 ?Add@?$TArray@UTCameraControlComponentController@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x104a9e30 ??$Add@PBUTCameraControlComponentController@@@?$TArray@UTCameraControlComponentController@@@@QAEXPBUTCameraControlComponentController@@0@Z

// FUNCTION: SHH 0x104aa710 ?CreateInstance@?$TScriptDefTemplate@UICameraControl@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104aa890 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControl@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104aa8c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControl@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104a3c40 ??_G?$TArray@UTCameraControlComponentController@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104a11c0 ??0?$TArray@UTActiveCameraControl@@@@QAE@XZ

// FUNCTION: SHH 0x104a1240 ??1?$TArray@UTActiveCameraControl@@@@UAE@XZ

// FUNCTION: SHH 0x104a1340 ?Clear@?$TArray@UTActiveCameraControl@@@@QAEXXZ

// FUNCTION: SHH 0x104a13d0 ?Reset@?$TArray@UTActiveCameraControl@@@@QAEXXZ

// FUNCTION: SHH 0x104a1490 ?OnHeapSwitch@?$TArray@UTActiveCameraControl@@@@UAEXXZ

// FUNCTION: SHH 0x104a14d0 ?OnHeapReset@?$TArray@UTActiveCameraControl@@@@UAEXXZ

// FUNCTION: SHH 0x104a19e0 ?Remove@?$TArray@UTActiveCameraControl@@@@QAE_NH@Z

// FUNCTION: SHH 0x104a1a50 ?Sort@?$TArray@UTActiveCameraControl@@@@QAEXP6AHPBUTActiveCameraControl@@0@Z@Z

// FUNCTION: SHH 0x104a4560 ?At@?$TArray@UTActiveCameraControl@@@@QAEAAUTActiveCameraControl@@H@Z

// FUNCTION: SHH 0x104a4650 ?Erase@?$TArray@UTActiveCameraControl@@@@QAEXPAUTActiveCameraControl@@0@Z

// FUNCTION: SHH 0x104a4740 ?Sort@?$TArray@UTActiveCameraControl@@@@QAEXHHP6AHPBUTActiveCameraControl@@0@Z@Z

// FUNCTION: SHH 0x104a4850 ?Expand@?$TArray@UTActiveCameraControl@@@@AAEXH@Z

// FUNCTION: SHH 0x104a48f0 ?MoveToNewBuffer@?$TArray@UTActiveCameraControl@@@@AAEXXZ

// FUNCTION: SHH 0x104a4970 ??$Destroy@PAUTActiveCameraControl@@@opt@@YAXPAUTActiveCameraControl@@0@Z

// FUNCTION: SHH 0x104a49d0 ??$MoveBackwards@PAUTActiveCameraControl@@PAU1@@opt@@YAXPAUTActiveCameraControl@@00@Z
// FUNCTION: SHH 0x104a6f70 ?SetAllocLength@?$TArray@UTActiveCameraControl@@@@QAEXH@Z

// FUNCTION: SHH 0x104a70d0 ?Allocate@?$TArray@UTActiveCameraControl@@@@CAPAUTActiveCameraControl@@H@Z

// FUNCTION: SHH 0x104aaab0 ?CreateInstance@?$TScriptDefTemplate@UICameraControlHelper@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104aac30 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlHelper@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104aac60 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlHelper@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104a3b70 ??_E?$TArray@UTActiveCameraControl@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1049ecf0 ??_EICameraControlManager@@UAEPAXI@Z

// FUNCTION: SHH 0x104a27b0 ??4?$TArray@UTEnemyFocus@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x104a5430 ?Reset@?$TArray@UTEnemyFocus@@@@QAEXXZ

// FUNCTION: SHH 0x104a5500 ?Add@?$TArray@UTEnemyFocus@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x104a5590 ?Add@?$TArray@UTEnemyFocus@@@@QAEHABUTEnemyFocus@@@Z

// FUNCTION: SHH 0x104a57a0 ?Erase@?$TArray@UTEnemyFocus@@@@QAEXPAUTEnemyFocus@@0@Z

// FUNCTION: SHH 0x104a7b00 ?Expand@?$TArray@UTEnemyFocus@@@@AAEXH@Z

// FUNCTION: SHH 0x104a7ba0 ?MoveToNewBuffer@?$TArray@UTEnemyFocus@@@@AAEXXZ

// FUNCTION: SHH 0x104a7c20 ??$Add@PBUTEnemyFocus@@@?$TArray@UTEnemyFocus@@@@QAEXPBUTEnemyFocus@@0@Z

// FUNCTION: SHH 0x104a9790 ?SetAllocLength@?$TArray@UTEnemyFocus@@@@QAEXH@Z // The TEnemyFocus allocation cleanup path differs.

// FUNCTION: SHH 0x104a98f0 ?Allocate@?$TArray@UTEnemyFocus@@@@CAPAUTEnemyFocus@@H@Z

// FUNCTION: SHH 0x104aa370 ?CreateInstance@?$TScriptDefTemplate@UICameraControlManager@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104aa4f0 ?GetTypeInfo@?$TScriptDefTemplate@UICameraControlManager@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104aa520 ?CreateDefaultInstance@?$TScriptDefTemplate@UICameraControlManager@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104a6970 ??0TEnemyFocus@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104aa6c0 ??_G?$TScriptDefTemplate@UICameraControlManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104a15a0 ?Insert@?$TArray@UTActiveCameraControl@@@@QAEPAUTActiveCameraControl@@PAU2@ABU2@@Z

// FUNCTION: SHH 0x104a4ab0 ??0TActiveCameraControl@@QAE@ABU0@@Z
// FUNCTION: SHH 0x104a1ed0 ??1?$TStack@PBD@@UAE@XZ

// FUNCTION: SHH 0x104a1f00 ?Pop@?$TStack@PBD@@QAEXXZ

// FUNCTION: SHH 0x104a1fc0 ?Top@?$TStack@PBD@@QBEABQBDXZ

// FUNCTION: SHH 0x104a3bf0 ??_G?$TStack@PBD@@UAEPAXI@Z

INSTANCE_IMPLEMENT(ICameraControlTriggerBound, IEntity) // FUNCTION: SHH 0x1049ac50 // FUNCTION: SHH 0x1049ac60 // FUNCTION: SHH 0x1049ac70 // FUNCTION: SHH 0x1049ac80 // FUNCTION: SHH 0x1049ac90
// Starts without a camera and can be triggered any number of times.
ICameraControlTriggerBound::ICameraControlTriggerBound() // FUNCTION: SHH 0x1049acd0
{
	managerFlags |= MANAGERFLAG_UNK40;
	m_timerGroup = 25;
	m_pCameraControl = static_cast<ICameraControl*>(0);
	m_bTriggerOnceOnly = false;
	m_triggerCount = 0;
}
// Has nothing to release beyond the members.
ICameraControlTriggerBound::~ICameraControlTriggerBound() // FUNCTION: SHH 0x1049adc0
{
}
// Creates the trigger volume, which reacts to the collision class of the player.
bool ICameraControlTriggerBound::Init() // FUNCTION: SHH 0x1049ade0
{
	m_bound.Init(this, PHYSICS_CLASS_PLAYER, TVector(0.0f, 0.0f, 0.0f));
	return IEntity::Init();
}
// Accepts only the player, and only if a camera is linked to the bound.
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
// Turns the linked camera on when the player enters, only once if so set. The touch area keeps its size.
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
// Releases the camera when the player leaves, even if entering did not count. The touch area keeps its size.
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
// Exposes the linked camera, the trigger-once option and the bound to the editor.
void ICameraControlTriggerBound::Prop_Serialize() // FUNCTION: SHH 0x1049afe0
{
	GetClassScriptDef()->Prop_AddInstPtr("Camera Control Object", m_pCameraControl, 0)->SetHelpText("Link this to a Camera Control Object");
	GetClassScriptDef()->Prop_AddBool("Trigger Once Only?", m_bTriggerOnceOnly, 0)->SetHelpText("Whether this trigger bound can only be triggered once.");
	m_bound.Prop_Serialize(GetClassScriptDef());
	IObject::Prop_Serialize();
}
// Adds nothing to the debug text of the base class.
bool ICameraControlTriggerBound::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1049b070
{
	return IEntity::GetDebugWatchInfo(dList, mode, worldOrigin);
}
// Draws a trigger icon, the bound and a link to the camera in the editor.
void ICameraControlTriggerBound::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1049b0a0
{
	dList.Add(new TInstRenderDataSprite("triggercamera", 32.0f));
	m_bound.SlayEd_QueryDrawInfo(dList, 0);
	if (m_pCameraControl)
		dList.Add(new TInstRenderDataLink(this, m_pCameraControl, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	IEntity::SlayEd_QueryDrawInfo(dList);
}
// Changes only the stored size of the bound. The physics volume that detects touches keeps its size.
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

// FUNCTION: SHH 0x1049fbc0 ?Destructor@?$TControllerItemInterface@UTCamComPrimaryFocusList@@@@SAXPAX@Z

// FUNCTION: SHH 0x1049fc10 ?Constructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAPAUTCamComPositioning@@XZ

// FUNCTION: SHH 0x1049fca0 ?Destructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAXPAX@Z

// FUNCTION: SHH 0x1049fcf0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAPAUTCamComConstrainDistance@@XZ

// FUNCTION: SHH 0x1049fd80 ?Destructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAXPAX@Z

// FUNCTION: SHH 0x1049fdd0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAPAUTCamComConstrainPosition@@XZ

// FUNCTION: SHH 0x1049fe60 ?Destructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAXPAX@Z

// FUNCTION: SHH 0x1049feb0 ?Constructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAPAUTCamComConstrainRotation@@XZ

// FUNCTION: SHH 0x1049ff40 ?Destructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAXPAX@Z

// FUNCTION: SHH 0x1049ff90 ?Constructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAPAUTCamComConstrainFOV@@XZ

// FUNCTION: SHH 0x104a0020 ?Destructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a0070 ?Constructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAPAUTCamComControlOrientation@@XZ

// FUNCTION: SHH 0x104a0100 ?Destructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a0150 ?Constructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAPAUTCamComControlPivot@@XZ

// FUNCTION: SHH 0x104a01e0 ?Destructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a0230 ?Constructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAPAUTCamComCollideGeometry@@XZ

// FUNCTION: SHH 0x104a02c0 ?Destructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a0310 ?Constructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAPAUTCamComSmoothing@@XZ

// FUNCTION: SHH 0x104a03a0 ?Destructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a03f0 ?Constructor@?$TControllerItemInterface@UTCamComFraming@@@@SAPAUTCamComFraming@@XZ

// FUNCTION: SHH 0x104a0480 ?Destructor@?$TControllerItemInterface@UTCamComFraming@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a04d0 ?Constructor@?$TControllerItemInterface@UTCamComBlending@@@@SAPAUTCamComBlending@@XZ

// FUNCTION: SHH 0x104a0560 ?Destructor@?$TControllerItemInterface@UTCamComBlending@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a05b0 ?Constructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAPAUTCamComLookAhead@@XZ

// FUNCTION: SHH 0x104a0640 ?Destructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a0690 ?Constructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAPAUTCamComFirstPerson@@XZ

// FUNCTION: SHH 0x104a0720 ?Destructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a0770 ?Constructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAPAUTCamComAnimatedCamera@@XZ

// FUNCTION: SHH 0x104a0800 ?Destructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a0850 ?Constructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAPAUTCamComOmniNavigation@@XZ

// FUNCTION: SHH 0x104a08e0 ?Destructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAXPAX@Z

// FUNCTION: SHH 0x104a3d20 ?PropConstructor@?$TControllerItemInterface@UTCamComPrimaryFocusList@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3d40 ?PropConstructor@?$TControllerItemInterface@UTCamComPositioning@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3d60 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainDistance@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3d80 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainPosition@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3da0 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainRotation@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3dc0 ?PropConstructor@?$TControllerItemInterface@UTCamComConstrainFOV@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3de0 ?PropConstructor@?$TControllerItemInterface@UTCamComControlOrientation@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3e00 ?PropConstructor@?$TControllerItemInterface@UTCamComControlPivot@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3e20 ?PropConstructor@?$TControllerItemInterface@UTCamComCollideGeometry@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3e40 ?PropConstructor@?$TControllerItemInterface@UTCamComSmoothing@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3e60 ?PropConstructor@?$TControllerItemInterface@UTCamComFraming@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3e80 ?PropConstructor@?$TControllerItemInterface@UTCamComBlending@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3ea0 ?PropConstructor@?$TControllerItemInterface@UTCamComLookAhead@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3ec0 ?PropConstructor@?$TControllerItemInterface@UTCamComFirstPerson@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3ee0 ?PropConstructor@?$TControllerItemInterface@UTCamComAnimatedCamera@@@@SAPAXXZ

// FUNCTION: SHH 0x104a3f00 ?PropConstructor@?$TControllerItemInterface@UTCamComOmniNavigation@@@@SAPAXXZ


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



#include "TInstRenderData.h"








// FUNCTION: SHH 0x104a8360 ??$Prop_Controller_Add__@UTCamComPrimaryFocusList@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComPrimaryFocusList@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8460 ??$Prop_Controller_Add__@UTCamComPositioning@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComPositioning@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8560 ??$Prop_Controller_Add__@UTCamComConstrainDistance@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainDistance@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8660 ??$Prop_Controller_Add__@UTCamComConstrainPosition@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainPosition@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8760 ??$Prop_Controller_Add__@UTCamComConstrainRotation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainRotation@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8860 ??$Prop_Controller_Add__@UTCamComConstrainFOV@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComConstrainFOV@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8960 ??$Prop_Controller_Add__@UTCamComControlOrientation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComControlOrientation@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8a60 ??$Prop_Controller_Add__@UTCamComControlPivot@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComControlPivot@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8b60 ??$Prop_Controller_Add__@UTCamComCollideGeometry@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComCollideGeometry@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8c60 ??$Prop_Controller_Add__@UTCamComSmoothing@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComSmoothing@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8d60 ??$Prop_Controller_Add__@UTCamComFraming@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComFraming@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8e60 ??$Prop_Controller_Add__@UTCamComLookAhead@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComLookAhead@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a8f60 ??$Prop_Controller_Add__@UTCamComBlending@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComBlending@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a9060 ??$Prop_Controller_Add__@UTCamComFirstPerson@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComFirstPerson@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a9160 ??$Prop_Controller_Add__@UTCamComAnimatedCamera@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComAnimatedCamera@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a9260 ??$Prop_Controller_Add__@UTCamComOmniNavigation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTCamComOmniNavigation@@P6APAXXZP6AXPAX@Z0H@Z

// FUNCTION: SHH 0x104a38f0 ??$XML_ElementInstanceList@UTCameraControlComponentBase@@UTCameraControlController@@@TXMLPropertyFormatter@@QAEXABUTCameraControlController@@AAU?$TArray@PAUTCameraControlComponentBase@@@@H@Z
#include "XMLDataLoader.hpp"
// FUNCTION: SHH 0x104a59c0 ??$Res_DeserializeBinary@UICameraControl@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x104a5ed0 ??$Res_DeserializeText@UICameraControl@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z

// FUNCTION: SHH 0x104a7ee0 ??$XML_DeserializeBinary@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NAAUICameraControl@@AAUTArchive@@@Z

// FUNCTION: SHH 0x104a8130 ??$XML_DeserializeText@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUICameraControl@@AAUTArchive@@HPAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x104a8260 ??$XML_SerializeBinary@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NAAUICameraControl@@AAUTArchive@@@Z

// FUNCTION: SHH 0x104a9c10 ??$Serialize@UICameraControl@@@TXMLPropertyFormatter@@AAEXPBDAAUICameraControl@@AAUTArchive@@@Z

// FUNCTION: SHH 0x104a9d40 ??$XML_DeserializeText@UICameraControl@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUICameraControl@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x104aa190 ??$Deserialize@UICameraControl@@@TXMLPropertyFormatter@@AAEXPBDAAUICameraControl@@PBUTXMLPropNodeLink@@@Z

// FUNCTION: SHH 0x1049ee20 ??4TCamComConstrainRotation@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049ee90 ??4TCamComConstrainFOV@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049ef50 ??4TCamComControlPivot@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049f020 ??4TCamComLookAhead@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049f140 ??4TCamComOmniNavigation@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1049f660 ??4TEnemyArray@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x104a2a70 ??$XML_Deserialize@UICameraControl@@@TXMLDataLoader@@SA_NPBDAAUICameraControl@@ABUTFileName@@_N@Z

// FUNCTION: SHH 0x104a5b60 ??$XML_DeserializeDelegate@UICameraControl@@@TXMLDataLoader@@SA_NPBDAAUICameraControl@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z

// FUNCTION: SHH 0x104a6090 ??$XML_SerializeBinaryOnlyIfNeeded@UICameraControl@@@TXMLDataLoader@@SAXAAUICameraControl@@ABUTFileName@@I@Z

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
