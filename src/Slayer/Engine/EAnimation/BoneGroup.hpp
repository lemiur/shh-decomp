#ifndef BONEGROUP_HPP
#define BONEGROUP_HPP
#include "XMLHeader.h"
#include "BoneGroup.h"
#include "StdAssert.h"
#include "SceneBoneAnimAPI.h"
#include "StdMem_Track.h"
#include "../../Tools/HavokTools/BoneGroupFileNames.h"














































// Returns the group definition at an index from GetBoneGroupHandle(). The index must be valid.
inline const TXMLBoneGroup& TXMLBoneGroupSkeletonData::GetBoneGroup(int boneGroup) const // FUNCTION: SHH 0x10faebc0
{
	ASSERTMSG(boneGroup >=0 && boneGroup < m_dBoneGroups.Length(), TString("INVALID BONE GROUP HANDLE"));
	return m_dBoneGroups.At(boneGroup);
}

















































































































// Returns the descendants of the root bone, without the root itself. Init() must have been called.
inline const TArray<TBoneInstance>& THierarchicalBoneInstance::GetChildBones() const // FUNCTION: SHH 0x10faee70
{
	ASSERTMSG(m_bBonesFound, TString("Trying to use an uninitialized hierarchical bone instance without this is not allowed"));
	return m_bones;
}

























// Returns the bones of the group. Only valid once every referenced group has been resolved.
inline TArray<TBoneInstance>& TBoneGroupInstance::GetBoneInstances() // FUNCTION: SHH 0x10faf100
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetBoneInstances initialization is not complete"));
	return m_dBones;
}
































// Returns the bone list that limits an animation to this group. Only valid once the group is complete.
inline const TCBoneAnimTarget& TBoneGroupInstance::GetTCBoneAnimTarget() const // FUNCTION: SHH 0x10fca600
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetTCBoneAnimTarget initialization is not complete"));
	return *m_pAnimTarget;
}























































// Returns a skeleton's definitions by their index from GetBoneGroupSkeletonDataHandle(). The index must be
// valid.
inline TXMLBoneGroupSkeletonData& TBoneGroupManager::GetBoneGroupSkeletonData(int skeletonData) // FUNCTION: SHH 0x10faed40
{
	ASSERTMSG((skeletonData<m_dBoneGroupSkeletonData.Length() && skeletonData >= 0), TString("INVALID BONE GROUP SKELETON DATA HANDLE"));
	return m_dBoneGroupSkeletonData.At(skeletonData);
}
// Returns the bone group instance at this index. An index out of range is an error.
inline TBoneGroupInstance* TBoneGroupManager::GetBoneGroupInstance(const int& boneGroup) // FUNCTION: SHH 0x10faf220
{
	ASSERTMSG(((Slong)boneGroup<m_dBoneGroupInstances.Length() && (Slong)boneGroup >= 0), TString("INVALID BONE HANDLE"));
	return m_dBoneGroupInstances[boneGroup];
}

#endif
