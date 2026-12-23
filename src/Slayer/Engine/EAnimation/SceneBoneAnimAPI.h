#ifndef SCENEBONEANIMAPI_H
#define SCENEBONEANIMAPI_H

#include "../../Standard/StdDynArray.h"
#include "../../Standard/StdString.h"
#include "../../Standard/StdIDString.hpp"
#include "../../Standard/StdMem_Track.h"
#include "StdGlobalResource.h"

struct TIDString;
struct TMatrix4;
struct TVector;
struct TQuat;
struct TRndBoneData;
struct TRndPSDData;
struct TAnimCameraInfo;
struct TFacialAnimation;
namespace HavokAnimationAPI { struct THavokAnimData; }
// A named list of bones that an animation is limited to. It owns the array of bone indices.
struct TCBoneAnimTarget
{
	TIDString m_name;
	short m_nBones;
	int* m_bones;
	bool m_bUseRootRel;

	TCBoneAnimTarget();
	TCBoneAnimTarget(const TCBoneAnimTarget& other);
	TCBoneAnimTarget& operator=(const TCBoneAnimTarget& other);
	~TCBoneAnimTarget();
};
// Starts with no bones.
inline TCBoneAnimTarget::TCBoneAnimTarget()
{
	m_nBones = 0;
	m_bones = 0;
	m_bUseRootRel = true;
}
// Frees the array of bone indices.
inline TCBoneAnimTarget::~TCBoneAnimTarget()
{
	if (m_bones)
	{
		delete[] m_bones;
		m_bones = 0;
	}
}
// Makes a full copy with its own array of bone indices.
inline TCBoneAnimTarget::TCBoneAnimTarget(const TCBoneAnimTarget& other)
{
	m_bUseRootRel = other.m_bUseRootRel;
	m_name = other.m_name;
	m_nBones = other.m_nBones;
	m_bones = new int[m_nBones];
	for (int i = 0; i < m_nBones; i++)
		m_bones[i] = other.m_bones[i];
}
// Replaces the contents with a full copy. Assigning an object to itself is not safe.
inline TCBoneAnimTarget& TCBoneAnimTarget::operator=(const TCBoneAnimTarget& other)
{
	m_bUseRootRel = other.m_bUseRootRel;
	m_name = other.m_name;
	m_nBones = other.m_nBones;
	if (m_bones)
		delete[] m_bones;
	m_bones = new int[m_nBones];
	for (int i = 0; i < m_nBones; i++)
		m_bones[i] = other.m_bones[i];
	return *this;
}
// Name and skeleton index of one bone, for the debug display.
struct TBoneDebugInfo
{
	TString m_name; /* +0x000 */
	int m_index; /* +0x004 */

}; // sizeof 0x8
// A bone group with its bones, for the debug display.
struct TBoneGroupDebugInfo
{
	TString m_name; /* +0x000 */
	TArray<TBoneDebugInfo> m_dBones; /* +0x004 */

}; // sizeof 0x24
// A skeleton with all its bone groups, for the debug display.
struct TSkeletonBoneGroupsDebugInfo
{
	TString m_name; /* +0x000 */
	TArray<TBoneGroupDebugInfo> m_dBoneGroups; /* +0x004 */

}; // sizeof 0x24
namespace TAnimationAPI
{
struct TAnimationRep
{
	TAnimationRep();
	TAnimationRep(TResource<HavokAnimationAPI::THavokAnimData> animation, void* pGroup, float time, float weight)
	{
		m_animation = animation;
		m_group = pGroup;
		m_time = time;
		m_weight = weight;
		m_dirty = true;
		m_updateTrackMask = false;
		m_isFacial = false;
	}
	~TAnimationRep();
	void SetAnimation(TResource<HavokAnimationAPI::THavokAnimData>);
	void SetBoneGroup(void*);
	void SetUpdateTrackMaskFlag(bool flag) { m_updateTrackMask = flag; }
	void SetDirtyFlag(bool);
	void SetIsFacialFlag(bool flag) { m_isFacial = flag; }
	void SetTime(float t) { m_time = t; m_dirty = true; }
	void SetWeight(float w) { m_weight = w; m_dirty = true; }
	TResource<HavokAnimationAPI::THavokAnimData> GetAnimation() const { return m_animation; }
	void* GetBoneGroup() const { return m_group; }
	bool GetUpdateTrackMaskFlag() const { return m_updateTrackMask; }
	bool GetDirtyFlag() const;
	bool GetIsFacialFlag() const { return m_isFacial; }
	float GetTime() const { return m_time; }
	float GetWeight() const { return m_weight; }
	TAnimationAPI::TAnimationRep& operator=(const TAnimationAPI::TAnimationRep&);
	bool operator==(const TAnimationAPI::TAnimationRep&);
private:
	TResource<HavokAnimationAPI::THavokAnimData> m_animation;
	void* m_group;
	bool m_dirty;
	bool m_updateTrackMask;
	bool m_isFacial;
	float m_time;
	float m_weight;
};
// The animations that are playing on one skeleton. It owns the skeleton instance.
struct TSkeletonState
{
	TSkeletonState()
	{
		m_dirty = true;
		m_numFacialAnimReps = 0;
	}
	TSkeletonState(void*, TResource<HavokAnimationAPI::THavokAnimData>, void*);
	~TSkeletonState();
	void SetDirty();
	void SetClean() { m_dirty = false; }
	void SetInstanceData(void* instanceData) { m_instanceData = instanceData; m_dirty = true; }
	void AddRep(const TAnimationRep& rep)
	{
		m_dAnimation.Add(rep);
		m_dirty = true;
		if (rep.GetIsFacialFlag())
		{
			++m_numFacialAnimReps;
		}
	}
	void RemoveRep(int);
	void RemoveAllReps() { m_dAnimation.Clear(); m_dirty = true; m_numFacialAnimReps = 0; }
	void* GetInstanceData() { return m_instanceData; }
	bool GetDirtyFlag() const;
	int GetNumAnimation() const { return m_dAnimation.Length(); }
	int GetNumFacialAnimReps() const { return m_numFacialAnimReps; }


	int FindRep(TResource<HavokAnimationAPI::THavokAnimData>);





	// Returns one of the playing animations by its position in the list. The index must be valid.
	TAnimationRep& operator[](unsigned int id) { ASSERT(id < m_dAnimation.Length()); return m_dAnimation[id]; } // FUNCTION: SHH 0x10bf9820
	const TAnimationRep& operator[](unsigned int id) const { ASSERT(id < m_dAnimation.Length()); return m_dAnimation[id]; } // FUNCTION: SHH 0x10fca720







private:
	void* m_instanceData;
	bool m_dirty;
	int m_numFacialAnimReps;
	TArray<TAnimationRep> m_dAnimation;
};

struct TAnimationCallback;
void Skel_RegisterCallback(void* pSkelInst, TAnimationCallback* pCallback);
}

namespace TAnimationAPI { void LoadAnimations(const TArray<const char*>& packages, const TArray<const char*>& animNames, const TArray<bool>* pAnimNamesInUse, TArray<TResource<HavokAnimationAPI::THavokAnimData> >& handles, TArray<const char*>& noMatchesOut, bool); }
namespace TAnimationAPI { void Anim_GetAHOTransformTM(TResource<HavokAnimationAPI::THavokAnimData> animHandle, TMatrix4& transform); }
namespace TAnimationAPI { void* Skel_DefineBoneGroup(void* hAnim, const TArray<int>& boneIndices, const TArray<float>& boneWeights); }
// Returns true if the animations have changed since the pose was last updated.
inline bool TAnimationAPI::TSkeletonState::GetDirtyFlag() const { return m_dirty; }


namespace TAnimationAPI
{
struct TAnimationCallback
{
	void* m_SkelInst;
	TAnimationCallback* m_pNext;

	TAnimationCallback();
	TAnimationCallback(void* skelInst) : m_SkelInst(skelInst), m_pNext(0) {}
	virtual ~TAnimationCallback()
	{
		m_pNext = 0;
		m_SkelInst = 0;
	}
	virtual void Update(float Elapsed) = 0;
};

struct TSkeletonState;

void L_EliminateDuplicates(const TArray<const char*>& dSource, TArray<const char*>& dUnique);
const char* Resource_StatSkel(void* pData, int bytes, int iter, char* output);
void Skel_ProcessCallbacks(void* hAnim, float elapsed);
void Skel_RegisterCallback(void* hAnim, TAnimationCallback* pCallback);
void Skel_UnregisterCallback(void* hAnim, TAnimationCallback* pCallback);
void Resource_InitSkel(void* pData);
void Resource_InitAnim(void* pData);
void Resource_AnimMapUnload(void* pData);
void Resource_UnloadSkel(void* pData);
void* Resource_LoadAnim(TArchive& archive, int bytes, const TFileName& filename, void* pExtendedData);
void Resource_UnloadAnim(void* pData);
HavokAnimationAPI::THavokAnimData* GetAnimation(TArchive& archive, int bytes, int, int);
void ReleaseAnimation(HavokAnimationAPI::THavokAnimData* pAnim);
bool FacialAnimation_IsValid();
TFacialAnimation* FacialAnimation_Init();
TFacialAnimation* FacialAnimation_Get();
void ReleaseSkeletonInstance(void* hAnim);
TIDString Skel_GetBoneName(void* hAnim, int boneIndex);
TString Skel_GetSkelName(void* hAnim);
void* Skel_DefineBoneGroup(void* hAnim, const int* boneIndices, const float* weights);
void Skel_UpdateBoneGroup(void* hAnim, void* hBoneGroup, const float* weights);
void ReleaseBoneGroup(void* hBoneGroup);
int* Skel_GetParentIndices(void* hAnim);
void Skel_Update(TSkeletonState& state);
void Skel_PostAnimUpdate(TSkeletonState& state);
void Skel_SetModelToWorldMatrix(void* hAnim, const TMatrix4& transform);
void Skel_GetModelToWorldMatrix(void* hAnim, TMatrix4& transform);
void Skel_UpdateWorldMatrices(void* hAnim, const TMatrix4& transform);
void Skel_UpdateMatrixArray(void* hAnim, const TMatrix4& transform, TMatrix4* renderTransforms);
void Skel_SetBoneRenderTransform(void* hAnim, int boneIndex, const TMatrix4& transform, TMatrix4* renderTransforms);
void Skel_GetBoneTransformInLocalSpace(void* hAnim, int boneIndex, TMatrix4& transform);
void Skel_SetBoneTRSInLocalSpace(void* hAnim, int boneIndex, const TVector& translation, const TQuat& rotation, const TVector& scale);
void Skel_SetBoneTRSInModelSpace(void* hAnim, int boneIndex, const TVector& translation, const TQuat& rotation, const TVector& scale);
void Skel_GetBoneRefPoseS(void* hAnim, int boneIndex, TVector& transform);
void Skel_GetBoneRefPoseR(void* hAnim, int boneIndex, TQuat& transform);
void Skel_GetBoneRefPoseT(void* hAnim, int boneIndex, TVector& transform);
void Skel_GetBoneRefPoseM(void* hAnim, int boneIndex, TMatrix4& transform);
void Skel_GetFacialBlendWeights(void* hAnim, int numWeights, float* weights);
void Skel_GetPSDDriverBoneEulerAngles(void* hAnim, const TRndBoneData* bones, TRndPSDData* psdData);
void GetBoneGroupDebugInfo(TArray<TSkeletonBoneGroupsDebugInfo>&);
int Skel_GetBoneIndex(void* hAnim, const TIDString& boneName);
int Skel_GetBoneIndex(void* hAnim, const char* boneName);
int Skel_GetBoneCount(void* hAnim);
int Skel_GetBoneParent(void* hAnim, int boneIndex);
const TMatrix4* Skel_GetWorldMatrices(void* hAnim);
int Anim_GetCameraInfoNodes(TResource<HavokAnimationAPI::THavokAnimData> animHandle, const TAnimCameraInfo** nodes);
float Anim_GetLength(TResource<HavokAnimationAPI::THavokAnimData> animHandle); const char* Anim_GetName(TResource<HavokAnimationAPI::THavokAnimData> animHandle);
bool Anim_HasAHOData(TResource<HavokAnimationAPI::THavokAnimData> animHandle);
bool Anim_HasFacialAnimData(TResource<HavokAnimationAPI::THavokAnimData> animHandle);
void Skel_GetBoneTransformInWorldSpace(void* hAnim, int boneIndex, TMatrix4& transform);
void Skel_GetBoneTransformInModelSpace(void* hAnim, int boneIndex, TMatrix4& transform);
void Skel_ProcessCallbacks(void* hAnim, float elapsed);
void ReleaseBoneGroup(void* boneGroup);
}
namespace TAnimationAPI { void Skel_SetToRefPose(void* hAnim); void Skel_CopyBoneLocalSpaceTransform(void* hAnimSrc, int boneIndexSrc, void* hAnimDst, int boneIndexDst); void Skel_CopyBoneModelSpaceTransform(void* hAnimSrc, int boneIndexSrc, void* hAnimDst, int boneIndexDst); TString Anim_GetDefaultCharacter(TResource<HavokAnimationAPI::THavokAnimData> handle); }
namespace TAnimationAPI { int Anim_GetCameraDataIndex(TResource<HavokAnimationAPI::THavokAnimData> animHandle, const char* name); }
struct TRndModel; namespace TAnimationAPI { void Skel_GetOriginTransformForAnimInModelSpace(TResource<HavokAnimationAPI::THavokAnimData> animHandle, float time, TMatrix4& transform, bool bIncludeOriginBone); void Skel_GetOriginTRForAnimInModelSpace(TResource<HavokAnimationAPI::THavokAnimData> animHandle, float time, TVector& trans, TQuat& rot); void Skel_SetBoneTransformInLocalSpace(void* hAnim, int boneIndex, const TMatrix4& transform); void Skel_SetBoneTransformInModelSpace(void* hAnim, int boneIndex, const TMatrix4& transform, bool propagate); void Skel_VerifyAnimSet(void* instance, TResource<HavokAnimationAPI::THavokAnimData>* dAnimation, int nAnimation); void Skel_MapBones(void* instance, TResource<TRndModel>& meshModel, bool bOverrideShortcutExit); void Resource_GetDependencies(TArchiveReadFile& file, TArray<TFileDependency>& deps); }
namespace TAnimationAPI
{

void AttachBoneGroup(const char* name, void* skeleton, const char* skeletonName);
void AttachBoneGroup(const TString& name, void* skeleton, const TString& skeletonName);
void AttachBoneGroup(const TIDString& name, void* skeleton, const TString& skeletonName);
bool GetBoneGroupTCBoneAnimTarget(const char* name, void* skeleton, TCBoneAnimTarget& target);
bool GetBoneGroupTCBoneAnimTarget(const TString& name, void* skeleton, TCBoneAnimTarget& target);
bool GetBoneGroupTCBoneAnimTarget(const TIDString& name, void* skeleton, TCBoneAnimTarget& target);
bool BoneGroupExists(const char* name, void* skeleton);
bool BoneGroupExists(const TString& name, void* skeleton);
bool BoneGroupExists(const TIDString& name, void* skeleton);
void Skel_UpdateBoneGroup(void* hAnim, void* hBoneGroup, int boneCount, const int* boneIndices, float weight);
void Initialize();
void Shutdown();
}
namespace TAnimationAPI { void Initialize(); void Shutdown(); }

namespace TAnimationAPI
{
void* Resource_LoadSkel(TArchive& archive, int bytes, const TFileName& filename, void* pExtendedData);
const char* Resource_StatAnim(void* pData, int iIndex, int iSubIndex, char* pBuffer);
void* CreateNativeSkeletonData(TArchive& archive, int bytes, const TFileName& filename);
void* CreateNonNativeSkeletonData(TArchive& archive, int bytes, const TFileName& filename);
}
namespace TAnimationAPI { int Anim_GetNumCameraPaths(TResource<HavokAnimationAPI::THavokAnimData> animHandle); }

struct TCineCameraNode;
namespace TAnimationAPI { bool Anim_GetCameraData(TResource<HavokAnimationAPI::THavokAnimData> animHandle, float time, TCineCameraNode& data, int index); }

namespace HavokAnimationAPI { struct THavokSkeletonData; }
namespace TAnimationAPI
{
void* CreateSkeletonInstance(const TFileName& filename, TSkeletonState* pState);
void* CreateSkeletonInstance(TResource<HavokAnimationAPI::THavokSkeletonData>& skelData, TSkeletonState* pState, TFileName filename);
TSkeletonState* CreateSkeletonState(void* inst, TResource<HavokAnimationAPI::THavokAnimData> anim, float weight, void* group);
int Skel_GetBoneIndexFromRenderIndex(void* inst, int renderMatrixIndex);
}

#endif
