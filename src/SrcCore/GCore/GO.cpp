#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "IObject.h"
#include "GO.h"
#include "gameexec.h"
#include "Manager_Object.h"
#include "Manager_Time.h"
#include "TGCoreInterface.h"
#include "GameConsoleDebugDisplays.h"
#include "GObjects/ICameraControl.h"
#include "GObjects/InstanceManager.h"
#include "../../Slayer/Standard/StdRandom.h"
#include "../../Slayer/Standard/StdTimer.h"
#include "../../Slayer/Standard/StdMemory.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdMapSequencer.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"

float TGO::s_streamCinematicTime = 0.0f;
bool TGO::s_hudEnabled = true;
int TGO::s_userCineIsRunningLock = 0;
int TGO::s_nRunningDirectorCount = 0;
TGO_Editor* TGO::s_pEditor = 0;

static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

TGameMapManager* TGO::Interface_GameMapManager() // STUB: SHH 0x10211400
{
	return gGame->m_pManager_Map;
}

TDialogueEngine* TGO::Interface_DialogueEngine() // STUB: SHH 0x10211490
{
	return gGame ? gGame->m_pDialogueEngine : 0;
}

const char* TGO::Interface_GetGameName() // STUB: SHH 0x102114c0
{
	if (gGame && IStandard->base.pIF->pStaticParams)
		return TGCoreInterface::GetGCoreInterface()->GetGameName();
	else
		return "";
}

const char* TGO::Interface_GetVersionNumber() // STUB: SHH 0x10211510
{
	if (gGame && IStandard->base.pIF->pStaticParams)
		return TGCoreInterface::GetGCoreInterface()->GetVersionNumber();
	else
		return "";
}

TMapSequencer* TGO::Interface_GetMapSequencer() // STUB: SHH 0x102115a0
{
	return IEngine()->pMapSequencer;
}

unsigned int TGO::GetSceneVersion() // STUB: SHH 0x102115c0
{
	return gGame ? gGame->m_sceneVersion : 0;
}

float TGO::QueryTargetLOD() // STUB: SHH 0x102115f0
{
	return gGame ? gGame->m_targetLOD : 1.0f;
}

void TGO::UIMessage(const TString& message, bool warning, float messageAdjustTime, const TRGBA& color, bool treatAsGameplay) // STUB: SHH 0x102116f0
{
	UIMessage(*message, warning, messageAdjustTime, color, treatAsGameplay);
}

void TGO::TimeScaleReset() // STUB: SHH 0x10211c50
{
	gGame->m_pManagerTime->ResetTimeScale();
}

void TGO::TimeScaleSetOneTick(float fScale) // STUB: SHH 0x10211d70
{
	gGame->m_pManagerTime->TimeScaleSetOneTick(fScale);
}

float TGO::TimeScaleGet() // STUB: SHH 0x10211da0
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->QueryApplyTimescale();
	return 1.0f;
}

float TGO::TimeGetTotalElapsed() // STUB: SHH 0x10211de0
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->totalElapsedGameTime;
	return 1.0f;
}

float TGO::TimeGetTotalElapsedWithPause() // STUB: SHH 0x10211e10
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->totalElapsedGameTimeWithPause;
	return 1.0f;
}

bool TGO::InShellMode() // STUB: SHH 0x10211e40
{
	if (IEngine()->pMapSequencer)
		return IEngine()->pMapSequencer->InShellMode();
	return true;
}

bool TGO::RunningEngine() // STUB: SHH 0x10212210
{
	return !IEngine()->bSlayEd;
}

bool TGO::RunningEditor() // STUB: SHH 0x10212240
{
	return IEngine()->bSlayEd;
}

void TGO::RandSeed(unsigned int seed) // STUB: SHH 0x10212320
{
	TRandom::Seed(seed);
}

float TGO::Rand(float max) // STUB: SHH 0x10212340
{
	return TRandom::Rand(max);
}

float TGO::RandUnit() // STUB: SHH 0x10212360
{
	return TRandom::RandUnit();
}

int TGO::RandInt(int max) // STUB: SHH 0x10212370
{
	return TRandom::RandInt(max);
}

float TGO::RandInRange(float min, float max) // STUB: SHH 0x10212390
{
	return TRandom::RandInRange(min, max);
}

float TGO::RandPlusMinus(float baseline, float percent) // STUB: SHH 0x102123b0
{
	return TRandom::RandPlusMinus(baseline, percent);
}

TVector TGO::RandInRange(const TVector& min, const TVector& max) // STUB: SHH 0x102123d0
{
	return TRandom::RandInRange(min, max);
}

TVector2 TGO::RandNormal2() // STUB: SHH 0x102123f0
{
	return TRandom::RandNormal2();
}

TVector TGO::RandNormal() // STUB: SHH 0x10212410
{
	return TRandom::RandNormal();
}

TVector2 TGO::RandInUnitCircle() // STUB: SHH 0x10212430
{
	return TRandom::RandInUnitCircle();
}

TVector TGO::RandInUnitSphere() // STUB: SHH 0x10212450
{
	return TRandom::RandInUnitSphere();
}

float TGO::GetElapsedTimeThisFrame() // STUB: SHH 0x10212790
{
	if (gGame)
		return gGame->m_elapsed;
	return 0.0f;
}

float TGO::GetTotalElapsedGameTime() // STUB: SHH 0x102127b0
{
	if (gGame)
		return gGame->m_pManagerTime->totalElapsedGameTime;
	return 0.0f;
}

float TGO::GetTotalElapsedGameTimeWithPause() // STUB: SHH 0x102127d0
{
	if (gGame)
		return gGame->m_pManagerTime->totalElapsedGameTimeWithPause;
	return 0.0f;
}

bool TGO::InTimeFreezeMode() // STUB: SHH 0x102127f0
{
	if (gGame)
		return gGame->m_pManagerTime->inTimeFreezeMode;
	return false;
}

void TGO::SetTimeFreezeMode(bool bOn) // STUB: SHH 0x10212810
{
	if (gGame)
		gGame->m_pManagerTime->inTimeFreezeMode = bOn;
}

float TGO::Time_GetTrueElapsed() // STUB: SHH 0x10212830
{
	if (gGame)
		return gGame->m_pManagerTime->GetTrueElapsed();
	return 0.0f;
}

bool TGO::FullFrameHasElapsed() // STUB: SHH 0x10212860
{
	return gGame->m_fullFrameElapsed;
}

float TGO::Time_GetModifiedElapsed() // STUB: SHH 0x10212870
{
	if (gGame)
		return gGame->m_pManagerTime->GetModifiedElapsed();
	return 0.0f;
}

TIMER_HANDLE TGO::TimerBegin() // STUB: SHH 0x102128a0
{
	TIMER_HANDLE handle;
	handle.mark = TTimerManager::GetClocks();
	return handle;
}

float TGO::TimerElapsed(const TIMER_HANDLE& handle) // STUB: SHH 0x102128c0
{
	return TTimerManager::GetClocksDeltaAndConvertMs(handle.mark);
}

float TGO::TimerElapsedAndReset(TIMER_HANDLE& handle) // STUB: SHH 0x102128e0
{
	unsigned __int64 prev = handle.mark;
	handle.mark = TTimerManager::GetClocks();
	return TTimerManager::ConvertDeltaClocksToMs(handle.mark, prev);
}

void TGO::CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat) // STUB: SHH 0x10212920
{
	TManager_Object::CreateObjectTimer(pObject, handle, milisecondDelay, continuallyRepeat);
}

bool TGO::DestroyObjectTimer(IObject* pObject, int handle) // STUB: SHH 0x10212940
{
	return TManager_Object::DestroyObjectTimer(pObject, handle);
}

bool TGO::Object_IsPersistent(IObject* pObject) // STUB: SHH 0x10212960
{
	return gGame->m_pManagerObject->IsObjectPersistent(pObject);
}

void TGO::Object_UpdateManagerFlags(IObject* pObject, bool bForceUpdate) // STUB: SHH 0x10212980
{
	if (gGame && gGame->m_pManagerObject)
		gGame->m_pManagerObject->UpdateInstanceManagerFlags(pObject, bForceUpdate);
}

IObject* TGO::Object_SpawnBegin(TScriptDef* pDef) // STUB: SHH 0x10212f90
{
	Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
	IObject* pObject = (IObject*)TInstanceManager::CreateInstance(pDef);
	Mem_PopCategory("Game Objects: Initialized");
	return pObject;
}

bool TGO::Object_SpawnAbort(IObject* pObject) // STUB: SHH 0x10212fd0
{
	delete pObject;
	return true;
}

bool TGO::Object_DestroyAllOwned(IObject* pObject) // STUB: SHH 0x102139a0
{
	if (gGame && gGame->m_pManagerObject)
		gGame->m_pManagerObject->DestroyAllOwned(pObject);
	return true;
}

IObject* TGO::GetCamera() // STUB: SHH 0x102145a0
{
	return (IObject*)GetCameraManager();
}

ICameraControlManager* TGO::GetCameraManager() // STUB: SHH 0x102145b0
{
	TStandardPersistent* p = TStandardPersistent::Get(false);
	if (p)
		return p->m_pCameraManager;
	return 0;
}

IObject* TGO::GetPlayer() // STUB: SHH 0x102145e0
{
	IObject* pRet = 0;
	if (IStandard->base.pIF->pStaticParams && !gGame->m_bNoPlayer)
	{
		TStandardPersistent* p = TStandardPersistent::Get(false);
		if (p)
			pRet = (IObject*)p->pCharacter;
	}
	return pRet;
}

ICharacter* TGO::GetPrimaryCharacter() // STUB: SHH 0x10214630
{
	return gGame->GetPrimaryCharacter();
}

ICharacter* TGO::GetSecondaryCharacter() // STUB: SHH 0x10214640
{
	return gGame->GetSecondaryCharacter();
}

bool TGO::AIDisabled() // STUB: SHH 0x10214740
{
	return IStandard->base.pIF->pDynamicParams->aiDisabled;
}

void TGO::ToggleAI() // STUB: SHH 0x10214760
{
	if (gGame)
		gGame->ToggleAllAICharsFreeze();
}

int TGO::GetMaxLights() // STUB: SHH 0x10214780
{
	return IStandard->base.pIF->pDynamicParams->maxLights;
}

bool TGO::GodMode() // STUB: SHH 0x102147a0
{
	return IStandard->base.pIF->pDynamicParams->godMode;
}

bool TGO::UseAttackRanges() // STUB: SHH 0x102147c0
{
	return IStandard->base.pIF->pDynamicParams->useRanges;
}

void TGO::RecomputeSceneAmbient() // STUB: SHH 0x102147e0
{
}

bool TGO::PlayCinematics() // STUB: SHH 0x102147f0
{
	return true;
}

bool TGO::ParticlesEnabled() // STUB: SHH 0x10214800
{
	if (RunningEditor())
		return true;
	return IStandard->base.pIF->pDynamicParams->conRenderOptions.particles;
}

bool TGO::MPServerOrClient() // STUB: SHH 0x102148f0
{
	if (RunningEditor())
		return false;
	return MPClient() || MPServer();
}

bool TGO::MPServerAndClient() // STUB: SHH 0x10214940
{
	if (RunningEditor())
		return false;
	return MPClient() && MPServer();
}

TNetworkManager* TGO::NetworkManager() // STUB: SHH 0x102149f0
{
	return gGame->m_pNetworkManager;
}

bool TGO::GetWorldBoundBox(TBoundBox& aWorldBound) // STUB: SHH 0x10214a00
{
	return false;
}

bool TGO::InViewFrustum(const TBoundBox& box) // STUB: SHH 0x10214ac0
{
	if (!TRndCamera::GetCurrent())
		return false;
	TRndCamera* pCam = TRndCamera::GetCurrent();
	return pCam->GetBoxVisibility(box) != VISIBILITY_INVISIBLE;
}

void TGO::Cine_UserCutSceneRunning_Lock() // STUB: SHH 0x10214d20
{
	s_userCineIsRunningLock++;
}

void TGO::Cine_SetStreamTime(float t) // STUB: SHH 0x10214f30
{
	s_streamCinematicTime = t;
}

void TGO::DumpTimerHierarchy() // STUB: SHH 0x10214f50
{
	TConsoleDebugDisplayTimer::s_bLogNextFrame = true;
}

bool TGO::WasRenderedThisFrame(IObject* pObject) // STUB: SHH 0x10214f60
{
	return false;
}

bool TGO::WasRenderedLastFrame(IObject* pObject) // STUB: SHH 0x10214f70
{
	return false;
}

bool TGO::ConsideredOnscreen(IObject* pObject) // STUB: SHH 0x10214f80
{
	return false;
}

bool TGO::IsGameFrozen() // STUB: SHH 0x102152c0
{
	return gGame->m_bFrozen || gGame->m_pManagerTime->inTimeFreezeMode;
}

bool TGO::IsSoundFrozen() // STUB: SHH 0x10215300
{
	return gGame->m_bSoundFrozen;
}

bool TGO::IsMusicFrozen() // STUB: SHH 0x10215310
{
	return gGame->m_bMusicFrozen;
}

bool TGO::IsFrozenTimeStepped() // STUB: SHH 0x10215320
{
	return IsGameFrozen() && gGame->m_pManagerTime->IsDebugTimeStepped();
}

void TGO::EnableHUD(bool enabled) // STUB: SHH 0x10215370
{
	s_hudEnabled = enabled;
}

bool TGO::IsHUDEnabled() // STUB: SHH 0x10215380
{
	return s_hudEnabled;
}

bool TGO::SetRelativeObjectTickOrder(IObject* pTickFirst, IObject* pTickAfter) // STUB: SHH 0x10215390
{
	if (!pTickFirst || !pTickAfter || pTickFirst == pTickAfter || pTickFirst->managerSortOrder != pTickAfter->managerSortOrder)
		return false;
	return gGame->m_pManagerObject->SetTickOrder(pTickFirst, pTickAfter);
}

// ResetCamera requires ICameraControlManager definition (parked)

void TGO::List_GetAllObjects(TArray<IObject *>& dOutput) // STUB: SHH 0x10218870
{
	dOutput.Add(gGame->m_pManagerObject->QueryObjects());
}

void TGO::List_DeleteAllObjects(const char* pName) // STUB: SHH 0x10218890
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(pName);
}

void TGO::SetEditorInterface(TGO_Editor* pInterface) // STUB: SHH 0x10218b50
{
	s_pEditor = pInterface;
}

TGO_Editor* TGO::GetEditorInterface() // STUB: SHH 0x10218b60
{
	return s_pEditor;
}

unsigned int TGO::AddNewTriggerEvent(const TTriggerInfo& aInfo) // STUB: SHH 0x10218b70
{
	if (IStandard->base.pIF->pStaticParams)
		return TConsoleDebugDisplayTrigger::AddNewTriggerEvent(aInfo);
	return 0;
}

void TGO::SceneShutdown() // STUB: SHH 0x10218c70
{
	s_nRunningDirectorCount = 0;
}

void TGO::RenderCollisionInfo() // STUB: SHH 0x10218f50
{
}

THash<IObject *>* TGO::HashedInstances() // STUB: SHH 0x10219410
{
	if (gGame->m_pManagerObject)
		return gGame->m_pManagerObject->HashedInstances();
	return 0;
}

// FUNCTION: SHH 0x1021c9f0 ?Add@?$TArray@PAUTString@@@@QAEHABQAUTString@@@Z
// FUNCTION: SHH 0x1021cb50 ??0?$TArray@PAUIObject@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1021cc20 ?Pop@?$TArray@M@@QAEMXZ
// FUNCTION: SHH 0x1021cd10 ?Add@?$TArray@USaveState@@@@QAEHABUSaveState@@@Z
// FUNCTION: SHH 0x1021ce60 ??0?$TArray@PAUTScriptDef@@@@QAE@XZ
// FUNCTION: SHH 0x1021cee0 ?Pop@?$TArray@PAUTScriptDef@@@@QAEPAUTScriptDef@@XZ
// FUNCTION: SHH 0x1021cf40 ?Remove@?$TArray@PAUTString@@@@QAE_NH@Z
// FUNCTION: SHH 0x1021cfb0 ?Idx@?$TArray@PAUTString@@@@QBEHABQAUTString@@@Z
// FUNCTION: SHH 0x1021d010 ?Expand@?$TArray@PAUTString@@@@AAEXH@Z
// FUNCTION: SHH 0x1021d0b0 ?MoveToNewBuffer@?$TArray@PAUTString@@@@AAEXXZ
// FUNCTION: SHH 0x1021d160 ?At@?$TArray@PAUIObject@@@@QBEABQAUIObject@@H@Z
// FUNCTION: SHH 0x1021d250 ?Remove@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAE_NH@Z
// FUNCTION: SHH 0x1021d350 ?At@?$TArray@USaveState@@@@QAEAAUSaveState@@H@Z
// FUNCTION: SHH 0x1021d440 ?Erase@?$TArray@USaveState@@@@QAEXPAUSaveState@@0@Z
// FUNCTION: SHH 0x1021d540 ?Expand@?$TArray@USaveState@@@@AAEXH@Z
// FUNCTION: SHH 0x1021d5e0 ?MoveToNewBuffer@?$TArray@USaveState@@@@AAEXXZ
// FUNCTION: SHH 0x1021d7a0 ?Erase@?$TArray@PAUTString@@@@QAEXPAPAUTString@@0@Z
// FUNCTION: SHH 0x1021d880 ?SetAllocLength@?$TArray@PAUTString@@@@QAEXH@Z
// FUNCTION: SHH 0x1021da30 ?Allocate@?$TArray@PAUTString@@@@CAPAPAUTString@@H@Z
// FUNCTION: SHH 0x1021da80 ?SetAllocLength@?$TArray@USaveState@@@@QAEXH@Z
// FUNCTION: SHH 0x1021dca0 ?Allocate@?$TArray@USaveState@@@@CAPAUSaveState@@H@Z
// FUNCTION: SHH 0x1021dcf0 ??0?$TArray@USaveState@@@@QAE@XZ
// FUNCTION: SHH 0x1021dd70 ?OnHeapSwitch@?$TArray@USaveState@@@@UAEXXZ
// FUNCTION: SHH 0x1021ddb0 ?OnHeapReset@?$TArray@USaveState@@@@UAEXXZ
// FUNCTION: SHH 0x1021de90 ??_G?$TArray@USaveState@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1021ded0 ??1?$TArray@USaveState@@@@UAE@XZ

template int TArray<TString*>::Add(TString* const&);
template TArray<IObject*>::TArray(TArray<IObject*> const&);
template float TArray<float>::Pop();
template int TArray<SaveState>::Add(SaveState const&);
template TArray<TScriptDef*>::TArray();
template TScriptDef* TArray<TScriptDef*>::Pop();
template bool TArray<TString*>::Remove(int);
template int TArray<TString*>::Idx(TString* const&)const ;
template void TArray<TString*>::Expand(int);
template void TArray<TString*>::MoveToNewBuffer();
template IObject* const& TArray<IObject*>::At(int)const ;
template bool TArray<IInstancePtr<IObject> >::Remove(int);
template SaveState& TArray<SaveState>::At(int);
template void TArray<SaveState>::Erase(SaveState*, SaveState*);
template void TArray<SaveState>::Expand(int);
template void TArray<SaveState>::MoveToNewBuffer();
template void TArray<TString*>::Erase(TString**, TString**);
template void TArray<TString*>::SetAllocLength(int);
template TString** TArray<TString*>::Allocate(int);
template void TArray<SaveState>::SetAllocLength(int);
template SaveState* TArray<SaveState>::Allocate(int);
template TArray<SaveState>::TArray();
template void TArray<SaveState>::OnHeapSwitch();
template void TArray<SaveState>::OnHeapReset();
template TArray<SaveState>::~TArray();

// STUB: SHH 0x1021cc80 ?Contains@?$TArray@U?$IInstancePtr@UIObject@@@@@@QBE_NABU?$IInstancePtr@UIObject@@@@@Z
template bool TArray<IInstancePtr<IObject> >::Contains(IInstancePtr<IObject> const&)const ;
// STUB: SHH 0x1021d2c0 ?Idx@?$TArray@U?$IInstancePtr@UIObject@@@@@@QBEHABU?$IInstancePtr@UIObject@@@@@Z
template int TArray<IInstancePtr<IObject> >::Idx(IInstancePtr<IObject> const&)const ;
