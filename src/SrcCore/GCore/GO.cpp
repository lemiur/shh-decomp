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
#include "GObjects/ILetterBox.h"
#include "GObjects/InstanceManager.h"
#include "../../Slayer/Standard/StdRandom.h"
#include "../../Slayer/Standard/StdTimer.h"
#include "../../Slayer/Standard/StdMemory.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdMapSequencer.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
#include "GObjects/GPhysicsData.h"
#include "GObjects/ICutscene.h"
#include "GameUI.h"
#include "GameMapManager.h"
#include "GObjects/CommandManager.h"
#include "../../Slayer/Engine/eShellManager/gamemanager.h"
#include "GObjects/IStreamedCinematicManager.h"
#include "GObjects/ICharacter.h"
#include "TFontManager.h"
#include "GOPhysics.h"
float TGO::s_streamCinematicTime = 0.0f;
bool TGO::s_hudEnabled = true;
int TGO::s_userCineIsRunningLock = 0;
int TGO::s_nRunningDirectorCount = 0;
TGO_Editor* TGO::s_pEditor = 0;

static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}

namespace
{
	enum { MultiplayerClient = 1, MultiplayerServer = 2 };
}

bool Editor_GetMapName(TString& name);
#include "GObjects/GOTypes.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndClothMeshInterface.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include "../../Slayer/Standard/StdTextReader.h"
#include "../../SrcOptionalLibs/TSaxParser/TSaxParser.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
#include "../../Slayer/Standard/StdMatrixList.h"
#include "../../Slayer/Engine/eGraphics/particles/FXParticleTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXParticleInstance.h"
#include "../../Slayer/Engine/eGraphics/particles/FXModulatorManager.h"
#include "../../Slayer/Engine/eGraphics/particles/FXTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXMeshTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXGroupTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXInstanceManager.h"
#include "GObjects/GAttackCollision.h"
#include "GObjects/ILevelProperties.h"
#include "AIMgr.h"
#include "AIStimulusMgr.h"
#include "AIDatabase.h"
#ifdef GetObject
#undef GetObject
#endif

static bool s_bGOInitialized = false;
static int s_nSpawnCount1 = 0;
static int s_nSpawnCount2 = 0;

#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include <stdio.h>
enum { MAX_SPAWN_RECURSE = 32 };
static IObject* s_SpawnStack[MAX_SPAWN_RECURSE];
static int s_nSpawnStack = 0;

#include "../GHavokPhysics/HavokCollisionTests.h"









































static void PushSpawnStack(IObject* pObject) // FUNCTION: SHH 0x10212d50 static PushSpawnStack
{
	ASSERTMSG(s_nSpawnStack < MAX_SPAWN_RECURSE, "You appear to have an infinite spawn recursion!");
	s_SpawnStack[s_nSpawnStack++] = pObject;
}
static void PopSpawnStack() // FUNCTION: SHH 0x10212e10 static PopSpawnStack
{
	ASSERT(s_nSpawnStack);
	s_nSpawnStack--;
}





void TGO::Init() // STUB: SHH 0x10211190
{
	s_pEditor = 0;
	s_bGOInitialized = true;
	s_dDummyList.Clear();
	Mem_PushCategory("Particle pool", MEMORYGROUP_PROGRAMMING);
	TFXParticleBasic::s_nFixedParticleCount = 1000;
	s_MasterParticleList.Init(1000);
	TFXParticleBasic::s_pFixedParticlePool = s_MasterParticleList.m_pMasterList;
	InitializeParticles(4096);
	TFXModulatorManager::Init();
	TFXTemplate::Setup();
	TFXParticleTemplate::Setup();
	TFXMeshTemplate::Setup();
	TFXStripTemplate::Setup();
	TFXGroupTemplate::Setup();
	TFXModulatorManager::Setup();
	TMatrix4List::s_nFixedMatrix4Count = 64;
	TMatrix4List::s_FixedMatrix4PoolMgr.Init(64);
	TMatrix4List::s_nPeakUsed = 0;
	TMatrix4List::s_pFixedMatrix4Pool = TMatrix4List::s_FixedMatrix4PoolMgr.m_pMasterList;
	TFXEffectsInstanceManager::Init();
	TFXEffectsInstanceManager::InitParticleInstancePool(400);
	TFXEffectsInstanceManager::InitMeshInstancePool(100);
	Mem_PopCategory("Particle pool");
	RecomputeSceneAmbient();
	if (RunningEditor())
		CreateFontManager();
}

















void TGO::CreateFontManager() // FUNCTION: SHH 0x10211290
{
	if (!m_spFontManager)
		m_spFontManager = new TFontManager;
}




void TGO::Term() // FUNCTION: SHH 0x10211310
{
	s_bGOInitialized = false;
	s_dDummyList.Reset();
	s_nSpawnCount2 = 0;
	s_nSpawnCount1 = 0;
	s_MasterParticleList.Clear();
	TMatrix4List::s_FixedMatrix4PoolMgr.Clear();
	TMatrix4List::s_pFixedMatrix4Pool = 0;
	TMatrix4List::s_nFixedMatrix4Count = 0;
	TMatrix4List::s_nPeakUsed = 0;
	TMatrix4List::s_nActive = 0;
	TFXModulatorManager::Deinit();
	TFXEffectsInstanceManager::Deinit();
	ShutdownParticles();
	delete m_spFontManager;
	s_hudEnabled = true;
	s_userCineIsRunningLock = 0;
	s_nRunningDirectorCount = 0;
	s_bPlayerOnly = false;
	s_pEditor = 0;
}









TGameMapManager* TGO::Interface_GameMapManager() // FUNCTION: SHH 0x10211400
{
	return gGame->m_pManager_Map;
}



ICameraControlManager* TGO::Interface_MasterCamera() // FUNCTION: SHH 0x10211410
{
	ASSERT( TGO::GetCamera()->IsTypeOf( GETID( ICameraControlManager ) ) );
	return static_cast<ICameraControlManager*>(GetCamera());
}



TDialogueEngine* TGO::Interface_DialogueEngine() // FUNCTION: SHH 0x10211490
{
	return gGame ? gGame->m_pDialogueEngine : 0;
}




const char* TGO::Interface_GetGameName() // FUNCTION: SHH 0x102114c0
{
	if (gGame && IStandard->base.pIF->pStaticParams)
		return TGCoreInterface::GetGCoreInterface()->GetGameName();
	else
		return "";
}



const char* TGO::Interface_GetVersionNumber() // FUNCTION: SHH 0x10211510
{
	if (gGame && IStandard->base.pIF->pStaticParams)
		return TGCoreInterface::GetGCoreInterface()->GetVersionNumber();
	else
		return "";
}



const char* TGO::Interface_GetLevelName() // FUNCTION: SHH 0x10211560
{
	if (gGame && IStandard->base.pIF->pStaticParams)
		return *IStandard->base.pIF->pStaticParams->levelName;
	else
		return "";

}
TMapSequencer* TGO::Interface_GetMapSequencer() // FUNCTION: SHH 0x102115a0
{
	return IEngine()->pMapSequencer;
}
unsigned int TGO::GetSceneVersion() // FUNCTION: SHH 0x102115c0
{
	return gGame ? gGame->m_sceneVersion : 0;
}
float TGO::QueryTargetLOD() // FUNCTION: SHH 0x102115f0
{
	return gGame ? gGame->m_targetLOD : 1.0f;
}







void TGO::UIMessage(const char* message, bool warning, float messageAdjustTime, const TRGBA& color, bool treatAsGameplay) // FUNCTION: SHH 0x10211630
{
	if (!gGame || !gGame->m_pUI)
		return;

	if (warning && color == TRGBA(1.0f, 1.0f, 0.0f, 0.0f))
		gGame->m_pUI->Message_Warning(message);
	else
		gGame->m_pUI->Message_Timed(message, messageAdjustTime + 2.0, color, treatAsGameplay);
}



void TGO::UIMessage(const TString& message, bool warning, float messageAdjustTime, const TRGBA& color, bool treatAsGameplay) // FUNCTION: SHH 0x102116f0
{
	UIMessage(*message, warning, messageAdjustTime, color, treatAsGameplay);
}




void TGO::UIAddReaction(const TReactionDesc& desc) // FUNCTION: SHH 0x10211720
{
	gGame->m_pUI->AddReaction(desc);
}



TReactionDescDetailed& TGO::GetDetailedReaction() // FUNCTION: SHH 0x10211740
{
	return gGame->m_pUI->GetDetailedReaction();
}




void TGO::UIGameInfo(const TString& text, bool add) // FUNCTION: SHH 0x10211750
{
	if (add)
		gGame->m_dDisplayGameInfo.Add(const_cast<TString*>(&text));
	else
		gGame->m_dDisplayGameInfo.RemoveItem(const_cast<TString*>(&text));
}



scripting::TSequence* TGO::EnvironmentalAttack(IObject* pTarget, IObject* pAttacker, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity) // FUNCTION: SHH 0x102117b0
{
	ICharacter* pChar = rtti_cast<ICharacter>(pTarget);
	if (!pChar)
		return 0;
	if (pChar->m_health.isDead)
		return 0;

	TAttackCollision data;
	data.m_pAttacker = pAttacker;
	data.m_pDefender = pChar;
	data.m_pAttackSequence = 0;
	if (damageOverride > 0.0f)
		data.m_damageOverride = damageOverride;
	data.m_pSpecialReactionTable = ILevelProperties::GetGlobalInstance()->m_pReactionTable;
	data.m_attackerWorldPoint = attackPoint;
	data.m_damageType = damageType;
	data.m_haltTargetVelocity = haltTargetVelocity;
	data.m_attackerWorldVelocity.Zero();
	data.m_boneData.m_pAttackerCapsule = 0;
	data.m_boneData.m_pDefenderCapsule = 0;

	scripting::TSequence* pSequence = 0;
	pChar->Reaction_Call(0, data, &pSequence);
	return pSequence;
}

scripting::TSequence* TGO::EnvironmentalAttack(IObject* pTarget, IObject* attacker, const char* attackName, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity, TAttackCollision* pData) // FUNCTION: SHH 0x10211960
{
	ICharacter* pChar = rtti_cast<ICharacter>(pTarget);
	if (!pChar)
		return 0;

	TAttackCollision data;
	data.m_pAttacker = attacker;
	data.m_pDefender = pChar;
	data.m_forceReactionName = attackName;
	data.m_pAttackSequence = 0;
	if (damageOverride > 0.0f)
		data.m_damageOverride = damageOverride;
	data.m_pSpecialReactionTable = ILevelProperties::GetGlobalInstance()->m_pReactionTable;
	data.m_pUseGrappleTable = 0;
	data.m_attackerWorldPoint = attackPoint;
	data.m_attackerWorldVelocity.Zero();
	if (pData)
		data.m_boneData.Set(pData->m_boneData.m_pAttackerCapsule, pData->m_boneData.m_pDefenderCapsule);
	data.m_damageType = damageType;
	data.m_haltTargetVelocity = haltTargetVelocity;
	pChar->m_unconvertedMomentumAttackerMatrix = m4Identity;
	pChar->m_unconvertedMomentumAttackerMatrix.rl = attackPoint;

	scripting::TSequence* pSequence = 0;
	pChar->Reaction_Call(0, data, &pSequence);
	return pSequence;
}























void TGO::ScaleTime(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks) // FUNCTION: SHH 0x10211b70
{
	ASSERTMSG(timeScale >= 0 && timeScale <= 1000.0f, TErrorString("timeScale has scale %f which must be between 0 and 1000.", timeScale));
	gGame->m_pManagerTime->ScaleTime(timeScale, rampUpTicks, holdTicks, rampDownTicks);
}



void TGO::TimeScaleReset() // FUNCTION: SHH 0x10211c50
{
	gGame->m_pManagerTime->ResetTimeScale();
}



void TGO::TimeScalePush(int nInterpTicks, float scaleTimeSpeed) // FUNCTION: SHH 0x10211c70
{
	ASSERTMSG(scaleTimeSpeed >= 0 && scaleTimeSpeed <= 1000.0f, TErrorString("TimeScalePush has scale %f which must be between 0 and 1000.", scaleTimeSpeed));
	gGame->m_pManagerTime->TimeScalePush(nInterpTicks, scaleTimeSpeed);
}



void TGO::TimeScalePop(int nInterpTicks) // FUNCTION: SHH 0x10211d50
{
	gGame->m_pManagerTime->TimeScalePop(nInterpTicks);
}



void TGO::TimeScaleSetOneTick(float fScale) // FUNCTION: SHH 0x10211d70
{
	gGame->m_pManagerTime->TimeScaleSetOneTick(fScale);
}


float TGO::TimeScaleGet() // FUNCTION: SHH 0x10211da0
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->QueryApplyTimescale();
	return 1.0f;
}


float TGO::TimeGetTotalElapsed() // FUNCTION: SHH 0x10211de0
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->totalElapsedGameTime;
	return 1.0f;
}


float TGO::TimeGetTotalElapsedWithPause() // FUNCTION: SHH 0x10211e10
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->totalElapsedGameTimeWithPause;
	return 1.0f;
}






bool TGO::InShellMode() // FUNCTION: SHH 0x10211e40
{
	if (IEngine()->pMapSequencer)
		return IEngine()->pMapSequencer->InShellMode();
	return true;
}


bool TGO::Map_IsValid() // FUNCTION: SHH 0x10211e80
{
	if (RunningEditor())
	{
		TString name;
		return Editor_GetMapName(name);
	}


	return gGame->m_pManager_Map->Query_IsValid();
}


bool TGO::Map_QueryName(TString& dst) // FUNCTION: SHH 0x10211f00
{
	if (RunningEditor())
		return Editor_GetMapName(dst);




	return gGame->m_pManager_Map->Query_Name(dst);
}

bool TGO::Map_Set(const TParamsMapSet& params) // FUNCTION: SHH 0x10211f60
{
	((TCommandManager*)TCommandManager::GetSingleton())->StopAllRumble();
	if (params.mapCompleted)
	{
		gGame->Map_Completed();
	}
	bool ignoreSequencer = false;
	if (params.pNewName && StrLen(params.pNewName))
	{
		ignoreSequencer = true;
	}
	return gGame->m_pManager_Map->Queue_MapChange(
		params.nextInSequence ? "" : params.pNewName,
		true, true, "", ignoreSequencer);
}






TArray<TString>& TGO::GetCurrentLaunchParameterList() // FUNCTION: SHH 0x10212060
{
	return IEngine()->Game()->GetCurrentParameterList();
}




void TGO::WakeObject(IObject* pObject) // FUNCTION: SHH 0x10212080
{
	if (pObject->m_sleepData.Asleep())
	{
		pObject->m_sleepData.asleep = false;
		if (gGame && gGame->m_pManagerObject) gGame->m_pManagerObject->AddToDirtySectorList(pObject);
	}
}




bool TGO::PlayerDeathReload(const char* message) // FUNCTION: SHH 0x102120e0
{
	TString curName;
	if (gGame->m_pManager_Map->Query_Name(curName))
	{
		gGame->m_pManager_Map->m_sameMap = true;
		if (!gGame->m_pManager_Map->Queue_MapChange(curName, false, false, message, true))
		{
			return false;
		}
		return true;
	}
	else
	{
		return false;
	}
}




bool TGO::RunningEngine() // FUNCTION: SHH 0x10212210
{
	return !IEngine()->bSlayEd;
}


bool TGO::RunningEditor() // FUNCTION: SHH 0x10212240
{
	return IEngine()->bSlayEd;
}

bool TGO::GameShuttingDown() // FUNCTION: SHH 0x10212260 // Awaiting byte verification through the compile junction.
{
	if (IEngine()->bSlayEd)
		return false;
	return !gGame->m_pManagerObject || gGame->m_pManagerObject->m_shuttingDown;
}

bool TGO::IsMapUnloading() // FUNCTION: SHH 0x102122c0 // Awaiting byte verification through the compile junction.
{
	if (IEngine()->bSlayEd)
		return false;
	return !gGame->m_pManagerObject || gGame->m_pManagerObject->m_isMapUnloading;
}








void TGO::RandSeed(unsigned int seed) // FUNCTION: SHH 0x10212320
{
	TRandom::Seed(seed);
}



float TGO::Rand(float max) // FUNCTION: SHH 0x10212340
{
	return TRandom::Rand(max);
}


float TGO::RandUnit() // FUNCTION: SHH 0x10212360
{
	return TRandom::RandUnit();
}


int TGO::RandInt(int max) // FUNCTION: SHH 0x10212370
{
	return TRandom::RandInt(max);
}



float TGO::RandInRange(float min, float max) // FUNCTION: SHH 0x10212390
{
	return TRandom::RandInRange(min, max);
}



float TGO::RandPlusMinus(float baseline, float percent) // FUNCTION: SHH 0x102123b0
{
	return TRandom::RandPlusMinus(baseline, percent);
}



TVector TGO::RandInRange(const TVector& min, const TVector& max) // FUNCTION: SHH 0x102123d0
{
	return TRandom::RandInRange(min, max);
}


TVector2 TGO::RandNormal2() // FUNCTION: SHH 0x102123f0
{
	return TRandom::RandNormal2();
}


TVector TGO::RandNormal() // FUNCTION: SHH 0x10212410
{
	return TRandom::RandNormal();
}



TVector2 TGO::RandInUnitCircle() // FUNCTION: SHH 0x10212430
{
	return TRandom::RandInUnitCircle();
}




TVector TGO::RandInUnitSphere() // FUNCTION: SHH 0x10212450
{
	return TRandom::RandInUnitSphere();
}



TVector TGO::InterpolateNormal(const TVector& normal1, const TVector& normal2, float t) // STUB: SHH 0x10212470
{
	TVector axis = normal1 % normal2;
	if (axis.x == 0.0f && axis.y == 0.0f && axis.z == 0.0f)
		return normal2;
	TVector n1 = normal1.Normal();
	float dot = n1 ^ normal2.Normal();
	float ang = MACos(dot);
	TAxisAngle axisAng(axis.Normal(), -ang * t);
	TQuat quat = MQuatFromAxisAng(axisAng);
	TMatrix3 matrix = MMatrix3FromQuat(quat);
	TVector res;
	Matrix3Transform(&res, &matrix, &n1);
	return res;
}




void TGO::Transform_GetDelta(const TMatrix4& matrixFrom, const TMatrix4& matrixTo, TVector& output_delta, TRotation& output_rotation) // FUNCTION: SHH 0x10212640
{
	TMatrix3 matrix3PrevInverse;
	TMatrix3 matrix3Current = *matrixTo.Get_Matrix3();
	Matrix3Inverse(&matrix3PrevInverse, matrixFrom.Get_Matrix3());
	TMatrix3 matrix3Delta = matrix3PrevInverse * matrix3Current;

	output_rotation.Set(matrix3Delta);
	output_delta = matrixTo.rl - matrixFrom.rl;
}






float TGO::GetElapsedTimeThisFrame() // FUNCTION: SHH 0x10212790
{
	if (gGame)
		return gGame->m_elapsed;
	return 0.0f;
}


float TGO::GetTotalElapsedGameTime() // FUNCTION: SHH 0x102127b0
{
	if (gGame)
		return gGame->m_pManagerTime->totalElapsedGameTime;
	return 0.0f;
}


float TGO::GetTotalElapsedGameTimeWithPause() // FUNCTION: SHH 0x102127d0
{
	if (gGame)
		return gGame->m_pManagerTime->totalElapsedGameTimeWithPause;
	return 0.0f;
}


bool TGO::InTimeFreezeMode() // FUNCTION: SHH 0x102127f0
{
	if (gGame)
		return gGame->m_pManagerTime->inTimeFreezeMode;
	return false;
}


void TGO::SetTimeFreezeMode(bool bOn) // FUNCTION: SHH 0x10212810
{
	if (gGame)
		gGame->m_pManagerTime->inTimeFreezeMode = bOn;
}


float TGO::Time_GetTrueElapsed() // FUNCTION: SHH 0x10212830
{
	if (gGame)
		return gGame->m_pManagerTime->GetTrueElapsed();
	return 0.0f;
}


bool TGO::FullFrameHasElapsed() // FUNCTION: SHH 0x10212860
{
	return gGame->m_fullFrameElapsed;
}


float TGO::Time_GetModifiedElapsed() // FUNCTION: SHH 0x10212870
{
	if (gGame)
		return gGame->m_pManagerTime->GetModifiedElapsed();
	return 0.0f;
}


TIMER_HANDLE TGO::TimerBegin() // FUNCTION: SHH 0x102128a0
{
	TIMER_HANDLE handle;
	handle.mark = TTimerManager::GetClocks();
	return handle;
}





float TGO::TimerElapsed(const TIMER_HANDLE& handle) // FUNCTION: SHH 0x102128c0
{
	return TTimerManager::GetClocksDeltaAndConvertMs(handle.mark);
}



float TGO::TimerElapsedAndReset(TIMER_HANDLE& handle) // FUNCTION: SHH 0x102128e0
{

	unsigned __int64 prev = handle.mark;


	handle.mark = TTimerManager::GetClocks();


	return TTimerManager::ConvertDeltaClocksToMs(handle.mark, prev);
}


void TGO::CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat) // FUNCTION: SHH 0x10212920
{
	TManager_Object::CreateObjectTimer(pObject, handle, milisecondDelay, continuallyRepeat);
}


bool TGO::DestroyObjectTimer(IObject* pObject, int handle) // FUNCTION: SHH 0x10212940
{
	return TManager_Object::DestroyObjectTimer(pObject, handle);
}






bool TGO::Object_IsPersistent(IObject* pObject) // FUNCTION: SHH 0x10212960
{
	return gGame->m_pManagerObject->IsObjectPersistent(pObject);
}


void TGO::Object_UpdateManagerFlags(IObject* pObject, bool bForceUpdate) // FUNCTION: SHH 0x10212980
{
	if (gGame && gGame->m_pManagerObject)
		gGame->m_pManagerObject->UpdateInstanceManagerFlags(pObject, bForceUpdate);
}


IObject* TGO::Object_Spawn(TTypeInfoPrim id, IObject* pOwner, const TMatrix4& matrix) // FUNCTION: SHH 0x102129c0
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(id);
	if (!pDef)
	{
		if (id != TTypeInfoPrim())
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", id));
		}
		return 0;
	}
	return Object_Spawn(pDef, pOwner, matrix);
}




static IObject* Object_Spawn_Internal(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix) // FUNCTION: SHH 0x10212c80 static Object_Spawn_Internal
{
	IObject* pObject = (IObject*)TInstanceManager::CreateInstance(pDef);
	if (!pObject)
		return 0;
	pObject->Mtx_SetWorld(matrix, true);
	if (gGame)
	{
		if (pOwner)
		{
			PushSpawnStack(pObject);
			bool status = gGame->m_pManagerObject->Add_Owned(pObject, pOwner);
			PopSpawnStack();
			if (!status)
				return 0;
		}
		else
		{
			PushSpawnStack(pObject);
			bool status = gGame->m_pManagerObject->Add_Dynamic(pObject, true, true);
			PopSpawnStack();
			if (!status)
				return 0;
		}
	}
	return pObject;
}





IObject* TGO::Object_Spawn(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix) // FUNCTION: SHH 0x10212af0
{
	Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
	char desc[256];
	sprintf(desc, "Spawn %s (from %s)", pDef->m_szScript, pOwner ? pOwner->GetScriptName() : "unowned");
	TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pOwner ? pOwner->id : 0, desc));
	IObject* pReturn = Object_Spawn_Internal(pDef, pOwner, matrix);
	IStandard->base.pIF->PopCrashDataContext(save);
	Mem_PopCategory("Game Objects: Initialized");
	return pReturn;
}
IObject* TGO::Object_SpawnBegin(TTypeInfoPrim id) // FUNCTION: SHH 0x10212e60
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(id);
	if (!pDef)
	{
		if (id != TTypeInfoPrim())
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", id));
		}
		return 0;
	}
	return Object_SpawnBegin(pDef);
}




IObject* TGO::Object_SpawnBegin(TScriptDef* pDef) // FUNCTION: SHH 0x10212f90
{
	Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
	IObject* pObject = (IObject*)TInstanceManager::CreateInstance(pDef);
	Mem_PopCategory("Game Objects: Initialized");
	return pObject;
}


bool TGO::Object_SpawnAbort(IObject* pObject) // FUNCTION: SHH 0x10212fd0
{
	delete pObject;
	return true;
}









bool TGO::Object_SpawnEnd(IObject* pObject, IObject* pOwner, const TMatrix4& matrix, bool allowInitInLevel) // FUNCTION: SHH 0x10213010
{
	if (!gGame)
		return false;
	ASSERTMSG(matrix.ValidNumbers(), TErrorString("Object_SpawnEnd on object of type %s, id 0x%08x (owner name = %s, id = 0x%08x) [<%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f>]", pObject->GetScriptName(), pObject->id, pOwner ? pOwner->GetScriptName() : "(no owner)", pOwner ? pOwner->id : -1, matrix.rx.x, matrix.rx.y, matrix.rx.z, matrix.ry.x, matrix.ry.y, matrix.ry.z, matrix.rz.x, matrix.rz.y, matrix.rz.z, matrix.rl.x, matrix.rl.y, matrix.rl.z));
	pObject->Mtx_SetWorld(matrix, true);
	if (pOwner)
	{
		PushSpawnStack(pObject);
		Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
		char desc[256];
		sprintf(desc, "SpawnEnd %s (from %s)", pObject->GetScriptName(), pOwner->GetScriptName());
		TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pOwner->id, desc));
		bool status = gGame->m_pManagerObject->Add_Owned(pObject, pOwner);
		IStandard->base.pIF->PopCrashDataContext(save);
		Mem_PopCategory("Game Objects: Initialized");
		PopSpawnStack();
		if (!status)
			return false;
	}
	else
	{
		PushSpawnStack(pObject);
		Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
		char desc[256];
		sprintf(desc, "SpawnEnd %s (unowned)", pObject->GetScriptName());
		TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pObject->id, desc));
		bool status = gGame->m_pManagerObject->Add_Dynamic(pObject, true, allowInitInLevel);
		IStandard->base.pIF->PopCrashDataContext(save);
		Mem_PopCategory("Game Objects: Initialized");
		PopSpawnStack();
		if (!status)
			return false;
	}
	return true;
}








bool TGO::Object_Damage(IObject* pObject, const TGDamage& damage) // FUNCTION: SHH 0x102134f0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Object_Damage"));
	TConsoleDebugDisplayDamage::AddDamageInfo(damage);
	bool bDestroyed = false;
	TGHealth after = pObject->m_health;
	after.current -= damage.damage;
	TEventParams_TakeDamage params;
	params.m_pAttacker = damage.pObjectAttacker;
	params.m_pDamage = &damage;
	params.m_healthBefore = &pObject->m_health;
	params.m_healthAfter = &after;
	params.m_bDestroyObject = after.current <= 0.0f;
	params.m_vImpactPoint = &damage.vImpactPoint;
	float damageAmount = pObject->m_health.current - after.current;
	pObject->Event_TakeDamage(params);
	pObject->m_health = after;
	TEventParams_CausedDamage CausedParams;
	CausedParams.m_pVictim = pObject;
	CausedParams.m_pDamage = &damage;
	CausedParams.m_amount = damageAmount;
	if (params.m_bDestroyObject)
	{
		Object_Destroy(pObject, damage.pObject, damage, false);
		bDestroyed = true;
	}
	return bDestroyed;
}
















bool TGO::Object_Destroy(IObject* pObject, IObject* pKilledBy, const TGDamage& damage, bool forceDeath) // FUNCTION: SHH 0x102136e0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Object_Destroy"));

	pObject->Event_ObjectRemoved();



	TEventParams_Die die;
	die.m_allowDeath = true;
	die.m_pKilledBy = pKilledBy;
	die.m_pDamage = &damage;
	if (!pObject->Disabled())
		pObject->Event_Die(die);
	if (forceDeath || die.m_allowDeath)
	{
		Object_Delete(pObject);
		return true;
	}
	return false;
}


void TGO::Object_Delete(IObject* pObject) // FUNCTION: SHH 0x102137e0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Object_Delete"));

	pObject->Event_Delete();









	gGame->m_pManagerObject->Delete(pObject);
}


bool TGO::Object_DestroyDelayed(IObject* pObject, float time, const TGDamage& damage) // FUNCTION: SHH 0x102138a0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Object_DestroyDelayed"));

	TEventParams_InitiateDeath params;
	params.m_delayTime = time;
	params.m_disallow = false;
	params.m_pDamage = &damage;
	if (!params.m_disallow)
	{

		if (params.m_delayTime <= 0.0f)
			Object_Destroy(pObject, 0, damage, false);
		else
			TManager_Object::CreateDeathTimer(pObject, (int)(params.m_delayTime * 1000.0), damage);
		return true;
	}

	return false;
}


bool TGO::Object_DestroyAllOwned(IObject* pObject) // FUNCTION: SHH 0x102139a0
{
	if (gGame && gGame->m_pManagerObject)
		gGame->m_pManagerObject->DestroyAllOwned(pObject);
	return true;
}


inline void TypeQuery_GetClassNames_Recursive(TArray<TString>& dOutput, TScriptDef* pRoot) // FUNCTION: SHH 0x1021bd40
{
	if (!pRoot)
		return;
	for (TScriptDef* pScan = pRoot; pScan; pScan = pScan->m_pScriptDefNextSibling)
	{
		dOutput.Add(TString(pScan->m_szScript));
		TypeQuery_GetClassNames_Recursive(dOutput, pScan->m_pScriptDefChild);
	}
}

bool TGO::TypeQuery_GetClassNames(TArray<TString>& dList, TTypeInfoPrim idRoot, bool sortOutput) // FUNCTION: SHH 0x102139e0
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(idRoot);
	if (!pDef)
		return false;
	dList.Add(TString(pDef->m_szScript));
	TypeQuery_GetClassNames_Recursive(dList, pDef->m_pScriptDefChild);
	if (sortOutput)
	{
		for (int i = 0; i < dList.Length() - 1; i++)
		{
			for (int j = i + 1; j < dList.Length(); j++)
			{
				if (StrICmp(*dList[i], *dList[j]) > 0)
				{
					TString tmp = dList[i];
					dList[i] = dList[j];
					dList[j] = tmp;
				}
			}
		}
	}
	return true;
}










TVector TGO::GetEyeLocation(IObject* pObject) // FUNCTION: SHH 0x10213bb0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetEyeLocation"));


	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	if (pCharacter)
	{
		TMatrix4 headMat(true);
		pCharacter->GetHeadBoneWorldMatrix(headMat);








		headMat.rl.y += 1.0;
		ASSERTMSG((headMat.rl).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", headMat.rl.x, headMat.rl.y, headMat.rl.z, __LINE__, __FILE__));
		return headMat.rl;
	}

	ASSERTMSG((pObject->Mtx_GetPosition()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pObject->Mtx_GetPosition().x, pObject->Mtx_GetPosition().y, pObject->Mtx_GetPosition().z, __LINE__, __FILE__));
	return pObject->Mtx_GetPosition();

}


TVector TGO::GetEyeDirection(IObject* pObject) // FUNCTION: SHH 0x10213e80
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetEyeLocation"));


	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	if (pCharacter)
	{
		TMatrix4 headMat(true);
		pCharacter->GetHeadBoneWorldMatrix(headMat);
		ASSERTMSG((headMat.rz).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", headMat.rz.x, headMat.rz.y, headMat.rz.z, __LINE__, __FILE__));
		return headMat.rz;
	}

	ASSERTMSG((pObject->Mtx_GetWorld().rz).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pObject->Mtx_GetWorld().rz.x, pObject->Mtx_GetWorld().rz.y, pObject->Mtx_GetWorld().rz.z, __LINE__, __FILE__));
	return pObject->Mtx_GetWorld().rz;
}


float TGO::GetChestOffset(IObject* pObject) // FUNCTION: SHH 0x10214140
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetChestOffset"));


	TMatrix4 mat;
	mat = pObject->Mtx_GetWorld();

	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);

	if (pCharacter)
	{
		pCharacter->GetChestBoneWorldMatrix(mat);

		if (mat.rl.IsZero())
			mat.rl.y = pCharacter->GetPrimaryBoundHeight() * 0.5 + pObject->Mtx_GetPosition().y;
	}

	return mat.rl.y - pObject->Mtx_GetPosition().y;

}


TVector TGO::GetChestLocation(IObject* pObject) // FUNCTION: SHH 0x102142b0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetChestLocation"));

	TVector location = pObject->Mtx_GetPosition();
	location.y += GetChestOffset(pObject);
	return location;
}

TVector TGO::GetCenter(IObject* pObject) // FUNCTION: SHH 0x102143d0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetCenter"));
	return pObject->Mtx_GetPosition();
}


void TGO::GetBoundBox(IObject* pObject, TBoundBox& box) // FUNCTION: SHH 0x102144a0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "GetBoundBox"));

	box.m_vMin.Set(-1.0f, -1.0f, -1.0f);
	box.m_vMax.Set(1.0f, 1.0f, 1.0f);
}



IObject* TGO::GetCamera() // FUNCTION: SHH 0x102145a0
{
	return (IObject*)GetCameraManager();
}



ICameraControlManager* TGO::GetCameraManager() // FUNCTION: SHH 0x102145b0
{
	TStandardPersistent* p = TStandardPersistent::Get(false);
	if (p)
		return p->m_pCameraManager;
	return 0;
}

IObject* TGO::GetPlayer() // FUNCTION: SHH 0x102145e0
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


ICharacter* TGO::GetPrimaryCharacter() // FUNCTION: SHH 0x10214630
{
	return gGame->GetPrimaryCharacter();
}



ICharacter* TGO::GetSecondaryCharacter() // FUNCTION: SHH 0x10214640
{
	return gGame->GetSecondaryCharacter();
}



void TGO::SetPlayer(ICharacter* player) // FUNCTION: SHH 0x10214650
{
	ICharacter* pOldPlayer = TStandardPersistent::Get(false)->pCharacter;


	TStandardPersistent::Get(false)->pCharacter = player;

	gGame->m_bNoPlayer = player == 0;
	if (player)
	{
		IInstance::SetPlayerTransform(&player->Mtx_GetWorld());
	}



	if (pOldPlayer)
	{
		player->SetInputStreamId(pOldPlayer->inputId);
	}
	else
	{

		player->SetInputStreamId(static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream));
	}
}



IObject* TGO::GetObject(int id, bool bIncludeDisabled) // FUNCTION: SHH 0x102146e0
{






	if (RunningEditor())
		return s_pEditor->GetObject(id);
	else if (gGame && gGame->m_pManagerObject)
		return gGame->m_pManagerObject->ObjectById(id, bIncludeDisabled);
	else
		return 0;
}




bool TGO::AIDisabled() // FUNCTION: SHH 0x10214740
{
	return IStandard->base.pIF->pDynamicParams->aiDisabled;
}


void TGO::ToggleAI() // FUNCTION: SHH 0x10214760
{
	if (gGame)
		gGame->ToggleAllAICharsFreeze();
}


int TGO::GetMaxLights() // FUNCTION: SHH 0x10214780
{
	return IStandard->base.pIF->pDynamicParams->maxLights;
}


bool TGO::GodMode() // FUNCTION: SHH 0x102147a0
{
	return IStandard->base.pIF->pDynamicParams->godMode;
}


bool TGO::UseAttackRanges() // FUNCTION: SHH 0x102147c0
{
	return IStandard->base.pIF->pDynamicParams->useRanges;
}



void TGO::RecomputeSceneAmbient() // FUNCTION: SHH 0x102147e0
{

}

bool TGO::PlayCinematics() // FUNCTION: SHH 0x102147f0
{
	return true;

}
bool TGO::ParticlesEnabled() // FUNCTION: SHH 0x10214800
{
	if (RunningEditor())
		return true;
	return IStandard->base.pIF->pDynamicParams->conRenderOptions.particles;
}

bool TGO::MPServer() // FUNCTION: SHH 0x10214830
{
	if (RunningEditor())
		return false;
	return (IStandard->base.pIF->pStaticParams->multiplayerMode & MultiplayerServer) != 0;
}
bool TGO::MPClient() // FUNCTION: SHH 0x10214860
{
	if (RunningEditor())
		return false;
	return (IStandard->base.pIF->pStaticParams->multiplayerMode & MultiplayerClient) != 0;
}
bool TGO::MPDedicatedClient() // FUNCTION: SHH 0x10214890
{
	if (RunningEditor())
		return false;
	return IStandard->base.pIF->pStaticParams->multiplayerMode == MultiplayerClient;
}
bool TGO::MPDedicatedServer() // FUNCTION: SHH 0x102148c0
{
	if (RunningEditor())
		return false;
	return IStandard->base.pIF->pStaticParams->multiplayerMode == MultiplayerServer;
}
bool TGO::MPServerOrClient() // FUNCTION: SHH 0x102148f0
{
	if (RunningEditor())
		return false;
	return MPClient() || MPServer();
}
bool TGO::MPServerAndClient() // FUNCTION: SHH 0x10214940
{
	if (RunningEditor())
		return false;
	return MPClient() && MPServer();
}
bool TGO::DisableDefaultPlayerSpawn() // FUNCTION: SHH 0x10214990
{
	if (IStandard->base.pIF->pStaticParams)
		return IStandard->base.pIF->pStaticParams->disableDefaultPlayerSpawn;
	return false;
}
bool TGO::ShouldLogPackets() // FUNCTION: SHH 0x102149c0
{
	if (IStandard->base.pIF->pStaticParams)
		return IStandard->base.pIF->pStaticParams->logPackets;
	return false;
}
TNetworkManager* TGO::NetworkManager() // FUNCTION: SHH 0x102149f0
{
	return gGame->m_pNetworkManager;
}

bool TGO::GetWorldBoundBox(TBoundBox& aWorldBound) // FUNCTION: SHH 0x10214a00
{
	return false;
}





bool TGO::InViewFrustum(const TVector& position, float radius) // FUNCTION: SHH 0x10214a10
{
	if (!TRndCamera::GetCurrent()) return false;


	TBoundSphere bound;
	bound.m_center = position;
	bound.m_radius = radius;
	return TRndCamera::GetCurrent()->GetSphereVisibility(bound) != VISIBILITY_INVISIBLE;
}


bool TGO::InViewFrustum(const TBoundBox& box) // FUNCTION: SHH 0x10214ac0
{
	if (!TRndCamera::GetCurrent()) return false;
	return TRndCamera::GetCurrent()->GetBoxVisibility(box) != VISIBILITY_INVISIBLE;
}


bool TGO::InViewFrustumEntirely(const TVector& position, float radius) // FUNCTION: SHH 0x10214b00
{
	if (!TRndCamera::GetCurrent()) return false;


	TBoundSphere bound;
	bound.m_center = position;
	bound.m_radius = radius;
	return TRndCamera::GetCurrent()->GetSphereVisibility(bound) == VISIBILITY_FULL;
}


bool TGO::WorldToScreen(TVector2& screen, const TVector& world, const bool ignoreFrustrum) // FUNCTION: SHH 0x10214bb0
{
	if (!TRndCamera::GetCurrent()) return false;
	ASSERT(TRndCamera::GetCurrent());

	return TRndCamera::GetCurrent()->ProjectWorld2Screen(screen, world, ignoreFrustrum);
}


bool TGO::ScreenToWorld(TVector& world, const TVector2& screen, const bool clipNearDepth, const float depth) // FUNCTION: SHH 0x10214c20
{
	if (!TRndCamera::GetCurrent()) return false;
	ASSERT(TRndCamera::GetCurrent());

	TRndCamera::GetCurrent()->ProjectScreen2World(world, screen, clipNearDepth, depth);

	return true;
}






bool TGO::Cine_IsCutsceneRunning() // FUNCTION: SHH 0x10214c90
{
	bool bLetterBox = false;
	ILetterBox* pLetterbox = static_cast<ILetterBox*>(ILetterBox::GetSingleton());

	if (pLetterbox)
		bLetterBox = pLetterbox->IsClosed();


	bool bInCutscene = ICutscene::GetCurrent() != 0;
	bool bUser = s_userCineIsRunningLock > 0;
	bool bStreamingCinematic = IStreamedCinematicManager::IsStreamingCinePlaying() != 0; return bLetterBox || bInCutscene || bUser || bStreamingCinematic;
}



void TGO::Cine_UserCutSceneRunning_Lock() // FUNCTION: SHH 0x10214d20
{
	s_userCineIsRunningLock++;
}



void TGO::Cine_UserCutSceneRunning_UnLock() // FUNCTION: SHH 0x10214d40
{
	if (--s_userCineIsRunningLock < 0)
		Warning(WARNING_Programming, "TGO::Cine_UserCutSceneRunning_UnLock() called more than TGO::Cine_UserCutSceneRunning_Lock()");
}




bool TGO::Cine_IsCutsceneSkipping() // FUNCTION: SHH 0x10214de0
{
	return ICutscene::IsCurrentSkipping();
}



bool TGO::Cine_IsCutsceneFastForwarding() // FUNCTION: SHH 0x10214df0
{
	return ICutscene::IsCurrentFastForwarding();
}



bool TGO::Cine_WasLastCutsceneSkipped() // FUNCTION: SHH 0x10214e00
{
	return ICutscene::WasLastCutsceneSkipped();
}



bool TGO::Cine_GetStreamingStatus(TStreamCinematicStatus* pOutputData) // FUNCTION: SHH 0x10214e10
{
	if (!IStreamedCinematicManager::IsStreamingCinePlaying())
		return false;

	if (!pOutputData)
		return true;

	TArray<IStreamedCinematicManager*> dManager;
	List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dManager), TProximity(), IStreamedCinematicManager::GetClassScriptDef(), true, -1, false);
	for (int i = 0; i < dManager.Length(); ++i)
	{
		IStreamedCinematicManager* pManager = dManager.At(i);
		if (pManager->IsPlaying())
		{
			pManager->GetPlayInfo(*pOutputData);
			return true;
		}
	}
	return false;
}


void TGO::Cine_SetStreamTime(float t) // FUNCTION: SHH 0x10214f30
{
	s_streamCinematicTime = t;
}



void TGO::DumpTimerHierarchy() // FUNCTION: SHH 0x10214f50
{

	TConsoleDebugDisplayTimer::s_bLogNextFrame = true;

}



bool TGO::WasRenderedThisFrame(IObject* pObject) // FUNCTION: SHH 0x10214f60
{

	return false;
}


bool TGO::WasRenderedLastFrame(IObject* pObject) // FUNCTION: SHH 0x10214f70
{

	return false;
}


bool TGO::ConsideredOnscreen(IObject* pObject) // FUNCTION: SHH 0x10214f80
{

	return false;
}










void TGO::OverrideFreezeState(bool bPauseGame, bool bPauseSound, bool bPauseDialog, bool bPauseMusic) // FUNCTION: SHH 0x10214f90
{
	s_saveStates.Add(SaveState(gGame->m_bFrozen, gGame->m_bSoundFrozen, gGame->m_bDialogFrozen, gGame->m_bMusicFrozen));
	FreezeGame(bPauseGame, bPauseSound, bPauseDialog, bPauseMusic);
}





void TGO::ResumeFreezeState() // FUNCTION: SHH 0x10215010
{
	if (s_saveStates.Length())
	{
		SaveState save = s_saveStates.Back();
		FreezeGame(save.Game, save.Sound, save.Dialog, save.Music);
		s_saveStates.Erase(s_saveStates.End() - 1);
	}
}




void TGO::FreezeGame(bool bPauseGame, bool bPauseSound, bool bPauseDialog, bool bPauseMusic) // FUNCTION: SHH 0x102150a0
{
	if (!gGame)
		return;
	if (bPauseGame && !gGame->m_bFrozen)
	{
		TimeScalePush(0, 0.0f);
	}
	else if (!bPauseGame && gGame->m_bFrozen)
	{
		TimeScalePop(0);
	}
	if (bPauseSound && !gGame->m_bSoundFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("SFX Gain", true);
		TSoundAPI::GetSingleton()->PauseCategory("Cinematic Gain", true);
	}
	else if (!bPauseSound && gGame->m_bSoundFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("SFX Gain", false);
		TSoundAPI::GetSingleton()->PauseCategory("Cinematic Gain", false);
	}
	if (bPauseDialog && !gGame->m_bDialogFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("Dialog Gain", true);
	}
	else if (!bPauseDialog && gGame->m_bDialogFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("Dialog Gain", false);
	}
	if (bPauseMusic && !gGame->m_bMusicFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("Music Gain", true);
	}
	else if (!bPauseMusic && gGame->m_bMusicFrozen)
	{
		TSoundAPI::GetSingleton()->PauseCategory("Music Gain", false);
	}
	gGame->m_bFrozen = bPauseGame;
	gGame->m_bSoundFrozen = bPauseSound;
	gGame->m_bDialogFrozen = bPauseDialog;
	gGame->m_bMusicFrozen = bPauseMusic;
	TRndClothMeshInterface::SetEnabledAllClothMeshes(!gGame->m_bFrozen);
	INPUT_DEVICE device;
	unsigned char devID;
	((TCommandManager*)TCommandManager::GetSingleton())->GetStreamDeviceInfo(0, &device, &devID);
	IEngine()->Input()->SetMotorSpeed(device, devID, 0.0f, 0.0f);
}















bool TGO::IsGameFrozen() // FUNCTION: SHH 0x102152c0
{
	return gGame->m_bFrozen || gGame->m_pManagerTime->inTimeFreezeMode;
}


bool TGO::IsSoundFrozen() // FUNCTION: SHH 0x10215300
{
	return gGame->m_bSoundFrozen;
}


bool TGO::IsMusicFrozen() // FUNCTION: SHH 0x10215310
{
	return gGame->m_bMusicFrozen;
}


bool TGO::IsFrozenTimeStepped() // FUNCTION: SHH 0x10215320
{
	return IsGameFrozen() && gGame->m_pManagerTime->IsDebugTimeStepped();
}


void TGO::EnableHUD(bool enabled) // FUNCTION: SHH 0x10215370
{
	s_hudEnabled = enabled;
}


bool TGO::IsHUDEnabled() // FUNCTION: SHH 0x10215380
{
	return s_hudEnabled;
}



bool TGO::SetRelativeObjectTickOrder(IObject* pTickFirst, IObject* pTickAfter) // FUNCTION: SHH 0x10215390
{
	if (!pTickFirst || !pTickAfter || pTickFirst == pTickAfter || pTickFirst->managerSortOrder != pTickAfter->managerSortOrder)
		return false;
	return gGame->m_pManagerObject->SetTickOrder(pTickFirst, pTickAfter);
}





void TGO::ResetCamera(float resetTime) // FUNCTION: SHH 0x102153e0 // Awaiting byte verification through the compile junction.
{
	Interface_MasterCamera()->Reset(resetTime);
}
















bool TGO::TestCollision_LineTrace(physics::tests::TWorldTraceOutput& output, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TArray<IObject*>* pdpIgnore) // STUB: SHH 0x10215400 // Retail frame reserves 0x50 more bytes (2x 0x28 from declined TVector::ValidNumbers inline); all instructions match.
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(output, p1, p2, radius, physicsClass, pdpIgnore);
	else
		ret = physics::tests::LineTrace(output, p1, p2, physicsClass, pdpIgnore);

	if (ret)
	{
		if (pHitObject)
			*pHitObject = output.m_hitObject;
		return true;
	}
	return false;
}



bool TGO::ProjectileLineTrace(TArray<physics::tests::TWorldTraceOutput>& dOutputs, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, TArray<IObject*>* pdpObjectsHits, TArray<IObject*>* pdpIgnore) // STUB: SHH 0x10215600 // Retail frame reserves 0x50 more bytes (2x 0x28 from declined TVector::ValidNumbers inline); all instructions match.
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(dOutputs, p1, p2, radius, physicsClass, pdpIgnore);
	else
		ret = physics::tests::LineTrace(dOutputs, p1, p2, physicsClass, pdpIgnore);

	if (pdpObjectsHits)
	{
		pdpObjectsHits->Clear();
		for (int i = 0, numHits = dOutputs.Length(); i < numHits; ++i)
		{
			if (dOutputs[i].m_hitObject)
				pdpObjectsHits->Add(dOutputs.At(i).m_hitObject);
		}
	}
	return ret;
}








bool TGO::TestCollision_LineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TArray<IObject*>* pdpIgnore) // FUNCTION: SHH 0x10215840
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	physics::tests::TWorldTraceOutput output;
	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(output, p1, p2, radius, physicsClass, pdpIgnore);
	else
		ret = physics::tests::LineTrace(output, p1, p2, physicsClass, pdpIgnore);

	if (ret)
	{
		if (pHitObject)
			*pHitObject = output.m_hitObject;
		coll = output.m_details;
		return true;
	}
	return false;
}










bool TGO::TestCollision_LineTrace(IObject* pTestAgainst, physics::tests::TWorldTraceOutput& output, const TVector& p1, const TVector& p2, float radius, unsigned int nPhysicsClassesToTestFor, bool bCollideIfGhosted) // STUB: SHH 0x10215aa0 // Retail frame reserves 0x50 more bytes (2x 0x28 from declined TVector::ValidNumbers inline); all instructions match.
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(output, pTestAgainst, p1, p2, radius, nPhysicsClassesToTestFor, bCollideIfGhosted);
	else
		ret = physics::tests::LineTrace(output, pTestAgainst, p1, p2, nPhysicsClassesToTestFor, bCollideIfGhosted);
	return ret;
}





bool TGO::TestCollision_LineTrace(IObject* pTestAgainst, TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int nPhysicsClassesToTestFor, bool bCollideIfGhosted) // FUNCTION: SHH 0x10215c80
{
	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	physics::tests::TWorldTraceOutput output;
	bool ret = false;
	if (radius > 0.0f)
		ret = physics::tests::SphereTrace(output, pTestAgainst, p1, p2, radius, nPhysicsClassesToTestFor, bCollideIfGhosted);
	else
		ret = physics::tests::LineTrace(output, pTestAgainst, p1, p2, nPhysicsClassesToTestFor, bCollideIfGhosted);

	if (ret)
	{
		coll = output.m_details;
		return true;
	}
	return false;
}



bool TGO::TestCollision_CylinderTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, float height, unsigned int physicsClass, IObject** pHitObject, TArray<IObject*>* pdpIgnore) // FUNCTION: SHH 0x10215ed0
{
	ASSERTMSG((p2 - p1).Length() < 100000.0f, TErrorString("TestCollision_CylinderTrace distance exceeds 100,000 inches.  Movement from (%.2f %.2f %.2f) to (%.2f %.2f %.2f)", p1.x, p1.y, p1.z, p2.x, p2.y, p2.z));

	ASSERTMSG((p1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p1).x, (p1).y, (p1).z, __LINE__, __FILE__));
	ASSERTMSG((p2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (p2).x, (p2).y, (p2).z, __LINE__, __FILE__));

	physics::tests::TWorldTraceOutput output;
	if (physics::tests::CylinderTrace(output, p1, p2, radius, height, physicsClass, pdpIgnore))
	{
		if (pHitObject)
			*pHitObject = output.m_hitObject;
		coll = output.m_details;
		return true;
	}
	return false;
}



IObject* TGO::GetObjectByName(const TIDString& name) // FUNCTION: SHH 0x10216290
{
	TArray<IObject*>& dObjects = gGame->m_pManagerObject->QueryObjects();
	for (int i = 0, n = dObjects.Length(); i != n; ++i)
		if (dObjects[i]->m_instanceName == name)
			return dObjects.At(i);
	return 0;
}void TGO::GetObjectsByName(TArray<IObject *> dpObjects, const TArray<TIDString>& names) // FUNCTION: SHH 0x10216310
{
	TArray<IObject *> dpAll;
	List_GetAllObjects(dpAll);
	dpObjects.SetLength(names.Length(), 0);
	for (int i = 0, nNames = names.Length(); i < nNames; i++)
	{
		dpObjects.At(i) = 0;
		for (int j = 0, m = dpAll.Length(); j < m; j++)
		{
			if (names[i] == dpAll[j]->m_instanceName)
			{
				dpObjects.At(i) = dpAll[j];
				dpAll.Remove(j);
				break;
			}
		}
	}
}









IObject* TGO::Hier_GetParent(IObject* pObject) // FUNCTION: SHH 0x102164f0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "Hier_GetParent"));
	return pObject->Hier_GetParent();
}



bool TGO::Hier_SetParent(IObject* pParent, IObject* pChild) // FUNCTION: SHH 0x102165a0
{
	ASSERTMSG(pChild, "Invalid child pointer!");
	ASSERT(pParent != pChild);

	if (pChild->m_pParent == pParent && (!pParent || (pParent && Hier_IsChildOf(pParent, pChild))))
		return true;




	ASSERTMSG(!pParent || !pChild->m_waitingForDeletion, TErrorString("You are trying to make a parent-child pairing with child being deleted. type: %s, id: %d", pChild->GetScriptName(), pChild->GetID()));


	if (pChild->m_waitingForDeletion)
	{
		if (pChild->m_pParent)
			pChild->m_pParent->m_dChildren.RemoveItem(pChild);
		return false;
	}

	if (pParent)
	{
		ASSERTMSG(!pParent->m_waitingForDeletion, TErrorString("You are trying to make a parent-child pairing with parent being deleted. type: %s, id: %d", pParent->GetScriptName(), pParent->GetID()));
		if (pParent->m_waitingForDeletion)
			return false;
	}

	ASSERTMSG(!pChild->m_dChildren.Contains(pParent), TErrorString("You are trying to make a parent-child pairing out of a child-parent pairing"));

	if (pChild->m_pParent)
	{
		IObject* pOldParent = pChild->m_pParent;
		{
			TEventParams_LoseParent params;
			params.m_pObject = pChild->m_pParent;
			pChild->Event_LoseParent(params);
		}
		{
			TEventParams_LoseChild params;
			params.m_pObject = pChild;
			pOldParent->Event_LoseChild(params);
		}
		while (pOldParent->m_dChildren.Contains(pChild))
		{
			pOldParent->m_dChildren.RemoveItem(pChild);
		}
		pChild->m_pParent = 0;
	}

	if (pParent)
	{
		{
			TEventParams_GainParent params;
			params.m_pObject = pParent;
			if (!pChild->Event_GainParent(params))
				return false;
		}
		{
			TEventParams_GainChild params;
			params.m_pObject = pChild;
			pParent->Event_GainChild(params);
			if (false) // Original dead rollback branch after Event_GainChild became void.
			{
				TEventParams_LoseParent params;
				params.m_pObject = pParent;
				pChild->Event_LoseParent(params);
				return false;
			}
		}
		if (!pParent->m_dChildren.Contains(pChild))
		{
			pParent->m_dChildren.Add(pChild);
		}
	}

	pChild->m_pParent = pParent;
	return true;
}










void TGO::Hier_FreeChildren(IObject* pObject) // FUNCTION: SHH 0x10216ce0
{








	for (int i = pObject->Hier_GetChildren().Length() - 1; i >= 0; i = MMin(i - 1, pObject->Hier_GetChildren().Length() - 1))
	{
		Hier_SetParent(0, pObject->Hier_GetChildren().At(i).GetPtr());
	}
}


bool TGO::Hier_IsChildOf(IObject* pParent, IObject* pChild) // FUNCTION: SHH 0x10216d70
{
	return pParent->Hier_GetChildren().Contains(pChild);
}









void TGO::MoveRelative(IObject* pObject, float dynamicsTime, const TVector& worldDelta, const TRotation* pExtraRotation, bool checkForCollisions) // FUNCTION: SHH 0x10216df0
{




	ASSERTMSG(worldDelta.ValidNumbers(), TErrorString("Invalid delta passed to TGO::MoveRelative (object name %s, id %d)", pObject->GetScriptName(), pObject->id));
	ASSERTMSG((pObject->m_velocity).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", pObject->m_velocity.x, pObject->m_velocity.y, pObject->m_velocity.z, __LINE__, __FILE__));



	TVector velocityDelta(0.0f, 0.0f, 0.0f);

	TRotation rotation;
	if (pExtraRotation)
		rotation = *pExtraRotation;


	TVector parentDelta(worldDelta);
	const float closeToZero = 0.0001f;

	float sum = MAbs(parentDelta.x) + MAbs(parentDelta.y) + MAbs(parentDelta.z);
	bool updateRotationOnly = false;

	if (sum < closeToZero)
	{
		updateRotationOnly = true;
	}


	TRotation parentRotation = rotation;




	physics::sim::SetPostVelocityDelta(pObject, parentDelta);

	if (rotation.angle != 0.0f)
		physics::sim::SetPostVelocityDelta(pObject, rotation);






	if (pObject->Hier_GetChildren().Length())
	{




		const TVector& parentLocation = pObject->Mtx_GetWorld().rl;


		TMatrix3 rotMatrix;
		bool identityRotation = false;

		if (parentRotation.angle != 0.0f)
		{
			rotMatrix = parentRotation.ToMatrix();
		}
		else
		{
			rotMatrix.Identity();
			identityRotation = true;
		}



		static TArray<int> validationList;

		int start = validationList.Length();
		for (int i = 0; i < pObject->Hier_GetChildren().Length(); ++i)
			validationList.Add(pObject->Hier_GetChildren().At(i).GetPtr()->GetID());
		int end = validationList.Length();

		for (int i = start; i < end; ++i)
		{
			IObject* child = GetObject(validationList[i]);
			if (child)
			{
				ASSERT(child != pObject);
				if (pObject->Hier_GetChildren().Contains(child))
				{
					TVector relative = child->Mtx_GetWorld().rl - TVector(parentLocation.x - parentDelta.x, parentLocation.y - parentDelta.y, parentLocation.z - parentDelta.z);

					TVector newRelative;
					if (!identityRotation)
						newRelative = (rotMatrix * relative) + parentDelta;
					else
						newRelative = relative + parentDelta;

					TVector delta = newRelative - relative;

					child->m_beingMovedByParent = true;

					MoveRelative(child, dynamicsTime, delta, &rotation, checkForCollisions);

					child->m_beingMovedByParent = false;
				}
			}
		}

		for (int i = end - 1; i >= start; --i)
			validationList.Remove(i);
	}
}

void TGO::MoveRotate(IObject* pObject, const TRotation& rotation) // FUNCTION: SHH 0x10217800
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "MoveRotate"));

	MoveRelative(pObject, 0.0f, TVector(0.0f, 0.0f, 0.0f), &rotation, false);
}


void TGO::MoveRotatePan(IObject* pObject, float angle) // FUNCTION: SHH 0x102178f0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "MoveRotatePan"));
	MoveRotate(pObject, TRotation(TVector(0.0f, 1.0f, 0.0f), angle));
}



void TGO::MoveTo(IObject* pObject, float dynamicsTime, const TMatrix4& matrix, bool checkForCollisions) // FUNCTION: SHH 0x10217a00
{
	TRotation rotation;
	TVector vDelta;
	Transform_GetDelta(pObject->Mtx_GetWorld(), matrix, vDelta, rotation);

	MoveRelative(pObject, dynamicsTime, vDelta, &rotation, checkForCollisions);
}


void TGO::MoveTo(IObject* pObject, float dynamicsTime, const TVector& worldPos, const TRotation& rotation, bool checkForCollisions) // FUNCTION: SHH 0x10217a90
{
	const TMatrix4& oldMatrix = pObject->Mtx_GetWorld();

	TMatrix3 newMatrix = rotation.ToMatrix();
	TMatrix3 oldMatrixInverse;
	Matrix3Inverse(&oldMatrixInverse, oldMatrix.Get_Matrix3());

	TMatrix3 deltaRot = oldMatrixInverse * newMatrix;

	TRotation rot(deltaRot);

	TVector t = worldPos - oldMatrix.rl;

	MoveRelative(pObject, dynamicsTime, t, rot.angle != 0 ? &rot : 0, checkForCollisions);
}






bool TGO::RenderEnabled(IObject* pObject) // FUNCTION: SHH 0x10217bd0
{
	if (pObject->Disabled() || pObject->m_waitingForDeletion)
		return false;
	if (pObject->Ghosted())
		return false;
	if (IStandard->base.pIF->pDynamicParams->conRenderOptions.idOnly)
		return pObject->id == IStandard->base.pIF->pDynamicParams->conRenderOptions.idOnly;
	bool bRender = true;
	bool bCheckMesh = false;
	switch (pObject->m_renderClassify)
	{

		break; // original quirk: unreachable break before first case (likely a disabled/commented case label)
	case 1:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.standardMeshes;
		bCheckMesh = true;
		break;
	case 2:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.skinnedMeshes;
		bCheckMesh = true;
		break;
	case 3:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.skinnedMeshes;
		bCheckMesh = true;
		break;
	case 4:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.instanceMeshes;
		bCheckMesh = true;
		break;
	case 5:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.particles;
		break;
	case 12:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.particleSynth;
		break;
	case 6:
		bRender = IStandard->base.pIF->pDynamicParams->conRenderOptions.stripFX;
		break;
	}
	if (bRender && bCheckMesh)
	{
		TGMMeshSpec* pSpec;
		TGMMesh* pMesh;
		bRender = pObject->Mesh_Get(pSpec, pMesh);
	}
	return bRender;
}



















bool TGO::RenderHUDEnabled() // FUNCTION: SHH 0x10217da0 // Awaiting byte verification through the compile junction.
{
	return IStandard->base.pIF->pDynamicParams->drawHUD != 0.0
		&& s_hudEnabled
		&& !static_cast<ILetterBox*>(ILetterBox::GetSingleton())->IsClosed();
}






void TGO::List_SortByDistance(TArray<IObject*>& dList, const TVector& location) // FUNCTION: SHH 0x10217e00
{
	TArray<float> dDist;
	for (int i = 0; i < dList.Length(); ++i)
	{
		float distSq = (dList[i]->Mtx_GetPosition() - location).LengthSquared();
		dDist.Add(distSq);
	}
	for (int i = 0; i < dList.Length() - 1; ++i)
	{
		for (int j = i + 1; j < dList.Length(); ++j)
		{
			if (dDist[i] > dDist[j])
			{
				IObject* pTemp = dList[i];
				dList[i] = dList[j];
				dList[j] = pTemp;

				float fTemp = dDist[i];
				dDist[i] = dDist[j];
				dDist[j] = fTemp;
			}
		}
	}
}





void TGO::List_GetNearObject(TArray<IInstancePtr<IObject> >& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted) // FUNCTION: SHH 0x102180f0
{
	s_dDummyList.Clear();
	IObject::Object_QueryList(s_dDummyList, pScriptDef, includeChildren);
	IObject** ppObj = s_dDummyList.Begin();
	int nCount = s_dDummyList.Length();
	if (requiredManagerFlags == 0xffffffff)
	{
		while (nCount)
		{
			if (!(*ppObj)->m_waitingForDeletion && !(*ppObj)->Disabled() && proximity.InProximity((*ppObj)->Mtx_GetPosition()) && (bIncludeGhosted || !(*ppObj)->Ghosted()))
				dList.Add(*ppObj);
			nCount--;
			ppObj++;
		}
	}
	else
	{
		while (nCount)
		{
			if (!(*ppObj)->m_waitingForDeletion && !(*ppObj)->Disabled() && ((*ppObj)->managerFlags & requiredManagerFlags) && proximity.InProximity((*ppObj)->Mtx_GetPosition()) && (bIncludeGhosted || !(*ppObj)->Ghosted()))
				dList.Add(*ppObj);
			nCount--;
			ppObj++;
		}
	}
}
















void TGO::List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted) // FUNCTION: SHH 0x10218350
{
	s_dDummyList.Clear();
	IObject::Object_QueryList(s_dDummyList, pScriptDef, includeChildren);
	IObject** ppObj = s_dDummyList.Begin();
	int nCount = s_dDummyList.Length();
	if (requiredManagerFlags == 0xffffffff)
	{
		while (nCount)
		{
			if (!(*ppObj)->m_waitingForDeletion && !(*ppObj)->Disabled() && proximity.InProximity((*ppObj)->Mtx_GetPosition()) && (bIncludeGhosted || !(*ppObj)->Ghosted()))
				dList.Add(*ppObj);
			nCount--;
			ppObj++;
		}
	}
	else
	{
		while (nCount)
		{
			if (!(*ppObj)->m_waitingForDeletion && !(*ppObj)->Disabled() && ((*ppObj)->managerFlags & requiredManagerFlags) && proximity.InProximity((*ppObj)->Mtx_GetPosition()) && (bIncludeGhosted || !(*ppObj)->Ghosted()))
				dList.Add(*ppObj);
			nCount--;
			ppObj++;
		}
	}
}

void TGO::List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, unsigned int managerFlag) // FUNCTION: SHH 0x102184d0
{
	IObject* const* pIter;
	const TArray<IObject*>& dGroup = gGame->m_pManagerObject->QueryGroup(managerFlag);
	int nCount;
	if (proximity.ignoreProximity)
	{
		for (int i = 0; i < dGroup.Length(); ++i)
		{
			IObject* pObj = dGroup[i];
			if (!pObj->m_waitingForDeletion && !pObj->Disabled() && !pObj->Ghosted())
				dList.Add(dGroup[i]);
		}
	}
	else
	{
		s_dDummyList.Clear();
		pIter = dGroup.Begin();
		nCount = dGroup.Length();
		while (nCount)
		{
			if (!(*pIter)->m_waitingForDeletion && !(*pIter)->Disabled() && proximity.InProximity((*pIter)->Mtx_GetPosition()) && !(*pIter)->Ghosted())
				dList.Add(*pIter);
			nCount--;
			pIter++;
		}
	}
}


























void TGO::List_GetTypeNames(TArray<TString>& dName, TTypeInfoPrim runTimeId, bool includeSlayerOnlyInstances) // FUNCTION: SHH 0x10218630
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(runTimeId);
	if (!pDef)
		return;
	TArray<TScriptDef*> dSearch;
	dSearch.Add(pDef);
	while (dSearch.Length())
	{
		TScriptDef* pPop = dSearch.Pop();
		if (includeSlayerOnlyInstances || pPop->GetDefaultInstance()->IsEditorType())
		{
			dName.Add(TString(pPop->m_szScript));
		}
		for (TScriptDef* pScan = pPop->m_pScriptDefChild; pScan; pScan = pScan->m_pScriptDefNextSibling)
		{
			dSearch.Add(pScan);
		}
	}
}


void TGO::List_GetTypeNames(TArray<const char*>& dName, TTypeInfoPrim runTimeId, bool includeSlayerOnlyInstances) // FUNCTION: SHH 0x10218760
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(runTimeId);
	if (!pDef)
		return;
	TArray<TScriptDef*> dSearch;
	dSearch.Add(pDef);
	while (dSearch.Length())
	{
		TScriptDef* pPop = dSearch.Pop();
		if (includeSlayerOnlyInstances || pPop->GetDefaultInstance()->IsEditorType())
		{
			dName.Add(pPop->m_szScript);
		}
		for (TScriptDef* pScan = pPop->m_pScriptDefChild; pScan; pScan = pScan->m_pScriptDefNextSibling)
		{
			dSearch.Add(pScan);
		}
	}
}

void TGO::List_GetAllObjects(TArray<IObject *>& dOutput) // FUNCTION: SHH 0x10218870
{
	dOutput.Add(gGame->m_pManagerObject->QueryObjects());
}




void TGO::List_DeleteAllObjects(const char* pName) // FUNCTION: SHH 0x10218890
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(pName);








}




void TGO::UpdateTouchList(IObject* pObject) // FUNCTION: SHH 0x102188b0
{
	ASSERTMSG(pObject, TErrorString("You are passing a NULL object to a TGO interface function '%s'", "UpdateTouchList"));

}


TTypeInfoPrim TGO::TypeIdFromString(const char* string) // FUNCTION: SHH 0x10218950
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(string);
	if (!pDef)
	{
		return TTypeInfoPrim();
	}

	IInstance* pInstance = pDef->GetDefaultInstance();
	if (!pInstance)
	{
		return TTypeInfoPrim();
	}

	return pInstance->GetTypeInfo();
}




















































































void TGO::MakeNoise(IObject* pNoiseMaker, const TVector& location, const float volume, EAIStimulusType eStimType, unsigned int nDetectionFlags) // FUNCTION: SHH 0x102189c0
{
	if (IStandard->base.pIF->pDynamicParams->noMakeNoise)
		return;

	unsigned int hSource = pNoiseMaker ? pNoiseMaker->GetID() : 0;
	TAIStimulusRecordCreateStruct createStruct(eStimType, location, hSource);
	createStruct.m_hStimulusTarget = hSource;
	createStruct.m_hStimulusSource = hSource;
	createStruct.m_fRadiusScalar = volume * 0.01f;
	createStruct.m_dwDynamicPosFlags = 0;
	createStruct.m_dwDetectionFlags = nDetectionFlags;
	unsigned int id = TAIMgr::GetStimulusMgr()->RegisterStimulus(createStruct);
	float fRadius = 1200.0f;
	TAIDB_StimulusRecord* pRecord = TAIDatabaseMgr::GetInstance()->GetStimulusRecord(eStimType);
	if (pRecord)
		fRadius = pRecord->fDistance;
	fRadius *= volume * 0.01f;
	float fRadiusSq = fRadius * fRadius;
	TEventParams_HearNoise params;
	params.m_location = location;
	params.m_noiseMaker = pNoiseMaker;
	params.m_eStimType = eStimType;
	params.m_volume = volume;
}











void TGO::SetEditorInterface(TGO_Editor* pInterface) // FUNCTION: SHH 0x10218b50
{
	s_pEditor = pInterface;
}


TGO_Editor* TGO::GetEditorInterface() // FUNCTION: SHH 0x10218b60
{
	return s_pEditor;
}






unsigned int TGO::AddNewTriggerEvent(const TTriggerInfo& aInfo) // FUNCTION: SHH 0x10218b70
{
	if (IStandard->base.pIF->pStaticParams)
		return TConsoleDebugDisplayTrigger::AddNewTriggerEvent(aInfo);
	return 0;

}











bool TGO::GetButton(unsigned char com, unsigned char is, bool debounce) // FUNCTION: SHH 0x10218ba0
{
	if (is >= INPUT_STREAM_COUNT)
		is = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	const TCommandState& state = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(is, com, false, 0);

	if (state.m_Info.m_on)
	{
		if (debounce)
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(is, com, true);

		return true;
	}

	return false;
}



float TGO::GetControl(unsigned char com, unsigned char is) // FUNCTION: SHH 0x10218c20
{
	if (is >= INPUT_STREAM_COUNT)
		is = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);

	const TCommandState& state = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(is, com, false, 0);
	return state.m_Info.m_value;
}







void TGO::SceneShutdown() // FUNCTION: SHH 0x10218c70
{



	s_nRunningDirectorCount = 0;
}




void TGO::PostRender() // FUNCTION: SHH 0x10218c80
{
	bool bDebugRender = false;
	int countLine = (reinterpret_cast<unsigned char*>(&IStandard->base.pIF->pDynamicParams->drawDebug.dummyAlwaysLast) - reinterpret_cast<unsigned char*>(&IStandard->base.pIF->pDynamicParams->drawDebug)) + 1;
	unsigned char* pCompare = reinterpret_cast<unsigned char*>(&IStandard->base.pIF->pDynamicParams->drawDebug);
	while (countLine)
	{
		if (*pCompare++)
		{
			bDebugRender = true;
			break;
		}
		countLine--;
	}
	if (bDebugRender)
	{
		TArray<IObject*> dSrcObject = gGame->m_pManagerObject->QueryGroup(8);
		for (int i = 0; i < dSrcObject.Length(); ++i)
		{
			IObject* pObject = dSrcObject.At(i);
			if (pObject->Ghosted())
				continue;
			IStandard->base.pIF->SetCrashInfo(CRASH_POSTRENDER, pObject->GetScriptName(), pObject->id);
			unsigned __int64 clocks = TTimerManager::GetClocks();
			pObject->Render_Debug(IStandard->base.pIF->pDynamicParams->drawDebug);
			if (!gGame->m_pManagerTime->IsFrozen())
				pObject->GetScriptDef()->m_renderProfile.Accum(TTimerManager::ConvertClocksToMs(TTimerManager::GetClocks() - clocks) * 1000.0f, pObject->id);
			IStandard->base.pIF->SetCrashInfo(CRASH_UNDEFINED, "", 0);
		}
	}
	if (IStandard->base.pIF->pDynamicParams->showAwakeCharacters)
		RenderAwakeCharacters();
}




















void TGO::RenderCollisionInfo() // FUNCTION: SHH 0x10218f50
{
}


void TGO::RenderAwakeCharacters() // STUB: SHH 0x10218f60 // Retail calls TArray<TVector>::TArray() out-of-line where ours inlines it.
{
	TArray<ICharacter*> dCharacter;
	List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dCharacter), TProximity(), ICharacter::GetClassScriptDef(), true, 0xFFFFFFFF, false);
	TMatrix4 mat(true);
	for (int i = 0; i < dCharacter.Length(); ++i)
	{
		ICharacter* pChar = dCharacter.At(i);
		if (pChar->m_health.isDead)
			continue;
		float percent = 1.0f;
		float radius = static_cast<float>(pChar->pBaseInformation->m_characterBoundDefaultRadius);
		float height = static_cast<float>(pChar->pBaseInformation->m_characterBoundDefaultHeight);
		mat.rl = pChar->m_matrix.rl;
		mat.rl.y += height * 0.5f;
		TRnd3DPrim::Box(mat, radius * 2.0f, height, radius * 2.0f, TRGBA(1.0f, 1.0f, 1.0f, percent), true, true, -1);
	}
	if (GetPlayer())
	{
		TArray<TVector> dVector;
		for (int i = 0; i < dCharacter.Length(); ++i)
		{
			ICharacter* pChar = dCharacter.At(i);
			if (pChar->m_health.isDead)
				continue;
			float percent = 1.0f;
			dVector.Clear();
			dVector.Add(GetPlayer()->Mtx_GetPosition());
			dVector.Add(pChar->m_matrix.rl + RandNormal());
			TRGBA color(1.0f, 1.0f, 1.0f, percent);
			if (pChar->m_sleepData.Asleep())
				color.Set(1.0f, 0.0f, 1.0f, 0.0f);
			TRnd3DPrim::List(m4Identity, dVector, CONTEXTPRIM_LINELIST, color, 0.0f, true, -1);
		}
	}
}







THash<IObject *>* TGO::HashedInstances() // FUNCTION: SHH 0x10219410
{
	if (gGame->m_pManagerObject)
		return gGame->m_pManagerObject->HashedInstances();
	return 0;
}

void TGO::AppendLanguageString(TString& strFile) // FUNCTION: SHH 0x10219440
{
	if (IStandard->base.pIF)
		strFile.Append(IStandard->base.pIF->pLanguageString);
}








bool TGO::ParseXMLFile(const TFileName& xmlFileName, TSaxXMLHandlerInterface* pParseHandler) // FUNCTION: SHH 0x102194b0
{
	TTextReaderParams textReaderParams("", "", "", "#");
	textReaderParams.bLeaveNewLinesInBuffer = true;

	TTextReader* pReader = IEngine()->pRes->Lock_Ext(xmlFileName, RESOURCETYPE_XML, 0, textReaderParams);
	ASSERTMSG(pReader != NULL, TErrorString("Failed in locking resource %s required to parse xml file", xmlFileName.GetFilePath()));

	if (!pReader)
	{
		return false;
	}
	TSaxParserInterface* pParser = TSaxParser::CreateParser(SAX_PARSIFAL);
	bool parsed = pParser->Parse(pParseHandler, pReader);
	IEngine()->pRes->Unlock(pReader);
	TSaxParser::DestroyParser(pParser);
	return parsed;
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
// FUNCTION: SHH 0x1021d6b0 ?At@?$TArray@UTWorldTraceOutput@tests@physics@@@@QAEAAUTWorldTraceOutput@tests@physics@@H@Z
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
template physics::tests::TWorldTraceOutput& TArray<physics::tests::TWorldTraceOutput>::At(int);
template void TArray<TString*>::Erase(TString**, TString**);
template void TArray<TString*>::SetAllocLength(int);
template TString** TArray<TString*>::Allocate(int);
template void TArray<SaveState>::SetAllocLength(int);
template SaveState* TArray<SaveState>::Allocate(int);
template TArray<SaveState>::TArray();
template void TArray<SaveState>::OnHeapSwitch();
template void TArray<SaveState>::OnHeapReset();
template TArray<SaveState>::~TArray();

// FUNCTION: SHH 0x1021cc80 ?Contains@?$TArray@U?$IInstancePtr@UIObject@@@@@@QBE_NABU?$IInstancePtr@UIObject@@@@@Z
template bool TArray<IInstancePtr<IObject> >::Contains(IInstancePtr<IObject> const&)const ;
// FUNCTION: SHH 0x1021d2c0 ?Idx@?$TArray@U?$IInstancePtr@UIObject@@@@@@QBEHABU?$IInstancePtr@UIObject@@@@@Z
template int TArray<IInstancePtr<IObject> >::Idx(IInstancePtr<IObject> const&)const ;
// FUNCTION: SHH 0x1021b730 ??8TRGBA@@QBE_NABU0@@Z
