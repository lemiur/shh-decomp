#ifndef SCENEBONEANIMAPI_H
#define SCENEBONEANIMAPI_H

#include "../../Standard/StdDynArray.h"
#include "../../Standard/StdString.h"

struct TIDString;
struct TMatrix4;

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
void Skel_GetBoneTransformInWorldSpace(void* hAnim, int boneIndex, TMatrix4& transform);
void Skel_GetBoneTransformInModelSpace(void* hAnim, int boneIndex, TMatrix4& transform);
}

#endif
