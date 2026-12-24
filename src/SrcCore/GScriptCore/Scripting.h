#ifndef SCRIPTING_H
#define SCRIPTING_H

#include "../../Slayer/Standard/StdDynArray.h"
#include "StdRtti.h"
#include "../../Slayer/Standard/StdTime.h"
#include <stdlib.h>
#include "../../Slayer/Standard/StdMem_Helper.h"
#include "StdGlobalResource.h"
#include "../../Slayer/Standard/StdMathTrig.h"
namespace scripting
{
struct TAnimFrameManager
{
	void Enter(int endFrame, float duration, float tweenLength, int defaultTweenOutLength, int currentFrame, float tweenAnimSpeed, bool looping, float speed);
	bool Tick(float& elapsed, bool& looped, float speed, int nextEventFrame);
	bool IsTweening() const { return m_tweenLength > 0.0; }
	float GetTween() const { return m_tween; }
	float GetTweenLength() const { return m_tweenLength; }
	float GetTweenWeight() const { if (IsTweening()) return m_tween / m_tweenLength; else return 1.0f; } // FUNCTION: SHH 0x1119d820
	int GetTweenDoneFrame() const;
	float GetTweenAnimSpeed() const { return m_tweenAnimSpeed; }
	bool IsTweeningOut() const { return m_tweenOutLength > 0.0; }
	float GetTweenOut() const;
	float GetDefaultTweenOutLength() const { return m_defaultTweenOutLength; }
	float GetTweenOutLength() const;
	float GetTweenOutWeight() const { if (IsTweeningOut()) return 1.0f - (m_tweenOut / m_tweenOutLength); else return 1.0f; } // FUNCTION: SHH 0x1119d890
	void SetTweenOutLength(float length) { m_tweenOutLength = length; } // scripting.h:167
	float IsDoneTweeningOut() const { return IsTweeningOut() && m_tweenOut > m_tweenOutLength; } // FUNCTION: SHH 0x1119d900
	float GetTime() const { return m_currentTime; }
	float GetFrame() const { return m_currentFrame; }
	void UpdatePrevFrame();
	void SetPrevFrame(int);
	int GetPreviousFrame() const;
	float GetDuration() const { return m_duration; }
	int GetLastFrame() const { return m_endFrame; }
	bool IsLooping() const { return m_bLooping; }
	float GetEffectiveSpeed() const { return (IsTweening() || IsTweeningOut()) ? 1.0f : m_speed; } // FUNCTION: SHH 0x1119d980
	float GetSpeed() const { return m_speed; }
	void SetSpeed(float speed) { m_speed = speed; }
	void UpdateTime(float time);
	float GetTotalElapsed() const { return m_totalElapsed; }
	void CloneExecutionState(const scripting::TAnimFrameManager& fm);
	void SetLooping(bool bLooping) { m_bLooping = bLooping; }
	void SetLastFrameEvent(int FrameEvent) { m_lastFrameEvent = FrameEvent; }
	int GetLastFrameEvent() { return m_lastFrameEvent; }
private:
	float m_duration;
	float m_currentTime;
	float m_tween;
	float m_tweenLength;
	float m_defaultTweenOutLength;
	float m_tweenOut;
	float m_tweenOutLength;
	float m_tweenAnimSpeed;
	float m_endTime;
	int m_endFrame;
	float m_totalElapsed;
	float m_currentFrame;
	int m_prevFrame;
	int m_lastFrameEvent;
	float m_speed;
	bool m_bLooping;
};
} // namespace scripting
// TScriptCharacterInfo: the tables, sounds, animations and bones that a script class uses.
namespace scripting
{
struct TScriptCharacterInfo
{
	bool m_initialized;
	const char* m_bodyTable;
	const char* m_soundTable;
	TArray<char const *> m_reactionTable;
	TArray<char const *> m_attackTable;
	TArray<char const *> m_dodgeTable;
	const char* m_grappleTable;
	const char* m_soundDir1;
	const char* m_soundDir2;
	const char* m_charType1;
	const char* m_charType2;
	TArray<char const *> m_animPackages;
	TArray<char const *> m_extraAnims;
	TArray<char const *> m_categories;
	unsigned int m_refCount;
	struct TBoneGroup
	{
		TBoneGroup(int _slot, const char* _boneGroupName) : slot(_slot), boneGroupName(_boneGroupName) {}
		int slot;
		const char* boneGroupName;
	};
	TArray<scripting::TScriptCharacterInfo::TBoneGroup> m_boneGroups;
	const char* m_facialAnims[5];
	const char* m_headbone;
	const char* m_sightbone;
	const char* m_lshoulderbone;
	const char* m_rshoulderbone;
	TScriptCharacterInfo();
	~TScriptCharacterInfo();
	void Cleanup();
};
} // namespace scripting

// Script RTTI uses the generated class name as a string key.
#define SCRIPT_RTTI_DECLARE(Class, ParentClass) \
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim(#Class, sizeof(#Class), 0); } \
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } \
	typedef ParentClass Parent; \
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo); } \
	virtual TTypeInfoPrim GetParentTypeInfo() const { return Parent::GetRTTI(); } \
	static const char* GetRTTIName() { return #Class; } \
	virtual const char* GetTypeName() { return GetRTTIName(); } \
	static const Class* CheckRTTI();

namespace scripting { struct TScriptCharacter; }
template <class T> struct TArray;
namespace scripting
{
struct TScriptCharacterDef
{
	// vfptr, 1-slot vtable
	static scripting::TScriptCharacter* Construct(const char* scriptName);
protected:
	virtual scripting::TScriptCharacter* Construct() = 0;
public:
	static void ConstructAll(TArray<scripting::TScriptCharacter *>& dCharacters);
	static void GetAllNames(TArray<char const *>& dCharacterNames);
	static scripting::TScriptCharacterDef* m_scriptDefList;
	bool m_precached;
protected:
	TScriptCharacterDef(const char* scriptName);
private:
	const char* m_scriptName;
	scripting::TScriptCharacterDef* m_nextDef;
};
} // namespace scripting

namespace scripting
{
// Registers the script class T under a name and creates its objects.
template <class T>
struct TScriptCharacterDefImpl : public TScriptCharacterDef
{
	TScriptCharacterDefImpl(const char* scriptName) : TScriptCharacterDef(scriptName) {}

	virtual TScriptCharacter* Construct()
	{
		return new T(this);
	}
};
}

// The script generator binds the character instance before emitting each script body.
// The original spellings of these macros are unrecorded.
#define SCRIPT_CHARACTER_CONTEXT(Class) Class& c = *this

#define SCRIPT_CHARACTER_CLASS_INFO(Class) \
	void Class::SetupClassInfo() \
	{ \
		static scripting::TScriptCharacterInfo classInfo; \
		m_classInfo = &classInfo; \
	} \
	void Class::InitClassInfo() \
	{ \
		m_classInfo->m_initialized = true; \
		parent::InitClassInfo(); \
		SCRIPT_CHARACTER_CONTEXT(Class);
#include "StdArchive.h"

// The script sequence category set uses the engine's fixed-size bit field.
template <int N>
struct TBitField
{
	TBitField() { MemSet(m_BitArray, 0, sizeof(m_BitArray)); }
	TBitField(const TBitField& src)
	{
		for (unsigned int i = 0; i < sizeof(m_BitArray) / sizeof(m_BitArray[0]); ++i)
			m_BitArray[i] = src.m_BitArray[i];
	}
	TBitField& operator=(const TBitField& src)
	{
		for (unsigned int i = 0; i < sizeof(m_BitArray) / sizeof(m_BitArray[0]); ++i)
			m_BitArray[i] = src.m_BitArray[i];
		return *this;
	}
	void Binary_Serialize(TArchive& archive)
	{
		for (unsigned int i = 0; i < sizeof(m_BitArray) / sizeof(m_BitArray[0]); ++i)
			archive << m_BitArray[i];
	}
	TBitField(unsigned int a);
	TBitField(unsigned int a, unsigned int b)
	{
		MemSet(m_BitArray, 0, sizeof(m_BitArray));
		Set(a);
		Set(b);
	}
	TBitField(unsigned int a, unsigned int b, unsigned int c)
	{
		MemSet(m_BitArray, 0, sizeof(m_BitArray));
		Set(a);
		Set(b);
		Set(c);
	}
	TBitField(unsigned int a, unsigned int b, unsigned int c, unsigned int d)
	{
		MemSet(m_BitArray, 0, sizeof(m_BitArray));
		Set(a);
		Set(b);
		Set(c);
		Set(d);
	}
	TBitField(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e)
	{
		MemSet(m_BitArray, 0, sizeof(m_BitArray));
		Set(a);
		Set(b);
		Set(c);
		Set(d);
		Set(e);
	}
	TBitField(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f)
	{
		MemSet(m_BitArray, 0, sizeof(m_BitArray));
		Set(a);
		Set(b);
		Set(c);
		Set(d);
		Set(e);
		Set(f);
	}
	void Set(unsigned int bit);
	void Set(unsigned int a, unsigned int b) { Set(a); Set(b); }
	void Set(const TBitField& other) { for (unsigned int i = 0; i < sizeof(m_BitArray) / sizeof(m_BitArray[0]); ++i) m_BitArray[i] |= other.m_BitArray[i]; }
	void Unset(unsigned int bit); void Unset(const TBitField& other) { for (unsigned int i = 0; i < sizeof(m_BitArray) / sizeof(m_BitArray[0]); ++i) m_BitArray[i] &= ~other.m_BitArray[i]; }
	void SetBasedOnUsageMask(const TBitField& usageMask, const TBitField& newValues) { for (unsigned int i = 0; i < sizeof(m_BitArray) / sizeof(m_BitArray[0]); ++i) { m_BitArray[i] &= ~usageMask.m_BitArray[i]; m_BitArray[i] |= (newValues.m_BitArray[i] & usageMask.m_BitArray[i]); } }
	bool IsSet(unsigned int bit) const; bool IsSet(unsigned int a, unsigned int b) const { return IsSet(a) || IsSet(b); }
	void Clear() { MemSet(m_BitArray, 0, sizeof(m_BitArray)); } void SetAll() { MemSet(m_BitArray, -1, sizeof(m_BitArray)); } bool IsZero() const { for (unsigned int i = 0; i < sizeof(m_BitArray) / sizeof(m_BitArray[0]); ++i) { if (m_BitArray[i] != 0) return false; } return true; }
	bool operator==(const TBitField& other) const
	{
		bool equal = false;
		equal = (m_BitArray[0] == other.m_BitArray[0]);
		// Retail compares the higher words with themselves.
		for (unsigned int i = 1; i < sizeof(m_BitArray) / sizeof(m_BitArray[0]); ++i)
			equal &= (m_BitArray[i] == m_BitArray[i]);
		return equal;
	}
	bool IsSet(const TBitField& category) const; bool IsSetAll(const TBitField& category) const;
private:
	unsigned int m_BitArray[(N + 31) / 32];
};

namespace scripting
{
struct TDummyCondition
{
	TDummyCondition() {}
};
} // namespace scripting

namespace scripting
{
struct TAnimEventCondition
{
	enum Type
	{
		None = 0,
		Enter = 1,
		Exit = 2,
		AnimEnd = 3,
	};
	TAnimEventCondition(Type event) : m_event(event) {}
	scripting::TAnimEventCondition::Type m_event;
};
} // namespace scripting
// TFrameRangeCondition: a range of animation frames and its place in the sequence.
namespace scripting
{
struct TFrameRangeCondition
{
	TFrameRangeCondition(int start, int end, int duration)
	{
		m_durationFrame = duration;
		m_animStartFrame = start;
		m_animEndFrame = end;
		m_miniTween = false;
		m_linker = false;
	}
	void SetSeqStart(float);
	void SetSeqEnd(float);
	float GetSeqStart() const;
	float GetSeqEnd() const;
	void SetMiniTween(bool t);
	bool IsMiniTween() const { return m_miniTween; }
	void SetLinker(bool t);
	bool IsLinker() const { return m_linker; }
	void SetupBounds();
	int m_durationFrame;
	float m_duration;
	float m_seqStart;
	float m_seqEnd;
	int m_seqStartFrame;
	int m_seqEndFrame;
	int m_animStartFrame;
	int m_animEndFrame;
	float m_animStart;
	float m_animEnd;
	float m_animSpeed;
	bool m_miniTween;
	bool m_linker;
};
// Works out times and speed from the frames. Without a duration, the range plays at normal speed.
inline void TFrameRangeCondition::SetupBounds() // FUNCTION: SHH 0x111a99d0
{
	m_animStart = TTickTime::TicksToTime(m_animStartFrame);
	m_animEnd = TTickTime::TicksToTime(m_animEndFrame);
	if (m_durationFrame <= 0)
		m_durationFrame = MAbs(m_animEndFrame - m_animStartFrame);

	m_duration = TTickTime::TicksToTime(m_durationFrame);
	if (m_duration > 0.0)
		m_animSpeed = (m_animEnd - m_animStart) / m_duration;
	else
		m_animSpeed = 0.0f;
}
} // namespace scripting

namespace scripting
{
struct TScriptCharacterSequenceInfo
{
	const char* name;
	const char** sequences;
};
} // namespace scripting

namespace scripting { struct TScriptCharacter; }
namespace scripting { struct TAnimFrameManager; }
struct TIDString;
namespace HavokAnimationAPI { struct THavokAnimData; }
struct TVector;
namespace scripting { struct TStyle; }
struct TGMAnimMeshAHO;
struct TString;
namespace scripting
{
struct TSequence;
// Script code together with the condition under which a sequence runs it.
template <class T>
struct TSequenceEvent
{
	typedef void (*TCode)(TSequence*, TScriptCharacter*);
	TSequenceEvent(T condition, TCode exec) : m_condition(condition), m_exec(exec) {}
	void Execute(TSequence* s, TScriptCharacter* c) const
	{
		if (m_exec)
			m_exec(s, c);
	}

	T m_condition;
	TCode m_exec;
};

struct TLinkedSequence
{
	TLinkedSequence(int slotIndex, int seqIndex);
	int m_slotIndex;
	int m_seqIndex;
};
}

struct TPoseBlendViewMapper;
struct ICharacter;
namespace scripting { template <class T> struct TSequenceEvent; }
namespace scripting { struct TFrameRangeCondition; }
namespace scripting { struct TAnimEventCondition; }
namespace scripting
{
struct TJumpCondition
{
	TJumpCondition(int length) : m_length(length) {}
	int m_length;
};
} // namespace scripting
namespace scripting
{
struct TLengthModCondition
{
	TLengthModCondition(int minLength) : m_minLength(minLength) {}
	int m_minLength;
};
} // namespace scripting
namespace scripting { struct TDummyCondition; }
namespace scripting
{
struct TSequence
{
	// vfptr, 5-slot vtable
	TSequence(short& seqIndex, const TTypeInfoPrim& ownerType);
	virtual void Init() {} // FUNCTION: SHH 0x111a98d0
	void Cleanup(bool Force);
	virtual void InitEvents() {} // FUNCTION: SHH 0x111a98e0
	virtual void InitFrameList();
	void InitDefaultEvents();
	virtual void Tick(scripting::TScriptCharacter* c, int sequenceSlot, scripting::TAnimFrameManager& frameManager, float& elapsed);
	virtual void InternalTick(scripting::TScriptCharacter* c, float elapsed);
	void Trans(scripting::TAnimFrameManager& frameManager, int tweenTicks, int skipTicks, int defaultTweenOutLength, float tweenAnimSpeed);
	void OnEvent(scripting::TScriptCharacter* c, scripting::TAnimEventCondition::Type e);
	const char* GetName() const { return m_name; }
	const TIDString GetIdsName() const { return TIDString(m_name); } // FUNCTION: SHH 0x103d8fc0
	const char* GetAnimName() const { return m_animName; }
	const TBitField<96>& GetDefaultSequenceCategory() const { return m_defaultCategory; }
	TResource<HavokAnimationAPI::THavokAnimData> GetAnim() const { return m_animRef; }
	float GetDefaultSpeed() const { return m_speed; }
	int GetMinAnimFrame() const { return m_minFrame; }
	int GetMaxAnimFrame() const { return m_maxFrame; }
	int GetFirstAnimFrame() const { return static_cast<int>(GetRemappedAnimationFrame(0.0f)); }
	int GetLastAnimFrame() const { return static_cast<int>(GetRemappedAnimationFrame(static_cast<float>(GetSequenceTicks()))); }
	float GetAnimDuration() const { return m_animDuration; }
	int GetAnimTicks() const { return TTickTime::TimeToTicks(m_animDuration); } // scripting.h:268
	float GetSequenceDuration() const { return TTickTime::TicksToTime(m_sequenceTicks); }
	int GetSequenceTicks() const { return m_sequenceTicks; }
	void GetAnimTranslationDelta(TVector& translation) const;
	const TTypeInfoPrim& GetOwnerType() const { return m_ownerType; }
	short GetSeqIndex() const { return m_seqIndex; }
	void SetAnim(TResource<HavokAnimationAPI::THavokAnimData>);
	void SetupStyle();
	scripting::TStyle* GetStyleData() { return m_styleData; }
	void PrepareMesh(TGMAnimMeshAHO* mesh, int slot, float tweenTicks, float firstFrame, float minFrame, float maxFrame, bool looping, scripting::TStyle* overriddenanim);
	bool IsLoopingByDefault() const;
	bool IsDefaultSequenceCategory(unsigned int cat) const { return m_defaultCategory.IsSet(cat); }
	void RunCharEventManagers(scripting::TScriptCharacter* c, int startFrame, int endFrame);
	void RunSpecialEvents(int frame, int frameEventIndex, int sequenceSlot, scripting::TScriptCharacter* c);
	void RunFrameEvents(int frame, int& frameEventIndex, int sequenceSlot, scripting::TScriptCharacter* c);
	void RunFrameEvent(int frame, scripting::TScriptCharacter* c, int sequenceSlot);
	void AddFrameListRepeat(float&, float, float);
	void AddFrameListRange(float&, float, float);
	void ClearFrameList();
	float GetRemappedAnimationTime(float seqTime) const;
	float GetRemappedAnimationFrame(float seqFrame) const;
	float GetMiniTweenWeight(float seqFrame) const;
	void SetLengthModBegin(int b) { m_lengthModBegin = b; }
	int GetLengthModBegin() { return m_lengthModBegin; }
	void SetLengthModEnd(int e);
	int GetLengthModEnd() { return m_lengthModEnd; }
	void SetLengthModMin(int m);
	int GetLengthModMin() { return m_lengthModMin; }
	static scripting::TSequence* GetSequenceList() { return m_sequenceList; }
	scripting::TSequence* GetNext() { return m_next; }
	int GetBoneGroup() { return m_boneGroup; }
	int GetSlot();
	void SetSlot(int slot) { m_slot = slot; }
	const TArray<TString>& GetScriptBinds() { return m_ScriptBinds; }
	bool IsExcluded() const { return m_bExcluded; }
	void Validate();
	void SequenceEditorTick(scripting::TScriptCharacter* c, int sequenceSlot, scripting::TAnimFrameManager& frameManager, float& elapsed);
	void SetLooping(bool bLooping) { m_bLooping = bLooping; }
protected:
	int GetEventBlockAtAnimFrame(int animFrame) const;
	int GetEventBlockAtAnimTime(float animTime) const;
	bool m_bLooping;
public:
	int AddLinkedSequence(int, int);
	const scripting::TLinkedSequence& GetLinkedSequenceInfo(int) const;
	int GetNumLinkedSequences() const;
	bool m_bExcluded;
	TPoseBlendViewMapper* m_pPoseViewMap;
	bool m_bGeneratePoseMap;
	const char* m_pPoseViewSightBoneName;
	void GeneratePoseMap(ICharacter* pChar);
protected:
	int GetEventBlockAtTime(float seqTime) const;
	int GetEventBlockAtFrame(int seqFrame) const;
	const char* m_name;
	const char* m_animName;
	float m_speed;
	int m_startFrame;
	int m_endFrame;
	int m_boneGroup;
	int m_minFrame;
	int m_maxFrame;
	int m_style;
	scripting::TStyle* m_styleData;
	int m_stylePoseCounts[4];
	bool m_eventsInitialized;
	TBitField<96> m_defaultCategory;
	TArray<TString> m_ScriptBinds;
	void SetNextJumpDur(int dur);
	int GetNextJumpDur() { return m_nextJumpDur; }
private:
	void SortEvents();
	float m_animDuration;
	int m_sequenceTicks;
	TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> > m_tweenEvents;
	TArray<scripting::TSequenceEvent<scripting::TFrameRangeCondition> > m_frameEvents;
	TArray<scripting::TSequenceEvent<scripting::TAnimEventCondition> > m_animEvents;
	TArray<scripting::TLinkedSequence> m_linkedSequences;
	short& m_seqIndex; friend struct TSequenceTable;
	TTypeInfoPrim m_ownerType;
	TResource<HavokAnimationAPI::THavokAnimData> m_animRef;
	scripting::TSequence* m_next;
	static scripting::TSequence* m_sequenceList;
	int m_nextJumpDur;
	int m_lengthModBegin;
	int m_lengthModEnd;
	int m_lengthModMin;
	int m_slot;
protected:
	void AddEvent(int& curSeqFrame, scripting::TAnimEventCondition, void (*)(scripting::TSequence*, scripting::TScriptCharacter*));
	void AddEvent(int& curSeqFrame, scripting::TJumpCondition, void (*)(scripting::TSequence*, scripting::TScriptCharacter*));
	void AddEvent(int& curSeqFrame, scripting::TLengthModCondition, void (*)(scripting::TSequence*, scripting::TScriptCharacter*));
	void AddEvent(int& curSeqFrame, scripting::TFrameRangeCondition, void (*)(scripting::TSequence*, scripting::TScriptCharacter*));
	void AddEvent(int& curSeqFrame, scripting::TDummyCondition, void (*)(scripting::TSequence*, scripting::TScriptCharacter*));
};
// Table of all script sequences in the game, in the order of their index.
struct TSequenceTable
{
	static void Init();
	static TSequence* GetSequence(short index) { return m_table[index]; }
	static TSequence** GetSequences() { return m_table; }
	static int GetNumSequences() { return m_numSequences; }
	static void Cleanup();

private:
	static bool m_initted;
	static int m_numSequences;
	static TSequence** m_table;
};

void OnMapUnload();

} // namespace scripting

struct TTypeInfoPrim;
namespace scripting
{
struct TScriptState : public TRTTI
{
	SCRIPT_RTTI_DECLARE(TScriptState, TRTTI) // FUNCTION: SHH 0x108cbdf0 // FUNCTION: SHH 0x108cbe20 // FUNCTION: SHH 0x108cbec0 // FUNCTION: SHH 0x108cbef0
	TScriptState(const char* name, unsigned int stateId, int score)
		: m_name(name), m_score(score), m_StateId(stateId)
	{
	}
	virtual void Init() {} // FUNCTION: SHH 0x108cbf60
	virtual void Enter() {} // FUNCTION: SHH 0x108cbf70
	virtual void Exit() {} // FUNCTION: SHH 0x108cbf80
	virtual void SetAnim() {} // FUNCTION: SHH 0x108cbf90
	virtual bool ScoreControl() { return false; } // FUNCTION: SHH 0x108cbfa0
	virtual void ExecuteNavigation(float elapsed) {} // FUNCTION: SHH 0x108cbfb0
	virtual void ExecuteMoves(float elapsed) {} // FUNCTION: SHH 0x108cbfc0
	virtual void DuringCommitted(float elapsed) {} // FUNCTION: SHH 0x108cbfd0
	const char* GetName() const { return m_name; }
	int GetScore() const { return m_score; }
	unsigned int GetStateId() const { return m_StateId; }
private:
	const char* m_name;
	int m_score;
	unsigned int m_StateId;
};
// Base class of the script states. Gives a state access to its character in the right type.
template <class T>
struct TScriptStateImpl : public TScriptState
{
	SCRIPT_RTTI_DECLARE(TScriptStateImpl, TScriptState)
	TScriptStateImpl(T* character, const char* name, unsigned int stateId, int priority)
		: TScriptState(name, stateId, priority), m_character(character)
	{
	}
protected:
	T* m_character;
};
} // namespace scripting


enum
{
	_sqcat_fullycommitted = 1,
	_sqcat_reaction = 2,
	_sqcat_reactionHitsOtherChars = 3,
	_sqcat_block = 4,
	_sqcat_falling = 5,
	_sqcat_stalk = 6,
	_sqcat_attack = 7,
	_sqcat_optional = 8,
	_sqcat_inair = 9,
	_sqcat_suspended = 10,
	_sqcat_looped = 11,
	_sqcat_idle = 12,
	_sqcat_interaction = 13,
	_sqcat_knockdown = 14,
	_sqcat_grab = 15,
	_sqcat_grabreact = 16,
	_sqcat_knockedfacedown = 17,
	_sqcat_wallsplat = 18,
	_sqcat_counter = 19,
	_sqcat_onehit = 20,
	_sqcat_smoothinterp = 21,
	_sqcat_cinematic = 22,
	_sqcat_idletrans = 23,
	_sqcat_nolayer = 24,
	_sqcat_headmove = 25,
	_sqcat_locked = 26,
	_sqcat_notmoving = 27,
	_sqcat_run = 28,
	_sqcat_walk = 29,
	_sqcat_ignoreguard = 30,
	_sqcat_doNotSetFriction = 31,
	_sqcat_aiunreachable = 32,
	_sqcat_allowInventoryLayers = 33,
	_sqcat_jump = 34,
	_sqcat_allowIK = 35,
	_sqcat_AND = 36,
	_sqcat_dodge = 37,
	_sqcat_stunned = 38,
	_sqcat_nonReactive = 39,
	_sqcat_low = 40,
	_sqcat_ceiling = 41,
	_sqcat_upAttack = 42,
	_sqcat_downAttack = 43,
	_sqcat_leftAttack = 44,
	_sqcat_rightAttack = 45,
};
// Returns true if the script gave the sequence the category "looped".
inline bool scripting::TSequence::IsLoopingByDefault() const { return m_defaultCategory.IsSet(_sqcat_looped); }

#define SCRIPT_SEQUENCE(Sequence, Character, Name, Index) \
	namespace Sequence##_namespace \
	{ \
	using namespace scripting; \
	struct Sequence : public TSequence \
	{ \
		typedef Sequence self; \
		typedef Sequence* pointer; \
		typedef TSequence parent; \
		static Sequence* instance(); \
		static Sequence* m_instance; \
		static bool m_unDeadStripped; \
		Sequence(); \
		virtual void Init(); \
		virtual void InitEvents(); \
		virtual void InternalTick(TScriptCharacter* ch, float elapsed); \
	}; \
	Sequence::Sequence() : TSequence(Index, Character::GetRTTI()) { m_name = Name; }

#define SCRIPT_SEQUENCE_INIT(Sequence) \
	void Sequence::Init() \
	{

#define SCRIPT_SEQUENCE_EVENTS(Sequence) \
	} \
	void Sequence::InitEvents() \
	{ \
		if (m_eventsInitialized) \
			return; \
		m_eventsInitialized = true; \
		int curSeqFrame = 0;

#define SCRIPT_SEQUENCE_EVENT(Sequence, Character, Condition, Code) \
	{ \
		struct functor \
		{ \
			static void func(TSequence* seq, TScriptCharacter* ch) \
			{ \
				Sequence& s = static_cast<Sequence&>(*seq); \
				Character& c = static_cast<Character&>(*ch); \
				Code \
			} \
		}; \
		Condition; \
		AddEvent(curSeqFrame, condition, functor::func); \
	}

#define SCRIPT_SEQUENCE_TICK(Sequence, Character) \
	} \
	void Sequence::InternalTick(TScriptCharacter* ch, float elapsed) \
	{ \
		TSequence::InternalTick(ch, elapsed); \
		Character& c = static_cast<Character&>(*ch);

// The tick's own statements, if any, go between SCRIPT_SEQUENCE_TICK and SCRIPT_SEQUENCE_INSTANCE.
#define SCRIPT_SEQUENCE_INSTANCE(Sequence) \
	} \
	Sequence Sequence##_inst; \
	Sequence* Sequence::m_instance = &Sequence##_inst; \
	bool Sequence::m_unDeadStripped = false; \
	}

#endif
