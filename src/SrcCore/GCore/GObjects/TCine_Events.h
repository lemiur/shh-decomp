#ifndef TCINE_EVENTS_H
#define TCINE_EVENTS_H

#include "TCine_EventsDef.h"
#include "TPropertyDef.h"
#include "TFactory.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "../IInstancePtr.hpp"
#include "StdColor.h"
#include "IObject.h"
template <class T>
struct TCineEventPool
{
	enum { PoolChunkSize = 32 };

public:
	static T* Alloc()
	{
		return new T;
	}

private:
	static T* m_pCurrentPool;
	static int m_totalNumAllocated;
	static int m_numAllocated;
};

enum CINE_UPDATEMODE
{
	CINE_UPDATEMODE_FREE = 0,
	CINE_UPDATEMODE_RELATIVE = 1,
	CINE_UPDATEMODE_LOCKED = 2,
	CINE_UPDATEMODE_COUNT = 3
};
#include "IEnabler.h"
struct IEnabler;
struct IEntity;
struct IObject;
struct TCinematic;













// Layer between TCine_Event and the three families of events: interpolated, phase and instant. It adds nothing
// of its own.
struct TCine_EventRoot : public TPropertyDef<TCine_EventRoot, TCine_Event>
{

	RTTI_DECLARE(TCine_EventRoot, TCine_Event) // FUNCTION: SHH 0x1077ff00 // FUNCTION: SHH 0x1077e9b0 // FUNCTION: SHH 0x1077ff30 // FUNCTION: SHH 0x1077ff60
public:
	CINE_FACTORY_DECLARE(TCine_EventRoot, TCine_Event) // FUNCTION: SHH 0x1077ff80
};












// An event that sets a value, such as a position, which blends into the value of the next event of its kind.
// The blend can ease in and out, or the value can hold until the next event starts.
struct TCine_Interp : public TPropertyDef<TCine_Interp, TCine_EventRoot>
{

	RTTI_DECLARE(TCine_Interp, TCine_EventRoot) // FUNCTION: SHH 0x1077fd00 // FUNCTION: SHH 0x1077ee90 // FUNCTION: SHH 0x1077fd30 // FUNCTION: SHH 0x1077fd60



	TCine_Interp() : m_fTimeInterp(0.0f), m_bHoldToNextEvent(false) {}
	TCine_Interp(const TCine_Interp& aInterp) : TPropertyDef<TCine_Interp, TCine_EventRoot>(aInterp) { m_fTimeInterp = aInterp.m_fTimeInterp; m_bHoldToNextEvent = aInterp.m_bHoldToNextEvent; }
	// The value of these events blends into that of the next one, so the event lasts until that one starts.
	virtual bool IsInterpolatedEvent() { return true; } // FUNCTION: SHH 0x1077edb0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:489
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:504
	static const char* GetModeDesc(CINE_UPDATEMODE nMode); // tcine_events.cpp:515
	float m_fTimeInterp; /* +0x020 */
	bool m_bHoldToNextEvent; /* +0x024 */
public:
	CINE_FACTORY_DECLARE(TCine_Interp, TCine_EventRoot) // FUNCTION: SHH 0x1077fd80
	virtual void Prop_Serialize();
};






// An event that covers a stretch of time, instead of one moment or a blend between two events. Animation
// triggers are the only ones.
struct TCine_Phase : public TPropertyDef<TCine_Phase, TCine_EventRoot>
{

	RTTI_DECLARE(TCine_Phase, TCine_EventRoot) // FUNCTION: SHH 0x107851c0 // FUNCTION: SHH 0x10784cd0 // FUNCTION: SHH 0x107851f0 // FUNCTION: SHH 0x10785220



	TCine_Phase() {}
	TCine_Phase(const TCine_Phase& aPhase) : TPropertyDef<TCine_Phase, TCine_EventRoot>(aPhase) {  }
	// Marks the event as one that covers a stretch of time.
	virtual bool IsPhaseEvent() { return true; } // FUNCTION: SHH 0x10784bf0
public:
	CINE_FACTORY_DECLARE(TCine_Phase, TCine_EventRoot) // FUNCTION: SHH 0x10785240
};
struct TCine_Instant : public TPropertyDef<TCine_Instant, TCine_EventRoot>
{

	RTTI_DECLARE(TCine_Instant, TCine_EventRoot) // FUNCTION: SHH 0x107838a0 // FUNCTION: SHH 0x1077e920 // FUNCTION: SHH 0x107838d0 // FUNCTION: SHH 0x10783900



	TCine_Instant() {}
	TCine_Instant(const TCine_Instant& aInstant) : TPropertyDef<TCine_Instant, TCine_EventRoot>(aInstant) {  }
	// Marks the event as one that happens at a single moment.
	virtual bool IsInstantEvent() { return true; } // FUNCTION: SHH 0x1077e7f0
	virtual TRGB GetColor() { return TRGB(1.0f, 1.0f, 0.0f); } // FUNCTION: SHH 0x1077e800
public:
	CINE_FACTORY_DECLARE(TCine_Instant, TCine_EventRoot) // FUNCTION: SHH 0x10783920
};
struct TCine_Position : public TPropertyDef<TCine_Position, TCine_Interp>, public TCineEventPool<TCine_Position>
{

	RTTI_DECLARE(TCine_Position, TCine_Interp) // FUNCTION: SHH 0x1077f3f0 // FUNCTION: SHH 0x1077f420 // FUNCTION: SHH 0x1077f4c0 // FUNCTION: SHH 0x1077f4f0

	// Starts at the origin with linear motion in and out of the event. The update mode is "Locked", which puts
	// the object exactly on the path.
	TCine_Position() { m_vPosition.Set(0.0f, 0.0f, 0.0f); m_fContinuity = 0.0f; m_nUpdateMode = CINE_UPDATEMODE_LOCKED; } // FUNCTION: SHH 0x1077f340
	TCine_Position(const TCine_Position& aPosition) : TPropertyDef<TCine_Position, TCine_Interp>(aPosition) { m_vPosition = aPosition.m_vPosition; m_fContinuity = aPosition.m_fContinuity; m_nUpdateMode = aPosition.m_nUpdateMode; } // FUNCTION: SHH 0x1077f5d0
	// Returns a copy of the position event. It gets its own ID when it is added to a cinematic.
	virtual TCine_Event* Duplicate() { return new TCine_Position(*this); } // FUNCTION: SHH 0x1077f530
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:560
	// Type number of position events, which is also stored in files.
	virtual int GetEventType() { return 1001; } // FUNCTION: SHH 0x1077f670
	virtual TRGB GetColor() { return TRGB(1.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x1077f690
	// Display name of position events.
	virtual TString GetDescription() { return TString("Position"); } // FUNCTION: SHH 0x1077f6e0
	virtual TString GetValue(); // override, tcine_events.cpp:595
	// Returns true, but nothing asks position events: they follow any change of the cinematic's time anyway.
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x1077f720
	virtual TVector GetPosition() { return m_vPosition; } // FUNCTION: SHH 0x1077f730
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:600
	TVector m_vPosition; /* +0x030 */ // check alignment
	float m_fContinuity; /* +0x040 */
	unsigned int m_nUpdateMode; /* +0x044 */
public:
	CINE_FACTORY_DECLARE(TCine_Position, TCine_Interp) // FUNCTION: SHH 0x1077f510
	virtual void Prop_Serialize();
};





// Base of the events that turn the object: by angles, by angles around its own axes, or towards another object.
struct TCine_Orientation : public TPropertyDef<TCine_Orientation, TCine_Interp>
{

	RTTI_DECLARE(TCine_Orientation, TCine_Interp) // FUNCTION: SHH 0x10781040 // FUNCTION: SHH 0x10780cc0 // FUNCTION: SHH 0x10781070 // FUNCTION: SHH 0x107810a0



	TCine_Orientation() {}
	// Has no type number of its own; each derived event returns its own.
	virtual int GetEventType() { return 0; } // FUNCTION: SHH 0x107810e0
	virtual TRGB GetColor() { return TRGB(0.0f, 0.0f, 1.0f); } // FUNCTION: SHH 0x10780b90
	// Returns true, but nothing asks these events: rotations follow any change of the cinematic's time anyway.
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10780be0
	virtual TVector GetOrientation() { return TVector(0.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x107810f0
	// Has no display name of its own; each derived event returns its own.
	virtual TString GetDescription() { return TString(""); } // FUNCTION: SHH 0x10781140
	virtual TString GetValue() { return TString(""); } // FUNCTION: SHH 0x10781180
public:
	CINE_FACTORY_DECLARE(TCine_Orientation, TCine_Interp) // FUNCTION: SHH 0x107810c0
};
struct TCine_Rotation : public TPropertyDef<TCine_Rotation, TCine_Orientation>, public TCineEventPool<TCine_Rotation>
{

	RTTI_DECLARE(TCine_Rotation, TCine_Orientation) // FUNCTION: SHH 0x10780bf0 // FUNCTION: SHH 0x10780c20 // FUNCTION: SHH 0x10780d60 // FUNCTION: SHH 0x10780d90

	// Starts without rotation. The update mode is "Locked", so the object takes exactly the angles of the
	// cinematic.
	TCine_Rotation() { m_vRotation.Zero(); m_nUpdateMode = CINE_UPDATEMODE_LOCKED; } // FUNCTION: SHH 0x10780af0
	TCine_Rotation(const TCine_Rotation& aCineRotation) : TPropertyDef<TCine_Rotation, TCine_Orientation>(aCineRotation) { m_vRotation = aCineRotation.m_vRotation; m_nUpdateMode = CINE_UPDATEMODE_LOCKED; }
	// Returns a copy of the rotation event. The copy's update mode is always "Locked", whatever this one has.
	virtual TCine_Event* Duplicate() { return new TCine_Rotation(*this); } // FUNCTION: SHH 0x10780dd0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:662
	// Type number of rotation events, which is also stored in files.
	virtual int GetEventType() { return 1002; } // FUNCTION: SHH 0x10780ed0
	// Display name of rotation events.
	virtual TString GetDescription() { return TString("Rotation"); } // FUNCTION: SHH 0x10780ef0
	virtual TString GetValue(); // override, tcine_events.cpp:643
	// Returns the pitch, yaw and roll in degrees.
	virtual TVector GetOrientation() { return m_vRotation; } // FUNCTION: SHH 0x10780f30
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:648
	TVector m_vRotation; /* +0x030 */ // check alignment
	unsigned int m_nUpdateMode; /* +0x040 */
public:
	CINE_FACTORY_DECLARE(TCine_Rotation, TCine_Orientation) // FUNCTION: SHH 0x10780db0
	virtual void Prop_Serialize();
};




// Turns the object around the axes of its start matrix, which is set when its cinematics are loaded, not when
// one of them starts. This rotation is applied before that of the TCine_Rotation events.
struct TCine_LocalRotation : public TPropertyDef<TCine_LocalRotation, TCine_Orientation>, public TCineEventPool<TCine_LocalRotation>
{

	RTTI_DECLARE(TCine_LocalRotation, TCine_Orientation) // FUNCTION: SHH 0x107819f0 // FUNCTION: SHH 0x10781a20 // FUNCTION: SHH 0x10781ac0 // FUNCTION: SHH 0x10781af0


	// Starts without rotation.
	TCine_LocalRotation() { m_vRotation.Zero(); } // FUNCTION: SHH 0x10781960
	TCine_LocalRotation(const TCine_LocalRotation& aCineRotation) : TPropertyDef<TCine_LocalRotation, TCine_Orientation>(aCineRotation) { m_vRotation = aCineRotation.m_vRotation; }
	// Returns a copy of the local rotation event, which gets its own ID when it is added.
	virtual TCine_Event* Duplicate() { return new TCine_LocalRotation(*this); } // FUNCTION: SHH 0x10781b30
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:719
	// Type number of local rotation events, which is also stored in files.
	virtual int GetEventType() { return 1009; } // FUNCTION: SHH 0x10781c20
	virtual TRGB GetColor() { return TRGB(0.0f, 0.5f, 0.5f); } // FUNCTION: SHH 0x10781c40
	// Display name of local rotation events.
	virtual TString GetDescription() { return TString("Local Rotation"); } // FUNCTION: SHH 0x10781c90
	virtual TString GetValue(); // override, tcine_events.cpp:700
	// Returns the pitch, yaw and roll around the object's own axes, in degrees.
	virtual TVector GetOrientation() { return m_vRotation; } // FUNCTION: SHH 0x10781cd0
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:705
	TVector m_vRotation; /* +0x030 */ // check alignment
public:
	CINE_FACTORY_DECLARE(TCine_LocalRotation, TCine_Orientation) // FUNCTION: SHH 0x10781b10
	virtual void Prop_Serialize();
};




// Meant to turn the object towards another one until the next orientation event. Playback does not use the
// target, and the event acts as a rotation of zero.
struct TCine_LookAt : public TPropertyDef<TCine_LookAt, TCine_Orientation>, public TCineEventPool<TCine_LookAt>
{

	RTTI_DECLARE(TCine_LookAt, TCine_Orientation) // FUNCTION: SHH 0x107822a0 // FUNCTION: SHH 0x107822d0 // FUNCTION: SHH 0x10782370 // FUNCTION: SHH 0x107823a0


	// Starts with no object to look at.
	TCine_LookAt() { m_pLookAtObject = 0; } // FUNCTION: SHH 0x107821c0
	TCine_LookAt(const TCine_LookAt& aCineLookAt) : TPropertyDef<TCine_LookAt, TCine_Orientation>(aCineLookAt) { m_pLookAtObject = aCineLookAt.m_pLookAtObject; } // FUNCTION: SHH 0x10782480
	// Returns a copy of the event that looks at the same object.
	virtual TCine_Event* Duplicate() { return new TCine_LookAt(*this); } // FUNCTION: SHH 0x107823e0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:741
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType); // override, tcine_events.cpp:762
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType); // override, tcine_events.cpp:777
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType); // override, tcine_events.cpp:790
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType); // override, tcine_events.cpp:806
	// Type number of look-at events, which is also stored in files.
	virtual int GetEventType() { return 1005; } // FUNCTION: SHH 0x10782500
	// Display name of look-at events.
	virtual TString GetDescription() { return TString("LookAt"); } // FUNCTION: SHH 0x10782520
	virtual TString GetValue(); // override, tcine_events.cpp:816
	virtual TVector GetOrientation(); // override, tcine_events.cpp:829
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:835
	IInstancePtr<IObject> m_pLookAtObject; /* +0x028 */
	bool m_bObjectPointerContainsID; /* +0x02C */
public:
	CINE_FACTORY_DECLARE(TCine_LookAt, TCine_Orientation) // FUNCTION: SHH 0x107823c0
	virtual void Prop_Serialize();
};






// Sets the size of the object along each axis, relative to its normal size.
struct TCine_Scale : public TPropertyDef<TCine_Scale, TCine_Interp>, public TCineEventPool<TCine_Scale>
{

	RTTI_DECLARE(TCine_Scale, TCine_Interp) // FUNCTION: SHH 0x10782b30 // FUNCTION: SHH 0x10782b60 // FUNCTION: SHH 0x10782c00 // FUNCTION: SHH 0x10782c30


	// Starts at normal size.
	TCine_Scale() { m_vScale.Set(1.0f, 1.0f, 1.0f); } // FUNCTION: SHH 0x10782aa0
	TCine_Scale(const TCine_Scale& aScale) : TPropertyDef<TCine_Scale, TCine_Interp>(aScale) { m_vScale = aScale.m_vScale; }
	// Returns a copy of the scale event, which gets its own ID when it is added.
	virtual TCine_Event* Duplicate() { return new TCine_Scale(*this); } // FUNCTION: SHH 0x10782c70
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:855
	// Type number of scale events, which is also stored in files.
	virtual int GetEventType() { return 1008; } // FUNCTION: SHH 0x10782d60
	virtual TRGB GetColor() { return TRGB(0.5f, 0.0f, 0.5f); } // FUNCTION: SHH 0x10782d80
	// Display name of scale events.
	virtual TString GetDescription() { return TString("Scale"); } // FUNCTION: SHH 0x10782dd0
	virtual TString GetValue(); // override, tcine_events.cpp:869
	// Returns true, but nothing asks scale events: the scale follows any change of the cinematic's time anyway.
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10782e10
	virtual TVector GetScale() { return m_vScale; } // FUNCTION: SHH 0x10782e20
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:874
	TVector m_vScale; /* +0x030 */ // check alignment
public:
	CINE_FACTORY_DECLARE(TCine_Scale, TCine_Interp) // FUNCTION: SHH 0x10782c50
	virtual void Prop_Serialize();
};




// Triggers or untriggers a list of objects. It can be told to stay quiet while a cutscene is skipped, and to
// untrigger the objects when the cutscene ends.
struct TCine_Trigger : public TPropertyDef<TCine_Trigger, TCine_Instant>, public TCineEventPool<TCine_Trigger>
{

	RTTI_DECLARE(TCine_Trigger, TCine_Instant) // FUNCTION: SHH 0x10783440 // FUNCTION: SHH 0x10783470 // FUNCTION: SHH 0x10783510 // FUNCTION: SHH 0x10783540


	// Starts as a normal trigger that also fires while skipping, and leaves the objects alone at the end.
	TCine_Trigger() { m_bUntrigger = false; m_bDontTriggerWhenSkipping = false; m_bUntriggerAtEndOfCutscene = false; } // FUNCTION: SHH 0x10783390
	TCine_Trigger(const TCine_Trigger& aCineTrigger) : TPropertyDef<TCine_Trigger, TCine_Instant>(aCineTrigger) { m_dTriggerObjects = aCineTrigger.m_dTriggerObjects; m_bUntrigger = aCineTrigger.m_bUntrigger; m_bDontTriggerWhenSkipping = aCineTrigger.m_bDontTriggerWhenSkipping; m_bUntriggerAtEndOfCutscene = aCineTrigger.m_bUntriggerAtEndOfCutscene; } // FUNCTION: SHH 0x10783620
	// Returns a copy of the event with the same objects and options.
	virtual TCine_Event* Duplicate() { return new TCine_Trigger(*this); } // FUNCTION: SHH 0x10783580
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:905
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType); // override, tcine_events.cpp:972
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType); // override, tcine_events.cpp:1009
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType); // override, tcine_events.cpp:1030
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType); // override, tcine_events.cpp:1056
	// Type number of trigger events, which is also stored in files.
	virtual int GetEventType() { return 20001; } // FUNCTION: SHH 0x10783700
	// Display name of trigger events.
	virtual TString GetDescription() { return TString("Trigger"); } // FUNCTION: SHH 0x10783720
	virtual TString GetValue(); // override, tcine_events.cpp:1069
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1085
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1122
	TArray<IInstancePtr<IObject> > m_dTriggerObjects; /* +0x020 */
	bool m_bObjectArrayContainsIDs; /* +0x040 */
	bool m_bUntrigger; /* +0x041 */
	bool m_bDontTriggerWhenSkipping; /* +0x042 */
	bool m_bUntriggerAtEndOfCutscene; /* +0x043 */
public:
	CINE_FACTORY_DECLARE(TCine_Trigger, TCine_Instant) // FUNCTION: SHH 0x10783560
	virtual void Prop_Serialize();
};




// Starts a named cinematic sequence on another object. With m_bRelative, the object is not moved to the start
// of the path first, and the time is not rewound.
struct TCine_SequenceTrigger : public TPropertyDef<TCine_SequenceTrigger, TCine_Instant>, public TCineEventPool<TCine_SequenceTrigger>
{

	RTTI_DECLARE(TCine_SequenceTrigger, TCine_Instant) // FUNCTION: SHH 0x107842b0 // FUNCTION: SHH 0x107842e0 // FUNCTION: SHH 0x10784380 // FUNCTION: SHH 0x107843b0


	// Starts with no object and no sequence name.
	TCine_SequenceTrigger() { m_pTriggerObject = 0; m_strSequenceName.Set(""); m_bRelative = false; } // FUNCTION: SHH 0x10784190
	TCine_SequenceTrigger(const TCine_SequenceTrigger& aCineTrigger) : TPropertyDef<TCine_SequenceTrigger, TCine_Instant>(aCineTrigger) { m_pTriggerObject = aCineTrigger.m_pTriggerObject; m_strSequenceName = aCineTrigger.m_strSequenceName; } // FUNCTION: SHH 0x10784490 // Original omits m_bRelative.
	// Returns a copy with the same object and sequence. The relative flag is not copied and is left unset.
	virtual TCine_Event* Duplicate() { return new TCine_SequenceTrigger(*this); } // FUNCTION: SHH 0x107843f0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1146
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType); // override, tcine_events.cpp:1179
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType); // override, tcine_events.cpp:1194
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType); // override, tcine_events.cpp:1207
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType); // override, tcine_events.cpp:1223
	// Type number of sequence triggers, which is also stored in files.
	virtual int GetEventType() { return 20002; } // FUNCTION: SHH 0x10784570
	// Display name of sequence triggers.
	virtual TString GetDescription() { return TString("Sequence Trigger"); } // FUNCTION: SHH 0x10784590
	virtual TString GetValue(); // override, tcine_events.cpp:1233
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1246
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1259
	TString m_strSequenceName; /* +0x020 */
	IInstancePtr<IObject> m_pTriggerObject; /* +0x024 */
	bool m_bObjectPointerContainsID; /* +0x028 */
	bool m_bRelative; /* +0x029 */
public:
	CINE_FACTORY_DECLARE(TCine_SequenceTrigger, TCine_Instant) // FUNCTION: SHH 0x107843d0
	virtual void Prop_Serialize();
};




// Plays an animation on the character that owns the cinematic. In the editor, it also drives the animation
// preview.
struct TCine_AnimationTrigger : public TPropertyDef<TCine_AnimationTrigger, TCine_Phase>, public TCineEventPool<TCine_AnimationTrigger>
{

	RTTI_DECLARE(TCine_AnimationTrigger, TCine_Phase) // FUNCTION: SHH 0x10784c00 // FUNCTION: SHH 0x10784c30 // FUNCTION: SHH 0x10784d60 // FUNCTION: SHH 0x10784d90


	// Starts with normal speed, no animation or blend time and -1 frames to skip, which fails an assert on use.
	TCine_AnimationTrigger() { m_strAnimationName.Set(""); m_fTweenSecs = 0.0f; m_nSkipFrames = -1; m_fScriptSpeedScale = 1.0f; m_bDisableAutomaticPlaybackSpeedAdjustment = false; } // FUNCTION: SHH 0x10784af0
	TCine_AnimationTrigger(const TCine_AnimationTrigger& aCineTrigger) : TPropertyDef<TCine_AnimationTrigger, TCine_Phase>(aCineTrigger) { m_strAnimationName = aCineTrigger.m_strAnimationName; m_fTweenSecs = aCineTrigger.m_fTweenSecs; m_nSkipFrames = aCineTrigger.m_nSkipFrames; m_fScriptSpeedScale = aCineTrigger.m_fScriptSpeedScale; m_bDisableAutomaticPlaybackSpeedAdjustment = aCineTrigger.m_bDisableAutomaticPlaybackSpeedAdjustment; } // FUNCTION: SHH 0x10784e70
	// Returns a copy of the event with the same animation and playback settings.
	virtual TCine_Event* Duplicate() { return new TCine_AnimationTrigger(*this); } // FUNCTION: SHH 0x10784dd0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1282
	// Type number of animation triggers, which is also stored in files.
	virtual int GetEventType() { return 10001; } // FUNCTION: SHH 0x10784f70
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 0.0f); } // FUNCTION: SHH 0x10784f90
	// Display name of animation triggers.
	virtual TString GetDescription() { return TString("Animation Trigger"); } // FUNCTION: SHH 0x10784fe0
	virtual TString GetValue(); // override, tcine_events.cpp:1305
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1313
	// Lets the event also run when the cinematic's time is set directly, so that the pose follows.
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10785020
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1429
	float GetAnimationTime() const; // tcine_events.cpp:1436
	bool UpdatePreview(IEntity* pOwner, float fBeginTime, float fEndTime); // tcine_events.cpp:1362

	// Returns the start time plus the animation's length, which is assumed to be 3 seconds at normal speed.
	virtual float GetEndTime() const { return GetAnimationTime() + m_fTime; } // FUNCTION: SHH 0x10785030
	TString m_strAnimationName; /* +0x020 */
	float m_fTweenSecs; /* +0x024 */
	int m_nSkipFrames; /* +0x028 */
	float m_fScriptSpeedScale; /* +0x02C */
	bool m_bDisableAutomaticPlaybackSpeedAdjustment; /* +0x030 */
	protected:
	void UpdateAnimationArray(TCinematic* pCinematic); // tcine_events.cpp:1512
	TArray<TString> m_aAnimationArray; /* +0x034 */
public:
	CINE_FACTORY_DECLARE(TCine_AnimationTrigger, TCine_Phase) // FUNCTION: SHH 0x10784db0
	virtual void OnPropChanged(TCinematic* pCinematic);
	virtual void Prop_Serialize();
};






// Meant to show a facial expression on a character for some time. It is still loaded and saved but shows
// nothing.
struct TCine_FacialTrigger : public TPropertyDef<TCine_FacialTrigger, TCine_Instant>, public TCineEventPool<TCine_FacialTrigger>
{

	RTTI_DECLARE(TCine_FacialTrigger, TCine_Instant) // FUNCTION: SHH 0x10785b80 // FUNCTION: SHH 0x10785bb0 // FUNCTION: SHH 0x10785c50 // FUNCTION: SHH 0x10785c80


	// Starts with no expression, a blend time of a quarter of a second and no duration.
	TCine_FacialTrigger() { m_strFacialName.Set(""); m_fTweenTime = 0.25f; m_fDuration = 0.0f; } // FUNCTION: SHH 0x10785ab0
	TCine_FacialTrigger(const TCine_FacialTrigger& aCineTrigger) : TPropertyDef<TCine_FacialTrigger, TCine_Instant>(aCineTrigger) { m_strFacialName = aCineTrigger.m_strFacialName; m_fTweenTime = aCineTrigger.m_fTweenTime; m_fDuration = aCineTrigger.m_fDuration; } // FUNCTION: SHH 0x10785d60
	// Returns a copy of the event with the same expression and times.
	virtual TCine_Event* Duplicate() { return new TCine_FacialTrigger(*this); } // FUNCTION: SHH 0x10785cc0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1544
	// Type number of facial triggers, which is also stored in files.
	virtual int GetEventType() { return 20003; } // FUNCTION: SHH 0x10785e30
	// Display name of facial triggers.
	virtual TString GetDescription() { return TString("Facial Trigger"); } // FUNCTION: SHH 0x10785e50
	virtual TString GetValue(); // override, tcine_events.cpp:1557
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1565
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1583
	TString m_strFacialName; /* +0x020 */
	float m_fTweenTime; /* +0x024 */
	float m_fDuration; /* +0x028 */
public:
	CINE_FACTORY_DECLARE(TCine_FacialTrigger, TCine_Instant) // FUNCTION: SHH 0x10785ca0
	virtual void Prop_Serialize();
};




// Meant to set the eyes, eyebrows, eyeballs and mouth of a character separately. It is still loaded and saved
// but shows nothing.
struct TCine_FacialTriggerExt : public TPropertyDef<TCine_FacialTriggerExt, TCine_Instant>, public TCineEventPool<TCine_FacialTriggerExt>
{

	RTTI_DECLARE(TCine_FacialTriggerExt, TCine_Instant) // FUNCTION: SHH 0x1077e850 // FUNCTION: SHH 0x1077e880 // FUNCTION: SHH 0x1077eb30 // FUNCTION: SHH 0x1077eb60
	TCine_FacialTriggerExt(); // tcine_events.cpp:1620
	TCine_FacialTriggerExt(const TCine_FacialTriggerExt& aCineTrigger); // tcine_events.cpp:1629



	// Returns a copy of the event with the same settings for all four face parts.
	virtual TCine_Event* Duplicate() { return new TCine_FacialTriggerExt(*this); } // FUNCTION: SHH 0x1077eba0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1638
	// Type number of extended facial triggers, which is also stored in files.
	virtual int GetEventType() { return 20006; } // FUNCTION: SHH 0x1077ec40
	// Display name of extended facial triggers.
	virtual TString GetDescription() { return TString("Extended Facial Trigger"); } // FUNCTION: SHH 0x1077ec60
	virtual TString GetValue(); // override, tcine_events.cpp:1694
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1702
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1739
	TString m_strEyes; /* +0x020 */
	TString m_strEyebrows; /* +0x024 */
	TString m_strEyeballs; /* +0x028 */
	TString m_strMouth; /* +0x02C */
	float m_fTweenEyes; /* +0x030 */
	float m_fTweenEyebrows; /* +0x034 */
	float m_fTweenEyeballs; /* +0x038 */
	float m_fTweenMouth; /* +0x03C */
	float m_fHoldEyes; /* +0x040 */
	float m_fHoldEyebrows; /* +0x044 */
	float m_fHoldEyeballs; /* +0x048 */
	float m_fHoldMouth; /* +0x04C */
	float m_fWeightEyes; /* +0x050 */
	float m_fWeightEyebrows; /* +0x054 */
	float m_fWeightEyeballs; /* +0x058 */
	float m_fWeightMouth; /* +0x05C */
	short m_nPriorityEyes; /* +0x060 */
	short m_nPriorityEyebrows; /* +0x062 */
	short m_nPriorityEyeballs; /* +0x064 */
	short m_nPriorityMouth; /* +0x066 */
public:
	CINE_FACTORY_DECLARE(TCine_FacialTriggerExt, TCine_Instant) // FUNCTION: SHH 0x1077eb80
	virtual void Prop_Serialize();
};









// Sets the camera's field of view in degrees.
struct TCine_FOV : public TPropertyDef<TCine_FOV, TCine_Interp>, public TCineEventPool<TCine_FOV>
{

	RTTI_DECLARE(TCine_FOV, TCine_Interp) // FUNCTION: SHH 0x1077edc0 // FUNCTION: SHH 0x1077edf0 // FUNCTION: SHH 0x1077ef20 // FUNCTION: SHH 0x1077ef50
	TCine_FOV(); // tcine_events.cpp:1786



	TCine_FOV(const TCine_FOV& aCineFOV) : TPropertyDef<TCine_FOV, TCine_Interp>(aCineFOV) { m_fFOV = aCineFOV.m_fFOV; }
	// Returns a copy of the field of view event, which gets its own ID when it is added.
	virtual TCine_Event* Duplicate() { return new TCine_FOV(*this); } // FUNCTION: SHH 0x1077ef90
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1798
	// Type number of field of view events, which is also stored in files.
	virtual int GetEventType() { return 1003; } // FUNCTION: SHH 0x1077f060
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 1.0f); } // FUNCTION: SHH 0x1077f080
	// Display name of field of view events.
	virtual TString GetDescription() { return TString("FOV"); } // FUNCTION: SHH 0x1077f0d0
	virtual TString GetValue() { return TString("%0.2f%s", m_fFOV, m_bHoldToNextEvent ? " [Hold]" : ""); } // FUNCTION: SHH 0x1077f110
	// Returns true, but nothing asks these events: the field of view is applied on every change of the time.
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x1077f190
	virtual float GetFOV() { return m_fFOV; } // FUNCTION: SHH 0x1077f1a0
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1791
	float m_fFOV; /* +0x028 */
public:
	CINE_FACTORY_DECLARE(TCine_FOV, TCine_Interp) // FUNCTION: SHH 0x1077ef70
	virtual void Prop_Serialize();
};




// Slows down or speeds up the whole game while the cinematic plays. 1 is normal speed. It has no effect while a
// cutscene is being skipped.
struct TCine_TimeScale : public TPropertyDef<TCine_TimeScale, TCine_Interp>, public TCineEventPool<TCine_TimeScale>
{

	RTTI_DECLARE(TCine_TimeScale, TCine_Interp) // FUNCTION: SHH 0x10786d70 // FUNCTION: SHH 0x10786da0 // FUNCTION: SHH 0x10786e40 // FUNCTION: SHH 0x10786e70



	TCine_TimeScale() : m_fTimeScale(1.0f) {}
	TCine_TimeScale(const TCine_TimeScale& aCineTimeScale) : TPropertyDef<TCine_TimeScale, TCine_Interp>(aCineTimeScale) { m_fTimeScale = aCineTimeScale.m_fTimeScale; }
	// Returns a copy of the time scale event, which gets its own ID when it is added.
	virtual TCine_Event* Duplicate() { return new TCine_TimeScale(*this); } // FUNCTION: SHH 0x10786eb0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1833
	// Type number of time scale events, which is also stored in files.
	virtual int GetEventType() { return 1006; } // FUNCTION: SHH 0x10786f80
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 0.5f); } // FUNCTION: SHH 0x10786fa0
	// Display name of time scale events.
	virtual TString GetDescription() { return TString("TimeScale"); } // FUNCTION: SHH 0x10786ff0
	virtual TString GetValue() { return TString("%0.2f%s", m_fTimeScale, m_bHoldToNextEvent ? " [Hold]" : ""); } // FUNCTION: SHH 0x10787030
	// Returns true, but nothing asks these events: the time scale is applied on every change of the time.
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x107870b0
	virtual float GetTimeScale() { return m_fTimeScale; } // FUNCTION: SHH 0x107870c0
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1826
	float m_fTimeScale; /* +0x028 */
public:
	CINE_FACTORY_DECLARE(TCine_TimeScale, TCine_Interp) // FUNCTION: SHH 0x10786e90
	virtual void Prop_Serialize();
};





// Sets the object's opacity from 0 to 1. The cinematic blends it between events.
struct TCine_Alpha : public TPropertyDef<TCine_Alpha, TCine_Interp>, public TCineEventPool<TCine_Alpha>
{

	RTTI_DECLARE(TCine_Alpha, TCine_Interp) // FUNCTION: SHH 0x10787640 // FUNCTION: SHH 0x10787670 // FUNCTION: SHH 0x10787710 // FUNCTION: SHH 0x10787740



	TCine_Alpha() : m_fAlpha(1.0f) {}
	TCine_Alpha(const TCine_Alpha& aCineAlpha) : TPropertyDef<TCine_Alpha, TCine_Interp>(aCineAlpha) { m_fAlpha = aCineAlpha.m_fAlpha; }
	// Returns a copy of the alpha event, which gets its own ID when it is added.
	virtual TCine_Event* Duplicate() { return new TCine_Alpha(*this); } // FUNCTION: SHH 0x10787780
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1868
	// Type number of alpha events, which is also stored in files.
	virtual int GetEventType() { return 1007; } // FUNCTION: SHH 0x10787850
	virtual TRGB GetColor() { return TRGB(1.0f, 0.0f, 1.0f); } // FUNCTION: SHH 0x10787870
	// Display name of alpha events.
	virtual TString GetDescription() { return TString("Alpha"); } // FUNCTION: SHH 0x107878c0
	virtual TString GetValue() { return TString("%0.2f%s", m_fAlpha, m_bHoldToNextEvent ? " [Hold]" : ""); } // FUNCTION: SHH 0x10787900
	// Returns true, but nothing asks alpha events: the alpha is read from the cinematic's time when needed.
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10787980
	virtual float GetAlpha() { return m_fAlpha; } // FUNCTION: SHH 0x10787990
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1861
	float m_fAlpha; /* +0x028 */
public:
	CINE_FACTORY_DECLARE(TCine_Alpha, TCine_Interp) // FUNCTION: SHH 0x10787760
	virtual void Prop_Serialize();
};





// Covers the whole screen with a color. Alpha 0 shows the picture and alpha 1 hides it.
struct TCine_Fade : public TPropertyDef<TCine_Fade, TCine_Interp>, public TCineEventPool<TCine_Fade>
{

	RTTI_DECLARE(TCine_Fade, TCine_Interp) // FUNCTION: SHH 0x10787f70 // FUNCTION: SHH 0x10787fa0 // FUNCTION: SHH 0x10788040 // FUNCTION: SHH 0x10788070


	// Starts with a transparent black, so the picture is fully visible.
	TCine_Fade() { m_rgbaColor.Set(0.0f, 0.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x10787ed0
	TCine_Fade(const TCine_Fade& aCineFade) : TPropertyDef<TCine_Fade, TCine_Interp>(aCineFade) { m_rgbaColor = aCineFade.m_rgbaColor; }
	// Returns a copy of the fade event, which gets its own ID when it is added.
	virtual TCine_Event* Duplicate() { return new TCine_Fade(*this); } // FUNCTION: SHH 0x107880b0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1903
	// Type number of fade events, which is also stored in files.
	virtual int GetEventType() { return 1004; } // FUNCTION: SHH 0x107881a0
	virtual TRGB GetColor() { return TRGB(0.0f, 0.5f, 0.0f); } // FUNCTION: SHH 0x107881c0
	// Display name of fade events.
	virtual TString GetDescription() { return TString("Fade"); } // FUNCTION: SHH 0x10788210
	virtual TString GetValue() { return TString("(%0.2f, %0.2f, %0.2f, %0.2f)%s", m_rgbaColor.r, m_rgbaColor.g, m_rgbaColor.b, m_rgbaColor.a, m_bHoldToNextEvent ? " [Hold]" : ""); } // FUNCTION: SHH 0x10788250
	// Marks fades as safe to jog, although the fade list draws nothing when the time is set directly.
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10788310
	virtual TRGBA GetFade() { return m_rgbaColor; } // FUNCTION: SHH 0x10788320
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1896
	TRGBA m_rgbaColor; /* +0x028 */
public:
	CINE_FACTORY_DECLARE(TCine_Fade, TCine_Interp) // FUNCTION: SHH 0x10788090
	virtual void Prop_Serialize();
};




// Drops the render offset that smooths the character's motion, for example at a hard cut. It has no Duplicate()
// of its own, so copying a cinematic that holds one raises an assert.
struct TCine_CharInterpReset : public TPropertyDef<TCine_CharInterpReset, TCine_Instant>, public TCineEventPool<TCine_CharInterpReset>
{

	RTTI_DECLARE(TCine_CharInterpReset, TCine_Instant) // FUNCTION: SHH 0x107888d0 // FUNCTION: SHH 0x10788900 // FUNCTION: SHH 0x107889a0 // FUNCTION: SHH 0x107889d0



	TCine_CharInterpReset() {}
	TCine_CharInterpReset(const TCine_CharInterpReset&);
	// Type number of interpolation resets, which is also stored in files.
	virtual int GetEventType() { return 20004; } // FUNCTION: SHH 0x10788a10
	// Display name of interpolation resets.
	virtual TString GetDescription() { return TString("Char. Interp. Reset"); } // FUNCTION: SHH 0x10788a30
	virtual TString GetValue() { return TString(""); } // FUNCTION: SHH 0x10788a70
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1932
	// Always returns false, because the event has no data to compare.
	virtual bool IsEventDataEqual(TCine_Event* pEvent) { return false; } // FUNCTION: SHH 0x10788ab0
public:
	CINE_FACTORY_DECLARE(TCine_CharInterpReset, TCine_Interp) // FUNCTION: SHH 0x107889f0
	virtual void Prop_Serialize();
};

// Speaks a dialogue line chosen by type, speaker, listener and line tag. It can freeze the cinematic while the
// line plays and let the dialogue engine control the camera.
struct TCine_Dialog : public TPropertyDef<TCine_Dialog, TCine_Instant>, public TCineEventPool<TCine_Dialog>
{

	RTTI_DECLARE(TCine_Dialog, TCine_Instant) // FUNCTION: SHH 0x10788fd0 // FUNCTION: SHH 0x10789000 // FUNCTION: SHH 0x107890a0 // FUNCTION: SHH 0x107890d0


	// Starts with the cutscene dialogue type "CIN" and no tags. Neither the freeze nor the dialogue camera is
	// on.
	TCine_Dialog() : m_strType("CIN") { m_bFreezeCinematic = false; m_bUseDialogueEngineCamera = false; m_nPlayingThread = 0; } // FUNCTION: SHH 0x10788ee0









	// Copies the type, tags and options of another event, but not the line it is playing, so that the copy can
	// start its own.
	TCine_Dialog(const TCine_Dialog& aCineDialog) : TPropertyDef<TCine_Dialog, TCine_Instant>(aCineDialog), m_strType(aCineDialog.m_strType), m_strSpeakerTag(aCineDialog.m_strSpeakerTag), m_strListenerTag(aCineDialog.m_strListenerTag), m_strLineTag(aCineDialog.m_strLineTag) { m_bFreezeCinematic = aCineDialog.m_bFreezeCinematic; m_bUseDialogueEngineCamera = aCineDialog.m_bUseDialogueEngineCamera; m_nPlayingThread = 0; } // FUNCTION: SHH 0x107891b0




	// Returns a copy of the event that is not playing a line yet.
	virtual TCine_Event* Duplicate() { return new TCine_Dialog(*this); } // FUNCTION: SHH 0x10789110
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1970
	// Type number of dialogue events, which is also stored in files.
	virtual int GetEventType() { return 20005; } // FUNCTION: SHH 0x107892d0
	// Display name of dialogue events.
	virtual TString GetDescription() { return TString("Dialog"); } // FUNCTION: SHH 0x107892f0
	virtual TString GetValue(); // override, tcine_events.cpp:2035
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1992
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:2028
	TString m_strType; /* +0x020 */
	TString m_strSpeakerTag; /* +0x024 */
	TString m_strListenerTag; /* +0x028 */
	TString m_strLineTag; /* +0x02C */
	bool m_bFreezeCinematic; /* +0x030 */
	bool m_bUseDialogueEngineCamera; /* +0x031 */
	int m_nPlayingThread; /* +0x034 */
	static bool b_dummy_world_load;
public:
	CINE_FACTORY_DECLARE(TCine_Dialog, TCine_Instant) // FUNCTION: SHH 0x107890f0
	virtual void Prop_Serialize();
};








// Ghosts the object, which hides it and stops its updates and collision, or brings it back.
struct TCine_Ghost : public TPropertyDef<TCine_Ghost, TCine_Instant>, public TCineEventPool<TCine_Ghost>
{

	RTTI_DECLARE(TCine_Ghost, TCine_Instant) // FUNCTION: SHH 0x107898e0 // FUNCTION: SHH 0x10789910 // FUNCTION: SHH 0x107899b0 // FUNCTION: SHH 0x107899e0



	TCine_Ghost() : m_bUnghost(false) {}
	TCine_Ghost(const TCine_Ghost& aCineTrigger) : TPropertyDef<TCine_Ghost, TCine_Instant>(aCineTrigger) { m_bUnghost = aCineTrigger.m_bUnghost; }
	// Returns a copy of the event that ghosts or unghosts in the same way.
	virtual TCine_Event* Duplicate() { return new TCine_Ghost(*this); } // FUNCTION: SHH 0x10789a20
	virtual void Serialize(TArchive& aArchive) { TCine_Event::Serialize(aArchive); aArchive << m_bUnghost; } // FUNCTION: SHH 0x10789af0
	// Type number of ghost events, which is also stored in files.
	virtual int GetEventType() { return 20007; } // FUNCTION: SHH 0x10789b30
	// Display name of ghost events.
	virtual TString GetDescription() { return TString("Ghost"); } // FUNCTION: SHH 0x10789b50
	virtual TString GetValue(); // override, tcine_events.cpp:2091
	virtual bool DoEvent(IObject* pObject, float fBeginTime, float fEndTime); // override, tcine_events.cpp:2107
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:2100
	bool m_bUnghost; /* +0x020 */
public:
	CINE_FACTORY_DECLARE(TCine_Ghost, TCine_Instant) // FUNCTION: SHH 0x10789a00
	virtual void Prop_Serialize();
};




// Switches the object to another of its cinematic sequences, at random or when an enabler is on. The option to
// reset the spline time is stored but has no effect.
struct TCine_SequenceSwitch : public TPropertyDef<TCine_SequenceSwitch, TCine_Instant>, public TCineEventPool<TCine_SequenceSwitch>
{

	RTTI_DECLARE(TCine_SequenceSwitch, TCine_Instant) // FUNCTION: SHH 0x1078a190 // FUNCTION: SHH 0x1078a1c0 // FUNCTION: SHH 0x1078a260 // FUNCTION: SHH 0x1078a290


	// Starts with probability 0 and no enabler, so the switch does not happen until one of them is set.
	TCine_SequenceSwitch() { m_fProbability = 0.0f; m_pEnabler = 0; m_bResetSplineTime = false; } // FUNCTION: SHH 0x1078a070
	TCine_SequenceSwitch(const TCine_SequenceSwitch& aCineEvent) : TPropertyDef<TCine_SequenceSwitch, TCine_Instant>(aCineEvent) { m_fProbability = aCineEvent.m_fProbability; m_pEnabler = aCineEvent.m_pEnabler; m_bResetSplineTime = aCineEvent.m_bResetSplineTime; } // FUNCTION: SHH 0x1078a370 // Original omits m_strSequence.
	// Returns a copy with the same probability and enabler. The sequence name is not copied and stays empty.
	virtual TCine_Event* Duplicate() { return new TCine_SequenceSwitch(*this); } // FUNCTION: SHH 0x1078a2d0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:2137
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType); // override, tcine_events.cpp:2160
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType); // override, tcine_events.cpp:2175
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType); // override, tcine_events.cpp:2188
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType); // override, tcine_events.cpp:2204
	// Type number of sequence switches, which is also stored in files.
	virtual int GetEventType() { return 20008; } // FUNCTION: SHH 0x1078a470
	// Display name of sequence switches.
	virtual TString GetDescription() { return TString("Sequence Switch"); } // FUNCTION: SHH 0x1078a490
	virtual TString GetValue(); // override, tcine_events.cpp:2214
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:2223
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:2243
	TString m_strSequence; /* +0x020 */
	float m_fProbability; /* +0x024 */
	bool m_bResetSplineTime; /* +0x028 */
	IInstancePtr<IEnabler> m_pEnabler; /* +0x02C */
	bool m_bObjectPointerContainsID; /* +0x030 */
	protected:
	void UpdateSequenceArray(TCinematic* pCinematic); // tcine_events.cpp:2271
	TArray<TString> m_aSequenceArray; /* +0x034 */
public:
	CINE_FACTORY_DECLARE(TCine_SequenceSwitch, TCine_Instant) // FUNCTION: SHH 0x1078a2b0
	virtual void OnPropChanged(TCinematic* pCinematic);
	virtual void Prop_Serialize();
};


































// Base of the events that shift one kind of texture on a surface. It has no type number of its own, so only the
// derived classes can be placed in a cinematic.
struct TCine_ScrollingTexturePosition : public TPropertyDef<TCine_ScrollingTexturePosition, TCine_Interp>
{

	RTTI_DECLARE(TCine_ScrollingTexturePosition, TCine_Interp) // FUNCTION: SHH 0x1078ae70 // FUNCTION: SHH 0x1078ab10 // FUNCTION: SHH 0x1078aea0 // FUNCTION: SHH 0x1078aed0




	// Starts without an offset.
	TCine_ScrollingTexturePosition() : m_Position(0.0f, 0.0f) {} // FUNCTION: SHH 0x10794ad0




	TCine_ScrollingTexturePosition(const TCine_ScrollingTexturePosition& aPosition) : TPropertyDef<TCine_ScrollingTexturePosition, TCine_Interp>(aPosition) { m_Position = aPosition.m_Position; }



	// Returns a copy as the base type. The derived classes return their own type instead.
	virtual TCine_Event* Duplicate() { return new TCine_ScrollingTexturePosition(*this); } // FUNCTION: SHH 0x1078af10
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:2308
	virtual TString GetValue(); // override, tcine_events.cpp:2326
	TVector2 m_Position; /* +0x028 */
public:
	CINE_FACTORY_DECLARE(TCine_ScrollingTexturePosition, TCine_Interp) // FUNCTION: SHH 0x1078aef0
	virtual void Prop_Serialize();
};











// Base of the events that rotate one kind of texture on a surface. Only the derived classes can be placed in a
// cinematic.
struct TCine_ScrollingTextureRotation : public TPropertyDef<TCine_ScrollingTextureRotation, TCine_Interp>
{

	RTTI_DECLARE(TCine_ScrollingTextureRotation, TCine_Interp) // FUNCTION: SHH 0x1078d000 // FUNCTION: SHH 0x1078ccc0 // FUNCTION: SHH 0x1078d030 // FUNCTION: SHH 0x1078d060





	TCine_ScrollingTextureRotation() : m_Angle(0.0f) {}




	TCine_ScrollingTextureRotation(const TCine_ScrollingTextureRotation& aPosition) : TPropertyDef<TCine_ScrollingTextureRotation, TCine_Interp>(aPosition) { m_Angle = aPosition.m_Angle; }



	// Returns a copy as the base type, with the same angle. The derived classes return their own type instead.
	virtual TCine_Event* Duplicate() { return new TCine_ScrollingTextureRotation(*this); } // FUNCTION: SHH 0x1078d0a0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:2358
	virtual TString GetValue(); // override, tcine_events.cpp:2376
	float m_Angle; /* +0x028 */
public:
	CINE_FACTORY_DECLARE(TCine_ScrollingTextureRotation, TCine_Interp) // FUNCTION: SHH 0x1078d080
	virtual void Prop_Serialize();
};











// Base of the events that scale one kind of texture on a surface. Only the derived classes can be placed in a
// cinematic.
struct TCine_ScrollingTextureScale : public TPropertyDef<TCine_ScrollingTextureScale, TCine_Interp>
{

	RTTI_DECLARE(TCine_ScrollingTextureScale, TCine_Interp) // FUNCTION: SHH 0x1078f140 // FUNCTION: SHH 0x1078ede0 // FUNCTION: SHH 0x1078f170 // FUNCTION: SHH 0x1078f1a0




	// Starts at the texture's normal size.
	TCine_ScrollingTextureScale() : m_Scale(1.0f, 1.0f) {} // FUNCTION: SHH 0x10795040




	TCine_ScrollingTextureScale(const TCine_ScrollingTextureScale& aPosition) : TPropertyDef<TCine_ScrollingTextureScale, TCine_Interp>(aPosition) { m_Scale = aPosition.m_Scale; }



	// Returns a copy as the base type, with the same scale. The derived classes return their own type instead.
	virtual TCine_Event* Duplicate() { return new TCine_ScrollingTextureScale(*this); } // FUNCTION: SHH 0x1078f1e0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:2407
	virtual TString GetValue(); // override, tcine_events.cpp:2425
	TVector2 m_Scale; /* +0x028 */
public:
	CINE_FACTORY_DECLARE(TCine_ScrollingTextureScale, TCine_Interp) // FUNCTION: SHH 0x1078f1c0
	virtual void Prop_Serialize();
};














// Shifts the diffuse texture of a surface.
struct TCine_DiffusePosition : public TPropertyDef<TCine_DiffusePosition, TCine_ScrollingTexturePosition>, public TCineEventPool<TCine_DiffusePosition>
{

	RTTI_DECLARE(TCine_DiffusePosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078aa40 // FUNCTION: SHH 0x1078aa70 // FUNCTION: SHH 0x1078abb0 // FUNCTION: SHH 0x1078abe0



	// Returns a copy of the event with the same diffuse texture offset.
	virtual TCine_Event* Duplicate() { return new TCine_DiffusePosition(*this); } // FUNCTION: SHH 0x1078ac20


	// Type number of diffuse texture offsets, which is also stored in files.
	virtual int GetEventType() { return 30001; } // FUNCTION: SHH 0x1078ad00
	virtual TString GetDescription() { return TString("Diffuse Position"); } // FUNCTION: SHH 0x1078ad20
	virtual TRGB GetColor() { return TRGB(1.0f, 0.9176470637321472f, 0.0f); } // FUNCTION: SHH 0x1078ad60
public:
	CINE_FACTORY_DECLARE(TCine_DiffusePosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078ac00
};




// Shifts the specular texture of a surface.
struct TCine_SpecularPosition : public TPropertyDef<TCine_SpecularPosition, TCine_ScrollingTexturePosition>, public TCineEventPool<TCine_SpecularPosition>
{

	RTTI_DECLARE(TCine_SpecularPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078b720 // FUNCTION: SHH 0x1078b750 // FUNCTION: SHH 0x1078b7f0 // FUNCTION: SHH 0x1078b820



	// Returns a copy of the event with the same specular texture offset.
	virtual TCine_Event* Duplicate() { return new TCine_SpecularPosition(*this); } // FUNCTION: SHH 0x1078b860


	// Type number of specular texture offsets, which is also stored in files.
	virtual int GetEventType() { return 30004; } // FUNCTION: SHH 0x1078b940
	virtual TString GetDescription() { return TString("Specular Position"); } // FUNCTION: SHH 0x1078b960
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 0.11764705926179886f); } // FUNCTION: SHH 0x1078b9a0
public:
	CINE_FACTORY_DECLARE(TCine_SpecularPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078b840
};




// Shifts the normal map of a surface.
struct TCine_NormalPosition : public TPropertyDef<TCine_NormalPosition, TCine_ScrollingTexturePosition>, public TCineEventPool<TCine_NormalPosition>
{

	RTTI_DECLARE(TCine_NormalPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078be10 // FUNCTION: SHH 0x1078be40 // FUNCTION: SHH 0x1078bee0 // FUNCTION: SHH 0x1078bf10



	// Returns a copy of the event with the same normal map offset.
	virtual TCine_Event* Duplicate() { return new TCine_NormalPosition(*this); } // FUNCTION: SHH 0x1078bf50


	// Type number of normal map offsets, which is also stored in files.
	virtual int GetEventType() { return 30007; } // FUNCTION: SHH 0x1078c030
	virtual TString GetDescription() { return TString("Normal Position"); } // FUNCTION: SHH 0x1078c050
	virtual TRGB GetColor() { return TRGB(0.0f, 0.4000000059604645f, 1.0f); } // FUNCTION: SHH 0x1078c090
public:
	CINE_FACTORY_DECLARE(TCine_NormalPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078bf30
};




// Shifts the alpha texture of a surface.
struct TCine_AlphaPosition : public TPropertyDef<TCine_AlphaPosition, TCine_ScrollingTexturePosition>, public TCineEventPool<TCine_AlphaPosition>
{

	RTTI_DECLARE(TCine_AlphaPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078c500 // FUNCTION: SHH 0x1078c530 // FUNCTION: SHH 0x1078c5d0 // FUNCTION: SHH 0x1078c600



	// Returns a copy of the event with the same alpha texture offset.
	virtual TCine_Event* Duplicate() { return new TCine_AlphaPosition(*this); } // FUNCTION: SHH 0x1078c640


	// Type number of alpha texture offsets, which is also stored in files.
	virtual int GetEventType() { return 30010; } // FUNCTION: SHH 0x1078c720
	virtual TString GetDescription() { return TString("Alpha Position"); } // FUNCTION: SHH 0x1078c740
	virtual TRGB GetColor() { return TRGB(1.0f, 0.21176470816135406f, 0.0f); } // FUNCTION: SHH 0x1078c780
public:
	CINE_FACTORY_DECLARE(TCine_AlphaPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078c620
};




// Rotates the diffuse texture of a surface.
struct TCine_DiffuseRotation : public TPropertyDef<TCine_DiffuseRotation, TCine_ScrollingTextureRotation>, public TCineEventPool<TCine_DiffuseRotation>
{

	RTTI_DECLARE(TCine_DiffuseRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078cbf0 // FUNCTION: SHH 0x1078cc20 // FUNCTION: SHH 0x1078cd60 // FUNCTION: SHH 0x1078cd90



	// Returns a copy of the event with the same diffuse texture angle.
	virtual TCine_Event* Duplicate() { return new TCine_DiffuseRotation(*this); } // FUNCTION: SHH 0x1078cdd0


	// Type number of diffuse texture rotations, which is also stored in files.
	virtual int GetEventType() { return 30002; } // FUNCTION: SHH 0x1078ceb0
	virtual TString GetDescription() { return TString("Diffuse Rotation"); } // FUNCTION: SHH 0x1078ced0
	virtual TRGB GetColor() { return TRGB(0.8588235378265381f, 0.7882353067398071f, 0.0f); } // FUNCTION: SHH 0x1078cf10
public:
	CINE_FACTORY_DECLARE(TCine_DiffuseRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078cdb0
};




// Rotates the specular texture of a surface.
struct TCine_SpecularRotation : public TPropertyDef<TCine_SpecularRotation, TCine_ScrollingTextureRotation>, public TCineEventPool<TCine_SpecularRotation>
{

	RTTI_DECLARE(TCine_SpecularRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078d8a0 // FUNCTION: SHH 0x1078d8d0 // FUNCTION: SHH 0x1078d970 // FUNCTION: SHH 0x1078d9a0



	// Returns a copy of the event with the same specular texture angle.
	virtual TCine_Event* Duplicate() { return new TCine_SpecularRotation(*this); } // FUNCTION: SHH 0x1078d9e0


	// Type number of specular texture rotations, which is also stored in files.
	virtual int GetEventType() { return 30005; } // FUNCTION: SHH 0x1078dac0
	virtual TString GetDescription() { return TString("Specular Rotation"); } // FUNCTION: SHH 0x1078dae0
	virtual TRGB GetColor() { return TRGB(0.0f, 0.7647058963775635f, 0.09019608050584793f); } // FUNCTION: SHH 0x1078db20
public:
	CINE_FACTORY_DECLARE(TCine_SpecularRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078d9c0
};




// Rotates the normal map of a surface.
struct TCine_NormalRotation : public TPropertyDef<TCine_NormalRotation, TCine_ScrollingTextureRotation>, public TCineEventPool<TCine_NormalRotation>
{

	RTTI_DECLARE(TCine_NormalRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078df70 // FUNCTION: SHH 0x1078dfa0 // FUNCTION: SHH 0x1078e040 // FUNCTION: SHH 0x1078e070



	// Returns a copy of the event with the same normal map angle.
	virtual TCine_Event* Duplicate() { return new TCine_NormalRotation(*this); } // FUNCTION: SHH 0x1078e0b0


	// Type number of normal map rotations, which is also stored in files.
	virtual int GetEventType() { return 30008; } // FUNCTION: SHH 0x1078e190
	virtual TString GetDescription() { return TString("Normal Rotation"); } // FUNCTION: SHH 0x1078e1b0
	virtual TRGB GetColor() { return TRGB(0.0f, 0.03921568766236305f, 0.8117647171020508f); } // FUNCTION: SHH 0x1078e1f0
public:
	CINE_FACTORY_DECLARE(TCine_NormalRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078e090
};




// Rotates the alpha texture of a surface.
struct TCine_AlphaRotation : public TPropertyDef<TCine_AlphaRotation, TCine_ScrollingTextureRotation>, public TCineEventPool<TCine_AlphaRotation>
{

	RTTI_DECLARE(TCine_AlphaRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078e640 // FUNCTION: SHH 0x1078e670 // FUNCTION: SHH 0x1078e710 // FUNCTION: SHH 0x1078e740



	// Returns a copy of the event with the same alpha texture angle.
	virtual TCine_Event* Duplicate() { return new TCine_AlphaRotation(*this); } // FUNCTION: SHH 0x1078e780


	// Type number of alpha texture rotations, which is also stored in files.
	virtual int GetEventType() { return 30011; } // FUNCTION: SHH 0x1078e860
	virtual TString GetDescription() { return TString("Alpha Rotation"); } // FUNCTION: SHH 0x1078e880
	virtual TRGB GetColor() { return TRGB(0.8117647171020508f, 0.1725490242242813f, 0.0f); } // FUNCTION: SHH 0x1078e8c0
public:
	CINE_FACTORY_DECLARE(TCine_AlphaRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078e760
};






// Scales the diffuse texture of a surface.
struct TCine_DiffuseScale : public TPropertyDef<TCine_DiffuseScale, TCine_ScrollingTextureScale>, public TCineEventPool<TCine_DiffuseScale>
{

	RTTI_DECLARE(TCine_DiffuseScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x1078ed10 // FUNCTION: SHH 0x1078ed40 // FUNCTION: SHH 0x1078ee80 // FUNCTION: SHH 0x1078eeb0



	// Returns a copy of the event with the same diffuse texture scale.
	virtual TCine_Event* Duplicate() { return new TCine_DiffuseScale(*this); } // FUNCTION: SHH 0x1078eef0


	// Type number of diffuse texture scales, which is also stored in files.
	virtual int GetEventType() { return 30003; } // FUNCTION: SHH 0x1078efd0
	virtual TString GetDescription() { return TString("Diffuse Scale"); } // FUNCTION: SHH 0x1078eff0
	virtual TRGB GetColor() { return TRGB(0.6823529601097107f, 0.6274510025978088f, 0.0f); } // FUNCTION: SHH 0x1078f030
public:
	CINE_FACTORY_DECLARE(TCine_DiffuseScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x1078eed0
};




// Scales the specular texture of a surface.
struct TCine_SpecularScale : public TPropertyDef<TCine_SpecularScale, TCine_ScrollingTextureScale>, public TCineEventPool<TCine_SpecularScale>
{

	RTTI_DECLARE(TCine_SpecularScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x1078f9f0 // FUNCTION: SHH 0x1078fa20 // FUNCTION: SHH 0x1078fac0 // FUNCTION: SHH 0x1078faf0



	// Returns a copy of the event with the same specular texture scale.
	virtual TCine_Event* Duplicate() { return new TCine_SpecularScale(*this); } // FUNCTION: SHH 0x1078fb30


	// Type number of specular texture scales, which is also stored in files.
	virtual int GetEventType() { return 30006; } // FUNCTION: SHH 0x1078fc10
	virtual TString GetDescription() { return TString("Specular Scale"); } // FUNCTION: SHH 0x1078fc30
	virtual TRGB GetColor() { return TRGB(0.0f, 0.5647059082984924f, 0.06666667014360428f); } // FUNCTION: SHH 0x1078fc70
public:
	CINE_FACTORY_DECLARE(TCine_SpecularScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x1078fb10
};




// Scales the normal map of a surface.
struct TCine_NormalScale : public TPropertyDef<TCine_NormalScale, TCine_ScrollingTextureScale>, public TCineEventPool<TCine_NormalScale>
{

	RTTI_DECLARE(TCine_NormalScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x107900e0 // FUNCTION: SHH 0x10790110 // FUNCTION: SHH 0x107901b0 // FUNCTION: SHH 0x107901e0



	// Returns a copy of the event with the same normal map scale.
	virtual TCine_Event* Duplicate() { return new TCine_NormalScale(*this); } // FUNCTION: SHH 0x10790220


	// Type number of normal map scales, which is also stored in files.
	virtual int GetEventType() { return 30009; } // FUNCTION: SHH 0x10790300
	virtual TString GetDescription() { return TString("Normal Scale"); } // FUNCTION: SHH 0x10790320
	virtual TRGB GetColor() { return TRGB(0.09803921729326248f, 0.0f, 0.6000000238418579f); } // FUNCTION: SHH 0x10790360
public:
	CINE_FACTORY_DECLARE(TCine_NormalScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x10790200
};




// Scales the alpha texture of a surface.
struct TCine_AlphaScale : public TPropertyDef<TCine_AlphaScale, TCine_ScrollingTextureScale>, public TCineEventPool<TCine_AlphaScale>
{

	RTTI_DECLARE(TCine_AlphaScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x107907d0 // FUNCTION: SHH 0x10790800 // FUNCTION: SHH 0x107908a0 // FUNCTION: SHH 0x107908d0



	// Returns a copy of the event with the same alpha texture scale.
	virtual TCine_Event* Duplicate() { return new TCine_AlphaScale(*this); } // FUNCTION: SHH 0x10790910


	// Type number of alpha texture scales, which is also stored in files.
	virtual int GetEventType() { return 30012; } // FUNCTION: SHH 0x107909f0
	virtual TString GetDescription() { return TString("Alpha Scale"); } // FUNCTION: SHH 0x10790a10
	virtual TRGB GetColor() { return TRGB(0.529411792755127f, 0.11372549086809158f, 0.0f); } // FUNCTION: SHH 0x10790a50
public:
	CINE_FACTORY_DECLARE(TCine_AlphaScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x107908f0
};
// Data that all events share: the next free ID, the events by ID, the editor's step and the default events.
struct TCine_EventPersistent
{
	TCine_EventPersistent();
	~TCine_EventPersistent();

	int m_nNextID;
	THash<TCine_Event*> m_aEventIDMap;
	float m_fMul;
	// The PC build keeps a default event for each registered factory item.
	TArray<TCine_Event*> m_aDefaultCineEventArray;
};

enum EScrollingTexturesEvents
{
	cineScrollingTexturesBegin = 30000,
	cineDiffusePosition = 30001,
	cineDiffuseRotation = 30002,
	cineDiffuseScale = 30003,
	cineSpecularPosition = 30004,
	cineSpecularRotation = 30005,
	cineSpecularScale = 30006,
	cineNormalPosition = 30007,
	cineNormalRotation = 30008,
	cineNormalScale = 30009,
	cineAlphaPosition = 30010,
	cineAlphaRotation = 30011,
	cineAlphaScale = 30012,
	cineScrollingTexturesEnd = 30013
};

#endif
