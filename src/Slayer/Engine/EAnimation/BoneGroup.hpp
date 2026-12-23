#ifndef BONEGROUP_HPP
#define BONEGROUP_HPP
#include "XMLHeader.h"
#include "BoneGroup.h"
#include "StdAssert.h"
#include "SceneBoneAnimAPI.h"
#include "StdMem_Track.h"
#include "../../Tools/HavokTools/BoneGroupFileNames.h"















































inline const TXMLBoneGroup& TXMLBoneGroupSkeletonData::GetBoneGroup(int boneGroup) const // FUNCTION: SHH 0x10faebc0
{
	ASSERTMSG(boneGroup >=0 && boneGroup < m_dBoneGroups.Length(), TString("INVALID BONE GROUP HANDLE"));
	return m_dBoneGroups.At(boneGroup);
}


















































































































inline const TArray<TBoneInstance>& THierarchicalBoneInstance::GetChildBones() const // FUNCTION: SHH 0x10faee70
{
	ASSERTMSG(m_bBonesFound, TString("Trying to use an uninitialized hierarchical bone instance without this is not allowed"));
	return m_bones;
}


























inline TArray<TBoneInstance>& TBoneGroupInstance::GetBoneInstances() // FUNCTION: SHH 0x10faf100
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetBoneInstances initialization is not complete"));
	return m_dBones;
}

































inline const TCBoneAnimTarget& TBoneGroupInstance::GetTCBoneAnimTarget() const // FUNCTION: SHH 0x10fca600
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetTCBoneAnimTarget initialization is not complete"));
	return *m_pAnimTarget;
}

























































inline TXMLBoneGroupSkeletonData& TBoneGroupManager::GetBoneGroupSkeletonData(int skeletonData) // FUNCTION: SHH 0x10faed40
{
	ASSERTMSG((skeletonData<m_dBoneGroupSkeletonData.Length() && skeletonData >= 0), TString("INVALID BONE GROUP SKELETON DATA HANDLE"));
	return m_dBoneGroupSkeletonData.At(skeletonData);
}

inline TBoneGroupInstance* TBoneGroupManager::GetBoneGroupInstance(const int& boneGroup) // FUNCTION: SHH 0x10faf220
{
	ASSERTMSG(((Slong)boneGroup<m_dBoneGroupInstances.Length() && (Slong)boneGroup >= 0), TString("INVALID BONE HANDLE"));
	return m_dBoneGroupInstances[boneGroup];
}

#endif
