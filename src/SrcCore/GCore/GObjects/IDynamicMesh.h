#ifndef IDYNAMICMESH_H
#define IDYNAMICMESH_H

#include "IMesh.h"
#include "IEntity.h"

struct TEventParams_Bump;
struct TEventOutput_Bump;
struct IRagdollAttachment;

struct IDynamicMesh : public IMesh /* +0x0 */ {
	INSTANCE_DECLARE(IDynamicMesh, IMesh, true)
	IDynamicMesh(); // idynamicmesh.cpp:18
	virtual void Prop_Serialize(); // override, idynamicmesh.cpp:31
	virtual void PreCache(); // override, idynamicmesh.cpp:39
	virtual bool Init(); // override, idynamicmesh.cpp:49
	virtual void Event_Bump(const TEventParams_Bump& bump, TEventOutput_Bump& output); // override, idynamicmesh.cpp:89
	virtual void Ghost(); // override, idynamicmesh.cpp:119
	virtual void UnGhost(); // override, idynamicmesh.cpp:131
	virtual void Tick(const TGTickParams& tickParams); // PC only
	virtual void Event_ActivatedByPhysics(); // override, idynamicmesh.cpp:143
	virtual void Event_DeactivatedByPhysics(); // override, idynamicmesh.cpp:151
	const TString& GetCollisionSoundEntry() const { return m_collisionSoundEntry; }
	bool FreezeTranslationOnRagdollBone(const TIDString& boneName); // idynamicmesh.cpp:160
	void SetTranslationOfFrozenRagdollBone(const TIDString& boneName, const TMatrix4& modelToWorld, bool bZeroVelocities); // idynamicmesh.cpp:169
	bool UnFreezeTranslationOnRagdollBone(const TIDString& boneName); // idynamicmesh.cpp:178
	void GetRagdollBoneNames(TArray<TIDString>& dBonenames); // idynamicmesh.cpp:187
	void AddAttachmentPoint(IInstancePtr<IRagdollAttachment> pAttachment); // idynamicmesh.cpp:195
	void RemoveAttachmentPoint(IInstancePtr<IRagdollAttachment> pAttachment); // idynamicmesh.cpp:200
private:
	TString m_collisionSoundEntry; /* +0x390 */
	float m_fLastImpactStimulus; /* +0x394 */
	float m_fDeactivateTimer; /* PC only, +0x398 */
	bool m_bStartRagdoll; /* +0x39C */
	TArray<IInstancePtr<IRagdollAttachment> > m_dAttachmentPoints; /* +0x3A0 */
}; // sizeof 0x3C0

struct IRagdollAttachment : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IRagdollAttachment, IEntity, true)
	IInstancePtr<IDynamicMesh> m_pDynamicMesh; /* +0x220 */
	TIDString m_idsBoneName; /* +0x224 */
	bool m_bTriggerOnStartup; /* +0x230 */
	TArray<TIDString> unk234; /* PC only, +0x234 */
	IInstancePtr<IDynamicMesh> unk254; /* PC only, +0x254 */
	IRagdollAttachment() // FUNCTION: SHH 0x1029c1e0
		: m_pDynamicMesh(0)
		, m_bTriggerOnStartup(true)
	{}
	virtual void Prop_Serialize(); // override, idynamicmesh.cpp:206
	virtual void InitInLevel(); // override, idynamicmesh.cpp:213
	virtual void Trigger(); // override, idynamicmesh.cpp:244
	virtual void UnTrigger(); // override, idynamicmesh.cpp:251
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies); // override, idynamicmesh.cpp:228
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
protected:
	bool FreezeRagdollBone(); // idynamicmesh.cpp:257
	bool UnfreezeRagdollBone(); // idynamicmesh.cpp:269
}; // sizeof 0x260

#endif
