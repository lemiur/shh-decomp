#include "GameCharState.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdTimer.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "StdBitField.h"
struct TIDString;
struct TProfiler;

// GLOBAL: SHH 0x11a9d1c3
bool g_bSTREAM;
#include "CharScriptImplement.h"
#include "ICharacter.h"
#include "StdSimple.h"






void TCharState::SetTimerManager(TTimerManagerContext* pManager) // FUNCTION: SHH 0x10585670
{
}















int TCharState::Anim_GetFirstFrame(int slot) const // STUB: SHH 0x105857c0 // The sequence slot helper needs byte comparison.
{
	return m_script->GetAnimFirstFrame(slot);
}

int TCharState::Anim_GetLastFrame(int slot) const // STUB: SHH 0x10585810 // The sequence tick helper needs byte comparison.
{
	scripting::TSequence* seq = m_script->GetSeqPtrAtSlot(slot);
	return static_cast<int>(seq->GetRemappedAnimationFrame(static_cast<float>(seq->GetSequenceTicks())));
}
void TCharState::ExecuteScript(const TIDString& ScriptName, void* pData) // FUNCTION: SHH 0x10585870
{
	m_script->Script_ExecuteScript(ScriptName, pData);
}


void TCharState::GetAnimTime(float& time) const // FUNCTION: SHH 0x105858a0
{
	time = m_script->GetAnimTime(0);
}

void TCharState::GetSequenceTime(float& time) const // FUNCTION: SHH 0x10585900
{

	time = m_script->GetSequenceTime(0);
}

void TCharState::GetSequenceLength(float& time) const // FUNCTION: SHH 0x10585940
{

	time = m_script->GetSequenceLength(0);
}











bool& ScriptFunc_GetStreamMode() // FUNCTION: SHH 0x10585980
{
	return g_bSTREAM;
}

void ScriptFunc_SetStreamMode(bool bTrue) // FUNCTION: SHH 0x10585990
{
	g_bSTREAM = bTrue;
}




































int TCharState::CacheSound(const TString& name) // FUNCTION: SHH 0x10585c90
{

	return 0;
}

unsigned int TCharState::PlaySound(int handle, float volume, const TVector* pSoundLocation, int loopCount, float range, int rampUpTicks, float pitch, float eventSoundRadius, unsigned int slot) // FUNCTION: SHH 0x10585ca0
{
	Log("TCharState_Game::PlaySound not implemented \n");



































	return -1;
}


unsigned int TCharState::PlaySoundUnattenuated(int handle, float volume, const TVector* pSoundLocation, int loopCount, float eventSoundRadius, unsigned int slot) // FUNCTION: SHH 0x10585d20
{
	Log("TCharState_Game::PlaySound not implemented \n");





























	return -1;
}










void TCharState::SetRunMode(unsigned int runMode) // FUNCTION: SHH 0x10585da0
{
















































}

void TCharState::PushRunMode(unsigned int runMode) // FUNCTION: SHH 0x10585db0
{
	if (runMode != m_runMode)
	{
		m_oldRunMode = m_runMode;
		SetRunMode(runMode);
	}

}

void TCharState::PopRunMode() // FUNCTION: SHH 0x10585df0
{
	SetRunMode(m_oldRunMode);
}

void TCharState::UpdatePreviewAnimState() // FUNCTION: SHH 0x10585e10
{
	m_pScriptData->pCharacter->Mtx_SetWorld(m_InitialMatrix, true);
	m_previewModeTime = 0;






}

void TCharState::SetPreviewModeAnim(short anim) // FUNCTION: SHH 0x10585e60
{
	m_previewModeAnim.anim = anim;
	if (m_runMode == 2)
		UpdatePreviewAnimState();
}









































void TCharState::AcceptTrans(int index) // FUNCTION: SHH 0x10586100
{
	TArray<TAITrans>& dTrans = m_bBuddyMode ? m_dBufferedBuddyAI : m_dBufferedAI;

	for (int i = 0; i < dTrans.Length(); ++i)
		dTrans.At(i).pass = false;

	dTrans.At(index).pass = true;
}

void TCharState::Update() // FUNCTION: SHH 0x10586190
{
	m_homingBones.Clear();
}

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

unsigned int TCharState::GetCurrentStateId() const // FUNCTION: SHH 0x10586240
{
	scripting::TScriptState* pState = m_script->GetCurrentState();
	if (pState)
		return pState->GetStateId();
	return 0;
}
















































void TCharState::SetForcedVelocityDir(float x, float y, float z) // FUNCTION: SHH 0x105864d0 // The expanded TVector::Set needs byte verification.
{
	m_isForcedVelocity = true;
	m_forcedVelocity.Set(x, y, z);
}

void TCharState::BeginProfiler(const char* name) // FUNCTION: SHH 0x10586520
{
	m_pScriptData->pCharacter->BeginScriptProfiler(name);
}

void TCharState::EndProfiler(const char* name) // FUNCTION: SHH 0x10586550
{
	m_pScriptData->pCharacter->EndScriptProfiler(name);
}





























void TCharState::AddCatOverrideToSeq(scripting::TSequence* seq, TBitField<96> cat) // FUNCTION: SHH 0x10586830 // The by-value category copy needs byte verification.
{
	AddOrRemoveOverride(true, true, seq, cat);
}

void TCharState::RemoveCatOverrideFromSeq(scripting::TSequence* seq, TBitField<96> cat) // FUNCTION: SHH 0x10586880 // The by-value category copy needs byte verification.
{
	AddOrRemoveOverride(true, false, seq, cat);
}

void TCharState::AddCatOverrideToSeq(scripting::TSequence* seq, unsigned int cat) // FUNCTION: SHH 0x105868d0 // The category constructor call needs byte verification.
{
	AddOrRemoveOverride(true, true, seq, TBitField<96>(cat));
}

void TCharState::RemoveCatOverrideFromSeq(scripting::TSequence* seq, unsigned int cat) // FUNCTION: SHH 0x10586900 // The category constructor call needs byte verification.
{
	AddOrRemoveOverride(false, false, seq, TBitField<96>(cat));
}

void TCharState::RemoveAllCatOverridesFrom(scripting::TSequence* seq) // FUNCTION: SHH 0x10586930
{
	TBitField<96> c;
	c.SetAll();
	AddOrRemoveOverride(false, false, seq, c);
}































bool TCharState::IsCategory(const scripting::TSequence* pSeqToExamine, const TBitField<96>& inCats) const // FUNCTION: SHH 0x10586b80
{
	return CategoryWithOverrides(pSeqToExamine).IsSet(inCats);
}

bool TCharState::IsCategory(const scripting::TSequence* pSeqToExamine, unsigned int cat) const // FUNCTION: SHH 0x10586be0 // The category constructor call needs byte verification.
{
	return IsCategory(pSeqToExamine, TBitField<96>(cat));
}


// Compiler-generated in this object:
// STUB: SHH 0x10587170 ??1?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QAE@XZ
// STUB: SHH 0x105871d0 ??1TCApplyBoneAnim@@QAE@XZ
// STUB: SHH 0x10587270 ??0TCatOverrideEntry@TCharState@@QAE@XZ
// FUNCTION: SHH 0x10587c30 ??_G?$TArray@UTCatOverrideEntry@TCharState@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10587c70 ??4TCatOverrideEntry@TCharState@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10587d10 ??_G?$TArray@UTAITrans@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10588060 ??0TCatOverrideEntry@TCharState@@QAE@ABU01@@Z


// FUNCTION: SHH 0x10587330 ?FindItem@?$TArray@UTIDString@@@@QBE_NABUTIDString@@AAH@Z
// FUNCTION: SHH 0x10587b10 ?Clear@?$TArray@F@@QAEXXZ
// FUNCTION: SHH 0x10587b90 ??$ClearAndDelete@U?$TArray@PAUTProfiler@@@@@@YAXAAU?$TArray@PAUTProfiler@@@@@Z

template bool TArray<TIDString>::FindItem(TIDString const&, int&)const ;
template void TArray<short>::Clear();
template void ClearAndDelete<TArray<TProfiler*> >(TArray<TProfiler*>&);

// FUNCTION: SHH 0x105877c0 ??0?$TArray@UTAITrans@@@@QAE@XZ
template TArray<TAITrans>::TArray();
// FUNCTION: SHH 0x10587840 ??1?$TArray@UTAITrans@@@@UAE@XZ
template TArray<TAITrans>::~TArray();
// FUNCTION: SHH 0x10587950 ?Clear@?$TArray@UTAITrans@@@@QAEXXZ
template void TArray<TAITrans>::Clear();
// FUNCTION: SHH 0x105879f0 ?OnHeapSwitch@?$TArray@UTAITrans@@@@UAEXXZ
template void TArray<TAITrans>::OnHeapSwitch();
// FUNCTION: SHH 0x10587a30 ?OnHeapReset@?$TArray@UTAITrans@@@@UAEXXZ
template void TArray<TAITrans>::OnHeapReset();
// FUNCTION: SHH 0x10587f70 ?At@?$TArray@UTAITrans@@@@QAEAAUTAITrans@@H@Z
template TAITrans& TArray<TAITrans>::At(int);

// FUNCTION: SHH 0x105872c0 ??0?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QAE@XZ
template TMap<TIDString, TCharState::TCatOverrideEntry>::TMap();
// FUNCTION: SHH 0x105873b0 ??0?$TArray@UTCatOverrideEntry@TCharState@@@@QAE@XZ
template TArray<TCharState::TCatOverrideEntry>::TArray();
// FUNCTION: SHH 0x10587430 ??1?$TArray@UTCatOverrideEntry@TCharState@@@@UAE@XZ
template TArray<TCharState::TCatOverrideEntry>::~TArray();
// FUNCTION: SHH 0x10587540 ?OnHeapSwitch@?$TArray@UTCatOverrideEntry@TCharState@@@@UAEXXZ
template void TArray<TCharState::TCatOverrideEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10587580 ?OnHeapReset@?$TArray@UTCatOverrideEntry@TCharState@@@@UAEXXZ
template void TArray<TCharState::TCatOverrideEntry>::OnHeapReset();
// FUNCTION: SHH 0x10587d50 ?Add@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEHABUTCatOverrideEntry@TCharState@@@Z
template int TArray<TCharState::TCatOverrideEntry>::Add(TCharState::TCatOverrideEntry const&);
// FUNCTION: SHH 0x105882e0 ?Expand@?$TArray@UTCatOverrideEntry@TCharState@@@@AAEXH@Z
template void TArray<TCharState::TCatOverrideEntry>::Expand(int);
// FUNCTION: SHH 0x10588380 ?MoveToNewBuffer@?$TArray@UTCatOverrideEntry@TCharState@@@@AAEXXZ
template void TArray<TCharState::TCatOverrideEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10588400 ?SetAllocLength@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEXH@Z
template void TArray<TCharState::TCatOverrideEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x105886b0 ?Erase@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEXPAUTCatOverrideEntry@TCharState@@0@Z
template void TArray<TCharState::TCatOverrideEntry>::Erase(TCharState::TCatOverrideEntry*, TCharState::TCatOverrideEntry*);

// STUB: SHH 0x10588100 ?At@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEAAUTCatOverrideEntry@TCharState@@H@Z // Needs emission from a caller with access to the protected entry type.
// STUB: SHH 0x105881f0 ?At@?$TArray@UTCatOverrideEntry@TCharState@@@@QBEABUTCatOverrideEntry@TCharState@@H@Z // Needs emission from a caller with access to the protected entry type.
// FUNCTION: SHH 0x105885a0 ?Allocate@?$TArray@UTCatOverrideEntry@TCharState@@@@CAPAUTCatOverrideEntry@TCharState@@H@Z // Needs emission from a caller with access to the protected entry type.

// FUNCTION: SHH 0x105885f0 ??$UninitializedCopy@PAUTCatOverrideEntry@TCharState@@PAU12@@opt@@YAXPAUTCatOverrideEntry@TCharState@@00@Z
// FUNCTION: SHH 0x105887b0 ??$Move@PAUTCatOverrideEntry@TCharState@@PAU12@@opt@@YAXPAUTCatOverrideEntry@TCharState@@00@Z
// FUNCTION: SHH 0x10588870 ??$placement_new@UTCatOverrideEntry@TCharState@@U12@@@YAPAUTCatOverrideEntry@TCharState@@PAXABU01@@Z
