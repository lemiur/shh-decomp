#ifndef SCENEBONEANIMAPI_H
#define SCENEBONEANIMAPI_H

#include "../../Standard/StdDynArray.h"
#include "../../Standard/StdString.h"
#include "../../StdGlobal/StdGlobalResource.h"

struct TIDString;
struct TMatrix4;
struct TAnimCameraInfo;
namespace HavokAnimationAPI { struct THavokAnimData; }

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

struct TBoneDebugInfo
{
	TString m_name; /* +0x000 */
	int m_index; /* +0x004 */

}; // sizeof 0x8

struct TBoneGroupDebugInfo
{
	TString m_name; /* +0x000 */
	TArray<TBoneDebugInfo> m_dBones; /* +0x004 */

}; // sizeof 0x24

struct TSkeletonBoneGroupsDebugInfo
{
	TString m_name; /* +0x000 */
	TArray<TBoneGroupDebugInfo> m_dBoneGroups; /* +0x004 */

}; // sizeof 0x24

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

void GetBoneGroupDebugInfo(TArray<TSkeletonBoneGroupsDebugInfo>&);
int Skel_GetBoneIndex(void* hAnim, const TIDString& boneName);
int Skel_GetBoneIndex(void* hAnim, const char* boneName);
int Skel_GetBoneCount(void* hAnim);
int Skel_GetBoneParent(void* hAnim, int boneIndex);
const TMatrix4* Skel_GetWorldMatrices(void* hAnim);
int Anim_GetCameraInfoNodes(TResource<HavokAnimationAPI::THavokAnimData> animHandle, const TAnimCameraInfo** nodes);
bool Anim_HasAHOData(TResource<HavokAnimationAPI::THavokAnimData> animHandle);
bool Anim_HasFacialAnimData(TResource<HavokAnimationAPI::THavokAnimData> animHandle);
void Skel_GetBoneTransformInWorldSpace(void* hAnim, int boneIndex, TMatrix4& transform);
void Skel_GetBoneTransformInModelSpace(void* hAnim, int boneIndex, TMatrix4& transform);
}



namespace TAnimationAPI
{
struct TAnimationRep
{
	TAnimationRep();
	TAnimationRep(TResource<HavokAnimationAPI::THavokAnimData>, void*, float, float);
	~TAnimationRep();
	void SetAnimation(TResource<HavokAnimationAPI::THavokAnimData>);
	void SetBoneGroup(void*);
	void SetUpdateTrackMaskFlag(bool flag) { m_updateTrackMask = flag; }
	void SetDirtyFlag(bool);
	void SetIsFacialFlag(bool flag) { m_isFacial = flag; }
	void SetTime(float t) { m_time = t; }
	void SetWeight(float w) { m_weight = w; }
	TResource<HavokAnimationAPI::THavokAnimData> GetAnimation() const;
	void* GetBoneGroup() const;
	bool GetUpdateTrackMaskFlag() const;
	bool GetDirtyFlag() const;
	bool GetIsFacialFlag() const;
	float GetTime() const;
	float GetWeight() const;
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
}

#endif
