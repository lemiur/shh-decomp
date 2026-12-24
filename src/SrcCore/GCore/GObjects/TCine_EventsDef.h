#ifndef TCINE_EVENTSDEF_H
#define TCINE_EVENTSDEF_H
struct IObject;
#include "StdMathMatrix.h"
#include "TCoreProperty.h"
#include "StdColor.h"
#include "StdAssert.h"
struct TCineEventData
{





























































































	// Copies restart parent tracking and use the default time scale.
	TCineEventData() : m_tmInitial(true), m_tmLastParent(true), m_pObject(0), m_fTime(0.0f), m_fTimeScale(1.0f), m_fLastParentTime(-1.0f) {} // FUNCTION: SHH 0x10345f30
	TCineEventData(const TCineEventData& copy) : m_tmInitial(copy.m_tmInitial), m_tmLastParent(true), m_pObject(copy.m_pObject), m_fTime(copy.m_fTime), m_fTimeScale(1.0f), m_fLastParentTime(-1.0f) {}

	TMatrix4 m_tmInitial;
	TMatrix4 m_tmLastParent;
	IObject* m_pObject;
	float m_fTime;
	float m_fTimeScale;
	float m_fLastParentTime;
};







struct TCinematic;
#include "TFactory.h"
// The factory family is recorded in the PC map. The macro name is invented.
#define CINE_FACTORY_DECLARE(Class, ParentClass) \
	static TFactoryItem<TCine_Event, Class, Class, ParentClass> sm_aFactoryItem##Class; \
	virtual TFactoryDef<TCine_Event>& GetFactoryDef() { return sm_aFactoryItem##Class; }











// Something that happens at a given time in a cinematic, such as a new position, a trigger or a line of
// dialogue. Each event has an ID that is unique among the loaded events.
struct TCine_Event : public TCorePropertyHandler, public TRefLinkBase
{

	RTTI_DECLARE(TCine_Event, TCorePropertyHandler) // FUNCTION: SHH 0x107800e0 // FUNCTION: SHH 0x1077ea30 // FUNCTION: SHH 0x10780110 // FUNCTION: SHH 0x10780140

	// A copy receives a fresh ID when it is registered.
	TCine_Event() : m_fTime(0.0f), m_nID(0) {} // FUNCTION: SHH 0x107920a0
	TCine_Event(const TCine_Event& aEvent) : TCorePropertyHandler(aEvent) { m_fTime = aEvent.m_fTime; m_nID = 0; } // FUNCTION: SHH 0x10792400

	int GetID() { return m_nID; }
	void SetID(int nID); // tcine_events.cpp:421
	void NewID(); // tcine_events.cpp:427


	// Returns a copy of the event. Each class that can be placed in a cinematic must override it; this version
	// raises an assert and returns 0.
	virtual TCine_Event* Duplicate() { ASSERTMSG(false, "This should never be called!"); return 0; } // FUNCTION: SHH 0x1077f8a0
	virtual bool IsEventDataEqual(TCine_Event* pEvent) { ASSERTMSG(false, "This should never be called!"); return false; } // FUNCTION: SHH 0x1077fe40
	// Must be overridden with the type number of the class; this version raises an assert and returns -1.
	virtual int GetEventType() { ASSERTMSG(false, "This should never be called!"); return -1; } // FUNCTION: SHH 0x1077f960
	virtual TRGB GetColor() { ASSERTMSG(false, "This should never be called!"); return TRGB(0.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x1077fa20
	// Must be overridden with the display name; this version raises an assert and returns an empty string.
	virtual TString GetDescription() { ASSERTMSG(false, "This should never be called!"); return TString(""); } // FUNCTION: SHH 0x1077fb20
	virtual TString GetValue() { ASSERTMSG(false, "This should never be called!"); return TString(""); } // FUNCTION: SHH 0x1077fc10
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:433

	// Returns whether the event's value blends into that of the next event. False unless overridden.
	virtual bool IsInterpolatedEvent() { return false; } // FUNCTION: SHH 0x1077e770
	virtual bool IsPhaseEvent() { return false; } // FUNCTION: SHH 0x1077e780
	virtual bool IsInstantEvent() { return false; } // FUNCTION: SHH 0x1077ed80
	// Returns whether the event also runs when the cinematic's time is set directly. False unless overridden.
	virtual bool IsJoggable() { return false; } // FUNCTION: SHH 0x1077e790
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) { return false; } // FUNCTION: SHH 0x1077ed90




	// Returns the time in seconds at which the event starts.
	virtual float GetBeginTime() const { return m_fTime; } // FUNCTION: SHH 0x1077e7a0
	virtual float GetEndTime() const { return m_fTime; } // FUNCTION: SHH 0x1077e7c0
	static void OnMapUnload(); // tcine_events.cpp:314
	static void Init(); // tcine_events.cpp:336
	static void Deinit(); // tcine_events.cpp:353
	static void ReleaseEventMap(); // tcine_events.cpp:358
	static bool IsValidEvent(int nEventType); // tcine_events.cpp:118
	static TCine_Event* NewEvent(int nEventType); // tcine_events.cpp:126
	static TCine_Event* FindEvent(int nID); // tcine_events.cpp:373
	static void AddEvent(TCine_Event* pEvent); // tcine_events.cpp:363
	static void RemoveEvent(TCine_Event* pEvent); // tcine_events.cpp:368
	static bool IsValidTime(TCine_Event* pEvent); // tcine_events.cpp:416
	static void AdjustTick(float& fTime, bool bMul); // tcine_events.cpp:393
	static float GetTickTime(); // tcine_events.cpp:388
	static void SetAdjustTickMul(float fMul); // tcine_events.cpp:378
	static float GetAdjustTickMul(); // tcine_events.cpp:383
	float m_fTime; /* +0x018 */
	int m_nID; /* +0x01C */
	virtual void Prop_Serialize();
	virtual void OnPropChanged(TCinematic* pCinematic) {} // FUNCTION: SHH 0x1077e7e0
	static TFactoryBase* GetFactoryBase();
	static TArray<TCine_Event*>& GetDefaultCineEventArray();
};

TArchive& operator<<(TArchive& aArchive, TCine_Event*& pEvent);

#endif
