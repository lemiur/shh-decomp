#ifndef FXGROUPINSTANCE_H
#define FXGROUPINSTANCE_H

#include "FXEventMapper.h"
#include "StdDynArray.h"
#include "StdHashString.h"
#include "StdMathBound.h"

struct TDebugDrawOptions;
struct TFXEvent;
struct TFXGroupTemplate;
struct TFXInstance;
struct TRndParticleGroup;

struct TFXGroupInstance
{
	TFXGroupInstance(); // fxgroupinstance.cpp:66
	~TFXGroupInstance(); // fxgroupinstance.cpp:75
	void Reset(); // fxgroupinstance.cpp:101
	void ResetAge();
	bool Init(float fParticleCollisionDistanceScale, bool& bSleep); // fxgroupinstance.cpp:128
	void PreCache(); // fxgroupinstance.cpp:122
	static bool PreCache(const char* pszFilename, const TIDString& pszKey); // fxgroupinstance.cpp:564
	void Prop_Serialize();
	void PlaySingleInstance(int nIdx);
	void GetInstanceOptionsList(TOptionsList& options, unsigned short index);
	void UnLock(); // fxgroupinstance.cpp:537
	void PreTick(float fElapsed, int nCount, const TMatrix4& ptmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty); // fxgroupinstance.cpp:235
	void Tick(float fElapsed, bool bOnScreen, const TMatrix4& ptmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty); // fxgroupinstance.cpp:197
	int DoTick(float fElapsed, const TMatrix4& ptmParent, const TVector& vMovementDiff, const TVector& vMovementNorm, bool bPositionDirty); // fxgroupinstance.cpp:491
	void RenderSetup(bool bDrawBoundSphere, const TMatrix4& tmCamera, const TMatrix4& tmObject, bool bRenderParticleAxis, float fParticleAxisSize); // fxgroupinstance.cpp:296
	void Render_Debug(const TDebugDrawOptions&, const TMatrix4&);
	void SetGroupID(TIDString);
	TIDString GetGroupID();
	void SetBoundSpherePosition(const TVector& vPos); // fxgroupinstance.cpp:481
	void SetBoundSphereRadius(float fRad); // fxgroupinstance.cpp:486
	float GetBoundSphereRadius();
	void Enable(bool bEnabled);
	bool IsEnabled();
	void SetMatrixSeries(TMatrix4* pMatrixList, int numMatrices); // fxgroupinstance.cpp:280
	int GetInstanceCount();
	TFXInstance* GetInstance(int nIdx); // fxgroupinstance.cpp:1033
	void SendEvent(const TFXEvent& aEvent); // fxgroupinstance.cpp:662
	void SendEvent_Finish(); // fxgroupinstance.cpp:623
	void SendEvent_Reset(); // fxgroupinstance.cpp:634
	void Instance_Release(); // fxgroupinstance.cpp:243
	void Instance_Restore(); // fxgroupinstance.cpp:259
	void ActivateParticleInstance(int i, TFXEventMapper* pEventMap); // fxgroupinstance.cpp:648
	void Attach_InternalMeshes(); // fxgroupinstance.cpp:944
	bool SetGroupTemplate(TResource<TFXGroupTemplate>& pGroup); // fxgroupinstance.cpp:862
	TResource<TFXGroupTemplate>& GetGroupTemplate();
	bool CacheTemplatesAndInstantiateInstances(); // fxgroupinstance.cpp:874
	void UpdateOffsets(); // fxgroupinstance.cpp:1003
	void UpdatePosition(const TVector&);
	void UpdatePosition(const TMatrix4&);
	void UpdateGroupPosition();
	void SetAbsPosition(const TVector&);
	void SetAbsPosition(const TMatrix4&);
	bool IsFinished(); // fxgroupinstance.cpp:777
	bool HasLivingParticles() const;
	bool IsActive(bool bDeleteInactive); // fxgroupinstance.cpp:802
	void SetProgrammableModulator(int nModIndex, float fValue); // fxgroupinstance.cpp:1043
	void SetTemplateScale(TFXEventMapper* pEventMapper, float fValue); // fxgroupinstance.cpp:1049
	void Scale(float fScale); // fxgroupinstance.cpp:1073
	void EnableSphere(bool);
	bool IsSphereEnabled();
	void EnableRenderAxis(bool, float);
	void KillParticles(); // fxgroupinstance.cpp:178
	bool Update_DynamicInstance(TFXInstance* pInstance, TFXEventMapper* pMapper); // fxgroupinstance.cpp:1089
	void SetOffset(const TVector&, const TVector&);
	void SetOffset(const TMatrix4&);
	void RenderBoundingRadius();
	void SetGeoDims(float fWidth, float fHeight, float fDepth); // fxgroupinstance.cpp:1153
	const TString& GetGroupName() const;
	void SetGroupName(TString);
	TString& GetGroupNameRef();
	bool SetupMatrixSeries(); // fxgroupinstance.cpp:286
	unsigned int GetRenderFlags();
	const TString toString(); // fxgroupinstance.cpp:1177
	bool RemoveInstance(int nIdx); // fxgroupinstance.cpp:987
	void SetOwnerNameDebug(TString);
	void SetAlwaysTickOffscreen(bool bTick);
	void Clear(); // fxgroupinstance.cpp:83
protected:
	void ClearInstanceState();
	void SetInstanceState(unsigned int nIndex);
	bool IsInstanceState(unsigned int nIndex);
	TString m_strGroupName;
	TResource<TFXGroupTemplate> m_paGroup;
	TIDString m_id;
	TArray<TFXInstance *> m_dInstanceArray;
	unsigned int m_bitInstanceState;
	bool m_bEnabled;
	bool m_boundWarningIssued;
	float m_Age;
	float m_OldAge;
	bool m_bBoneOrientation;
	EParticleEventMsg m_aState;
	bool m_bAxisRender;
	float m_fAxisSize;
	bool m_bDebugSphere;
	TBoundSphere m_boundSphere;
	bool m_bHasLivingParticles;
	float m_fGroupScale;
	float m_fProgramMod[4];
	TString m_ownerNameDebug;
	bool m_alwaysTickOffscreen;
	static TArray<TString> m_strMessages;
	static TArray<TString> m_strSubMessages;
private:
	TMatrix4* m_pMatrixSeries;
	int m_numMatrices;
	bool m_bUseUIList;
public:
	bool m_bRenderAlways;
	float m_fGroupAlphaMultiplier;
	float m_fGroupAlphaAdd;
	bool m_skipMatrixSeriesCallback;
	TRndParticleGroup* m_pFxGroup;
};

struct TParticleGroupAssetTrack
{
	static void Begin_ID(const TIDString& pName, const char* pGroup);
	static void Begin_RawGroup(const char* pName);
	static void AddTemplate(const char* pName);
	static void End();
	static void OutputAll();
	struct TEntryGroup
	{
		TString m_id;
		TString m_group;
		int m_nTemplate;
		short m_dTemplate[24];
		int m_instanceCount;
	};
	static TArray<TString *> s_dTemplateName;
	static THashString<short,101> s_hLookupTemplate;
	static THashString<TParticleGroupAssetTrack::TEntryGroup *,101> s_hGroup;
	static THashString<TParticleGroupAssetTrack::TEntryGroup *,101> s_hId;
	static bool s_Processing;
	static bool s_done;
	static TIDString s_pID;
	static const char* s_pGroup;
	static int s_nTemplate;
	static short s_dTemplate[24];
};

inline void TFXGroupInstance::SetGroupID(TIDString id) { m_id = id; }
inline TIDString TFXGroupInstance::GetGroupID() { return m_id; } // FUNCTION: SHH 0x10740530
inline float TFXGroupInstance::GetBoundSphereRadius() { return m_boundSphere.m_radius; }
inline void TFXGroupInstance::Enable(bool bEnabled) { m_bEnabled = bEnabled; }
inline int TFXGroupInstance::GetInstanceCount() { return m_dInstanceArray.Length(); }
inline TResource<TFXGroupTemplate>& TFXGroupInstance::GetGroupTemplate() { return m_paGroup; }
inline bool TFXGroupInstance::IsSphereEnabled() { return m_bDebugSphere; }
inline const TString& TFXGroupInstance::GetGroupName() const { return m_strGroupName; }
inline void TFXGroupInstance::SetGroupName(TString name) { const char* pName = *name; m_strGroupName.Set(pName); }
inline TString& TFXGroupInstance::GetGroupNameRef() { return m_strGroupName; }
inline void TFXGroupInstance::SetOwnerNameDebug(TString name) { m_ownerNameDebug = name; }
inline void TFXGroupInstance::SetAlwaysTickOffscreen(bool bTick) { m_alwaysTickOffscreen = bTick; }
inline void TFXGroupInstance::ClearInstanceState() { m_bitInstanceState = 0; }
inline void TFXGroupInstance::SetInstanceState(unsigned int nIndex) { m_bitInstanceState |= 1U << nIndex; }
inline bool TFXGroupInstance::IsInstanceState(unsigned int nIndex) { return (m_bitInstanceState & (1U << nIndex)) != 0; }

#endif
