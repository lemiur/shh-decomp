#ifndef IFXGROUP_H
#define IFXGROUP_H

#include "IGroupEntity.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXGroupInstance.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"

enum EParticleAttachType
{
	EPT_Default = 1,
	EPT_Mesh = 2,
	EPT_Bone = 3,
	EPT_BoneToBone = 4,
	EPT_AttachmentPoint = 5,
	EPT_Chunks = 6,
	EPT_MeshOrigin = 7
};

struct TGMMesh;
struct TGMAttachment;
struct TFXParticleBasic;
struct TFXInstance;
struct TFXEventMapper;
struct TGObjectBind;

struct IFXGroup : public IGroupEntity /* +0x0 */
{
	// FUNCTION: SHH 0x107b8c90 ?GetTypeInfo@IFXGroup@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x10740360 ?IsTypeOf@IFXGroup@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x107b8cc0 ?GetParentTypeInfo@IFXGroup@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x107b8cf0 ?GetTypeName@IFXGroup@@UAEPBDXZ
	// FUNCTION: SHH 0x107b8d10 ?IsEditorType@IFXGroup@@UBE_NXZ
	INSTANCE_DECLARE(IFXGroup, IGroupEntity, false)

protected:
	TFXGroupInstance m_GroupInstance; /* +0x290 (X360: +0x280) */
	short m_nBoneIndex; /* +0x334 */
	TGMMesh* m_pMesh; /* +0x338 */
	EParticleAttachType m_aAttachmentType; /* +0x33C */
	TArray<int> m_dChunkArray; /* +0x340 */
	TArray<TMatrix4*> m_dEmissionArray; /* +0x360 */
	bool m_bBoneOrientation; /* +0x380 */
	mutable int m_attachmentObjectId; /* +0x384 */
	int m_nObjectID; /* +0x388 */
	bool m_bPlaced; /* +0x38C */
	TMatrix4 m_tmRotation; /* +0x390 */
	TVector m_vOffsetPos; /* +0x3D0 */
private:
	TGMMesh* m_pAttachmentSafetyMesh; /* +0x3E0 */
	TGMAttachment* m_pInternalAttachmentPtr; /* +0x3E4 */

public:
	IFXGroup(); // ifxgroup.cpp:48
	virtual ~IFXGroup(); // override, ifxgroup.cpp:59
	virtual void Ghost(); // override, ifxgroup.cpp:138
	virtual void UnGhost(); // override, ifxgroup.cpp:147
	virtual void Reset(); // vtbl slot 152, ifxgroup.cpp:63
	void ResetAge();
	void OnResourceReloaded(); // ifxgroup.cpp:1056
	virtual void PreCache(); // override, ifxgroup.cpp:71
	static bool PreCache(const char* pszFilename, const TIDString& pszKey); // ifxgroup.cpp:487
	virtual bool Init(); // override, ifxgroup.cpp:77
	virtual void Tick(const TGTickParams& params); // override, ifxgroup.cpp:431
	void Render_UpdateAttachmentBoundSphere(); // ifxgroup.cpp:260
	virtual void RenderSetup(const TGTickParams& params); // override, ifxgroup.cpp:209
	virtual void Render_Debug(const TDebugDrawOptions& options); // override, ifxgroup.cpp:305
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies); // override, ifxgroup.cpp:225
	TGMAttachment* Attachment() const; // ifxgroup.cpp:806
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, ifxgroup.cpp:243
	virtual void Event_Sleep(); // override, ifxgroup.cpp:156
	virtual void Event_Wake(); // override, ifxgroup.cpp:161
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList); // ifxgroup.cpp:353
	virtual void SlayEd_Init(); // ifxgroup.cpp:315
	virtual int SlayEd_Tick(float fElapsed); // ifxgroup.cpp:332
	virtual void SlayEd_Trigger(); // ifxgroup.cpp:415
	void Validate(); // ifxgroup.cpp:492
	virtual void Prop_Serialize(); // override, ifxgroup.cpp:423
	static IFXGroup* Alloc(const char* pszFilename, const TIDString& pID); // ifxgroup.cpp:461
	void UnLock(); // ifxgroup.cpp:482
	virtual void Enable(bool bEnabled) { m_GroupInstance.Enable(bEnabled); } // FUNCTION: SHH 0x10740240
	virtual bool IsEnabled() { return true; } // FUNCTION: SHH 0x10740260
	void PreTick(float fElapsed, int nCount); // ifxgroup.cpp:133
	void SetMatrixSeries(TMatrix4* pMatrixList, int numMatrices); // ifxgroup.cpp:204
	void SetOwnerNameDebug(TString name) { m_GroupInstance.SetOwnerNameDebug(name); }
	void SetAlwaysTickOffscreen(bool bTick) { m_GroupInstance.SetAlwaysTickOffscreen(bTick); }
protected:
	void RenderIndices(TFXParticleBasic* pList); // ifxgroup.cpp:184
	void Attach_InternalMeshes();
	void Instance_Release(); // ifxgroup.cpp:166
	void Instance_Restore(); // ifxgroup.cpp:171
	void UpdateGroupPosition_Mesh(IObject* pAttachedTo, bool bIsEPTMeshOrigin); // ifxgroup.cpp:560
	void UpdateGroupPosition_Bone(IObject* pAttachedTo); // ifxgroup.cpp:597
	void UpdateGroupPosition_Attachment(IObject* pAttachedTo); // ifxgroup.cpp:631
	void UpdateGroupPosition_Chunks(); // ifxgroup.cpp:660
public:
	int GetParticleInstanceCount();
	TFXInstance* GetInstance(int nIdx); // ifxgroup.cpp:727
	TFXGroupInstance& GetGroupInstance() { return m_GroupInstance; }
	void PlaySingleInstance(int);
	virtual void SendEvent(const TFXEvent& aEvent); // vtbl slot 155, ifxgroup.cpp:497
	virtual bool SetGroupTemplate(TResource<TFXGroupTemplate>& pGroup); // vtbl slot 156, ifxgroup.cpp:712
	virtual TResource<TFXGroupTemplate>& GetGroupTemplate() { return m_GroupInstance.GetGroupTemplate(); } // FUNCTION: SHH 0x10740270
	void UpdateOffsets(); // ifxgroup.cpp:722
	void UpdatePosition(const TVector& pos); // ifxgroup.cpp:531
	void UpdatePosition(const TMatrix4& mat); // ifxgroup.cpp:547
	void UpdateGroupPosition(); // ifxgroup.cpp:668
	void SetAbsPosition(const TVector& pos); // ifxgroup.cpp:701
	void SetAbsPosition(const TMatrix4& pos); // ifxgroup.cpp:706
	bool IsFinished(); // ifxgroup.cpp:521
	bool HasLivingParticles() const;
	bool IsActive(); // ifxgroup.cpp:526
	void SetProgrammableModulator(int nModIndex, float fValue); // ifxgroup.cpp:733
	void SetTemplateScale(TFXEventMapper* pEventMapper, float fValue); // ifxgroup.cpp:738
	void Scale(float fScale); // ifxgroup.cpp:743
	void SetSleeper(bool bCanSleep); // ifxgroup.cpp:179
	void EnableSphere(bool);
	void EnableRenderAxis(bool, float);
	void KillParticles(); // ifxgroup.cpp:128
	void Attach_MeshToInstances(TGMMesh* pMeshInstance); // ifxgroup.cpp:748
	void Attach_Mesh(int nObjectID, const TIDString& meshName, TGMMesh* pMesh, bool bSetAttachmentType); // ifxgroup.cpp:761
	void Attach_Bone(int nObjectID, short nBoneIndex, bool bBoneOrientation); // ifxgroup.cpp:794
	void Attach_Attachment(int nObjectID, const TIDString& strAttachmentName); // ifxgroup.cpp:828
	bool Attach_Chunks(int nObjectID, const TArray<int>& dChunkArray); // ifxgroup.cpp:845
	bool Attach_StripBindings(int nObjectID, const char* pszStripName, const char* pszBindingName, const TGObjectBind& aBinding); // ifxgroup.cpp:880
	bool Update_DynamicInstance(TFXInstance*, TFXEventMapper*);
	void SetOffset(const TVector& vOffPos, const TVector& vOffRot); // ifxgroup.cpp:949
	void SetOffset(const TMatrix4& tmOffset); // ifxgroup.cpp:966
	void RenderBoundingRadius();
	void SetGeoDims(float, float, float);
	const TString& GetGroupName() const { return m_GroupInstance.GetGroupName(); }
	bool SetupMatrixSeries(); // ifxgroup.cpp:220
	unsigned int GetRenderFlags();
	const TString toString(); // ifxgroup.cpp:973
	bool RemoveInstance(int nIdx); // ifxgroup.cpp:717
	void SetGroupName(TString name);
}; // sizeof 0x3F0 (X360: 0x3E0)

#endif
