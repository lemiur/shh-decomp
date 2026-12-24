#ifndef SHV_IBOSSBREAKABLE_H
#define SHV_IBOSSBREAKABLE_H

#include "../../SrcCore/GCore/GObjects/IDynamicMesh.h"
#include "../../SrcCore/GCore/GObjects/BreakProperties.h"
#include "../../SrcCore/GMesh/GMMeshSpec.h"

struct TGTickParams;
struct TEventParams_Die;
struct TEventParams_TakeDamage;
struct TGTargetProspect;
struct TGTargeterTransform;
struct TResource_Base;
struct TGMMesh;
struct ICharacter;
struct IBossBreakable : public IDynamicMesh
{
	INSTANCE_DECLARE(IBossBreakable, IDynamicMesh, true) // FUNCTION: SHH 0x10e25a80 // FUNCTION: SHH 0x10e25ab0 // FUNCTION: SHH 0x10e25b50 // FUNCTION: SHH 0x10e25b80 // FUNCTION: SHH 0x10e25ba0
	IBossBreakable();
	virtual ~IBossBreakable();
	virtual void Prop_Serialize();
	virtual void PreCache();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void Object_Remove();
	virtual void Event_Die(TEventParams_Die& params);
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	virtual void GetAsTarget(TGTargetProspect& prospect, const IObject* triggerer, const TGTargeterTransform& transform) const;


	// Always returns false; by its name, it tells the level editor (SlayEd) not to manage this object. Nothing
	// calls it.
	virtual bool SlayEd_CanBeManaged() { return false; } // FUNCTION: SHH 0x10e25bb0
	virtual void Trigger();
	bool IsDead() const { return m_dead; }
	static void StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData);
	static void StreamGroupLoadCallback(int groupIndex, void* pData);

protected:
	virtual void RegisterStreamingMesh();
	TVector m_offsetToCenter; /* +0x3C0 */
	TGMMesh* m_pDestroyedMesh; /* +0x3D0 */
	IInstancePtr<IObject> m_triggerWhenHit; /* +0x3D4 */
	TGMMeshSpec m_destroyedMeshSpec; /* +0x3D8 */
	bool m_useDestroyedMesh; /* +0x430 */
	bool m_dead; /* +0x431 */
	bool m_destroyedCollisionInit; /* +0x432 */
	float m_damageThreshold; /* +0x434 */
	int m_childBreakableIndex; /* +0x438 */
	IInstancePtr<ICharacter> m_pBoss; /* +0x43C */
	TArray<TGMMeshSpec> m_dChildBreakableMeshes; /* +0x440 */
	TArray<TGMMesh*> m_dChildMeshes; /* +0x460 */
	TArray<ChunkSystem::TBreakController> m_dChildBreakables; /* +0x480 */
	TArray<IInstancePtr<IObject> > m_dTriggerWhenDestroyed; /* +0x4A0 */
}; // sizeof 0x4C0 (X360: 0x4B0)

#endif
