// include: c:\slayer\PC
#include "GameCharState.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdTimer.h"
#include "ScriptCharacter.h"
#include "Slayer\standard\StdBitField.h"
struct TIDString;
struct TProfiler;
// GLOBAL: SHH 0x11a9d1c3
bool g_bSTREAM;
#include "CharScriptImplement.h"
#include "ICharacter.h"
#include "StdSimple.h"
#include "TargetFinder.h"
#include "StdAssert.h"



// Does nothing; the timer manager is ignored.
void TCharState::SetTimerManager(TTimerManagerContext* pManager) // FUNCTION: SHH 0x10585670
{
}






// Deletes the profiler entries of the character's scripts.
TCharState::~TCharState() // FUNCTION: SHH 0x10585680
{
	ClearAndDelete(dProfileScript);
}



// Returns the first frame of the animation that plays in a slot.
int TCharState::Anim_GetFirstFrame(int slot) const // FUNCTION: SHH 0x105857c0
{
	return m_script->GetAnimFirstFrame(slot);
}
// Returns the last frame of the animation that plays in a slot.
int TCharState::Anim_GetLastFrame(int slot) const // FUNCTION: SHH 0x10585810
{
	return m_script->GetAnimLastFrame(slot);
}
// Runs a script of the character by name; pData is passed on to the script.
void TCharState::ExecuteScript(const TIDString& ScriptName, void* pData) // FUNCTION: SHH 0x10585870
{
	m_script->Script_ExecuteScript(ScriptName, pData);
}

// Gets the current time within the animation in slot 0.
void TCharState::GetAnimTime(float& time) const // FUNCTION: SHH 0x105858a0
{
	time = m_script->GetAnimTime(0);
}
// Gets the current time within the sequence in slot 0.
void TCharState::GetSequenceTime(float& time) const // FUNCTION: SHH 0x10585900
{

	time = m_script->GetSequenceTime(0);
}
// Gets the length of the sequence in slot 0.
void TCharState::GetSequenceLength(float& time) const // FUNCTION: SHH 0x10585940
{

	time = m_script->GetSequenceLength(0);
}










// Gives access to the stream mode flag. While it is set, many script functions return without doing anything.
bool& ScriptFunc_GetStreamMode() // FUNCTION: SHH 0x10585980
{
	return g_bSTREAM;
}
// Turns stream mode on or off.
void ScriptFunc_SetStreamMode(bool bTrue) // FUNCTION: SHH 0x10585990
{
	g_bSTREAM = bTrue;
}







// Starts in run mode 1 without a current sequence, and with no forced blend time, skip or velocity.
TCharState::TCharState(scripting::TScriptCharacter* charScript, TGMAnimMesh* pMesh, TCharScriptData* pScriptData, const TFileName& filename) // FUNCTION: SHH 0x105859a0
	: profileSequence("<Sequence>"), profileAnim("<Anims>"), profileInterp("<Interpolate>"), m_idxCinematic(-1)
{
	m_script = charScript;
	pLocals = charScript;
	pInterpreter = charScript;
	m_pMesh = pMesh;
	m_iSeqTick = 0;
	m_iForceSkipTime = -1;
	m_iForceTweenTime = -1;
	m_iForceTweenAnimSpeed = -1.0f;
	pCurrentSequence = 0;
	pTransitioningTo = 0;
	pOldSequence = 0;
	m_pScriptData = pScriptData;
	m_runMode = 1;
	m_previewModeAnim.speed = 1.0f;
	m_previewModeAnim.loop = true;
	m_previewModeAnim.dstTick = 0;
	m_previewModeAnim.tweenTicks = 0.0f;
	m_previewModeAnim.tweenWeight = 0.5f;
	m_isForcedVelocity = false;
	m_bBuddyMode = false;
	m_bClearBuddyTransListHACK = false;
}

// Not implemented; always returns 0.
int TCharState::CacheSound(const TString& name) // FUNCTION: SHH 0x10585c90
{

	return 0;
}
// Not implemented: only writes a log message and returns -1.
unsigned int TCharState::PlaySound(int handle, float volume, const TVector* pSoundLocation, int loopCount, float range, int rampUpTicks, float pitch, float eventSoundRadius, unsigned int slot) // FUNCTION: SHH 0x10585ca0
{
	Log("TCharState_Game::PlaySound not implemented \n");



































	return -1;
}

// Not implemented, like PlaySound: writes the same log message and returns -1.
unsigned int TCharState::PlaySoundUnattenuated(int handle, float volume, const TVector* pSoundLocation, int loopCount, float eventSoundRadius, unsigned int slot) // FUNCTION: SHH 0x10585d20
{
	Log("TCharState_Game::PlaySound not implemented \n");





























	return -1;
}









// Does nothing, so the run mode never changes from its initial value.
void TCharState::SetRunMode(unsigned int runMode) // FUNCTION: SHH 0x10585da0
{
















































}
// Remembers the current run mode and asks for a new one. The mode stays the same, as SetRunMode is empty.
void TCharState::PushRunMode(unsigned int runMode) // FUNCTION: SHH 0x10585db0
{
	if (runMode != m_runMode)
	{
		m_oldRunMode = m_runMode;
		SetRunMode(runMode);
	}

}
// Asks for the run mode saved by PushRunMode. Has no effect, as SetRunMode is empty.
void TCharState::PopRunMode() // FUNCTION: SHH 0x10585df0
{
	SetRunMode(m_oldRunMode);
}
// Puts the character at m_InitialMatrix, which nothing sets, and resets a preview clock that nothing reads.
void TCharState::UpdatePreviewAnimState() // FUNCTION: SHH 0x10585e10
{
	m_pScriptData->pCharacter->Mtx_SetWorld(m_InitialMatrix, true);
	m_previewModeTime = 0;






}
// Stores the preview animation, which nothing reads. Never restarts the preview: the run mode is never 2.
void TCharState::SetPreviewModeAnim(short anim) // FUNCTION: SHH 0x10585e60
{
	m_previewModeAnim.anim = anim;
	if (m_runMode == 2)
		UpdatePreviewAnimState();
}

// Carries out the first accepted AI transition, unless the character deals with that one itself.
void TCharState::SearchTransOptions() // FUNCTION: SHH 0x10585e90
{
	TArray<TAITrans>& dTrans = (m_bBuddyMode && m_pScriptData->pCharacter->IsAIControlled()) ? m_dBufferedBuddyAI : m_dBufferedAI;
	for (int i = 0; i < dTrans.Length(); ++i)
	{
		TAITrans& trans = dTrans.At(i);
		if (trans.pass)
		{
			if (!m_pScriptData->pCharacter->SpecialHandleTrans(trans))
				ExecuteTrans(trans);
			break;
		}
	}
}

// Targets and homes in on the enemy given in an AI transition, then blends to the transition's sequence.
void TCharState::ExecuteTrans(TAITrans& trans) // FUNCTION: SHH 0x10585f70
{
	ASSERTMSG(trans.homing.idTarget != m_pScriptData->pCharacter->GetID(), TString("Targeting Self - Tell Michel. trans.homing.idTarget=%i", trans.homing.idTarget));
	m_pScriptData->m_pTargetFinder->SetTarget(trans.homing.idTarget);
	m_pScriptData->m_pTargetHomer->LockOnTarget(trans.homing);
	m_script->ExecuteTransition(trans.pSequence, trans.tween, trans.skip, 0, 6, trans.tweenAnimSpeed, false, false);
	m_pScriptData->pCharacter->m_openLevel = trans.openLevel;
}













// Accepts one of the queued AI transitions and rejects all others. SearchTransOptions carries out the accepted
// one.
void TCharState::AcceptTrans(int index) // FUNCTION: SHH 0x10586100
{
	TArray<TAITrans>& dTrans = m_bBuddyMode ? m_dBufferedBuddyAI : m_dBufferedAI;

	for (int i = 0; i < dTrans.Length(); ++i)
		dTrans.At(i).pass = false;

	dTrans.At(index).pass = true;
}
// Clears the list of homing bones.
void TCharState::Update() // FUNCTION: SHH 0x10586190
{
	m_homingBones.Clear();
}
// Clears the queued AI transitions; those for buddies are cleared only on every second call.
void TCharState::ClearBufferedTrans() // FUNCTION: SHH 0x105861b0
{
	m_dBufferedAI.Clear();

	if (m_bClearBuddyTransListHACK)
	{
		m_dBufferedBuddyAI.Clear();
		m_bClearBuddyTransListHACK = false;
	}
	else
	{
		m_bClearBuddyTransListHACK = true;
	}
}
// Clears the queued AI transitions of the list in use: the buddy list in buddy mode, else the normal one.
void TCharState::ClearCurrentTransList() // FUNCTION: SHH 0x10586200
{
	if (m_bBuddyMode)
	{
		m_dBufferedBuddyAI.Clear();
	}
	else
	{
		m_dBufferedAI.Clear();
	}
}
// Returns the ID of the script state that the character is in, or 0 if there is none.
unsigned int TCharState::GetCurrentStateId() const // FUNCTION: SHH 0x10586240
{
	scripting::TScriptState* pState = m_script->GetCurrentState();
	if (pState)
		return pState->GetStateId();
	return 0;
}

// Gives the velocity of an attack: the forced direction, relative to the attack's axis, at the incoming speed
// but at least 1. Without a forced direction it is straight ahead. Always returns true.
bool TCharState::GetForcedVelocityDir(TVector& output, const TVector& attackZAxis, const TVector& incomingVelocity) // FUNCTION: SHH 0x105862b0
{
	if (!m_isForcedVelocity)
		SetForcedVelocityDir(0.0f, 0.0f, 1.0f);
	float speed = incomingVelocity.Length();
	if (speed < 1.0f)
		speed = 1.0f;
	if (m_forcedVelocity.x == 0.0f && m_forcedVelocity.y == 0.0f)
	{
		output = attackZAxis * speed;
		return true;
	}
	TMatrix4 m(true);
	m.rz = attackZAxis;
	m.ry = TVector(0.0f, 1.0f, 0.0f);
	m.rx = m.ry % m.rz;
	output = m * m_forcedVelocity;



	output.Normalize();
	output *= speed;
	return true;
}





















// Sets the direction, relative to the attack's axis, that GetForcedVelocityDir uses from now on.
void TCharState::SetForcedVelocityDir(float x, float y, float z) // FUNCTION: SHH 0x105864d0 // The expanded TVector::Set needs byte verification.
{
	m_isForcedVelocity = true;
	m_forcedVelocity.Set(x, y, z);
}
// Starts timing a named section of the character's scripts.
void TCharState::BeginProfiler(const char* name) // FUNCTION: SHH 0x10586520
{
	m_pScriptData->pCharacter->BeginScriptProfiler(name);
}
// Stops timing a named section of the character's scripts.
void TCharState::EndProfiler(const char* name) // FUNCTION: SHH 0x10586550
{
	m_pScriptData->pCharacter->EndScriptProfiler(name);
}

// Sets or removes category overrides. Always changes the current sequence; pSeq is only checked for null.
void TCharState::AddOrRemoveOverride(bool bAdd, bool bNewValue, scripting::TSequence* pSeq, TBitField<96> catsToChange) // FUNCTION: SHH 0x10586580
{
	if (!pSeq)
		return;
	TIDString key = pCurrentSequence->GetIdsName();
	if (!m_categoryOverrides.Contains(key))
		m_categoryOverrides.Set(key, TCatOverrideEntry());
	TCatOverrideEntry entry;
	m_categoryOverrides.Get(key, entry);
	if (bAdd)
	{
		entry.m_inEffect.Set(catsToChange);
		if (bNewValue)
			entry.m_zeroOr1.Set(catsToChange);
		else
			entry.m_zeroOr1.Unset(catsToChange);
	}
	else
	{
		entry.m_inEffect.Unset(catsToChange);
	}
	m_categoryOverrides.Set(key, entry);
	m_curSeqCategoryWithOverrides = CategoryWithOverrides(pCurrentSequence);
}



// Switches categories on by an override. Despite the parameter, this changes the current sequence and not seq.
void TCharState::AddCatOverrideToSeq(scripting::TSequence* seq, TBitField<96> cat) // FUNCTION: SHH 0x10586830 // The by-value category copy needs byte verification.
{
	AddOrRemoveOverride(true, true, seq, cat);
}
// Switches categories off for the current sequence, even those that it has by default.
void TCharState::RemoveCatOverrideFromSeq(scripting::TSequence* seq, TBitField<96> cat) // FUNCTION: SHH 0x10586880 // The by-value category copy needs byte verification.
{
	AddOrRemoveOverride(true, false, seq, cat);
}
// Switches one category on for the current sequence.
void TCharState::AddCatOverrideToSeq(scripting::TSequence* seq, unsigned int cat) // FUNCTION: SHH 0x105868d0 // The category constructor call needs byte verification.
{
	AddOrRemoveOverride(true, true, seq, TBitField<96>(cat));
}
// Removes the override of one category, so that the current sequence goes back to its default for it.
void TCharState::RemoveCatOverrideFromSeq(scripting::TSequence* seq, unsigned int cat) // FUNCTION: SHH 0x10586900 // The category constructor call needs byte verification.
{
	AddOrRemoveOverride(false, false, seq, TBitField<96>(cat));
}
// Removes all category overrides from the current sequence.
void TCharState::RemoveAllCatOverridesFrom(scripting::TSequence* seq) // FUNCTION: SHH 0x10586930
{
	TBitField<96> c;
	c.SetAll();
	AddOrRemoveOverride(false, false, seq, c);
}

// Returns the categories of a sequence with its overrides applied. Asserts if the sequence is null.
TBitField<96> TCharState::CategoryWithOverrides(const scripting::TSequence* pSeqToExamine) const // FUNCTION: SHH 0x105869a0
{
	if (!pSeqToExamine)
		return TBitField<96>(0);
	TBitField<96> cat = pSeqToExamine->GetDefaultSequenceCategory();
	if (m_categoryOverrides.Contains(pSeqToExamine->GetIdsName()))
	{
		TCatOverrideEntry entry;
		m_categoryOverrides.Get(pSeqToExamine->GetIdsName(), entry);
		cat.SetBasedOnUsageMask(entry.m_inEffect, entry.m_zeroOr1);
	}
	return cat;
}











// Returns true if the sequence has at least one of these categories, overrides included.
bool TCharState::IsCategory(const scripting::TSequence* pSeqToExamine, const TBitField<96>& inCats) const // FUNCTION: SHH 0x10586b80
{
	return CategoryWithOverrides(pSeqToExamine).IsSet(inCats);
}
// Returns true if the sequence has this category, overrides included.
bool TCharState::IsCategory(const scripting::TSequence* pSeqToExamine, unsigned int cat) const // FUNCTION: SHH 0x10586be0 // The category constructor call needs byte verification.
{
	return IsCategory(pSeqToExamine, TBitField<96>(cat));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x105871f0 ??0TCApplyBoneAnim@@QAE@XZ
// FUNCTION: SHH 0x10587660 ?Get@?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QBE_NABUTIDString@@AAUTCatOverrideEntry@TCharState@@@Z
// FUNCTION: SHH 0x10587700 ?Set@?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QAEXABUTIDString@@ABUTCatOverrideEntry@TCharState@@@Z
// FUNCTION: SHH 0x10587170 ??1?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QAE@XZ
// FUNCTION: SHH 0x105871d0 ??1TCApplyBoneAnim@@QAE@XZ
// FUNCTION: SHH 0x10587270 ??0TCatOverrideEntry@TCharState@@QAE@XZ
// FUNCTION: SHH 0x10587c30 ??_G?$TArray@UTCatOverrideEntry@TCharState@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10587c70 ??4TCatOverrideEntry@TCharState@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10587d10 ??_G?$TArray@UTAITrans@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10588060 ??0TCatOverrideEntry@TCharState@@QAE@ABU01@@Z


// FUNCTION: SHH 0x10587330 ?FindItem@?$TArray@UTIDString@@@@QBE_NABUTIDString@@AAH@Z
// FUNCTION: SHH 0x10587b10 ?Clear@?$TArray@F@@QAEXXZ
// FUNCTION: SHH 0x10587b90 ??$ClearAndDelete@U?$TArray@PAUTProfiler@@@@@@YAXAAU?$TArray@PAUTProfiler@@@@@Z





// FUNCTION: SHH 0x105877c0 ??0?$TArray@UTAITrans@@@@QAE@XZ

// FUNCTION: SHH 0x10587840 ??1?$TArray@UTAITrans@@@@UAE@XZ

// FUNCTION: SHH 0x10587950 ?Clear@?$TArray@UTAITrans@@@@QAEXXZ

// FUNCTION: SHH 0x105879f0 ?OnHeapSwitch@?$TArray@UTAITrans@@@@UAEXXZ

// FUNCTION: SHH 0x10587a30 ?OnHeapReset@?$TArray@UTAITrans@@@@UAEXXZ

// FUNCTION: SHH 0x10587f70 ?At@?$TArray@UTAITrans@@@@QAEAAUTAITrans@@H@Z


// FUNCTION: SHH 0x105872c0 ??0?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QAE@XZ

// FUNCTION: SHH 0x105873b0 ??0?$TArray@UTCatOverrideEntry@TCharState@@@@QAE@XZ

// FUNCTION: SHH 0x10587430 ??1?$TArray@UTCatOverrideEntry@TCharState@@@@UAE@XZ

// FUNCTION: SHH 0x10587540 ?OnHeapSwitch@?$TArray@UTCatOverrideEntry@TCharState@@@@UAEXXZ

// FUNCTION: SHH 0x10587580 ?OnHeapReset@?$TArray@UTCatOverrideEntry@TCharState@@@@UAEXXZ

// FUNCTION: SHH 0x10587d50 ?Add@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEHABUTCatOverrideEntry@TCharState@@@Z

// FUNCTION: SHH 0x105882e0 ?Expand@?$TArray@UTCatOverrideEntry@TCharState@@@@AAEXH@Z

// FUNCTION: SHH 0x10588380 ?MoveToNewBuffer@?$TArray@UTCatOverrideEntry@TCharState@@@@AAEXXZ

// FUNCTION: SHH 0x10588400 ?SetAllocLength@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEXH@Z

// FUNCTION: SHH 0x105886b0 ?Erase@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEXPAUTCatOverrideEntry@TCharState@@0@Z


// FUNCTION: SHH 0x10588100 ?At@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEAAUTCatOverrideEntry@TCharState@@H@Z
// FUNCTION: SHH 0x105881f0 ?At@?$TArray@UTCatOverrideEntry@TCharState@@@@QBEABUTCatOverrideEntry@TCharState@@H@Z
// FUNCTION: SHH 0x105885a0 ?Allocate@?$TArray@UTCatOverrideEntry@TCharState@@@@CAPAUTCatOverrideEntry@TCharState@@H@Z // Needs emission from a caller with access to the protected entry type.

// FUNCTION: SHH 0x105885f0 ??$UninitializedCopy@PAUTCatOverrideEntry@TCharState@@PAU12@@opt@@YAXPAUTCatOverrideEntry@TCharState@@00@Z
// FUNCTION: SHH 0x105887b0 ??$Move@PAUTCatOverrideEntry@TCharState@@PAU12@@opt@@YAXPAUTCatOverrideEntry@TCharState@@00@Z
// FUNCTION: SHH 0x10588870 ??$placement_new@UTCatOverrideEntry@TCharState@@U12@@@YAPAUTCatOverrideEntry@TCharState@@PAXABU01@@Z
