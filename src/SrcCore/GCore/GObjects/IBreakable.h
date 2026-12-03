#ifndef IBREAKABLE_H
#define IBREAKABLE_H

#include "../IInstancePtr.hpp"
#include "StdString.h"
#include "IDynamicMesh.h"
#include "IExplosion.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TScriptDef;
struct IObject;
struct TRndModel;
struct TBreakableInclusionItem {
	void Prop_Serialize(TScriptDef* pScriptDef); // ibreakable.cpp:32
	bool Compare(IInstancePtr<IObject>); // ibreakable.cpp:40
	IInstancePtr<IObject> m_pObject; /* +0x000 */
	TString m_weaponFileName; /* +0x004 */
}; // sizeof 0x8

struct IBreakable : public IDynamicMesh
{
	INSTANCE_DECLARE(IBreakable, IDynamicMesh, true)
	IBreakable(); // ibreakable.cpp:68
	virtual ~IBreakable(); // ibreakable.cpp:76
	virtual void Object_Remove(); // ibreakable.cpp:82
	virtual void Prop_Serialize(); // ibreakable.cpp:219
	virtual void PreCache(); // ibreakable.cpp:103
	virtual bool SerializePersistentData(TArchive& aArchive); // ibreakable.cpp:113
	virtual bool Init(); // ibreakable.cpp:123
	virtual void Tick(const TGTickParams& params); // ibreakable.cpp:196
	virtual void Event_Die(TEventParams_Die& params); // ibreakable.cpp:255
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // ibreakable.cpp:363
	virtual void GetAsTarget(TGTargetProspect& prospect, const IObject* triggerer, const TGTargeterTransform& transform) const; // ibreakable.cpp:432
	virtual void Trigger(); // ibreakable.cpp:243
	bool IsDead() const { return m_dead; }
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList); // ibreakable.h:49
	static void StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // ibreakable.cpp:462
	static void StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // ibreakable.cpp:484
	static void StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // ibreakable.cpp:496
	static void StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // ibreakable.cpp:509
	bool IsFixed() const { return m_IsFixed; } // ibreakable.h:56
protected:
	virtual void RegisterStreamingMesh(); // ibreakable.cpp:440
	bool IsObjectInInclusionList(IInstancePtr<IObject>); // ibreakable.cpp:350
	TVector m_offsetToCenter;
	TGMMesh* m_pOriginalMesh;
	TGMMesh* m_pDestroyedMesh;
	IInstancePtr<IObject> m_destroyedStatic;
	IInstancePtr<IObject> m_triggerWhenHit;
	TExplosionProperties m_explosionProps;
	TGMMeshSpec m_destroyedMeshSpec;
	unsigned int m_damageFlags;
	bool m_useDestroyedMesh;
	bool m_dead;
	bool m_IsFixed;
	bool m_explosionOnlyDamageAttacker;
	bool m_destroyedCollisionInit;
	TArray<IInstancePtr<IObject> > m_weaponsSpawned;
	TArray<TBreakableInclusionItem> m_dInclusionList;
	bool m_enableExplosion;
	float m_damageThreshold;
	bool m_bHandledStreamUnload;
	TResource<TRndModel> m_pTemplate;
};

#endif
