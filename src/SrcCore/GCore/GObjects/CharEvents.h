#ifndef CHAREVENTS_H
#define CHAREVENTS_H
#include "CharTickEventTypeNames.h"
#include "CharEventManager.h"
#include "StdRtti.h"
#include "StdString.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdMathVector.h"
#include "CharLoadEventTypeNames.h"
struct TXMLPropertyFormatter;
struct TCharEventTree;
struct TCharEvent_TickEvent;
struct TCharEvent_Sequence;
struct TCharEvent_AINotifySound;
struct TCharEvent_LoadSound;

template <class T>
struct TCharEventPool
{
private: static T* m_pCurrentPool; static int m_totalNumAllocated; static int m_numAllocated; };

struct TCharEvent_TickEvent : public TCharEventNode
{
	RTTI_DECLARE_NO_ID(TCharEvent_TickEvent, TCharEventNode) // FUNCTION: SHH 0x10725fe0 ?GetTypeInfo@TCharEvent_TickEvent@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726010 ?IsTypeOf@TCharEvent_TickEvent@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10726090 ?GetParentTypeInfo@TCharEvent_TickEvent@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x107260c0 ?GetTypeName@TCharEvent_TickEvent@@UAEPBDXZ
	TCharEvent_TickEvent() : m_tick(0), m_flags(0) {}
	virtual void Event_Trigger(TCharEventManager*) = 0;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	unsigned short GetTick() const { return m_tick; }
	unsigned char GetFlags() const { return m_flags; }
private:
	friend struct TTimeScrubberSequenceEventBase; friend struct TInGameCreateTickEventGroup; friend struct TI_C_D_D_Creator;
	void SetTick(unsigned short tick) { m_tick = tick; }
	unsigned short m_tick;
	unsigned char m_flags;
};
struct TCharEvent_AINotifySound : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_AINotifySound>
{
	RTTI_DECLARE_NO_ID(TCharEvent_AINotifySound, TCharEvent_TickEvent) // FUNCTION: SHH 0x107284a0 ?GetTypeInfo@TCharEvent_AINotifySound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x107284d0 ?IsTypeOf@TCharEvent_AINotifySound@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10728550 ?GetParentTypeInfo@TCharEvent_AINotifySound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728580 ?GetTypeName@TCharEvent_AINotifySound@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_AINotifySound"; } // FUNCTION: SHH 0x107285a0 ?XML_GetInstName@TCharEvent_AINotifySound@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_AINotifySound() : m_eStimType(0), m_fVolume(0.0f), m_fNextTriggerTime(0.0f), m_fInterval(0.0f) {} // FUNCTION: SHH 0x10728390
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	struct TXMLMoveCondition
	{
		virtual void XML_Serialize(TXMLPropertyFormatter& f);
		unsigned int m_moveCondition;
		bool m_bValue;
		TString moveConditionName;
		TString conditionValue;
	};
	TString stimTypeName;
private:
	int m_eStimType;
	float m_fVolume;
	float m_fNextTriggerTime;
	float m_fInterval;
	TString m_scriptCondition;
	TArray<TCharEvent_AINotifySound::TXMLMoveCondition> m_dMoveConditions;
};

struct TCharEvent_LoadSound : public TCharEventNode, public TCharEventPool<TCharEvent_LoadSound>
{
	RTTI_DECLARE_NO_ID(TCharEvent_LoadSound, TCharEventNode)
	virtual const char* XML_GetInstName() const { return "CharEvent_LoadSound"; } // FUNCTION: SHH 0x1071e200
	static const char* XML_GetName();
	TCharEvent_LoadSound() : m_pSound(0) {}
	virtual void Init(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual bool InGameSequenceEditorValidateEventData(TInGameSequenceEditorBaseGroup* pDisplay);
private: friend struct TCharEventManager; friend struct TI_C_D_D_Creator;
	GSound* m_pSound;
	TString m_soundCueName;
};

struct TCharEvent_Sequence : public TCharEventNode, public TCharEventPool<TCharEvent_Sequence>
{
	RTTI_DECLARE_NO_ID(TCharEvent_Sequence, TCharEventNode) // FUNCTION: SHH 0x10725e00 ?GetTypeInfo@TCharEvent_Sequence@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10725e30 ?IsTypeOf@TCharEvent_Sequence@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10725eb0 ?GetParentTypeInfo@TCharEvent_Sequence@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10725ee0 ?GetTypeName@TCharEvent_Sequence@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_Sequence"; } // FUNCTION: SHH 0x10725f00 ?XML_GetInstName@TCharEvent_Sequence@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_Sequence();
	virtual ~TCharEvent_Sequence();
	virtual void Init(TCharEventManager* pParent);
	virtual void InitInLevel(TCharEventManager* pParent);
	virtual void FrameTick(int tick, TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	void OnEnter(TCharEventManager* pParent);
	void OnExit(TCharEventManager* pParent);
	const TString& GetName() { return m_seqName; }
	const TArray<TCharEvent_TickEvent *>& GetEvents() { return m_events; }
	bool IsAnim() { return m_isAnim; }
private:
	static int TickSort(TCharEvent_TickEvent* const* p1, TCharEvent_TickEvent* const* p2);
	bool m_isAnim;
	TString m_seqName;
	TArray<TCharEvent_TickEvent *> m_events;
public:
	void InGameSequenceEditorAddEvent(TCharEvent_TickEvent* pNewEvent);
	void InGameSequenceEditorDeleteEvent(TCharEvent_TickEvent* pOldEvent);
	void InGameSequenceEditorRequestReSort();
	void SetUpdated() { m_pParent->SetUpdated(); }
private:
	friend struct TCharEventManager; friend struct TInGameCreateTickEventGroup;
	void SetParent(TCharEventTree* pParent) { m_pParent = pParent; }
	TCharEventTree* m_pParent;
};

struct TCharEvent_Footstep : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_Footstep>
{
	RTTI_DECLARE_NO_ID(TCharEvent_Footstep, TCharEvent_TickEvent) // FUNCTION: SHH 0x10726140 ?GetTypeInfo@TCharEvent_Footstep@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726170 ?IsTypeOf@TCharEvent_Footstep@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x107261f0 ?GetParentTypeInfo@TCharEvent_Footstep@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726220 ?GetTypeName@TCharEvent_Footstep@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_Footstep"; } // FUNCTION: SHH 0x10726240 ?XML_GetInstName@TCharEvent_Footstep@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_Footstep();
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	const char* GetType() { return m_type.GetBufPtr(); }
private: friend struct TI_C_D_D_Creator;
	float m_volume;
	float m_pitchVariation;
	float m_range;
	TString m_type;
	TString m_option;
	TString m_loopID;
	TIDString m_boneName;
};

struct TCharEvent_TriggerFX : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_TriggerFX>
{
	RTTI_DECLARE_NO_ID(TCharEvent_TriggerFX, TCharEvent_TickEvent) // FUNCTION: SHH 0x10728bd0 ?GetTypeInfo@TCharEvent_TriggerFX@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728c00 ?IsTypeOf@TCharEvent_TriggerFX@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10728c80 ?GetParentTypeInfo@TCharEvent_TriggerFX@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728cb0 ?GetTypeName@TCharEvent_TriggerFX@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_TriggerFX"; } // FUNCTION: SHH 0x10728cd0 ?XML_GetInstName@TCharEvent_TriggerFX@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_TriggerFX() : m_event(1) {} // FUNCTION: SHH 0x10728b10
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TString eventName;
private:
	TString m_refID;
	unsigned char m_event;
};

struct TCharEvent_StopSound : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_StopSound>
{
	RTTI_DECLARE_NO_ID(TCharEvent_StopSound, TCharEvent_TickEvent) // FUNCTION: SHH 0x10728730 ?GetTypeInfo@TCharEvent_StopSound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728760 ?IsTypeOf@TCharEvent_StopSound@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x107287e0 ?GetParentTypeInfo@TCharEvent_StopSound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728810 ?GetTypeName@TCharEvent_StopSound@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_StopSound"; } // FUNCTION: SHH 0x10728830 ?XML_GetInstName@TCharEvent_StopSound@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_StopSound();
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	TString m_refID;
};

struct TCharEvent_StopFootstep : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_StopFootstep>
{
	RTTI_DECLARE_NO_ID(TCharEvent_StopFootstep, TCharEvent_TickEvent) // FUNCTION: SHH 0x10728970 ?GetTypeInfo@TCharEvent_StopFootstep@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x107289a0 ?IsTypeOf@TCharEvent_StopFootstep@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10728a20 ?GetParentTypeInfo@TCharEvent_StopFootstep@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728a50 ?GetTypeName@TCharEvent_StopFootstep@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_StopFootstep"; } // FUNCTION: SHH 0x10728a70 ?XML_GetInstName@TCharEvent_StopFootstep@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_StopFootstep();
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	TString m_loopID;
};

struct TCharEvent_SetAnimSpeed : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_SetAnimSpeed>
{
	RTTI_DECLARE_NO_ID(TCharEvent_SetAnimSpeed, TCharEvent_TickEvent) // FUNCTION: SHH 0x10726600 ?GetTypeInfo@TCharEvent_SetAnimSpeed@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726630 ?IsTypeOf@TCharEvent_SetAnimSpeed@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x107266b0 ?GetParentTypeInfo@TCharEvent_SetAnimSpeed@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x107266e0 ?GetTypeName@TCharEvent_SetAnimSpeed@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_SetAnimSpeed"; } // FUNCTION: SHH 0x10726700 ?XML_GetInstName@TCharEvent_SetAnimSpeed@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_SetAnimSpeed();
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	float m_speed;
};

struct TCharEvent_PlaySound : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_PlaySound>
{
	RTTI_DECLARE_NO_ID(TCharEvent_PlaySound, TCharEvent_TickEvent) // FUNCTION: SHH 0x107281f0 ?GetTypeInfo@TCharEvent_PlaySound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728220 ?IsTypeOf@TCharEvent_PlaySound@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x107282a0 ?GetParentTypeInfo@TCharEvent_PlaySound@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x107282d0 ?GetTypeName@TCharEvent_PlaySound@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_PlaySound"; } // FUNCTION: SHH 0x107282f0 ?XML_GetInstName@TCharEvent_PlaySound@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_PlaySound() : m_volume(100.0f), m_pitchVariation(0.0f), m_loopCount(1), m_range(1000.0f) {} // FUNCTION: SHH 0x10728100
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private: friend struct TI_C_D_D_Creator;
	float m_volume;
	float m_pitchVariation;
	int m_loopCount;
	float m_range;
	TString m_cueName;
};

struct TCharEvent_ItemCollision : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_ItemCollision>
{
	RTTI_DECLARE_NO_ID(TCharEvent_ItemCollision, TCharEvent_TickEvent) // FUNCTION: SHH 0x10726340 ?GetTypeInfo@TCharEvent_ItemCollision@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726370 ?IsTypeOf@TCharEvent_ItemCollision@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x107263f0 ?GetParentTypeInfo@TCharEvent_ItemCollision@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726420 ?GetTypeName@TCharEvent_ItemCollision@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_ItemCollision"; } // FUNCTION: SHH 0x10726440 ?XML_GetInstName@TCharEvent_ItemCollision@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_ItemCollision();
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	bool m_swing;
	bool m_toggle;
	bool m_enable;
	bool m_scale;
	bool m_allowSelfDamage;
	float m_scaleRadius;
	float m_scaleLength;
};

struct TCharEvent_ChangeVelocity : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_ChangeVelocity>
{
	RTTI_DECLARE_NO_ID(TCharEvent_ChangeVelocity, TCharEvent_TickEvent) // FUNCTION: SHH 0x107264a0 ?GetTypeInfo@TCharEvent_ChangeVelocity@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x107264d0 ?IsTypeOf@TCharEvent_ChangeVelocity@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10726550 ?GetParentTypeInfo@TCharEvent_ChangeVelocity@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726580 ?GetTypeName@TCharEvent_ChangeVelocity@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_ChangeVelocity"; } // FUNCTION: SHH 0x107265a0 ?XML_GetInstName@TCharEvent_ChangeVelocity@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_ChangeVelocity();
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	bool m_add;
	bool m_localSpace;
	float m_magnitude;
	TVector m_dir;
};

struct TCharEvent_AICounterOffer : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_AICounterOffer>
{
	RTTI_DECLARE_NO_ID(TCharEvent_AICounterOffer, TCharEvent_TickEvent) // FUNCTION: SHH 0x10726760 ?GetTypeInfo@TCharEvent_AICounterOffer@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726790 ?IsTypeOf@TCharEvent_AICounterOffer@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10726810 ?GetParentTypeInfo@TCharEvent_AICounterOffer@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10726840 ?GetTypeName@TCharEvent_AICounterOffer@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_AICounterOffer"; } // FUNCTION: SHH 0x10726860 ?XML_GetInstName@TCharEvent_AICounterOffer@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_AICounterOffer();
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	bool m_activate;
	TString m_key;
};

struct TCharEvent_ExecuteScript : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_ExecuteScript>
{
	RTTI_DECLARE_NO_ID(TCharEvent_ExecuteScript, TCharEvent_TickEvent) // FUNCTION: SHH 0x10728d90 ?GetTypeInfo@TCharEvent_ExecuteScript@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728dc0 ?IsTypeOf@TCharEvent_ExecuteScript@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10728e40 ?GetParentTypeInfo@TCharEvent_ExecuteScript@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728e70 ?GetTypeName@TCharEvent_ExecuteScript@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_ExecuteScript"; } // FUNCTION: SHH 0x10728e90 ?XML_GetInstName@TCharEvent_ExecuteScript@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_ExecuteScript() {} // STUB: members not initialised yet; the constructor emits the vtable here
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	int m_delayTicks;
	TIDString m_script;
};

struct TCharEvent_ChangeHealth : public TCharEvent_TickEvent, public TCharEventPool<TCharEvent_ChangeHealth>
{
	RTTI_DECLARE_NO_ID(TCharEvent_ChangeHealth, TCharEvent_TickEvent) // FUNCTION: SHH 0x10728f30 ?GetTypeInfo@TCharEvent_ChangeHealth@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10728f60 ?IsTypeOf@TCharEvent_ChangeHealth@@UBE_NUTTypeInfoPrim@@@Z // FUNCTION: SHH 0x10728fe0 ?GetParentTypeInfo@TCharEvent_ChangeHealth@@UBE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH 0x10729010 ?GetTypeName@TCharEvent_ChangeHealth@@UAEPBDXZ
	virtual const char* XML_GetInstName() const { return "CharEvent_ChangeHealth"; } // FUNCTION: SHH 0x10729030 ?XML_GetInstName@TCharEvent_ChangeHealth@@UBEPBDXZ
	static const char* XML_GetName();
	TCharEvent_ChangeHealth() : m_delta(0.0f) {}
	virtual void Event_Trigger(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	float m_delta;
};

struct TCharEvent_LoadFX : public TCharEventNode, public TCharEventPool<TCharEvent_LoadFX>
{
	RTTI_DECLARE_NO_ID(TCharEvent_LoadFX, TCharEventNode)
	virtual const char* XML_GetInstName() const { return "CharEvent_LoadFX"; } // FUNCTION: SHH 0x1071e4e0
	static const char* XML_GetName();
	TCharEvent_LoadFX() : m_offset(0.0f, 0.0f, 0.0f), m_rotation(0.0f, 0.0f, 0.0f) {} // FUNCTION: SHH 0x1071e2a0
	virtual void PreCache();
	virtual void Init(TCharEventManager* pParent);
	virtual void InitInLevel(TCharEventManager* pParent);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
private:
	TString m_refID;
	TIDString m_fxID;
	TIDString m_attachmentName;
	TIDString m_boneName;
	TVector m_offset;
	TVector m_rotation;
};

struct TCharTickEventController
{
	TCharEvent_TickEvent* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

#endif
