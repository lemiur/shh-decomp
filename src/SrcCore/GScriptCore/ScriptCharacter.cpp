#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "ScriptCharacter.h"
#include "StdDynArray.hpp"
#include "Scripting.h"
#include "StdSequenceOptimizers.hpp"
#include "../GCore/GSound.h"
#include "Style.h"
namespace scripting { struct TStickyCapHierDef; }
#include "ScriptBind.h"
namespace scripting { struct TStyle; }
namespace scripting { struct TScriptState; }
namespace scripting { struct TCollisionDef; }
namespace scripting { struct TStickyCapsule; }
namespace scripting { struct TSequence; }
struct TAttackTable;
struct GSound;
#include <algorithm>

namespace scripting { bool s_bInitializedAllClasses = false; }
#include "ICharacter.h"
#include "StdTimer.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "AI.h"
#include "SceneBoneAnimAPI.h"
#include "../GCore/GObjects/GO.h"
void DeleteSequenceStyles(const char* pName) { // FUNCTION: SHH 0x111988c0
	int numSequences = scripting::TSequenceTable::GetNumSequences();
	scripting::TSequence** sequences = scripting::TSequenceTable::GetSequences();

	for (int i = 0; i < numSequences; ++i)
	{
		scripting::TSequence* seq = sequences[i];
		if (!seq->IsExcluded())
		{


			// NOTE: sizeof(pName) is the size of the pointer, not of the name; the original passes 4.
			if (TTypeInfoPrim(pName, sizeof(pName), (unsigned char*)pName) == seq->GetOwnerType())
			{


				seq->Cleanup(true);
			}
		}
	}
}

#include "../GCore/GObjects/CamComAnimatedCamera.h"
#include "../GCore/GObjects/GameCharState.h"
#include "../GCore/GObjects/CharScriptImplement.h"
#include "../GMesh/GMAnimMeshAHO.h"
#include "ScriptTimer.h"
#include "../GCore/GObjects/GCharGrappling.h"
typedef float Float;
// Registers a script class under its name, so that Construct() can find it.
scripting::TScriptCharacterDef::TScriptCharacterDef(const char* scriptName) : m_precached(false), m_scriptName(scriptName), m_nextDef(0) // FUNCTION: SHH 0x11198950
{
	m_nextDef = m_scriptDefList;
	m_scriptDefList = this;
}

// GLOBAL: SHH 0x11eb3675
scripting::TScriptCharacterDef* scripting::TScriptCharacterDef::m_scriptDefList = 0; // GLOBAL: SHH 0x11eb3678
scripting::TScriptCharacter* scripting::TScriptCharacterDef::Construct(const char* scriptName) // FUNCTION: SHH 0x111989a0
{
	if (!s_bInitializedAllClasses)
	{
		for (TScriptCharacterDef* pDef = m_scriptDefList; pDef; pDef = pDef->m_nextDef)
		{
			TScriptCharacter* pCharacter = pDef->Construct();
			if (!pCharacter->GetClassInfo() || !pCharacter->GetClassInfo()->m_initialized)
			{
				pCharacter->SetupClassInfo();
				pCharacter->InitClassInfo();
			}
			delete pCharacter;
		}
		s_bInitializedAllClasses = true;
	}

	for (TScriptCharacterDef* pDef = m_scriptDefList; pDef; pDef = pDef->m_nextDef)
	{
		if (StrICmp(scriptName, pDef->m_scriptName) == 0)
		{
			return pDef->Construct();
		}
	}
	return 0;
}

// GLOBAL: SHH 0x11eb3654
bool scripting::TScriptCharacter::s_transed[scripting::TScriptCharacter::MaxSequences];
// GLOBAL: SHH 0x1190169c
int scripting::TScriptCharacter::s_currentSlot = -1;
// Creates an object of every registered script class. The caller has to delete them.
void scripting::TScriptCharacterDef::ConstructAll(TArray<TScriptCharacter*>& dCharacters) // FUNCTION: SHH 0x11198aa0
{
	for (TScriptCharacterDef* pDef = m_scriptDefList; pDef; pDef = pDef->m_nextDef)
		dCharacters.Add(pDef->Construct());
}
// Lists the names of all registered script classes.
void scripting::TScriptCharacterDef::GetAllNames(TArray<const char*>& dCharacterNames) // FUNCTION: SHH 0x11198ae0
{
	for (TScriptCharacterDef* pDef = m_scriptDefList; pDef; pDef = pDef->m_nextDef)
		dCharacterNames.Add(pDef->m_scriptName);
}










// Starts without tables, sounds or bones. Each script class fills in its own.
scripting::TScriptCharacterInfo::TScriptCharacterInfo() : m_initialized(false), m_bodyTable(0), m_soundTable(0), m_reactionTable(0), m_attackTable(0), m_grappleTable(0), m_soundDir1(0), m_soundDir2(0), m_charType1(0), m_charType2(0), m_refCount(0), m_facialAnims(), m_headbone(0), m_sightbone(0), m_lshoulderbone(0), m_rshoulderbone(0) // FUNCTION: SHH 0x11198b20
{





}

// Nothing to release beyond the members. The strings are not owned.
scripting::TScriptCharacterInfo::~TScriptCharacterInfo() // FUNCTION: SHH 0x11198c80
{
}
void scripting::TScriptCharacterInfo::Cleanup() // FUNCTION: SHH 0x11198d50
{
}
















// Starts without an owner, class information or a playing sequence. All sequence slots are empty.
scripting::TScriptCharacter::TScriptCharacter(scripting::TScriptCharacterDef* scriptDef) // FUNCTION: SHH 0x11198d60
	: m_scriptData(0)
	, m_classInfo(0)
	, m_currentState(-1)
	, m_currentStateUnset(true)
	, m_owner(0)
	, m_classInfoInitialized(false)
	, m_bEditorTick(false)
	, m_defaultSequence(0)
	, m_seqData(0)
	, m_scriptDef(scriptDef)
	, m_lengthModSpeed(1.0f)
	, m_attackTable(0)
{
	for (int i = 0; i < MaxSequences; ++i)
		m_sequences[i] = 0;
	m_watchList.SetAllocLength(100);
}

// Gives up its share of the class information and deletes its states and cached sounds.
scripting::TScriptCharacter::~TScriptCharacter() // FUNCTION: SHH 0x11198f80
{
	if (m_classInfo && m_classInfo->m_refCount)
	{
		--m_classInfo->m_refCount;
		if (m_classInfo->m_refCount == 0)
		{
			m_classInfo->Cleanup();
			m_classInfo = 0;
		}
	}
	ClearAndDelete(m_states);
	Cleanup();
}

// Connects the script to its character. Sets up the class information and the collision capsules, requests the
// animations and collects the names of the groups the character belongs to.
void scripting::TScriptCharacter::Setup(ICharacter* owner) // FUNCTION: SHH 0x11199170
{


	m_owner = owner;
	SetupClassInfo();

	if (!m_classInfoInitialized)
	{
		m_classInfo->m_refCount++;
		m_classInfoInitialized = true;
	}
	InitLocals();
	InitCollision();
	InitStickyCapsules();
	PreCacheAnimations();


	m_classifications.Add(m_classInfo->m_charType1 ? m_classInfo->m_charType1 : "<Unassigned>");
	m_classifications.Add(m_classInfo->m_charType2 ? m_classInfo->m_charType2 : "<Unassigned>");

	for (int i = 0; i < m_classInfo->m_categories.Length(); i++)
		m_classifications.Add(m_classInfo->m_categories[i]);
}
// Initializes all script states. There must be at least one.
void scripting::TScriptCharacter::InitStates() // FUNCTION: SHH 0x11199340
{
	ASSERT(m_states.Length() > 0);
	for (int i = 0; i < m_states.Length(); ++i)
	{
		m_states[i]->Init();
	}

}
// Loads animations, adds the states and picks a default sequence. False if an extra animation is missing.
bool scripting::TScriptCharacter::Init() // FUNCTION: SHH 0x111993e0
{
	if (!LoadAnimations())
		return false;

	m_scriptData = m_owner->pScriptData;

	AddStates();

	InitStates();





	InitScript();







	FindDefaultSequence();

	m_currentState = m_states.Length() - 1;

	return true;
}
// Deletes the cached sounds that are not on the global heap and empties all sequence slots.
void scripting::TScriptCharacter::OnMapUnload() // FUNCTION: SHH 0x11199460
{
	for (int i = m_dCachedSounds.Length() - 1; i >= 0; i--)
	{
		GSound* pSound = m_dCachedSounds.At(i);
		if (pSound && !Mem_DataIsInGlobalHeap(pSound))
		{
			m_dCachedSounds.Remove(i);
			delete pSound;
		}
	}
	for (int seq = 0; seq < 33; seq++) m_sequences[seq] = 0;
}
void scripting::TScriptCharacter::InitInLevel() // FUNCTION: SHH 0x11199530
{
	if (Mem_DataIsInGlobalHeap(m_owner))
		LoadScriptBoundAnimations();
}

// Starts the default sequence. Before that, it would work out which blend of poses looks in which direction for
// each sequence that sets m_bGeneratePoseMap, but none does.
void scripting::TScriptCharacter::InitSequencePoseBlendViewMappers() // FUNCTION: SHH 0x11199560
{
	TArray<scripting::TSequence *> mySequences;
	GatherMySequences(mySequences);

	for (int i = 0; i < mySequences.Length(); i++)
	{
		if (mySequences[i]->m_bGeneratePoseMap && mySequences[i]->m_pPoseViewSightBoneName)
		{
			ExecuteTransition(mySequences[i], 0, 0, 0, 6, 0.0f, false, false);
			mySequences[i]->GeneratePoseMap(m_owner);
		}
	}

	ExecuteTransition(m_defaultSequence, 0, 0, 0, 6, 0.0f, false, false);
}
void scripting::TScriptCharacter::PreCacheAnimations() // FUNCTION: SHH 0x11199690
{
	TArray<scripting::TSequence *> mySequences;
	GatherMySequences(mySequences);

	TArray<TString> animNames;
	TArray<TResource<HavokAnimationAPI::THavokAnimData> > handles;
	for (int i = 0; i < mySequences.Length(); i++)
	{
		const char* animName = mySequences[i]->GetAnimName();
		scripting::TStyle::GenerateNames(animName, animNames);
	}
	for (int i = 0; i < animNames.Length(); i++)
		IStandard->base.pIF->pRes->PreCache(animNames[i], RESOURCETYPE_SKELETON_ANIM, 0);

	for (int i = 0; i < m_classInfo->m_extraAnims.Length(); i++)
	{
		IStandard->base.pIF->pRes->PreCache(m_classInfo->m_extraAnims[i], RESOURCETYPE_SKELETON_ANIM, 0);
	}






}
void scripting::TScriptCharacter::Cleanup() // FUNCTION: SHH 0x111998e0
{
	m_classifications.Reset();
	m_mySequences.Reset();
	m_remappedAnims.Reset();
	delete[] m_seqData;
	m_seqData = 0;
	ClearAndDelete(m_dCachedSounds);
}
// Loads the animations again, now including those that depend on the level's script binds.
bool scripting::TScriptCharacter::LoadScriptBoundAnimations() // FUNCTION: SHH 0x11199950
{
	return LoadAnimations();
}


// Loads the animations of all sequences of this script class and sets up their events. On the global heap,
// sequences with script binds are skipped. Also loads the extra animations of the class. If one of those is
// missing, aborts with a list of them and returns false.
bool scripting::TScriptCharacter::LoadAnimations() // FUNCTION: SHH 0x11199970
{

	TArray<const char*> noMatch;
	TArray<scripting::TSequence*> mySequences;
	GatherMySequences(mySequences);
	int numSequences = TSequenceTable::GetNumSequences();


	ASSERT(m_classInfo);
	TStyle::ClearMissingAnims();

	for (int i = 0; i < mySequences.Length(); i++)
	{
		TSequence* pSequence = mySequences[i];
		ASSERT(pSequence);

		ASSERTMSG(pSequence->GetAnimName(), TString("Sequence '%s' has not been assigned an animation", pSequence->GetName()));



		bool bScriptBound = pSequence->GetScriptBinds().Length() > 0;
		if (!bScriptBound)
		{

			TInteractiveMeshScriptBind* pBind = TScriptBindSystem::GetSingleton()->GetIMSScriptBind(pSequence->GetIdsName());
			if (pBind && pBind->m_dBindName.Length())
				bScriptBound = true;
		}

		if (!Mem_IsInLevelHeap() && bScriptBound)
			continue;


		if (pSequence->GetStyleData() && pSequence->GetStyleData()->GetMainAnimHandle().IsPtrValid())
			continue;


		pSequence->SetupStyle();
		if (pSequence->GetStyleData()->GetMainAnimHandle().IsPtrValid())
		{
			pSequence->SetAnim(pSequence->GetStyleData()->GetMainAnimHandle());
			pSequence->InitEvents();
			pSequence->InitDefaultEvents();

			pSequence->Validate();
		}
	}


	TStyle::ReportMissingAnims();

	if (m_owner != TGO::GetPlayer() || !Mem_IsInLevelHeap())
	{
		if (!m_classInfo->m_extraAnims.IsEmpty())
		{

			TArray<TResource<HavokAnimationAPI::THavokAnimData> > secondaryAnims;
			secondaryAnims.Reserve(m_classInfo->m_extraAnims.Length());
			TAnimationAPI::LoadAnimations(m_classInfo->m_animPackages, m_classInfo->m_extraAnims, NULL, secondaryAnims, noMatch, false);
			for (int i = 0; i < m_classInfo->m_extraAnims.Length(); i++)
			{
				if (secondaryAnims[i].IsPtrValid())
					m_secondaryAnims.Add(TSecondaryAnim(m_classInfo->m_extraAnims[i], secondaryAnims[i]));
			}
		}
	}
	if (!noMatch.IsEmpty())
	{
		TString warningMsg("You are missing required animations for character %s, which will fail to initialize:\n", GetScriptName());
		TString logMsg(warningMsg);
		const int maxLines = 16;
		int i;
		for (i = 0; i < noMatch.Length(); i++)
		{
			if (i < maxLines)
				warningMsg.Append(TString("%s\n", noMatch[i]));
			logMsg.Append(TString("%s\n", noMatch[i]));
		}
		if (warningMsg.Length() < logMsg.Length())
			warningMsg.Append(TString("<%d more> (full list written to message.log)", noMatch.Length() - i));
		Log(logMsg);
		Abort(warningMsg);
		return false;
	}
	if (m_owner != TGO::GetPlayer() || !Mem_IsInLevelHeap())
	{
		m_mySequences.SetLength(numSequences, TSequenceMapping());
		m_remappedAnims.SetLength(numSequences, 0);
		for (int i = 0; i < mySequences.Length(); i++)
		{
			short seqIndex = mySequences[i]->GetSeqIndex();
			m_mySequences[seqIndex] = TSequenceMapping(mySequences[i]->GetName(), mySequences[i], -1);
			m_remappedAnims.At(i) = 0;
		}
		m_seqData = new TScrSequenceInstanceData[numSequences];
	}
	return true;
}

// Picks "idle" as the default sequence, or else an idle one that is not fully committed, or else any.
void scripting::TScriptCharacter::FindDefaultSequence() // FUNCTION: SHH 0x1119a5c0
{
	m_defaultSequence = FindSequence("idle");
	if (!m_defaultSequence)
	{
		for (int i = 0, Count = GetMySequences().Length(); i < Count; ++i)
		{
			m_defaultSequence = m_mySequences[i].GetSequence();
			if (m_defaultSequence && m_defaultSequence->GetDefaultSequenceCategory().IsSet(_sqcat_idle) && !m_defaultSequence->GetDefaultSequenceCategory().IsSet(_sqcat_fullycommitted))
				break;
		}
	}

	if (!m_defaultSequence)
	{
		for (int i = 0, Count = GetMySequences().Length(); i < Count; ++i)
		{
			m_defaultSequence = m_mySequences[i].GetSequence();
			if (m_defaultSequence)
				break;
		}
	}

	ASSERTMSG(m_defaultSequence, TString("No valid default sequence could be found."));
}
int scripting::TScriptCharacter::DefineCollisionCapsule(const char* name, unsigned int zone) { // FUNCTION: SHH 0x1119a7d0
	return m_collision.Add(TCollisionDef(TIDStringLiteral(name), zone));
}

// Returns the definition of a collision capsule by name, or null.
const scripting::TCollisionDef* scripting::TScriptCharacter::FindCollisionDef(const TIDString& name) const // FUNCTION: SHH 0x1119a880
{
	for (int i = 0; i < m_collision.Length(); ++i)
		if (m_collision[i].m_name == name)
			return &m_collision.At(i);
	return 0;
}








// Adds lock-on settings to a collision capsule that is already defined: a sphere at an offset from it, and the
// shortest and longest lock time and distance. Returns the index of the new entry. The game stores these
// settings with the capsule but never reads them, and no script class defines any.
int scripting::TScriptCharacter::DefineStickyCapsule(const char* name, float radius, float offset_x, float offset_y, float offset_z, float minTimeToLock, float maxTimeToLock, float minLockDist, float maxLockDist, bool precisionOnly) // FUNCTION: SHH 0x1119a900
{
	TStickyCapsule stickyToAdd;
	if (!FindCollisionDef(TIDStringLiteral(name)))
	{




		ASSERT(FALSE);
	}
	stickyToAdd.m_name = TIDStringLiteral(name);
	stickyToAdd.radius = radius;
	stickyToAdd.offset = TVector(offset_x, offset_y, offset_z);
	stickyToAdd.minTime = minTimeToLock; stickyToAdd.maxTime = maxTimeToLock;
	stickyToAdd.minDist = minLockDist; stickyToAdd.maxDist = maxLockDist; stickyToAdd.precisionOnly = precisionOnly;
	return m_stickyCaps.Add(stickyToAdd);
}

// Returns the lock-on settings of a collision capsule, or null if it has none.
const scripting::TStickyCapsule* scripting::TScriptCharacter::FindStickyCapDef(const TIDString& name) const // FUNCTION: SHH 0x1119ab10
{
	for (int i = 0; i < m_stickyCaps.Length(); ++i)
		if (m_stickyCaps[i].m_name == name)
			return &m_stickyCaps.At(i);
	return 0;
}
// Same as FindStickyCapDef(), but the result can be changed.
scripting::TStickyCapsule* scripting::TScriptCharacter::GetStickyCapDef(const TIDString& name) // FUNCTION: SHH 0x1119ab90
{
	for (int i = 0; i < m_stickyCaps.Length(); ++i)
		if (m_stickyCaps[i].m_name == name)
			return &m_stickyCaps.At(i);
	return 0;
}
void scripting::TScriptCharacter::DefineStickyHierarchy(const char* name, unsigned int direction, int targetIndex) // FUNCTION: SHH 0x1119ac10
{

	TStickyCapsule* pCapDef = GetStickyCapDef(TIDStringLiteral(name));

	if (!pCapDef)
	{




		ASSERT(FALSE);
	}

	TStickyCapHierDef hierDef;
	hierDef.capIndex = targetIndex; hierDef.direction = direction;
	pCapDef->m_capHierarchy.Add(hierDef);
}
// Returns the index of the capsule linked in the given direction, or -1 if there is none.
int scripting::TStickyCapsule::GetNextCapsule(unsigned int direction) const // FUNCTION: SHH 0x1119acd0
{
	for (int i = 0; i < m_capHierarchy.Length(); ++i)
	{
		if (direction == m_capHierarchy[i].direction)
			return m_capHierarchy.At(i).capIndex;
	}
	return -1;
}
// Runs the script and all playing sequences. A follower in a grapple copies the timing of its driver.
void scripting::TScriptCharacter::Tick(float elapsed) // FUNCTION: SHH 0x1119ad40
{
	if (elapsed <= 0.0)
		return;





	m_scriptData = m_owner->pScriptData;

	m_owner->pState->Update();







	ScriptTimer::elapsed = elapsed;
	TTimerManager::PushTimer(__FILE__, __LINE__, "TickScript");
	TickScript(elapsed);
	TTimerManager::PopTimer(__FILE__, __LINE__);



	for (int i = 0; i < MaxSequences; ++i)
	{
		s_currentSlot = i;
		float slotElapsedRemaining = elapsed;
		TSequence* seq = 0;
		while ((seq = GetSeqPtrAtSlot(i)) != 0 && slotElapsedRemaining > 0.0 && !m_frameManagers[i].IsDoneTweeningOut())
		{


			ASSERT(m_frameManagers[i].GetFrame() <= (Float)m_frameManagers[i].GetLastFrame() && m_frameManagers[i].GetFrame() >= 0);
			TTimerManager::PushTimer(__FILE__, __LINE__, "SequenceTick");
			if (m_bEditorTick)
			{
				slotElapsedRemaining = m_owner->GetScriptEditorTick();
				seq->SequenceEditorTick(this, i, m_frameManagers[i], slotElapsedRemaining);
			}
			else
			{
				seq->Tick(this, i, m_frameManagers[i], slotElapsedRemaining);
			}





			TTimerManager::PopTimer(__FILE__, __LINE__);
			ASSERT(m_frameManagers[i].GetFrame() <= (Float)m_frameManagers[i].GetLastFrame() && m_frameManagers[i].GetFrame() >= 0);
		}
		if ((seq = GetSeqPtrAtSlot(i)) != 0)
		{
			if (i > 0 && m_frameManagers[i].IsDoneTweeningOut())
			{
				m_owner->m_pMesh->DisableSlot(i);
				m_sequences[i] = 0;
				continue;
			}


			bool tweening = m_frameManagers[i].IsTweening();
			float tweenWeight = m_frameManagers[i].GetTweenWeight();
			if (m_frameManagers[i].IsTweeningOut())
			{
				tweenWeight = MMin(tweenWeight, m_frameManagers[i].GetTweenOutWeight());

			}
			else
			{
				float miniTweenWeight = seq->GetMiniTweenWeight(m_frameManagers[i].GetFrame());
				if (miniTweenWeight >= 0.0)
				{
					tweenWeight *= miniTweenWeight;
					tweening = true;
				}
			}

			m_owner->m_pMesh->UpdateSlotAnimTime(i, seq->GetRemappedAnimationFrame(m_frameManagers[i].GetFrame()), tweening, tweenWeight, m_frameManagers[i].GetEffectiveSpeed() * elapsed);
		}
	}
	s_currentSlot = -1;

	if (m_pendingTransForGrappleReactor.m_shouldTransAfterTick)
	{
		ExecuteTransition(m_pendingTransForGrappleReactor.m_seq, m_pendingTransForGrappleReactor.m_tweenTicks, m_pendingTransForGrappleReactor.m_skipTicks, 0, 6, m_pendingTransForGrappleReactor.m_tweenAnimSpeed, false, false);
		m_pendingTransForGrappleReactor.m_shouldTransAfterTick = false;
	}

	if (m_owner->pScriptData->m_grappleManager && m_owner->pScriptData->m_grappleManager->IsFollower())
	{
		ICharacter* pDriver = m_owner->pScriptData->m_grappleManager->GetDriver();
		m_frameManagers[0].CloneExecutionState(pDriver->m_script->m_frameManagers[0]);
	}
}
















// Runs once at the end of the setup, after the states were initialized. Does nothing here; script classes
// override it.
void scripting::TScriptCharacter::InitScript() // FUNCTION: SHH 0x1119b330
{
}
// Runs on every update before the sequences, with the elapsed seconds. Does nothing here.
void scripting::TScriptCharacter::TickScript(float elapsed) // FUNCTION: SHH 0x1119b340
{
}





















// Called when an AI action starts, ticks, ends or is interrupted. Does nothing here; script classes override it
// to act out the action.
void scripting::TScriptCharacter::HandleAction(EAIActionType eAction, EAIScriptEvent eEvent, float fTimeInAction, float fElapsedFrame, TAIBrain& Brain, bool bInterrupted) // FUNCTION: SHH 0x1119b350
{
}

// Returns whether the character may start an AI action. Always true here; script classes can refuse.
bool scripting::TScriptCharacter::CheckActionPreconditions(EAIActionType eAction, TAIBrain& Brain) // FUNCTION: SHH 0x1119b360
{
	return true;
}



// Reacts to a hit in two steps. DetermineWoundDamageType() may change the details of the hit, then
// HandleWoundDamageType() acts on them. Both do nothing here and are left to the script classes.
void scripting::TScriptCharacter::HandleWound(EAICharClass attackerCharacterClass, TIDString weaponName, unsigned int hitLocation, TIDString damageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int powerLevel) // FUNCTION: SHH 0x1119b370
{
	EAICharClass newAttackerCharacterClass = attackerCharacterClass;
	TIDString newWeaponName = weaponName;
	TIDString newDamageType = damageType; // NOTE: the original copies damageType and powerLevel but passes the parameters themselves.
	int newPowerLevel = powerLevel;
	unsigned int newHitLocation = hitLocation;
	bool bHandled = false;
	DetermineWoundDamageType(bHandled, newAttackerCharacterClass, newWeaponName, newHitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
	HandleWoundDamageType(bHandled, newAttackerCharacterClass, newWeaponName, newHitLocation, damageType, boneIndex, impactPos, impactNormal, powerLevel);
}
// First step of a hit reaction: may change the details of the hit. Does nothing here.
void scripting::TScriptCharacter::DetermineWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& DamageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1119b480
{
}

// Second step of a hit reaction: acts on the hit. Does nothing here.
void scripting::TScriptCharacter::HandleWoundDamageType(bool& bHandled, EAICharClass& attackerCharacterClass, TIDString& weaponName, unsigned int& hitLocation, TIDString& DamageType, short boneIndex, const TVector& impactPos, const TVector& impactNormal, int& powerLevel) // FUNCTION: SHH 0x1119b490
{
}


// Would make a state current by its index. Does nothing here; the character classes of the game override it.
void scripting::TScriptCharacter::SetState(int nextState, bool setAnim) // FUNCTION: SHH 0x1119b4a0
{
}
// Would switch to the state with this score. Does nothing here either.
void scripting::TScriptCharacter::SwitchState(int score, bool setAnim) // FUNCTION: SHH 0x1119b4b0
{
}
// Plays a sequence by its index, or the one that overrides it for this character.
bool scripting::TScriptCharacter::ExecuteTransition(short seqIndex, int tweenTicks, int skipTicks, int slot, int defaultTweenOutLength, float tweenAnimSpeed, bool calledFromNetCode, bool allowTransToSelf) // FUNCTION: SHH 0x1119b4c0
{
	TSequence* seq = TSequenceTable::GetSequence(seqIndex); // NOTE: original dead store; the call below takes the mapped sequence instead (R36).
	return ExecuteTransition(m_mySequences.At(seqIndex).GetSequence(), tweenTicks, skipTicks, slot, defaultTweenOutLength, tweenAnimSpeed, calledFromNetCode, allowTransToSelf);
}
// Starts a sequence in a slot, blending over tweenTicks. False if it already plays and may not restart.
bool scripting::TScriptCharacter::ExecuteTransition(scripting::TSequence* seq, int tweenTicks, int skipTicks, int slot, int defaultTweenOutLength, float tweenAnimSpeed, bool calledFromNetCode, bool allowTransToSelf) // FUNCTION: SHH 0x1119b530
{
	if (!allowTransToSelf && m_sequences[slot] == seq)
	{

		return false;
	}
	TCamComAnimatedCamera::AnimatedCamera_ExecuteTransition(slot, GetOwner());










	if (m_sequences[slot])
	{
		m_sequences[slot]->OnEvent(this, TAnimEventCondition::Exit);

		m_owner->InformLeavingSequence(m_sequences[slot], slot);
	}





	ASSERT(seq);



	if (slot == 0)
		m_owner->pState->SetCurrentSequence(seq);
	m_sequences[slot] = seq;
	m_owner->InformEnteringSequence(seq, tweenTicks, skipTicks, slot);

	ASSERTMSG(skipTicks >= 0, TString("%s: Skip ticks value (%d) is not supposed to be negative.  Use tick 0 for the first frame of the sequence.", seq->GetName(), skipTicks));
	ASSERTMSG(skipTicks <= seq->GetSequenceTicks(), TString("%s: Skip ticks value (%d) is beyond the end of the sequence.", seq->GetName(), skipTicks));









	seq->Trans(m_frameManagers[slot], tweenTicks, skipTicks, defaultTweenOutLength, tweenAnimSpeed);
	MarkTransed(slot);
	seq->SetSlot(slot);
	m_owner->m_pMesh->SetFadeSpeedMod(tweenAnimSpeed);

	float firstFrame = seq->GetRemappedAnimationFrame((float)skipTicks);

	seq->PrepareMesh(m_owner->m_pMesh, slot, (float)tweenTicks, firstFrame, (float)seq->GetMinAnimFrame(), (float)seq->GetMaxAnimFrame(), m_scriptData->pState->IsLooping(seq), GetRemappedSequence(seq->GetSeqIndex()));



	seq->OnEvent(this, TAnimEventCondition::Enter);
	m_owner->pState->SeqCollision_ClearDisable();
	seq->RunFrameEvent(skipTicks, this, slot);

	return true;
}
// Makes this character play one sequence whenever another one is asked for.
void scripting::TScriptCharacter::OverrideSequence(short original, short override) // FUNCTION: SHH 0x1119b990
{
	m_mySequences.At(original).SetSequence(m_mySequences.At(override).GetSequence());
	m_mySequences.At(override).SetBaseIndex(original);
}
// Same as above, and also stores the index of the new sequence in overrideVar.
void scripting::TScriptCharacter::OverrideSequence(short original, short override, short& overrideVar) // FUNCTION: SHH 0x1119ba00
{
	OverrideSequence(original, override);
	overrideVar = override;
}

// Lets the character play the original sequence again after OverrideSequence().
void scripting::TScriptCharacter::RestoreOverriddenSequence(short seqIndex) // FUNCTION: SHH 0x1119ba30
{
	m_mySequences[seqIndex].SetSequence(TSequenceTable::GetSequence(seqIndex));
	m_mySequences[seqIndex].SetBaseIndex(-1);
}
// Gives a sequence other animations, for this character only. Warns if the new one is shorter.
void scripting::TScriptCharacter::RemapSequence(short seqIndex, const char* names) // FUNCTION: SHH 0x1119ba90
{
	TStyle* s = new TStyle;






	TSequence* pSeq = TSequenceTable::GetSequence(seqIndex);
	ASSERT(pSeq);

	TStyle* pSeqIndexStyle = pSeq->GetStyleData();
	ASSERT(pSeqIndexStyle);
	if (!pSeqIndexStyle)
		return;
	s->SetType(pSeqIndexStyle->m_type);
	s->LoadAnimations(names);
	s->InitializeStyle();
	if (TAnimationAPI::Anim_GetLength(s->GetAnimRef(0)) < TAnimationAPI::Anim_GetLength(TSequenceTable::GetSequence(seqIndex)->GetStyleData()->GetAnimRef(0)))
		Warning(WARNING_Scripting, TString("Remapped animation (%s) has a length shorter than original animation (%s) for sequence '%s'!  This is will cause glitchy looking animations and other asserts down the road!", names, TSequenceTable::GetSequence(seqIndex)->GetAnimName(), TSequenceTable::GetSequence(seqIndex)->GetName()));




	m_remappedAnims.At(seqIndex) = s;
}
// Undoes RemapSequence(): the sequence plays its own animations again. The replacements stay locked.
void scripting::TScriptCharacter::RestoreRemappedSequence(short seqIndex) // FUNCTION: SHH 0x1119bd40
{
	if (m_remappedAnims[seqIndex])
	{
		m_remappedAnims[seqIndex]->Reset(true);
		delete m_remappedAnims.At(seqIndex);
		m_remappedAnims.At(seqIndex) = 0;
	}

}
// Returns the sequence's index in the table of all sequences.
short scripting::TScriptCharacter::GetSeqIndex(scripting::TSequence* seqPtr) const // FUNCTION: SHH 0x1119be00
{
	return seqPtr->GetSeqIndex();
}











// Returns the index of the sequence that this character plays instead of the given one. Returns -1 if it is not
// overridden or not loaded.
short scripting::TScriptCharacter::GetOverriddenSeqIndex(scripting::TSequence* seqPtr) const // FUNCTION: SHH 0x1119be30
{

	if (!seqPtr)
		return -1;

	TSequence* mySeq = m_mySequences.At(seqPtr->GetSeqIndex()).GetSequence();

	if (mySeq == seqPtr || !mySeq)
		return -1;




	ASSERTMSG(mySeq, TString("Character %s Script %s: Sequence override for %s has not been loaded, possibly a script bind issue. Tell a scripter.", m_owner->m_instanceName.ToCharPtr(), GetScriptName(), seqPtr->GetName()));

















	return mySeq->GetSeqIndex();
}
short scripting::TScriptCharacter::GetDefaultSeqIndex(scripting::TSequence* seqPtr) const // FUNCTION: SHH 0x1119bfa0
{



	TScopeTimer scopeTimer(__FILE__, __LINE__, "GetDefaultSeqIndex");



	if (!seqPtr)
		return -1;

	return m_mySequences.At(seqPtr->GetSeqIndex()).GetBaseIndex();

















}

// Adds a state, which the script then owns, and sorts the states by score, highest first.
void scripting::TScriptCharacter::AddState(scripting::TScriptState* state) // FUNCTION: SHH 0x1119c080
{
	if (m_currentState == -1)
	{
		m_currentState = 0;
		m_currentStateUnset = true;
	}
	m_states.Add(state);
	SortStates();
}










namespace scripting { namespace {
struct TScoreSort
{
	bool operator()(TScriptState*& p1, TScriptState*& p2) { return p1->GetScore() > p2->GetScore(); }
}; } }
void scripting::TScriptCharacter::SortStates() { // FUNCTION: SHH 0x1119c0d0
	std::sort(m_states.Begin(), m_states.End(), TScoreSort());
}

// Collects the sequences of this script class and its base classes, without the excluded ones.
void scripting::TScriptCharacter::GatherMySequences(TArray<scripting::TSequence *>& sequences) // FUNCTION: SHH 0x1119c170
{
	int numSequences = TSequenceTable::GetNumSequences();
	TSequence** seqTable = TSequenceTable::GetSequences();
	for (int i = 0; i < numSequences; ++i)
	{
		if (!seqTable[i]->IsExcluded())
		{
			const TTypeInfoPrim& ownerType = seqTable[i]->GetOwnerType();
			if (IsTypeOf(ownerType))
				sequences.Add(seqTable[i]);
		}
	}
}
// Returns the index of one of this character's sequences by name, or -1.
int scripting::TScriptCharacter::FindSequenceIndex(const char* seqName) const // FUNCTION: SHH 0x1119c210
{
	TSequence* pSeq = FindSequence(seqName);
	if (pSeq)
		return pSeq->GetSeqIndex();
	return -1;
}
scripting::TSequence* scripting::TScriptCharacter::FindSequence(const char* seqName) const // FUNCTION: SHH 0x1119c250
{
	return FindSequence(TIDStringLiteral(seqName));
}
scripting::TSequence* scripting::TScriptCharacter::FindSequence(const TIDString& seqName) const // FUNCTION: SHH 0x1119c2c0
{
	for (int i = 0; i < m_mySequences.Length(); ++i)
	{
		if (m_mySequences[i].IsValid() && m_mySequences[i].GetName() == seqName)
			return m_mySequences[i].GetSequence();
	}
	return 0;
}
// Finds an animation by file name among the sequences and extra animations. Null if there is none.
TResource<HavokAnimationAPI::THavokAnimData> scripting::TScriptCharacter::FindAnimationByName(const char* name) const // FUNCTION: SHH 0x1119c440
{

	for (int i = 0; i < m_mySequences.Length(); i++)
		if (m_mySequences[i].IsValid() && StrICmp(m_mySequences[i].GetSequence()->GetAnimName(), name) == 0)
			return m_mySequences[i].GetSequence()->GetAnim();

	for (int i = 0; i < m_secondaryAnims.Length(); i++)
		if (StrICmp(m_secondaryAnims[i].m_name, name) == 0)
			return m_secondaryAnims[i].m_anim;

	return TResource<HavokAnimationAPI::THavokAnimData>();
}
// Chooses by name which version of a state the character's AI uses.
void scripting::TScriptCharacter::NameAIState(EAIState eState, TIDString name) // FUNCTION: SHH 0x1119c5a0
{



	ASSERT(m_owner && m_owner->GetAI());
	m_owner->GetAI()->NameState(eState, name);
}





// FUNCTION: SHH 0x1119f210 ?SetLength@?$TArray@PAUTStyle@scripting@@@@QAEXHABQAUTStyle@scripting@@@Z

// FUNCTION: SHH 0x1119f310 ??0?$TArray@PAUTScriptState@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119f390 ??1?$TArray@PAUTScriptState@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119f480 ?OnHeapSwitch@?$TArray@PAUTScriptState@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119f4c0 ?OnHeapReset@?$TArray@PAUTScriptState@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119f580 ?Add@?$TArray@PAUTScriptState@scripting@@@@QAEHABQAUTScriptState@scripting@@@Z

// FUNCTION: SHH 0x1119f6e0 ??0?$TArray@UTCollisionDef@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119f760 ??1?$TArray@UTCollisionDef@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119f860 ?OnHeapSwitch@?$TArray@UTCollisionDef@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119f8a0 ?OnHeapReset@?$TArray@UTCollisionDef@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119f970 ?Add@?$TArray@UTCollisionDef@scripting@@@@QAEHABUTCollisionDef@scripting@@@Z

// FUNCTION: SHH 0x1119fb30 ??0?$TArray@UTStickyCapsule@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119fbb0 ??1?$TArray@UTStickyCapsule@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119fcb0 ?OnHeapSwitch@?$TArray@UTStickyCapsule@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119fcf0 ?OnHeapReset@?$TArray@UTStickyCapsule@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119fdc0 ?Add@?$TArray@UTStickyCapsule@scripting@@@@QAEHABUTStickyCapsule@scripting@@@Z

// FUNCTION: SHH 0x111a0520 ??$ClearAndDelete@U?$TArray@PAUTScriptState@scripting@@@@@@YAXAAU?$TArray@PAUTScriptState@scripting@@@@@Z

// FUNCTION: SHH 0x111a05e0 ??0?$TArray@PAUTSequence@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x111a0660 ??1?$TArray@PAUTSequence@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x111a0750 ?OnHeapSwitch@?$TArray@PAUTSequence@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x111a0790 ?OnHeapReset@?$TArray@PAUTSequence@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x111a0850 ?Add@?$TArray@PAUTSequence@scripting@@@@QAEHABQAUTSequence@scripting@@@Z

// FUNCTION: SHH 0x111a0f00 ??0?$TArray@UTStickyCapHierDef@scripting@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x111a0fd0 ?At@?$TArray@UTStickyCapHierDef@scripting@@@@QBEABUTStickyCapHierDef@scripting@@H@Z

// FUNCTION: SHH 0x111a10c0 ?Expand@?$TArray@UTStickyCapHierDef@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111a1160 ?MoveToNewBuffer@?$TArray@UTStickyCapHierDef@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x111a1240 ?Erase@?$TArray@UTSequenceMapping@scripting@@@@QAEXPAUTSequenceMapping@scripting@@0@Z

// FUNCTION: SHH 0x111a1340 ?Expand@?$TArray@UTSequenceMapping@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111a13e0 ??$Destroy@PAUTSequenceMapping@scripting@@@opt@@YAXPAUTSequenceMapping@scripting@@0@Z

// FUNCTION: SHH 0x111a1440 ?Erase@?$TArray@PAUTStyle@scripting@@@@QAEXPAPAUTStyle@scripting@@0@Z

// FUNCTION: SHH 0x111a1520 ?Expand@?$TArray@PAUTStyle@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111a15c0 ?Clear@?$TArray@PAUTScriptState@scripting@@@@QAEXXZ

// FUNCTION: SHH 0x111a1640 ?At@?$TArray@PAUTScriptState@scripting@@@@QAEAAPAUTScriptState@scripting@@H@Z

// FUNCTION: SHH 0x111a1730 ?Expand@?$TArray@PAUTScriptState@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111a17d0 ?MoveToNewBuffer@?$TArray@PAUTScriptState@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x111a1880 ?Expand@?$TArray@UTCollisionDef@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111a1920 ?MoveToNewBuffer@?$TArray@UTCollisionDef@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x111a1a10 ??$Destroy@PAUTCollisionDef@scripting@@@opt@@YAXPAUTCollisionDef@scripting@@0@Z

// FUNCTION: SHH 0x111a1a70 ?At@?$TArray@UTStickyCapsule@scripting@@@@QAEAAUTStickyCapsule@scripting@@H@Z

// FUNCTION: SHH 0x111a1b60 ?At@?$TArray@UTStickyCapsule@scripting@@@@QBEABUTStickyCapsule@scripting@@H@Z

// FUNCTION: SHH 0x111a1c50 ?Expand@?$TArray@UTStickyCapsule@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111a1cf0 ?MoveToNewBuffer@?$TArray@UTStickyCapsule@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x111a1d70 ??$Destroy@PAUTStickyCapsule@scripting@@@opt@@YAXPAUTStickyCapsule@scripting@@0@Z

// FUNCTION: SHH 0x111a2090 ?SetLength@?$TArray@PAUTAttackTable@@@@QAEXHABQAUTAttackTable@@@Z

// FUNCTION: SHH 0x111a2190 ?Clear@?$TArray@PAUGSound@@@@QAEXXZ

// FUNCTION: SHH 0x111a2210 ?At@?$TArray@PAUTSequence@scripting@@@@QAEAAPAUTSequence@scripting@@H@Z

// FUNCTION: SHH 0x111a2300 ?Expand@?$TArray@PAUTSequence@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111a23a0 ?MoveToNewBuffer@?$TArray@PAUTSequence@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x111a24e0 ?SetAllocLength@?$TArray@UTStickyCapHierDef@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111a2710 ?Allocate@?$TArray@UTStickyCapHierDef@scripting@@@@CAPAUTStickyCapHierDef@scripting@@H@Z

// FUNCTION: SHH 0x111a2760 ?SetAllocLength@?$TArray@UTSequenceMapping@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111a2940 ?SetAllocLength@?$TArray@PAUTStyle@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111a2af0 ?SetAllocLength@?$TArray@PAUTScriptState@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111a2ca0 ?Allocate@?$TArray@PAUTScriptState@scripting@@@@CAPAPAUTScriptState@scripting@@H@Z

// FUNCTION: SHH 0x111a2cf0 ?SetAllocLength@?$TArray@UTCollisionDef@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111a2ed0 ?Allocate@?$TArray@UTCollisionDef@scripting@@@@CAPAUTCollisionDef@scripting@@H@Z

// FUNCTION: SHH 0x111a3090 ?Allocate@?$TArray@UTStickyCapsule@scripting@@@@CAPAUTStickyCapsule@scripting@@H@Z

// FUNCTION: SHH 0x111a3420 ?SetAllocLength@?$TArray@PAUTSequence@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111a35d0 ?Allocate@?$TArray@PAUTSequence@scripting@@@@CAPAPAUTSequence@scripting@@H@Z

// FUNCTION: SHH 0x111a37f0 ?Erase@?$TArray@UTStickyCapHierDef@scripting@@@@QAEXPAUTStickyCapHierDef@scripting@@0@Z

// FUNCTION: SHH 0x111a38f0 ??$Add@PBUTStickyCapHierDef@scripting@@@?$TArray@UTStickyCapHierDef@scripting@@@@QAEXPBUTStickyCapHierDef@scripting@@0@Z

// FUNCTION: SHH 0x111a3930 ?Allocate@?$TArray@UTSequenceMapping@scripting@@@@CAPAUTSequenceMapping@scripting@@H@Z

// FUNCTION: SHH 0x111a3a40 ?Allocate@?$TArray@PAUTStyle@scripting@@@@CAPAPAUTStyle@scripting@@H@Z

// FUNCTION: SHH 0x111a3a90 ?Erase@?$TArray@PAUTScriptState@scripting@@@@QAEXPAPAUTScriptState@scripting@@0@Z

// FUNCTION: SHH 0x111a3b70 ?Erase@?$TArray@UTCollisionDef@scripting@@@@QAEXPAUTCollisionDef@scripting@@0@Z

// FUNCTION: SHH 0x111a3d20 ?Erase@?$TArray@UTStickyCapsule@scripting@@@@QAEXPAUTStickyCapsule@scripting@@0@Z

// FUNCTION: SHH 0x111a3f10 ?Erase@?$TArray@PAUTSequence@scripting@@@@QAEXPAPAUTSequence@scripting@@0@Z

// FUNCTION: SHH 0x111a4b60 ?Reset@?$TArray@UTStickyCapHierDef@scripting@@@@QAEXXZ

// FUNCTION: SHH 0x111a0b30 ??_E?$TArray@UTScrWatch@@@@UAEPAXI@Z

// FUNCTION: SHH 0x111a0b70 ??_G?$TArray@UTStickyCapHierDef@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a0bb0 ??_G?$TArray@UTSequenceMapping@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a0bf0 ??_G?$TArray@PAUTStyle@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a0c30 ??_E?$TArray@PAUTScriptState@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a0c70 ??_G?$TArray@UTCollisionDef@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a0cb0 ??_G?$TArray@UTStickyCapsule@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a0e60 ??_G?$TArray@PAUTSequence@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a09b0 ??$ClearAndDelete@U?$TArray@PAUGSound@@@@@@YAXAAU?$TArray@PAUGSound@@@@@Z

// FUNCTION: SHH 0x111a2450 ?Add@?$TArray@UTStickyCapHierDef@scripting@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x111a4860 ??4?$TArray@UTStickyCapHierDef@scripting@@@@QAEAAU0@ABU0@@Z


// FUNCTION: SHH 0x1119e100 ??0?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119e180 ??1?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119e290 ?OnHeapSwitch@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119e2d0 ?OnHeapReset@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x111a0030 ??0?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x111a00b0 ??1?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x111a01c0 ?OnHeapSwitch@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x111a0200 ?OnHeapReset@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x111a02e0 ?Add@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@QAEHABUTSecondaryAnim@TScriptCharacter@scripting@@@Z

// FUNCTION: SHH 0x111a1f10 ?Expand@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111a1fb0 ?MoveToNewBuffer@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x111a31a0 ?SetAllocLength@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111a3e10 ?Erase@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@QAEXPAUTSecondaryAnim@TScriptCharacter@scripting@@0@Z


// FUNCTION: SHH 0x111a0af0 ??_E?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a0e20 ??_E?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1119dbc0 ??0?$TArray@UTAnimRef@TStyle@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119dc40 ??1?$TArray@UTAnimRef@TStyle@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119dd50 ?OnHeapSwitch@?$TArray@UTAnimRef@TStyle@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119dd90 ?OnHeapReset@?$TArray@UTAnimRef@TStyle@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119de70 ??0?$TArray@UTStyle@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119def0 ??1?$TArray@UTStyle@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119dff0 ?OnHeapSwitch@?$TArray@UTStyle@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119e030 ?OnHeapReset@?$TArray@UTStyle@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x111a0ea0 ??$Destroy@PAUTStyle@scripting@@@opt@@YAXPAUTStyle@scripting@@0@Z

// FUNCTION: SHH 0x111a2f20 ?SetAllocLength@?$TArray@UTStickyCapsule@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111a0a70 ??_G?$TArray@UTAnimRef@TStyle@scripting@@@@UAEPAXI@Z
// FUNCTION: SHH 0x111a0ab0 ??_E?$TArray@UTStyle@scripting@@@@UAEPAXI@Z

// FUNCTION: SHH 0x111a1e20 ?At@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@QBEABUTSecondaryAnim@TScriptCharacter@scripting@@H@Z

// FUNCTION: SHH 0x111a33d0 ?Allocate@?$TArray@UTSecondaryAnim@TScriptCharacter@scripting@@@@CAPAUTSecondaryAnim@TScriptCharacter@scripting@@H@Z // Its original caller must emit the private TSecondaryAnim return type.

// FUNCTION: SHH 0x1119d740 ??_GTScriptCharacter@scripting@@UAEPAXI@Z











// Lists the names of the script class and of the classes it is based on. This is the root, so it adds only
// "base".
inline void scripting::TScriptCharacter::GetHierarchyNames(TArray<const char*>& names) // FUNCTION: SHH 0x1119d6a0
{
	names.Add("base");
}

// FUNCTION: SHH 0x1119d780 ??1TSequenceMapping@scripting@@QAE@XZ
// FUNCTION: SHH 0x1119d7a0 ??1TCollisionDef@scripting@@QAE@XZ

// FUNCTION: SHH 0x1119d7c0 ??1TStickyCapsule@scripting@@QAE@XZ
// FUNCTION: SHH 0x111a0cf0 ??0TStickyCapsule@scripting@@QAE@ABU01@@Z
// FUNCTION: SHH 0x111a30e0 ??$UninitializedCopy@PAUTStickyCapsule@scripting@@PAU12@@opt@@YAXPAUTStickyCapsule@scripting@@00@Z
// FUNCTION: SHH 0x111a3980 ??$Move@PAUTSequenceMapping@scripting@@PAU12@@opt@@YAXPAUTSequenceMapping@scripting@@00@Z
// FUNCTION: SHH 0x111a3c60 ??$Move@PAUTCollisionDef@scripting@@PAU12@@opt@@YAXPAUTCollisionDef@scripting@@00@Z
// FUNCTION: SHH 0x111a4790 ??4TStickyCapsule@scripting@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x111a4940 ??$MoveOpt@PAUTStickyCapsule@scripting@@PAU12@@detail@opt@@YAXPAUTStickyCapsule@scripting@@00U?$IsPODTag@$0A@@01@@Z















// FUNCTION: SHH 0x111a3620 (no PDB evidence: ??$_Sort@PAPAUTScriptState@scripting@@HUTScoreSort@?A0x9d2ab680@2@@std@@YAXPAPAUTScriptState@scripting@@0HUTScoreSort@?A0x9d2ab680@2@@Z)
// FUNCTION: SHH 0x111a3ff0 (no PDB evidence: ??$_Unguarded_partition@PAPAUTScriptState@scripting@@UTScoreSort@?A0x9d2ab680@2@@std@@YA?AU?$pair@PAPAUTScriptState@scripting@@PAPAU12@@0@PAPAUTScriptState@scripting@@0UTScoreSort@?A0x9d2ab680@3@@Z)
// FUNCTION: SHH 0x111a44f0 (no PDB evidence: ??$make_heap@PAPAUTScriptState@scripting@@UTScoreSort@?A0x9d2ab680@2@@std@@YAXPAPAUTScriptState@scripting@@0UTScoreSort@?A0x9d2ab680@2@@Z)
// FUNCTION: SHH 0x111a4580 (no PDB evidence: ??$_Insertion_sort@PAPAUTScriptState@scripting@@UTScoreSort@?A0x9d2ab680@2@@std@@YAXPAPAUTScriptState@scripting@@0UTScoreSort@?A0x9d2ab680@2@@Z)
// FUNCTION: SHH 0x111a4a30 (no PDB evidence: ??$_Median@PAPAUTScriptState@scripting@@UTScoreSort@?A0x9d2ab680@2@@std@@YAXPAPAUTScriptState@scripting@@00UTScoreSort@?A0x9d2ab680@2@@Z)
// FUNCTION: SHH 0x111a4c30 (no PDB evidence: ??$_Med3@PAPAUTScriptState@scripting@@UTScoreSort@?A0x9d2ab680@2@@std@@YAXPAPAUTScriptState@scripting@@00UTScoreSort@?A0x9d2ab680@2@@Z)
// FUNCTION: SHH 0x111a4d40 (no PDB evidence: ??$_Adjust_heap@PAPAUTScriptState@scripting@@HPAU12@UTScoreSort@?A0x9d2ab680@2@@std@@YAXPAPAUTScriptState@scripting@@HHPAU12@UTScoreSort@?A0x9d2ab680@2@@Z)
// FUNCTION: SHH 0x111a4e40 (no PDB evidence: ??$pop_heap@PAPAUTScriptState@scripting@@UTScoreSort@?A0x9d2ab680@2@@std@@YAXPAPAUTScriptState@scripting@@0UTScoreSort@?A0x9d2ab680@2@@Z)
// FUNCTION: SHH 0x111a4ec0 (no PDB evidence: ??$_Push_heap@PAPAUTScriptState@scripting@@HPAU12@UTScoreSort@?A0x9d2ab680@2@@std@@YAXPAPAUTScriptState@scripting@@HHPAU12@UTScoreSort@?A0x9d2ab680@2@@Z)
// FUNCTION: SHH 0x111a4f70 (no PDB evidence: ??$_Rotate@PAPAUTScriptState@scripting@@HPAU12@@std@@YAXPAPAUTScriptState@scripting@@00PAH0@Z)

// FUNCTION: SHH 0x111a0440 ??0?$TArray@PAUTAttackTable@@@@QAE@H@Z

// FUNCTION: SHH 0x1119e3b0 ??0?$TArray@UTScrWatch@@@@QAE@XZ

// FUNCTION: SHH 0x1119e430 ??1?$TArray@UTScrWatch@@@@UAE@XZ

// FUNCTION: SHH 0x1119e540 ?OnHeapSwitch@?$TArray@UTScrWatch@@@@UAEXXZ

// FUNCTION: SHH 0x1119e580 ?OnHeapReset@?$TArray@UTScrWatch@@@@UAEXXZ

// FUNCTION: SHH 0x1119e660 ??0?$TArray@UTStickyCapHierDef@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119e6e0 ??1?$TArray@UTStickyCapHierDef@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119e7f0 ?OnHeapSwitch@?$TArray@UTStickyCapHierDef@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119e830 ?OnHeapReset@?$TArray@UTStickyCapHierDef@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119e910 ?Add@?$TArray@UTStickyCapHierDef@scripting@@@@QAEHABUTStickyCapHierDef@scripting@@@Z

// FUNCTION: SHH 0x1119ea70 ??0?$TArray@UTSequenceMapping@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119eaf0 ??1?$TArray@UTSequenceMapping@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119ebf0 ?Reset@?$TArray@UTSequenceMapping@scripting@@@@QAEXXZ

// FUNCTION: SHH 0x1119ecb0 ?OnHeapSwitch@?$TArray@UTSequenceMapping@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119ecf0 ?OnHeapReset@?$TArray@UTSequenceMapping@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119edc0 ?SetLength@?$TArray@UTSequenceMapping@scripting@@@@QAEXHABUTSequenceMapping@scripting@@@Z

// FUNCTION: SHH 0x1119eef0 ??0?$TArray@PAUTStyle@scripting@@@@QAE@XZ

// FUNCTION: SHH 0x1119ef70 ??1?$TArray@PAUTStyle@scripting@@@@UAE@XZ

// FUNCTION: SHH 0x1119f060 ?Reset@?$TArray@PAUTStyle@scripting@@@@QAEXXZ

// FUNCTION: SHH 0x1119f110 ?OnHeapSwitch@?$TArray@PAUTStyle@scripting@@@@UAEXXZ

// FUNCTION: SHH 0x1119f150 ?OnHeapReset@?$TArray@PAUTStyle@scripting@@@@UAEXXZ

