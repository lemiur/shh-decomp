// include: c:\slayer\pc\slayer\engine\eanimation
#include "SceneBoneAnimAPI.h"
#include "StdSequenceOptimizers.hpp"
#include "StdDynArray.hpp"
#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include "TXMLPropertyFormatter.hpp"
#include <BoneGroup.hpp>
#include <HavokAnimationAPI.h>
#include "../../StdGlobal/EGInterface.h"
#include "XMLDataLoader.hpp"
enum { INVALID_BONE_GROUP_INSTANCE = -1, INVALID_BONE_GROUP_SKELETON_DATA = -1 };
TXMLIDSRef::TXMLIDSRef() // FUNCTION: SHH 0x10fa5e60
{
}
// include: c:\slayer\PC
TXMLIDSRef::TXMLIDSRef(const TXMLIDSRef& other) // FUNCTION: SHH 0x10fa5e80
{
	m_name = other.m_name;
}

void TXMLIDSRef::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10fa5ee0 // Open. The XML attribute call agrees, but the retail frame retains initialization from the inlined formatter
{
	f.XML_Attr("Name", m_name);
}

TXMLStrRef::TXMLStrRef() // FUNCTION: SHH 0x10fa5f10
{
}

TXMLStrRef::TXMLStrRef(const TXMLStrRef& other) // FUNCTION: SHH 0x10fa5f30
{
	m_name = other.m_name;
}

void TXMLStrRef::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10fa5f90 // Open. The XML attribute call agrees, but the retail frame retains initialization from the inlined formatter
{
	f.XML_Attr("Name", m_name);
}

TXMLBoneGroup::TXMLBoneGroup() // FUNCTION: SHH 0x10fa5fc0
{
	m_bones.Clear();
	m_excludedBones.Clear();
	m_hierarchicalBones.Clear();
	m_excludedHierarchicalBones.Clear();
	m_boneGroupRefs.Clear();
}

TXMLBoneGroup::TXMLBoneGroup(const TXMLBoneGroup& other) : m_name(other.m_name) // FUNCTION: SHH 0x10fa60d0
{
	m_bones.Clear();
	m_excludedBones.Clear();
	m_hierarchicalBones.Clear();
	m_excludedHierarchicalBones.Clear();
	m_boneGroupRefs.Clear();
	for (int i = other.m_bones.Length() - 1; i >= 0; --i)
	{
		m_bones.Add(other.m_bones[i]);
	}
	for (int i = other.m_excludedBones.Length() - 1; i >= 0; --i)
	{
		m_excludedBones.Add(other.m_excludedBones[i]);
	}
	for (int i = other.m_hierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_hierarchicalBones.Add(other.m_hierarchicalBones[i]);
	}
	for (int i = other.m_excludedHierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_excludedHierarchicalBones.Add(other.m_excludedHierarchicalBones.At(i));
	}
	for (int i = other.m_boneGroupRefs.Length() - 1; i >= 0; --i)
	{
		m_boneGroupRefs.Add(other.m_boneGroupRefs.At(i));
	}
}

void TXMLBoneGroup::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10fa6450
{
	f.XML_Attr("Name", m_name);
	f.XML_ElementList("Bone", m_bones, INT_MAX);
	f.XML_ElementList("ExcludedBone", m_excludedBones, INT_MAX);
	f.XML_ElementList("HierarchicalBone", m_hierarchicalBones, INT_MAX);
	f.XML_ElementList("ExcludedHierarchicalBone", m_excludedHierarchicalBones, INT_MAX);
	f.XML_ElementList("BoneGroupRef", m_boneGroupRefs, INT_MAX);
}

void TXMLBoneGroup::GetName(TString& name) const // FUNCTION: SHH 0x10fa6510
{
	name.Set(m_name.ToCharPtr());
}

void TXMLBoneGroup::GetBoneNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa6540
{
	for (int i = m_bones.Length() - 1; i >= 0; --i)
	{
		names.Add(m_bones.At(i).GetName().ToString());
	}
}

void TXMLBoneGroup::GetExcludedBoneNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa65e0
{
	for (int i = m_excludedBones.Length() - 1; i >= 0; --i)
	{
		names.Add(m_excludedBones.At(i).GetName().ToString());
	}
}

void TXMLBoneGroup::GetHierarchicalBoneNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa6680
{
	for (int i = m_hierarchicalBones.Length() - 1; i >= 0; --i)
	{
		names.Add(m_hierarchicalBones.At(i).GetName().ToString());
	}
}

void TXMLBoneGroup::GetExcludedHierarchicalBoneNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa6720
{
	for (int i = m_excludedHierarchicalBones.Length() - 1; i >= 0; --i)
	{
		names.Add(m_excludedHierarchicalBones.At(i).GetName().ToString());
	}
}

void TXMLBoneGroup::GetBoneGroupRefNames(TArray<TString>& names) const // FUNCTION: SHH 0x10fa67c0
{
	for (int i = m_boneGroupRefs.Length() - 1; i >= 0; --i)
	{
		names.Add(m_boneGroupRefs.At(i).GetName().ToString());
	}
}

TXMLBoneGroup& TXMLBoneGroup::operator=(const TXMLBoneGroup& other) // FUNCTION: SHH 0x10fa6870
{
	m_name = other.m_name;
	m_bones.Clear();
	m_excludedBones.Clear();
	m_hierarchicalBones.Clear();
	m_excludedHierarchicalBones.Clear();
	m_boneGroupRefs.Clear();
	for (int i = other.m_bones.Length() - 1; i >= 0; --i)
	{
		m_bones.Add(other.m_bones[i]);
	}
	for (int i = other.m_excludedBones.Length() - 1; i >= 0; --i)
	{
		m_excludedBones.Add(other.m_excludedBones[i]);
	}
	for (int i = other.m_hierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_hierarchicalBones.Add(other.m_hierarchicalBones.At(i));
	}
	for (int i = other.m_excludedHierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_excludedHierarchicalBones.Add(other.m_excludedHierarchicalBones.At(i));
	}
	for (int i = other.m_boneGroupRefs.Length() - 1; i >= 0; --i)
	{
		m_boneGroupRefs.Add(other.m_boneGroupRefs.At(i));
	}
	return *this;
}

TXMLBoneGroupSkeletonData::TXMLBoneGroupSkeletonData(const char* name) : m_name(name) // FUNCTION: SHH 0x10fa6a70
{
	m_dBoneGroups.Clear();
	m_dFileNames.Clear();
	TString fileName("%s_bonegroup", name);
	fileName.ToLower();
	m_dFileNames.Add(fileName);
}

TXMLBoneGroupSkeletonData::TXMLBoneGroupSkeletonData(const TString& name) : m_name(name) // FUNCTION: SHH 0x10fa6b30
{
	m_dBoneGroups.Clear();
	m_dFileNames.Clear();
	TString fileName = name + TString("_bonegroup");
	fileName.ToLower();
	m_dFileNames.Add(fileName);
}

TXMLBoneGroupSkeletonData::TXMLBoneGroupSkeletonData(const TXMLBoneGroupSkeletonData& other) : m_name(other.m_name) // FUNCTION: SHH 0x10fa6c20
{
	m_dBoneGroups.Clear();
	for (int i = other.m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		m_dBoneGroups.Add(other.m_dBoneGroups.At(i));
	}
	m_dFileNames.Clear();
	for (int i = other.m_dFileNames.Length() - 1; i >= 0; --i)
	{
		m_dFileNames.Add(other.m_dFileNames.At(i));
	}
}

TXMLBoneGroupSkeletonData& TXMLBoneGroupSkeletonData::operator=(const TXMLBoneGroupSkeletonData& other) // FUNCTION: SHH 0x10fa6d30
{
	m_name = other.m_name;
	m_dBoneGroups.Clear();
	for (int i = other.m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		m_dBoneGroups.Add(other.m_dBoneGroups.At(i));
	}
	m_dFileNames.Clear();
	for (int i = other.m_dFileNames.Length() - 1; i >= 0; --i)
	{
		m_dFileNames.Add(other.m_dFileNames.At(i));
	}
	return *this;
}

bool TXMLBoneGroupSkeletonData::operator==(const TXMLBoneGroupSkeletonData& other) // FUNCTION: SHH 0x10fa6df0
{
	if (m_name != other.m_name || m_dBoneGroups.Length() != other.m_dBoneGroups.Length() || m_dFileNames.Length() != other.m_dFileNames.Length())
	{
		return false;
	}
	for (int i = other.m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		if (m_dBoneGroups[i] != other.m_dBoneGroups[i])
		{
			return false;
		}
	}
	for (int i = m_dFileNames.Length() - 1; i >= 0; --i)
	{
		if (m_dFileNames[i] != other.m_dFileNames[i])
		{
			return false;
		}
	}
	return true;
}

bool TXMLBoneGroupSkeletonData::operator!=(const TXMLBoneGroupSkeletonData& other) // FUNCTION: SHH 0x10fa6f70
{
	return !(*this == other);
}

























































void TXMLBoneGroupSkeletonData::AddBoneGroup(const TXMLBoneGroup& boneGroup) // FUNCTION: SHH 0x10fa6fa0
{
	ASSERTMSG(m_dBoneGroups.AddUnique(boneGroup) != -1, TString("Bone Group %s is not unique for skeleton %s", boneGroup.GetName().ToCharPtr(), m_name.ToCharPtr()));
}

void TXMLBoneGroupSkeletonData::AddFileName(const char* name) // FUNCTION: SHH 0x10fa70c0
{
	AddFileName(TString(name));
}

void TXMLBoneGroupSkeletonData::AddFileName(const TString& name) // FUNCTION: SHH 0x10fa7130
{
	TString file(name);
	file.ToLower();
	file.Path_StripExt();




	ASSERTMSG(m_dFileNames.AddUnique(file)!=-1, TString("File name %s is not unique for skeleton %s", *name, m_name.ToCharPtr()));
}

const int TXMLBoneGroupSkeletonData::GetBoneGroupHandle(const char* name) const // FUNCTION: SHH 0x10fa7280
{
	return GetBoneGroupHandle(TIDString(name));
}

const int TXMLBoneGroupSkeletonData::GetBoneGroupHandle(const TString& name) const // FUNCTION: SHH 0x10fa72f0
{
	return GetBoneGroupHandle(TIDString(name));
}

const int TXMLBoneGroupSkeletonData::GetBoneGroupHandle(const TIDString& name) const // FUNCTION: SHH 0x10fa7360
{
	for (int i = m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		if (name == m_dBoneGroups.At(i).GetName())
		{
			return i;
		}
	}
	return -1;
}

TBoneInstance::TBoneInstance(const TIDString& name, int index) : m_name(name), m_index(index) // FUNCTION: SHH 0x10fa73d0
{
}

TBoneInstance::TBoneInstance(const TXMLIDSRef& bone, int index) : m_index(index) // FUNCTION: SHH 0x10fa7400
{
	m_name = bone.m_name;
}

TBoneInstance::TBoneInstance(const TBoneInstance& other) : m_name(other.m_name), m_index(other.m_index) // FUNCTION: SHH 0x10fa7460
{
}

THierarchicalBoneInstance::THierarchicalBoneInstance(const TIDString& name) : m_root(name, 0), m_bBonesFound(false) // FUNCTION: SHH 0x10fa74a0
{
	m_bones.Clear();
}

THierarchicalBoneInstance::THierarchicalBoneInstance(const THierarchicalBoneInstance& other)
	: m_root(other.m_root), m_bBonesFound(other.m_bBonesFound) // FUNCTION: SHH 0x10fa7520
{
	m_bones.Clear();
	for (int i = other.m_bones.Length() - 1; i >= 0; --i)
	{
		m_bones.Add(TBoneInstance(other.m_bones[i]));

	}
}

THierarchicalBoneInstance& THierarchicalBoneInstance::operator=(const THierarchicalBoneInstance& other) // FUNCTION: SHH 0x10fa7610
{
	// Assignment preserves the destination's m_bBonesFound flag.
	m_root = other.m_root;
	m_bones.Clear();
	for (int i = other.m_bones.Length() - 1; i >= 0; --i)
	{
		m_bones.Add(TBoneInstance(other.m_bones[i]));

	}
	return *this;
}

bool THierarchicalBoneInstance::operator==(const THierarchicalBoneInstance& other) const // FUNCTION: SHH 0x10fa76f0
{
	if (m_bones.Length() != other.m_bones.Length() || m_root != other.m_root)
	{
		return false;
	}
	for (int i = m_bones.Length() - 1; i >= 0; --i)
	{
		if (!(m_bones[i] == other.m_bones[i]))
		{
			return false;
		}
	}
	return true;
}

bool THierarchicalBoneInstance::operator!=(const THierarchicalBoneInstance& other) const // FUNCTION: SHH 0x10fa7810
{
	return !(*this == other);
}
























bool THierarchicalBoneInstance::Init(HavokAnimationAPI::THavokSkeletonData* skeleton) // FUNCTION: SHH 0x10fa7840
{
	ASSERTMSG(skeleton, TString("THavokSkeletonData pointer is NULL in heirarchical bone instance %s this is not allowed", m_root.GetName().ToCharPtr()));
	m_bBonesFound = true;
	if (skeleton->GetBoneIndex(m_root.GetName()) < 0)
	{
		return false;
	}
	m_root.SetIndex(skeleton->GetBoneIndex(m_root.GetName()));
	for (int i = skeleton->GetNumBones() - 1; i >= 0; --i)
	{
		for (int parent = skeleton->GetBoneParentIndex(i); parent >= 0 && parent < skeleton->GetNumBones(); parent = skeleton->GetBoneParentIndex(parent))
		{
			if (parent == m_root.GetIndex())
			{
				m_bones.Add(TBoneInstance(TIDString(skeleton->GetBoneName(i)), i));
				break;
			}
		}
	}
	return true;
}



















TBoneGroupInstance::TBoneGroupInstance(int boneGroup, HavokAnimationAPI::THavokSkeletonData* skeleton, int skeletonData)
	: m_iBoneGroup(boneGroup), m_pAnimTarget(0), m_pSkeleton(skeleton), m_bBonesFound(false) // FUNCTION: SHH 0x10fa7b10
{
	ASSERTMSG(m_pSkeleton, TString("THavokSkeletonData pointer is NULL in bone group instance this is not allowed"));
	ASSERTMSG(skeletonData!=INVALID_BONE_GROUP_SKELETON_DATA, TString("Invalid skeleton data this skeleton does not exists in bone group manager"));
	m_iSkeletonData = skeletonData;
	m_dBones.Clear();
	m_dUnfinishedGroups.Clear();
	m_dUnfinishedGroups.Add(NULL);
}




TBoneGroupInstance::TBoneGroupInstance(const TBoneGroupInstance& other)
	: m_iBoneGroup(other.m_iBoneGroup), m_pSkeleton(other.m_pSkeleton), m_bBonesFound(other.m_bBonesFound) // FUNCTION: SHH 0x10fa7d20
{
	ASSERTMSG(m_pSkeleton, TString("THavokSkeletonData pointer is NULL in bone group instance this is not allowed"));
	m_dBones.Clear();
	m_dUnfinishedGroups.Clear();
	m_dExcludedBones.Clear();
	for (int i = other.m_dBones.Length() - 1; i >= 0; --i)
	{
		m_dBones.Add(TBoneInstance(other.m_dBones[i]));
	}
	for (int i = other.m_dUnfinishedGroups.Length() - 1; i >= 0; --i)
	{
		m_dUnfinishedGroups.Add(other.m_dUnfinishedGroups[i]);
	}
	for (int i = other.m_dExcludedBones.Length() - 1; i >= 0; --i)
	{
		m_dExcludedBones.Add(other.m_dExcludedBones.At(i));
	}
	if (m_pAnimTarget && other.m_pAnimTarget)
	{
		*m_pAnimTarget = *other.m_pAnimTarget;
	}
	else if (!m_pAnimTarget)
	{
		m_pAnimTarget = new TCBoneAnimTarget(*other.m_pAnimTarget);
	}
	else
	{
		delete m_pAnimTarget;
		m_pAnimTarget = 0;
	}
	m_iSkeletonData = other.m_iSkeletonData;
}

TBoneGroupInstance::~TBoneGroupInstance() // FUNCTION: SHH 0x10fa8130
{
	if (m_pAnimTarget)
	{
		delete m_pAnimTarget;
		m_pAnimTarget = 0;
	}
}

TBoneGroupInstance& TBoneGroupInstance::operator=(const TBoneGroupInstance& other) // FUNCTION: SHH 0x10fa81e0
{
	m_iSkeletonData = other.m_iSkeletonData;
	m_pSkeleton = other.m_pSkeleton;
	if (m_pAnimTarget && other.m_pAnimTarget)
	{
		*m_pAnimTarget = *other.m_pAnimTarget;
	}
	else if (!m_pAnimTarget)
	{
		m_pAnimTarget = new TCBoneAnimTarget(*other.m_pAnimTarget);
	}
	else
	{
		delete m_pAnimTarget;
		m_pAnimTarget = 0;
	}
	m_dBones.Clear();
	m_dUnfinishedGroups.Clear();
	// The original then shares the other instance's target pointer, dropping the copy made above.
	m_pAnimTarget = other.m_pAnimTarget;
	for (int i = other.m_dBones.Length() - 1; i >= 0; --i)
	{
		m_dBones.Add(other.m_dBones[i]);
	}
	for (int i = other.m_dUnfinishedGroups.Length() - 1; i >= 0; --i)
	{
		m_dUnfinishedGroups.Add(other.m_dUnfinishedGroups.At(i));
	}
	for (int i = other.m_dExcludedBones.Length() - 1; i >= 0; --i)
	{
		m_dExcludedBones.Add(other.m_dExcludedBones.At(i));
	}
	if (m_dUnfinishedGroups.Length() == 0)
	{
		m_dUnfinishedGroups.Shrink();
	}
	m_iBoneGroup = other.m_iBoneGroup;
	return *this;
}



























void TBoneGroupInstance::CreateTCBoneAnimTarget() // FUNCTION: SHH 0x10fa8470
{
	ASSERTMSG(!m_pAnimTarget, TString("TCBoneAnimTarget already exists in bone group &s for skeleton", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(m_iBoneGroup).GetName().ToCharPtr()));
	m_pAnimTarget = new TCBoneAnimTarget;
	m_pAnimTarget->m_name = GetName();
	m_pAnimTarget->m_nBones = m_dBones.Length();
	m_pAnimTarget->m_bones = new int[m_pAnimTarget->m_nBones];
	for (int i = m_dBones.Length() - 1; i >= 0; --i)
	{
		m_pAnimTarget->m_bones[i] = m_dBones.At(i).GetIndex();
	}
}




int TBoneGroupInstance::GetBoneIndex(const TIDString& name) const // FUNCTION: SHH 0x10fa86e0
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetBoneIndex initialization is not complete"));
	ASSERTMSG(m_bBonesFound, TString("Trying to initialize bone group without calling GetBonesFromSkeleton this is not allowed"));
	for (int i = m_dBones.Length() - 1; i >= 0; --i)
	{
		if (name == m_dBones.At(i).GetName())
		{
			return m_dBones.At(i).GetIndex();
		}
	}
	return -1;
}



void TBoneGroupInstance::GetBoneIndices(TArray<int>& indices) const // FUNCTION: SHH 0x10fa8940
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetBoneInstances initialization is not complete"));
	ASSERTMSG(m_bBonesFound, TString("Trying to initialize bone group %s without calling GetBonesFromSkeleton this is not allowed"));
	for (int i = m_dBones.Length() - 1; i >= 0; --i)
	{
		indices.Add(m_dBones.At(i).GetIndex());
	}
}


const int TBoneGroupInstance::GetBoneHandle(const TIDString& name) const // FUNCTION: SHH 0x10fa8b20
{
	ASSERTMSG(m_dUnfinishedGroups.Length()==0, TString("Illegal call to GetBoneHandle initialization is not complete"));
	ASSERTMSG(m_bBonesFound, TString("Trying to initialize bone group without calling GetBonesFromSkeleton this is not allowed"));
	for (int i = m_dBones.Length() - 1; i >= 0; --i)
	{
		if (name == m_dBones.At(i).GetName())
		{
			return i;
		}
	}
	return -1;
}

void TBoneGroupInstance::GetBonesFromSkeleton() // FUNCTION: SHH 0x10fa8d70
{
	m_bBonesFound = true;
	m_dExcludedBones.Clear();
	GetBonesFromSkeleton(m_iBoneGroup);
}

void TBoneGroupInstance::RemoveReferences() // FUNCTION: SHH 0x10fa8db0
{
	for (int i = m_dUnfinishedGroups.Length() - 1; i >= 0; --i)
	{
		ResolveReference(m_dUnfinishedGroups[i]);
	}
	m_dUnfinishedGroups.Clear();
	m_dUnfinishedGroups.Shrink();
	m_dExcludedBones.Clear();
	m_dExcludedBones.Shrink();
	CreateTCBoneAnimTarget();
}

void TBoneGroupInstance::GetBonesFromSkeleton(int group) // FUNCTION: SHH 0x10fa8e70
{
	bool isOwnGroup = (m_iBoneGroup == group);
	TArray<TIDString> exclusions;
	exclusions.Clear();
	if (isOwnGroup)
	{
		for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedBones().Length() - 1; i >= 0; --i)
		{
			m_dExcludedBones.Add(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedBones()[i].GetName());
		}
	}
	else
	{
		for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedBones().Length() - 1; i >= 0; --i)
		{
			exclusions.Add(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedBones()[i].GetName());
		}
	}
	TArray<THierarchicalBoneInstance> hierarchicalBones;
	for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedHierarchicalBones().Length() - 1; i >= 0; --i)
	{
		THierarchicalBoneInstance bone(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedHierarchicalBones()[i].GetName());
		if (bone.Init(m_pSkeleton))
		{
			if (isOwnGroup)
			{
				m_dExcludedBones.Add(bone.GetRoot().GetName());
				for (int j = bone.GetChildBones().Length() - 1; j >= 0; --j)
				{
					m_dExcludedBones.Add(bone.GetChildBones()[j].GetName());
				}
			}
			else
			{
				exclusions.Add(bone.GetRoot().GetName());
				for (int j = bone.GetChildBones().Length() - 1; j >= 0; --j)
				{
					exclusions.Add(bone.GetChildBones()[j].GetName());
				}
			}
		}
		else
		{
			Warning(WARNING_Scripting, TString("Invalid excluded hierarchical bone name %s in bone group %s", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedHierarchicalBones()[i].GetName().ToCharPtr(), TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetName().ToCharPtr()));
		}
	}
	for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetHierarchicalBones().Length() - 1; i >= 0; --i)
	{
		if (!IsExcluded(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetHierarchicalBones()[i].GetName(), exclusions))
		{
			THierarchicalBoneInstance bone(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetHierarchicalBones()[i].GetName());
			if (bone.Init(m_pSkeleton))
			{
				hierarchicalBones.Add(bone);
			}
			else
			{
				// Original bug: reads exclusions hierarchical bone array instead of hierarchical bones.
				Warning(WARNING_Scripting, TString("Invalid bone name %s in bone group %s", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetExcludedHierarchicalBones()[i].GetName().ToCharPtr(), TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetName().ToCharPtr()));
			}
		}
	}
	for (int i = hierarchicalBones.Length() - 1; i >= 0; --i)
	{
		m_dBones.Add(hierarchicalBones[i].GetRoot());
		for (int j = hierarchicalBones[i].GetChildBones().Length() - 1; j >= 0; --j)
		{
			if (!IsExcluded(hierarchicalBones[i].GetChildBones()[j].GetName(), exclusions))
			{
				m_dBones.Add(hierarchicalBones[i].GetChildBones()[j]);
			}
		}
	}
	for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBones().Length() - 1; i >= 0; --i)
	{
		if (m_pSkeleton->GetBoneIndex(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBones()[i].GetName()) > 0)
		{
			if (!IsExcluded(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBones()[i].GetName(), exclusions))
			{
				m_dBones.Add(TBoneInstance(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBones()[i], m_pSkeleton->GetBoneIndex(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBones()[i].GetName())));
			}
		}
		else
		{
			Warning(WARNING_Scripting, TString("Unknown Bone %s in bone group %s", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetBones()[i].GetName().ToCharPtr(), TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(group).GetName().ToCharPtr()));
		}
	}
}



































bool TBoneGroupInstance::Init() // FUNCTION: SHH 0x10fa9b40
{
	ASSERTMSG(m_bBonesFound, TString("Trying to initialize a bone group without calling GetBonesFromSkeleton this is not allowed"));
	m_dUnfinishedGroups.Clear();
	for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(m_iBoneGroup).GetBoneGroupRefs().Length() - 1; i >= 0; --i)
	{
		int handle = TBoneGroupManager::Instance()->GetBoneGroupInstanceHandle(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(m_iBoneGroup).GetBoneGroupRefs()[i].GetName(), m_pSkeleton);
		if (handle != -1 && !TBoneGroupManager::Instance()->GetBoneGroupInstance(handle)->InitComplete())
		{
			m_dUnfinishedGroups.Add(TBoneGroupManager::Instance()->GetBoneGroupInstance(handle));
		}
		else if (handle != -1)
		{
			for (int j = TBoneGroupManager::Instance()->GetBoneGroupInstance(handle)->GetBoneInstances().Length() - 1; j >= 0; --j)
			{
				if (!IsExcluded(TBoneGroupManager::Instance()->GetBoneGroupInstance(handle)->GetBoneInstances()[j].GetName()))
				{
					m_dBones.Add(TBoneGroupManager::Instance()->GetBoneGroupInstance(handle)->GetBoneInstances()[j]);
				}
			}
		}
	}
	if (m_dUnfinishedGroups.Length() == 0)
	{
		m_dUnfinishedGroups.Shrink();
		m_dExcludedBones.Clear();
		m_dExcludedBones.Shrink();
		CreateTCBoneAnimTarget();
	}
	return m_dUnfinishedGroups.Length() == 0;
}








bool TBoneGroupInstance::FinishInit() // FUNCTION: SHH 0x10fa9ee0
{
	for (int i = m_dUnfinishedGroups.Length() - 1; i >= 0; --i)
	{
		if (m_dUnfinishedGroups[i]->InitComplete())
		{
			for (int j = m_dUnfinishedGroups[i]->GetBoneInstances().Length() - 1; j >= 0; --j)
			{
				if (!IsExcluded(m_dUnfinishedGroups[i]->GetBoneInstances()[j].GetName()))
				{
					m_dBones.Add(m_dUnfinishedGroups[i]->GetBoneInstances()[j]);
				}
			}
			m_dUnfinishedGroups.Remove(i);
		}
	}
	if (m_dUnfinishedGroups.Length() == 0)
	{
		m_dExcludedBones.Clear();
		m_dUnfinishedGroups.Shrink();
		m_dExcludedBones.Shrink();
		CreateTCBoneAnimTarget();
	}
	return m_dUnfinishedGroups.Length() == 0;
}



void TBoneGroupInstance::CleanupLevelData() // FUNCTION: SHH 0x10faa100
{
	m_dUnfinishedGroups.Reset();
	m_dExcludedBones.Reset();
	m_dBones.Reset();
	if (m_pAnimTarget)
	{
		delete m_pAnimTarget;
		m_pAnimTarget = 0;
	}
}











void TBoneGroupInstance::ResolveReference(const TBoneGroupInstance* boneGroup) // STUB: SHH 0x10faa170 // The declined bone lookup helpers are missing eight bytes of frame reservation. // /Ob1 probe: frame 0x1f0 vs retail 0x200; no single budget step gives it (first-site charge 1-64: 1f0,1f0,1f0,1e8,1dc,1d8,1c0; caller IL 1-64: 1f0,1f0,1f8,1f8,204,21c,240; extra later site: 1f0,1f0,1f0,1f0,1f0,1f0,1f0) // X360 _d local names (queue, checkList, currentGroup, hnd2) are byte-neutral; only the high 16-byte reservation block differs (slots below 0x1b0 equal)
{
	ASSERTMSG(boneGroup, TString("NULL pointer passes into ResolveReference tell Neal this should never happen"));
	Warning(WARNING_Scripting, TString("Bone group instance could not finish init constains a circular reference", boneGroup->GetName().ToCharPtr()));

	TArray<int> queue;
	queue.Clear();
	queue.Add(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroupHandle(boneGroup->GetName()));

	TArray<int> checkList;
	checkList.Clear();
	checkList.Add(TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroupHandle(boneGroup->GetName()));

	while (queue.Length() > 0)
	{
		int currentGroup = queue.Pop();
		GetBonesFromSkeleton(currentGroup);

		for (int i = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetBoneGroupRefs().Length() - 1; i >= 0; --i)
		{
			int hnd = TBoneGroupManager::Instance()->GetBoneGroupInstanceHandle(
				TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetBoneGroupRefs()[i].GetName(),
				m_pSkeleton);

			ASSERTMSG(hnd!=INVALID_BONE_GROUP_INSTANCE, TString("Invalid bone group instance handle in ResolveReference this should never happen the problem is most likely in CreateBoneGroupInstance"));

			if (TBoneGroupManager::Instance()->GetBoneGroupInstance(hnd)->InitComplete())
			{
				// Original bug: initializes j but tests, decrements and indexes with outer i.
				for (int j = TBoneGroupManager::Instance()->GetBoneGroupInstance(hnd)->GetBoneInstances().Length() - 1; i >= 0; --i)
				{
					if (!IsExcluded(TBoneGroupManager::Instance()->GetBoneGroupInstance(hnd)->GetBoneInstances()[i].GetName()))
					{
						m_dBones.Add(TBoneGroupManager::Instance()->GetBoneGroupInstance(hnd)->GetBoneInstances()[i]);
					}
				}
			}
			else
			{
				int hnd2 = TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroupHandle(
					TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetBoneGroupRefs()[i].GetName());

				if (hnd2 != -1)
				{
					if (checkList.AddUnique(hnd2) == -1)
					{

						ASSERTMSG(FALSE, TString("Creating a possible circular reference in bone group %s referencing bone group %s this can cause an infinite loop in final builds so you have to remove this bone group reference", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetName(), TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(hnd2).GetName()));
					}
					else
					{
						queue.Add(hnd2);
					}
				}
				else
				{
					Warning(WARNING_Scripting, TString("Undefined bone group %s used in bone group %s", TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetBoneGroupRefs()[i].GetName(), TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(currentGroup).GetName()));
				}
			}
		}
	}
}

TBoneGroupManager::TBoneGroupXmlList::TBoneGroupXmlList() // FUNCTION: SHH 0x10faaa20
{
	m_dBoneGroups.Clear();
	m_dFiles.Clear();
}

void TBoneGroupManager::TBoneGroupXmlList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10faaa90
{
	f.XML_ElementList("File", m_dFiles, INT_MAX);
	f.XML_ElementList("BoneGroup", m_dBoneGroups, INT_MAX);
}

void TBoneGroupManager::AddSkeleton(const TString& name) // FUNCTION: SHH 0x10faaaf0
{
	TString skeletonFile = name + TString("_bonegroup");
	bool hasXmb = false;
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(skeletonFile, RESOURCETYPE_BINARY_XML))
	{
		hasXmb = true;
	}
	bool hasXml = false;
	if (IStandard->base.pIF->pRes->QueryResourceExists(skeletonFile, RESOURCETYPE_XML))
	{
		hasXml = true;
	}
	bool bAlreadyExists = false;
	if (GetBoneGroupSkeletonDataHandle(name) != -1)
	{
		bAlreadyExists = true;
	}
	if (bAlreadyExists || (!hasXml && !hasXmb))
	{
		return;
	}
	m_dBoneGroupSkeletonData.Push(TXMLBoneGroupSkeletonData(name));
	int skelIdx = m_dBoneGroupSkeletonData.Length() - 1;
	for (int i = 0; i < m_dBoneGroupSkeletonData[skelIdx].GetFileNames().Length(); ++i)
	{
		TFileName fileName(m_dBoneGroupSkeletonData[skelIdx].GetFileNames()[i].GetBufPtr(), LOWERCASE);
		fileName.SetExt("xml");
		TBoneGroupXmlList list;
		bool bLoaded = false;
		bool found = false;
		TFileName path;
		if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_XML, path)) || IStandard->base.pIF->pRes->QueryPath(fileName.GetFile(REMOVE_EXT), RESOURCETYPE_XML, path))
		{
			found = true;
			bLoaded = TXMLDataLoader::XML_Deserialize("BoneGroups", list, path, true);
		}
		else
		{
			Warning(WARNING_Scripting, TString("Invalid Bone Group File Name %s", skeletonFile.GetBufPtr()));
		}
		if (found && !bLoaded)
		{
			Warning(WARNING_Scripting, TString("XML Deserialize Failed For Bone Group File Name %s", m_dBoneGroupSkeletonData[skelIdx].GetFileNames()[i].GetBufPtr()));
		}
		else if (bLoaded)
		{
			InsertNewEntries(list, skelIdx);
		}
	}
}












TBoneGroupManager* TBoneGroupManager::ms_pInstance;

TBoneGroupManager* TBoneGroupManager::Instance() // FUNCTION: SHH 0x10fab150
{
	if (!ms_pInstance)
	{
		ms_pInstance = new TBoneGroupManager;
	}
	return ms_pInstance;
}

TBoneGroupInstance* TBoneGroupManager::GetBoneGroupInstance(const TIDString& name, TArray<int>& indices) // FUNCTION: SHH 0x10fab1e0
{
	for (int i = indices.Length() - 1; i >= 0; --i)
	{
		if (GetBoneGroupInstance(indices[i])->GetName() == name)
		{
			return GetBoneGroupInstance(indices[i]);
		}
	}
	return 0;
}

TBoneGroupManager::TBoneGroupManager() // FUNCTION: SHH 0x10fab270
{
	m_dBoneGroupSkeletonData.Clear();
	m_dBoneGroupInstances.Clear();
	m_dLevelInstances.Clear();
}

TBoneGroupManager::~TBoneGroupManager() // FUNCTION: SHH 0x10fab300
{
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		delete m_dBoneGroupInstances.At(i);
	}
}

void TBoneGroupManager::DeleteInstance() // FUNCTION: SHH 0x10fab3f0
{
	if (ms_pInstance)
	{
		delete ms_pInstance;
		ms_pInstance = 0;
	}
}









void TBoneGroupManager::AddBoneGroupSkeletonData(const TXMLBoneGroupSkeletonData& skeletonData) // FUNCTION: SHH 0x10fab440
{
	ASSERTMSG(GetBoneGroupSkeletonDataHandle(skeletonData.GetName())==INVALID_BONE_GROUP_SKELETON_DATA, TString("Trying to add non unique skeleton data %s to the bone group manager", skeletonData.GetName().ToCharPtr()));
	m_dBoneGroupSkeletonData.Add(skeletonData);
}

const int TBoneGroupManager::GetBoneGroupSkeletonDataHandle(const TIDString& name) const // FUNCTION: SHH 0x10fab540
{
	for (int i = m_dBoneGroupSkeletonData.Length() - 1; i >= 0; --i)
	{
		if (name == m_dBoneGroupSkeletonData.At(i).GetName())
		{
			return i;
		}
	}
	return -1;
}

const int TBoneGroupManager::GetBoneGroupInstanceHandle(const TIDString& name, const HavokAnimationAPI::THavokSkeletonData* skeleton) const // FUNCTION: SHH 0x10fab5b0
{
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		if (m_dBoneGroupInstances[i]->GetSkeleton() == skeleton && m_dBoneGroupInstances[i]->GetName() == name)
		{
			return i;
		}
	}
	return -1;
}

void TBoneGroupManager::GetAttachedBoneGroupInstances(HavokAnimationAPI::THavokSkeletonData* skeleton, TArray<int>& indices) // FUNCTION: SHH 0x10fab650 // Verify the array and skeleton accessor temporaries.
{
	indices.Clear();
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		if (m_dBoneGroupInstances[i]->GetSkeleton() == skeleton)
			indices.Add(i);
	}
}

void TBoneGroupManager::InsertNewEntries(TBoneGroupXmlList& groups, int index) // FUNCTION: SHH 0x10fab6d0 // Verify the record and file-name array accessor temporaries.
{
	for (int i = groups.m_dBoneGroups.Length() - 1; i >= 0; --i)
	{
		m_dBoneGroupSkeletonData.At(index).AddBoneGroup(groups.m_dBoneGroups[i]);
	}
	for (int i = groups.m_dFiles.Length() - 1; i >= 0; --i)
	{
		m_dBoneGroupSkeletonData.At(index).AddFileName(groups.m_dFiles[i].m_name);
	}
}


const int TBoneGroupManager::RegisterBoneGroupInstance(const TIDString& name, HavokAnimationAPI::THavokSkeletonData* skeleton, const TString& skeletonName) // FUNCTION: SHH 0x10fab780
{
	int handle = GetBoneGroupInstanceHandle(name, skeleton);
	if (handle == -1)
	{
		int skeletonData = GetBoneGroupSkeletonDataHandle(skeletonName);
		if (skeletonData == INVALID_BONE_GROUP_SKELETON_DATA)
		{
			Warning(WARNING_Scripting, TString("Invalid skeleton data %s trying to create a bone group from a skeleton without a bone group xml file", *skeletonName));
		}
		else
		{
			int boneGroup = GetBoneGroupSkeletonData(skeletonData).GetBoneGroupHandle(name);
			if (boneGroup != -1)
			{
				handle = CreateBoneGroupInstance(boneGroup, skeleton, skeletonName, true);
			}
			else
			{
				Warning(WARNING_Scripting, TString("INVALID BONE GROUP REFERENCE: when trying to create bone group %s", name.ToCharPtr()));
				return -1;
			}
		}
	}
	return handle;
}

















void TBoneGroupManager::GetBoneGroupDebugInfo(TArray<TSkeletonBoneGroupsDebugInfo>& debugInfo) // STUB: SHH 0x10fab9b0 // X360 _d body, names and lines (braces at 1175/1179/1187/1189/1191/1194/1196/1198) move the frame 0x148 -> 0x164, retail 0x170: 12 bytes of declined-inline reservation above the named locals still missing; .At(i) at any site shrinks it, unbracing 1189/1191 or 1194/1196 too. The calls agree with X360 _d and retail; the missing 12 bytes sit on line 1200, between the GetSkeletonData temp and the GetName this-temp (ours 12 unused, retail 24; the same gap on line 1188 is 12 in both). Sig probes: the 12 bytes are not At (no At trial in either), and 2-8 caller-IL stores at the end give retail exactly (k=1 does not); X360 `const int skeletonData` on GetBoneGroupSkeletonData and post-decrement loops are neutral
{
	debugInfo.Clear();
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		TBoneGroupDebugInfo boneGroup;
		boneGroup.m_name = m_dBoneGroupInstances[i]->GetName().ToString();
		for (int j = m_dBoneGroupInstances[i]->GetBoneInstances().Length() - 1; j >= 0; --j)
		{
			TBoneDebugInfo bone;
			bone.m_name = m_dBoneGroupInstances[i]->GetBoneInstances()[j].GetName().ToString();
			bone.m_index = m_dBoneGroupInstances[i]->GetBoneInstances()[j].GetIndex();
			boneGroup.m_dBones.Add(bone);
		}
		int index = -1;
		for (int j = debugInfo.Length() - 1; j >= 0; --j)
		{
			if (debugInfo[j].m_name == GetBoneGroupSkeletonData(m_dBoneGroupInstances[i]->GetSkeletonData()).GetName().ToString())
			{
				index = j;
			}
		}
		if (index >= 0)
		{
			debugInfo[index].m_dBoneGroups.Add(boneGroup);
		}
		else
		{
			TSkeletonBoneGroupsDebugInfo newSkeleton;
			newSkeleton.m_name = GetBoneGroupSkeletonData(m_dBoneGroupInstances[i]->GetSkeletonData()).GetName().ToString();
			newSkeleton.m_dBoneGroups.Add(boneGroup);
			debugInfo.Add(newSkeleton);
		}
	}
}



void TBoneGroupManager::HandleSkeletonDestruction(HavokAnimationAPI::THavokSkeletonData*) // FUNCTION: SHH 0x10fabe30 // Verify the level-heap guard and deleting-destructor dispatch.
{
	// The PC build clears all level-heap instances when a skeleton is destroyed.
	for (int i = m_dBoneGroupInstances.Length() - 1; i >= 0; --i)
	{
		TBoneGroupInstance* pInstance = m_dBoneGroupInstances.At(i);
		if (pInstance && !Mem_DataIsInGlobalHeap(pInstance))
		{
			pInstance->CleanupLevelData();
			delete pInstance;
			m_dBoneGroupInstances.Remove(i);
		}
	}
}
const int TBoneGroupManager::CreateBoneGroupInstance(int group, HavokAnimationAPI::THavokSkeletonData* skeleton, const TString& name, bool recurse) // FUNCTION: SHH 0x10fabee0
{
	ASSERTMSG(skeleton, TString("Invalid skeleton pointer in CreateBoneGroup tell Neal this should never happen"));
	int skeletonData = GetBoneGroupSkeletonDataHandle(name);

	ASSERTMSG(skeletonData != INVALID_BONE_GROUP_SKELETON_DATA, TString("Invalid skeleton data %s in end registration tell Neal this should never happen", skeleton->GetModelName().GetBufPtr()));
	TArray<int> queue;
	queue.Clear();
	queue.Add(group);
	TArray<TBoneGroupInstance*> created;
	created.Clear();
	while (queue.Length() > 0)
	{
		int current = queue.Pop();
		TBoneGroupInstance* instance = new TBoneGroupInstance(current, skeleton, skeletonData);
		if (recurse)
		{
			instance->GetBonesFromSkeleton();
			created.Add(instance);
		}
		m_dBoneGroupInstances.Add(instance);
		for (int i = GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(current).GetBoneGroupRefs().Length() - 1; i >= 0; --i)
		{
			if (GetBoneGroupInstanceHandle(GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(current).GetBoneGroupRefs()[i].GetName(), skeleton) == -1)
			{
				int refGroup = GetBoneGroupSkeletonData(skeletonData).GetBoneGroupHandle(GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(current).GetBoneGroupRefs()[i].GetName());
				if (refGroup != -1)
				{
					queue.Add(refGroup);
				}
				else
				{
					Warning(WARNING_Scripting, TString("Using undefined bone group %s to create bone group instance %s ", GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(current).GetBoneGroupRefs()[i].GetName().ToCharPtr(), GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(group).GetName().ToCharPtr()));
				}
			}
		}
	}
	for (int i = created.Length() - 1; i >= 0; --i)
	{
		if (created[i]->Init())
		{
			created.Remove(i);
		}
	}
	while (created.Length() > 0 && recurse)
	{
		bool progress = false;
		for (int i = created.Length() - 1; i >= 0; --i)
		{
			if (created[i]->FinishInit())
			{
				progress = true;
				created.Remove(i);
			}
		}
		if (!progress)
		{
			for (int i = created.Length() - 1; i >= 0; --i)
			{
				created[i]->RemoveReferences();
			}
			break;
		}
	}
	return GetBoneGroupInstanceHandle(GetBoneGroupSkeletonData(skeletonData).GetBoneGroup(group).GetName(), skeleton);
}











void TBoneGroupManager::GetAllBoneGroupFileNames(const char* skeletonName, TArray<TString>& dFileNames) // STUB: SHH 0x10fac650 // X360 _d names (byte-neutral). Retail expands the string-array constructors and the mapped extent includes ValidateName. Code is identical up to the first TArray<TString>() (retail expands it around a TArrayManaged() call, ours calls it); 1-32 caller-IL stores and an initializer-list TArrayManaged() do not flip it (same family as PeturbWaterPrivate)
{
	dFileNames.Clear();
	TString fileName(skeletonName);
	fileName.Path_StripPath();
	fileName.Path_StripExt();
	fileName.Append(TString("_bonegroup"));
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(fileName, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(fileName, RESOURCETYPE_XML, 0);
	}
	else
	{
		return;
	}
	dFileNames.Add(skeletonName);
	TArray<TString> fileNameQueue;
	fileNameQueue.Add(fileName);
	TArray<TString> dEnsureUniqueFileNames;
	dEnsureUniqueFileNames.Add(fileName);
	while (fileNameQueue.Length())
	{
		TFileName filePath(fileNameQueue[0].GetBufPtr(), LOWERCASE);
		if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(filePath, RESOURCETYPE_BINARY_XML)) || IStandard->base.pIF->pRes->QueryResourceExists(filePath, RESOURCETYPE_XML))
		{
			TBoneGroupXmlList tmpList;
			filePath.SetExt("xmb");
			bool bOk = false;
			TFileName path;
			if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_XML, path)) || IStandard->base.pIF->pRes->QueryPath(filePath.GetFile(REMOVE_EXT), RESOURCETYPE_XML, path))
			{
				bOk = TXMLDataLoader::XML_Deserialize("BoneGroups", tmpList, path, true);
			}
			if (!bOk)
			{
				Warning(WARNING_Scripting, TString("Pre Cache XML Deserialize Failed For Bone Group File Name %s", fileNameQueue[0].GetBufPtr()));
			}
			else
			{
				for (int i = tmpList.m_dFiles.Length() - 1; i >= 0; --i)
				{
					// Original quirk: tests AddUnique() as bool rather than >= 0.
					if (dEnsureUniqueFileNames.AddUnique(tmpList.m_dFiles[i].m_name))
					{
						fileNameQueue.Add(tmpList.m_dFiles[i].m_name);
						dFileNames.Add(tmpList.m_dFiles[i].m_name);
					}
				}
			}
		}
		else
		{
			Warning(WARNING_Scripting, TString("Invalid Bone Group File Name %s", fileName.GetBufPtr()));
		}
		fileNameQueue.Remove(0);
	}
}

// FUNCTION: SHH 0x10facdc0 static ValidateName

// FUNCTION: SHH 0x10faf3e0 ??1TBoneGroupXmlList@TBoneGroupManager@@QAE@XZ

inline const TIDString& TBoneGroupInstance::GetName() const // FUNCTION: SHH 0x10faecf0
{
	return TBoneGroupManager::Instance()->GetBoneGroupSkeletonData(m_iSkeletonData).GetBoneGroup(m_iBoneGroup).GetName();
}

bool TBoneGroupInstance::IsExcluded(const TIDString& name, const TArray<TIDString>& exclusions) const // FUNCTION: SHH 0x10faef80
{
	for (int i = exclusions.Length() - 1; i >= 0; --i)
	{
		if (name == exclusions[i])
			return true;
	}
	return IsExcluded(name);
}

inline bool TBoneGroupInstance::IsExcluded(const TIDString& name) const // FUNCTION: SHH 0x10faf010
{
	for (int i = m_dExcludedBones.Length() - 1; i >= 0; --i)
	{
		if (name == m_dExcludedBones[i])
		{
			return true;
		}
	}
	return false;
}


// FUNCTION: SHH 0x10fb0b50 ??0?$TArray@PAUTBoneGroupInstance@@@@QAE@XZ
// FUNCTION: SHH 0x10fb0bd0 ??1?$TArray@PAUTBoneGroupInstance@@@@UAE@XZ
// FUNCTION: SHH 0x10fb0cc0 ?Clear@?$TArray@PAUTBoneGroupInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10fb0d40 ?Reset@?$TArray@PAUTBoneGroupInstance@@@@QAEXXZ
// FUNCTION: SHH 0x10fb0df0 ?OnHeapSwitch@?$TArray@PAUTBoneGroupInstance@@@@UAEXXZ
// FUNCTION: SHH 0x10fb0e30 ?OnHeapReset@?$TArray@PAUTBoneGroupInstance@@@@UAEXXZ
// FUNCTION: SHH 0x10fb0ef0 ?Add@?$TArray@PAUTBoneGroupInstance@@@@QAEHABQAUTBoneGroupInstance@@@Z
// FUNCTION: SHH 0x10fb1050 ?Remove@?$TArray@PAUTBoneGroupInstance@@@@QAE_NH@Z
// FUNCTION: SHH 0x10fb35a0 ??_G?$TArray@PAUTBoneGroupInstance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fb43f0 ?At@?$TArray@PAUTBoneGroupInstance@@@@QAEAAPAUTBoneGroupInstance@@H@Z
// FUNCTION: SHH 0x10fb44e0 ?At@?$TArray@PAUTBoneGroupInstance@@@@QBEABQAUTBoneGroupInstance@@H@Z
// FUNCTION: SHH 0x10fb45d0 ?Erase@?$TArray@PAUTBoneGroupInstance@@@@QAEXPAPAUTBoneGroupInstance@@0@Z
// FUNCTION: SHH 0x10fb46b0 ?SetAllocLength@?$TArray@PAUTBoneGroupInstance@@@@QAEXH@Z
// FUNCTION: SHH 0x10fb4860 ?Expand@?$TArray@PAUTBoneGroupInstance@@@@AAEXH@Z
// FUNCTION: SHH 0x10fb4900 ?MoveToNewBuffer@?$TArray@PAUTBoneGroupInstance@@@@AAEXXZ
// FUNCTION: SHH 0x10fb7cd0 ?Allocate@?$TArray@PAUTBoneGroupInstance@@@@CAPAPAUTBoneGroupInstance@@H@Z

template TArray<TBoneGroupInstance*>::TArray();
template TArray<TBoneGroupInstance*>::~TArray();
template void TArray<TBoneGroupInstance*>::Clear();
template void TArray<TBoneGroupInstance*>::Reset();
template void TArray<TBoneGroupInstance*>::OnHeapSwitch();
template void TArray<TBoneGroupInstance*>::OnHeapReset();
template int TArray<TBoneGroupInstance*>::Add(TBoneGroupInstance* const&);
template bool TArray<TBoneGroupInstance*>::Remove(int);
template TBoneGroupInstance*& TArray<TBoneGroupInstance*>::At(int);
template TBoneGroupInstance* const& TArray<TBoneGroupInstance*>::At(int)const ;
template void TArray<TBoneGroupInstance*>::Erase(TBoneGroupInstance**, TBoneGroupInstance**);
template void TArray<TBoneGroupInstance*>::SetAllocLength(int);
template void TArray<TBoneGroupInstance*>::Expand(int);
template void TArray<TBoneGroupInstance*>::MoveToNewBuffer();
template TBoneGroupInstance** TArray<TBoneGroupInstance*>::Allocate(int);


// FUNCTION: SHH 0x10faf560 ??0?$TArray@UTBoneDebugInfo@@@@QAE@XZ
template TArray<TBoneDebugInfo>::TArray();
// FUNCTION: SHH 0x10faf5e0 ?Add@?$TArray@UTBoneDebugInfo@@@@QAEHABUTBoneDebugInfo@@@Z
template int TArray<TBoneDebugInfo>::Add(TBoneDebugInfo const&);
// FUNCTION: SHH 0x10faf7d0 ??0?$TArray@UTBoneGroupDebugInfo@@@@QAE@XZ
template TArray<TBoneGroupDebugInfo>::TArray();
// FUNCTION: SHH 0x10faf850 ?Add@?$TArray@UTBoneGroupDebugInfo@@@@QAEHABUTBoneGroupDebugInfo@@@Z
template int TArray<TBoneGroupDebugInfo>::Add(TBoneGroupDebugInfo const&);
// FUNCTION: SHH 0x10fafa90 ??0?$TArray@UTXMLIDSRef@@@@QAE@XZ
template TArray<TXMLIDSRef>::TArray();
// FUNCTION: SHH 0x10fafb10 ??1?$TArray@UTXMLIDSRef@@@@UAE@XZ
template TArray<TXMLIDSRef>::~TArray();
// FUNCTION: SHH 0x10fafc10 ?Clear@?$TArray@UTXMLIDSRef@@@@QAEXXZ
template void TArray<TXMLIDSRef>::Clear();
// FUNCTION: SHH 0x10fafca0 ?OnHeapSwitch@?$TArray@UTXMLIDSRef@@@@UAEXXZ
template void TArray<TXMLIDSRef>::OnHeapSwitch();
// FUNCTION: SHH 0x10fafce0 ?OnHeapReset@?$TArray@UTXMLIDSRef@@@@UAEXXZ
template void TArray<TXMLIDSRef>::OnHeapReset();
// FUNCTION: SHH 0x10fafdb0 ?Add@?$TArray@UTXMLIDSRef@@@@QAEHABUTXMLIDSRef@@@Z
template int TArray<TXMLIDSRef>::Add(TXMLIDSRef const&);
// FUNCTION: SHH 0x10faff70 ??0?$TArray@UTXMLBoneGroup@@@@QAE@XZ
template TArray<TXMLBoneGroup>::TArray();
// FUNCTION: SHH 0x10fafff0 ??1?$TArray@UTXMLBoneGroup@@@@UAE@XZ
template TArray<TXMLBoneGroup>::~TArray();
// FUNCTION: SHH 0x10fb00f0 ?Clear@?$TArray@UTXMLBoneGroup@@@@QAEXXZ
template void TArray<TXMLBoneGroup>::Clear();
// FUNCTION: SHH 0x10fb01a0 ?OnHeapSwitch@?$TArray@UTXMLBoneGroup@@@@UAEXXZ
template void TArray<TXMLBoneGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb01e0 ?OnHeapReset@?$TArray@UTXMLBoneGroup@@@@UAEXXZ
template void TArray<TXMLBoneGroup>::OnHeapReset();
// FUNCTION: SHH 0x10fb02b0 ?Add@?$TArray@UTXMLBoneGroup@@@@QAEHABUTXMLBoneGroup@@@Z
template int TArray<TXMLBoneGroup>::Add(TXMLBoneGroup const&);
// FUNCTION: SHH 0x10fb0520 ?Contains@?$TArray@UTXMLBoneGroup@@@@QBE_NABUTXMLBoneGroup@@@Z
template bool TArray<TXMLBoneGroup>::Contains(TXMLBoneGroup const&)const ;
// FUNCTION: SHH 0x10fb05b0 ??0?$TArray@UTBoneInstance@@@@QAE@XZ
template TArray<TBoneInstance>::TArray();
// FUNCTION: SHH 0x10fb0630 ??1?$TArray@UTBoneInstance@@@@UAE@XZ
template TArray<TBoneInstance>::~TArray();
// FUNCTION: SHH 0x10fb0730 ?Clear@?$TArray@UTBoneInstance@@@@QAEXXZ
template void TArray<TBoneInstance>::Clear();
// FUNCTION: SHH 0x10fb07c0 ?Reset@?$TArray@UTBoneInstance@@@@QAEXXZ
template void TArray<TBoneInstance>::Reset();
// FUNCTION: SHH 0x10fb0880 ?OnHeapSwitch@?$TArray@UTBoneInstance@@@@UAEXXZ
template void TArray<TBoneInstance>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb08c0 ?OnHeapReset@?$TArray@UTBoneInstance@@@@UAEXXZ
template void TArray<TBoneInstance>::OnHeapReset();
// FUNCTION: SHH 0x10fb0990 ?Add@?$TArray@UTBoneInstance@@@@QAEHABUTBoneInstance@@@Z
template int TArray<TBoneInstance>::Add(TBoneInstance const&);
// FUNCTION: SHH 0x10fb10c0 ??0?$TArray@UTXMLStrRef@@@@QAE@XZ
template TArray<TXMLStrRef>::TArray();
// FUNCTION: SHH 0x10fb1140 ??1?$TArray@UTXMLStrRef@@@@UAE@XZ
template TArray<TXMLStrRef>::~TArray();
// FUNCTION: SHH 0x10fb1240 ?Clear@?$TArray@UTXMLStrRef@@@@QAEXXZ
template void TArray<TXMLStrRef>::Clear();
// FUNCTION: SHH 0x10fb12d0 ?OnHeapSwitch@?$TArray@UTXMLStrRef@@@@UAEXXZ
template void TArray<TXMLStrRef>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb1310 ?OnHeapReset@?$TArray@UTXMLStrRef@@@@UAEXXZ
template void TArray<TXMLStrRef>::OnHeapReset();
// FUNCTION: SHH 0x10fb13e0 ??0?$TArray@UTXMLBoneGroupSkeletonData@@@@QAE@XZ
template TArray<TXMLBoneGroupSkeletonData>::TArray();
// FUNCTION: SHH 0x10fb1460 ??1?$TArray@UTXMLBoneGroupSkeletonData@@@@UAE@XZ
template TArray<TXMLBoneGroupSkeletonData>::~TArray();
// FUNCTION: SHH 0x10fb1580 ?Clear@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEXXZ
template void TArray<TXMLBoneGroupSkeletonData>::Clear();
// FUNCTION: SHH 0x10fb1630 ?OnHeapSwitch@?$TArray@UTXMLBoneGroupSkeletonData@@@@UAEXXZ
template void TArray<TXMLBoneGroupSkeletonData>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb1670 ?OnHeapReset@?$TArray@UTXMLBoneGroupSkeletonData@@@@UAEXXZ
template void TArray<TXMLBoneGroupSkeletonData>::OnHeapReset();
// FUNCTION: SHH 0x10fb1760 ?Add@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEHABUTXMLBoneGroupSkeletonData@@@Z
template int TArray<TXMLBoneGroupSkeletonData>::Add(TXMLBoneGroupSkeletonData const&);
// FUNCTION: SHH 0x10fb1bb0 ??1?$TArray@UTHierarchicalBoneInstance@@@@UAE@XZ
template TArray<THierarchicalBoneInstance>::~TArray();
// FUNCTION: SHH 0x10fb1cb0 ?OnHeapSwitch@?$TArray@UTHierarchicalBoneInstance@@@@UAEXXZ
template void TArray<THierarchicalBoneInstance>::OnHeapSwitch();
// FUNCTION: SHH 0x10fb1cf0 ?OnHeapReset@?$TArray@UTHierarchicalBoneInstance@@@@UAEXXZ
template void TArray<THierarchicalBoneInstance>::OnHeapReset();
// FUNCTION: SHH 0x10fb1dc0 ?Add@?$TArray@UTHierarchicalBoneInstance@@@@QAEHABUTHierarchicalBoneInstance@@@Z
template int TArray<THierarchicalBoneInstance>::Add(THierarchicalBoneInstance const&);
// FUNCTION: SHH 0x10fb3110 ?Clear@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEXXZ
template void TArray<TSkeletonBoneGroupsDebugInfo>::Clear();
// FUNCTION: SHH 0x10fb31a0 ?Add@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEHABUTSkeletonBoneGroupsDebugInfo@@@Z
template int TArray<TSkeletonBoneGroupsDebugInfo>::Add(TSkeletonBoneGroupsDebugInfo const&);
// FUNCTION: SHH 0x10fb33e0 ??_G?$TArray@UTXMLIDSRef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fb3440 ??_E?$TArray@UTXMLBoneGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fb3560 ??_G?$TArray@UTBoneInstance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fb35e0 ??_E?$TArray@UTXMLStrRef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fb3620 ??_E?$TArray@UTXMLBoneGroupSkeletonData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fb3660 ??_G?$TArray@UTHierarchicalBoneInstance@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10fb36a0 ??0?$TArray@UTBoneDebugInfo@@@@QAE@ABU0@@Z
template TArray<TBoneDebugInfo>::TArray(TArray<TBoneDebugInfo> const&);
// FUNCTION: SHH 0x10fb3770 ?Expand@?$TArray@UTBoneDebugInfo@@@@AAEXH@Z
template void TArray<TBoneDebugInfo>::Expand(int);
// FUNCTION: SHH 0x10fb3810 ?MoveToNewBuffer@?$TArray@UTBoneDebugInfo@@@@AAEXXZ
template void TArray<TBoneDebugInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb3890 ??0?$TArray@UTBoneGroupDebugInfo@@@@QAE@ABU0@@Z
template TArray<TBoneGroupDebugInfo>::TArray(TArray<TBoneGroupDebugInfo> const&);
// FUNCTION: SHH 0x10fb3960 ?Expand@?$TArray@UTBoneGroupDebugInfo@@@@AAEXH@Z
template void TArray<TBoneGroupDebugInfo>::Expand(int);
// FUNCTION: SHH 0x10fb3a00 ?MoveToNewBuffer@?$TArray@UTBoneGroupDebugInfo@@@@AAEXXZ
template void TArray<TBoneGroupDebugInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb3a80 ?At@?$TArray@UTXMLIDSRef@@@@QBEABUTXMLIDSRef@@H@Z
template TXMLIDSRef const& TArray<TXMLIDSRef>::At(int)const ;
// FUNCTION: SHH 0x10fb3b70 ?Expand@?$TArray@UTXMLIDSRef@@@@AAEXH@Z
template void TArray<TXMLIDSRef>::Expand(int);
// FUNCTION: SHH 0x10fb3c10 ?MoveToNewBuffer@?$TArray@UTXMLIDSRef@@@@AAEXXZ
template void TArray<TXMLIDSRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb3c90 ??$Destroy@PAUTXMLIDSRef@@@opt@@YAXPAUTXMLIDSRef@@0@Z
template void opt::Destroy<TXMLIDSRef*>(TXMLIDSRef*, TXMLIDSRef*);
// FUNCTION: SHH 0x10fb3cf0 ?At@?$TArray@UTXMLBoneGroup@@@@QAEAAUTXMLBoneGroup@@H@Z
template TXMLBoneGroup& TArray<TXMLBoneGroup>::At(int);
// FUNCTION: SHH 0x10fb3df0 ?At@?$TArray@UTXMLBoneGroup@@@@QBEABUTXMLBoneGroup@@H@Z
template TXMLBoneGroup const& TArray<TXMLBoneGroup>::At(int)const ;
// FUNCTION: SHH 0x10fb3ef0 ?Expand@?$TArray@UTXMLBoneGroup@@@@AAEXH@Z
template void TArray<TXMLBoneGroup>::Expand(int);
// FUNCTION: SHH 0x10fb3f90 ?MoveToNewBuffer@?$TArray@UTXMLBoneGroup@@@@AAEXXZ
template void TArray<TXMLBoneGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb4010 ??$Destroy@PAUTXMLBoneGroup@@@opt@@YAXPAUTXMLBoneGroup@@0@Z
template void opt::Destroy<TXMLBoneGroup*>(TXMLBoneGroup*, TXMLBoneGroup*);
// FUNCTION: SHH 0x10fb4090 ?At@?$TArray@UTBoneInstance@@@@QAEAAUTBoneInstance@@H@Z
template TBoneInstance& TArray<TBoneInstance>::At(int);
// FUNCTION: SHH 0x10fb4180 ?At@?$TArray@UTBoneInstance@@@@QBEABUTBoneInstance@@H@Z
template TBoneInstance const& TArray<TBoneInstance>::At(int)const ;
// FUNCTION: SHH 0x10fb4270 ?Expand@?$TArray@UTBoneInstance@@@@AAEXH@Z
template void TArray<TBoneInstance>::Expand(int);
// FUNCTION: SHH 0x10fb4310 ?MoveToNewBuffer@?$TArray@UTBoneInstance@@@@AAEXXZ
template void TArray<TBoneInstance>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb4390 ??$Destroy@PAUTBoneInstance@@@opt@@YAXPAUTBoneInstance@@0@Z
template void opt::Destroy<TBoneInstance*>(TBoneInstance*, TBoneInstance*);
// FUNCTION: SHH 0x10fb49b0 ?At@?$TArray@UTXMLStrRef@@@@QAEAAUTXMLStrRef@@H@Z
template TXMLStrRef& TArray<TXMLStrRef>::At(int);
// FUNCTION: SHH 0x10fb4aa0 ??$Destroy@PAUTXMLStrRef@@@opt@@YAXPAUTXMLStrRef@@0@Z
template void opt::Destroy<TXMLStrRef*>(TXMLStrRef*, TXMLStrRef*);
// FUNCTION: SHH 0x10fb4b00 ?At@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEAAUTXMLBoneGroupSkeletonData@@H@Z
template TXMLBoneGroupSkeletonData& TArray<TXMLBoneGroupSkeletonData>::At(int);
// FUNCTION: SHH 0x10fb4bf0 ?At@?$TArray@UTXMLBoneGroupSkeletonData@@@@QBEABUTXMLBoneGroupSkeletonData@@H@Z
template TXMLBoneGroupSkeletonData const& TArray<TXMLBoneGroupSkeletonData>::At(int)const ;
// FUNCTION: SHH 0x10fb4ce0 ?Expand@?$TArray@UTXMLBoneGroupSkeletonData@@@@AAEXH@Z
template void TArray<TXMLBoneGroupSkeletonData>::Expand(int);
// FUNCTION: SHH 0x10fb4d80 ?MoveToNewBuffer@?$TArray@UTXMLBoneGroupSkeletonData@@@@AAEXXZ
template void TArray<TXMLBoneGroupSkeletonData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb4e00 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLIDSRef@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLIDSRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLIDSRef>&, int);
// FUNCTION: SHH 0x10fb4f90 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLIDSRef@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLIDSRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLIDSRef>&, int);
// FUNCTION: SHH 0x10fb50b0 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLIDSRef@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLIDSRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLIDSRef>&, int);
// FUNCTION: SHH 0x10fb5280 ?At@?$TArray@UTHierarchicalBoneInstance@@@@QAEAAUTHierarchicalBoneInstance@@H@Z
template THierarchicalBoneInstance& TArray<THierarchicalBoneInstance>::At(int);
// FUNCTION: SHH 0x10fb5370 ?Expand@?$TArray@UTHierarchicalBoneInstance@@@@AAEXH@Z
template void TArray<THierarchicalBoneInstance>::Expand(int);
// FUNCTION: SHH 0x10fb5410 ?MoveToNewBuffer@?$TArray@UTHierarchicalBoneInstance@@@@AAEXXZ
template void TArray<THierarchicalBoneInstance>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb5490 ??$Destroy@PAUTHierarchicalBoneInstance@@@opt@@YAXPAUTHierarchicalBoneInstance@@0@Z
template void opt::Destroy<THierarchicalBoneInstance*>(THierarchicalBoneInstance*, THierarchicalBoneInstance*);
// FUNCTION: SHH 0x10fb5540 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLStrRef@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLStrRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLStrRef>&, int);
// FUNCTION: SHH 0x10fb56d0 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLStrRef@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLStrRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLStrRef>&, int);
// FUNCTION: SHH 0x10fb57f0 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLStrRef@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLStrRef>(TXMLPropertyFormatter&, char const*, TArray<TXMLStrRef>&, int);
// FUNCTION: SHH 0x10fb59c0 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TXMLBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLBoneGroup>&, int);
// FUNCTION: SHH 0x10fb5b90 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TXMLBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLBoneGroup>&, int);
// FUNCTION: SHH 0x10fb5cf0 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TXMLBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLBoneGroup>&, int);
// FUNCTION: SHH 0x10fb5ec0 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TXMLBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TXMLBoneGroup>&, int);
// FUNCTION: SHH 0x10fb69c0 ?Expand@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@AAEXH@Z
template void TArray<TSkeletonBoneGroupsDebugInfo>::Expand(int);
// FUNCTION: SHH 0x10fb6a60 ?MoveToNewBuffer@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@AAEXXZ
template void TArray<TSkeletonBoneGroupsDebugInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fb6b00 ?Add@?$TArray@UTBoneDebugInfo@@@@QAEXABU1@@Z
template void TArray<TBoneDebugInfo>::Add(TArray<TBoneDebugInfo> const&);
// FUNCTION: SHH 0x10fb6b90 ?SetAllocLength@?$TArray@UTBoneDebugInfo@@@@QAEXH@Z
template void TArray<TBoneDebugInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb6d00 ?Allocate@?$TArray@UTBoneDebugInfo@@@@CAPAUTBoneDebugInfo@@H@Z
template TBoneDebugInfo* TArray<TBoneDebugInfo>::Allocate(int);
// FUNCTION: SHH 0x10fb6e20 ?Add@?$TArray@UTBoneGroupDebugInfo@@@@QAEXABU1@@Z
template void TArray<TBoneGroupDebugInfo>::Add(TArray<TBoneGroupDebugInfo> const&);
// FUNCTION: SHH 0x10fb6eb0 ?SetAllocLength@?$TArray@UTBoneGroupDebugInfo@@@@QAEXH@Z
template void TArray<TBoneGroupDebugInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb7020 ?Allocate@?$TArray@UTBoneGroupDebugInfo@@@@CAPAUTBoneGroupDebugInfo@@H@Z
template TBoneGroupDebugInfo* TArray<TBoneGroupDebugInfo>::Allocate(int);
// FUNCTION: SHH 0x10fb7150 ?SetLength@?$TArray@UTXMLIDSRef@@@@QAEXHABUTXMLIDSRef@@@Z
template void TArray<TXMLIDSRef>::SetLength(int, TXMLIDSRef const&);
// FUNCTION: SHH 0x10fb7290 ?SetAllocLength@?$TArray@UTXMLIDSRef@@@@QAEXH@Z
template void TArray<TXMLIDSRef>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb7400 ?Allocate@?$TArray@UTXMLIDSRef@@@@CAPAUTXMLIDSRef@@H@Z
template TXMLIDSRef* TArray<TXMLIDSRef>::Allocate(int);
// FUNCTION: SHH 0x10fb7510 ??4?$TArray@UTXMLBoneGroup@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLBoneGroup>& TArray<TXMLBoneGroup>::operator=(TArray<TXMLBoneGroup> const&);
// FUNCTION: SHH 0x10fb7620 ?SetLength@?$TArray@UTXMLBoneGroup@@@@QAEXHABUTXMLBoneGroup@@@Z
template void TArray<TXMLBoneGroup>::SetLength(int, TXMLBoneGroup const&);
// FUNCTION: SHH 0x10fb7770 ?SetAllocLength@?$TArray@UTXMLBoneGroup@@@@QAEXH@Z
template void TArray<TXMLBoneGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb7930 ?Allocate@?$TArray@UTXMLBoneGroup@@@@CAPAUTXMLBoneGroup@@H@Z
template TXMLBoneGroup* TArray<TXMLBoneGroup>::Allocate(int);
// FUNCTION: SHH 0x10fb7a50 ?SetAllocLength@?$TArray@UTBoneInstance@@@@QAEXH@Z
template void TArray<TBoneInstance>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb7bc0 ?Allocate@?$TArray@UTBoneInstance@@@@CAPAUTBoneInstance@@H@Z
template TBoneInstance* TArray<TBoneInstance>::Allocate(int);
// FUNCTION: SHH 0x10fb7d20 ??4?$TArray@UTXMLStrRef@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLStrRef>& TArray<TXMLStrRef>::operator=(TArray<TXMLStrRef> const&);
// FUNCTION: SHH 0x10fb7e00 ?SetLength@?$TArray@UTXMLStrRef@@@@QAEXHABUTXMLStrRef@@@Z
template void TArray<TXMLStrRef>::SetLength(int, TXMLStrRef const&);
// FUNCTION: SHH 0x10fb7f50 ?SetAllocLength@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEXH@Z
template void TArray<TXMLBoneGroupSkeletonData>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb8100 ?Allocate@?$TArray@UTXMLBoneGroupSkeletonData@@@@CAPAUTXMLBoneGroupSkeletonData@@H@Z
template TXMLBoneGroupSkeletonData* TArray<TXMLBoneGroupSkeletonData>::Allocate(int);
// FUNCTION: SHH 0x10fb8210 ?SetAllocLength@?$TArray@UTHierarchicalBoneInstance@@@@QAEXH@Z
template void TArray<THierarchicalBoneInstance>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb8380 ?Allocate@?$TArray@UTHierarchicalBoneInstance@@@@CAPAUTHierarchicalBoneInstance@@H@Z
template THierarchicalBoneInstance* TArray<THierarchicalBoneInstance>::Allocate(int);
// FUNCTION: SHH 0x10fb8910 ?SetAllocLength@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEXH@Z
template void TArray<TSkeletonBoneGroupsDebugInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb8a80 ?Allocate@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@CAPAUTSkeletonBoneGroupsDebugInfo@@H@Z
template TSkeletonBoneGroupsDebugInfo* TArray<TSkeletonBoneGroupsDebugInfo>::Allocate(int);
// FUNCTION: SHH 0x10fb8c50 ?Erase@?$TArray@UTBoneDebugInfo@@@@QAEXPAUTBoneDebugInfo@@0@Z
template void TArray<TBoneDebugInfo>::Erase(TBoneDebugInfo*, TBoneDebugInfo*);
// FUNCTION: SHH 0x10fb8d40 ??$Add@PBUTBoneDebugInfo@@@?$TArray@UTBoneDebugInfo@@@@QAEXPBUTBoneDebugInfo@@0@Z
template void TArray<TBoneDebugInfo>::Add<TBoneDebugInfo const*>(TBoneDebugInfo const*, TBoneDebugInfo const*);
// FUNCTION: SHH 0x10fb8d80 ?Erase@?$TArray@UTBoneGroupDebugInfo@@@@QAEXPAUTBoneGroupDebugInfo@@0@Z
template void TArray<TBoneGroupDebugInfo>::Erase(TBoneGroupDebugInfo*, TBoneGroupDebugInfo*);
// FUNCTION: SHH 0x10fb8e80 ??$Add@PBUTBoneGroupDebugInfo@@@?$TArray@UTBoneGroupDebugInfo@@@@QAEXPBUTBoneGroupDebugInfo@@0@Z
template void TArray<TBoneGroupDebugInfo>::Add<TBoneGroupDebugInfo const*>(TBoneGroupDebugInfo const*, TBoneGroupDebugInfo const*);
// FUNCTION: SHH 0x10fb8ec0 ?At@?$TArray@UTXMLIDSRef@@@@QAEAAUTXMLIDSRef@@H@Z
template TXMLIDSRef& TArray<TXMLIDSRef>::At(int);
// FUNCTION: SHH 0x10fb8fb0 ?Erase@?$TArray@UTXMLIDSRef@@@@QAEXPAUTXMLIDSRef@@0@Z
template void TArray<TXMLIDSRef>::Erase(TXMLIDSRef*, TXMLIDSRef*);
// FUNCTION: SHH 0x10fb90a0 ?Reset@?$TArray@UTXMLBoneGroup@@@@QAEXXZ
template void TArray<TXMLBoneGroup>::Reset();
// FUNCTION: SHH 0x10fb9160 ?Add@?$TArray@UTXMLBoneGroup@@@@QAEXABU1@@Z
template void TArray<TXMLBoneGroup>::Add(TArray<TXMLBoneGroup> const&);
// FUNCTION: SHH 0x10fb9200 ?Erase@?$TArray@UTXMLBoneGroup@@@@QAEXPAUTXMLBoneGroup@@0@Z
template void TArray<TXMLBoneGroup>::Erase(TXMLBoneGroup*, TXMLBoneGroup*);
// FUNCTION: SHH 0x10fb9300 ?Erase@?$TArray@UTBoneInstance@@@@QAEXPAUTBoneInstance@@0@Z
template void TArray<TBoneInstance>::Erase(TBoneInstance*, TBoneInstance*);
// FUNCTION: SHH 0x10fb93f0 ?Reset@?$TArray@UTXMLStrRef@@@@QAEXXZ
template void TArray<TXMLStrRef>::Reset();
// FUNCTION: SHH 0x10fb94b0 ?Add@?$TArray@UTXMLStrRef@@@@QAEXABU1@@Z
template void TArray<TXMLStrRef>::Add(TArray<TXMLStrRef> const&);
// FUNCTION: SHH 0x10fb9540 ?Add@?$TArray@UTXMLStrRef@@@@QAEHABUTXMLStrRef@@@Z
template int TArray<TXMLStrRef>::Add(TXMLStrRef const&);
// FUNCTION: SHH 0x10fb9700 ?Erase@?$TArray@UTXMLStrRef@@@@QAEXPAUTXMLStrRef@@0@Z
template void TArray<TXMLStrRef>::Erase(TXMLStrRef*, TXMLStrRef*);
// FUNCTION: SHH 0x10fb97e0 ?SetAllocLength@?$TArray@UTXMLStrRef@@@@QAEXH@Z
template void TArray<TXMLStrRef>::SetAllocLength(int);
// FUNCTION: SHH 0x10fb9950 ?Expand@?$TArray@UTXMLStrRef@@@@AAEXH@Z
template void TArray<TXMLStrRef>::Expand(int);
// FUNCTION: SHH 0x10fb99f0 ?Erase@?$TArray@UTXMLBoneGroupSkeletonData@@@@QAEXPAUTXMLBoneGroupSkeletonData@@0@Z
template void TArray<TXMLBoneGroupSkeletonData>::Erase(TXMLBoneGroupSkeletonData*, TXMLBoneGroupSkeletonData*);
// FUNCTION: SHH 0x10fb9be0 ?Erase@?$TArray@UTHierarchicalBoneInstance@@@@QAEXPAUTHierarchicalBoneInstance@@0@Z
template void TArray<THierarchicalBoneInstance>::Erase(THierarchicalBoneInstance*, THierarchicalBoneInstance*);
// FUNCTION: SHH 0x10fb9ed0 ?Erase@?$TArray@UTSkeletonBoneGroupsDebugInfo@@@@QAEXPAUTSkeletonBoneGroupsDebugInfo@@0@Z
template void TArray<TSkeletonBoneGroupsDebugInfo>::Erase(TSkeletonBoneGroupsDebugInfo*, TSkeletonBoneGroupsDebugInfo*);
// FUNCTION: SHH 0x10fb9fd0 ??4?$TArray@UTBoneDebugInfo@@@@QAEAAU0@ABU0@@Z
template TArray<TBoneDebugInfo>& TArray<TBoneDebugInfo>::operator=(TArray<TBoneDebugInfo> const&);
// FUNCTION: SHH 0x10fba190 ??4?$TArray@UTBoneGroupDebugInfo@@@@QAEAAU0@ABU0@@Z
template TArray<TBoneGroupDebugInfo>& TArray<TBoneGroupDebugInfo>::operator=(TArray<TBoneGroupDebugInfo> const&);
// FUNCTION: SHH 0x10fba440 ??$Add@PBUTXMLBoneGroup@@@?$TArray@UTXMLBoneGroup@@@@QAEXPBUTXMLBoneGroup@@0@Z
template void TArray<TXMLBoneGroup>::Add<TXMLBoneGroup const*>(TXMLBoneGroup const*, TXMLBoneGroup const*);
// FUNCTION: SHH 0x10fba620 ?Allocate@?$TArray@UTXMLStrRef@@@@CAPAUTXMLStrRef@@H@Z
template TXMLStrRef* TArray<TXMLStrRef>::Allocate(int);
// FUNCTION: SHH 0x10fba670 ?MoveToNewBuffer@?$TArray@UTXMLStrRef@@@@AAEXXZ
template void TArray<TXMLStrRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10fba6f0 ??$Add@PBUTXMLStrRef@@@?$TArray@UTXMLStrRef@@@@QAEXPBUTXMLStrRef@@0@Z
template void TArray<TXMLStrRef>::Add<TXMLStrRef const*>(TXMLStrRef const*, TXMLStrRef const*);
// FUNCTION: SHH 0x10fbad30 ?Reset@?$TArray@UTBoneDebugInfo@@@@QAEXXZ
template void TArray<TBoneDebugInfo>::Reset();
// FUNCTION: SHH 0x10fbadf0 ?Reset@?$TArray@UTBoneGroupDebugInfo@@@@QAEXXZ
template void TArray<TBoneGroupDebugInfo>::Reset();

// FUNCTION: SHH 0x10faeb30 ??1TBoneInstance@@QAE@XZ
// FUNCTION: SHH 0x10faf090 ??1THierarchicalBoneInstance@@QAE@XZ
// FUNCTION: SHH 0x10faf360 ??1TXMLBoneGroupSkeletonData@@QAE@XZ
// FUNCTION: SHH 0x10faf440 ??_GTBoneGroupManager@@MAEPAXI@Z
// FUNCTION: SHH 0x10faf480 ??1TBoneGroupDebugInfo@@QAE@XZ
// FUNCTION: SHH 0x10faf4e0 ??1TBoneDebugInfo@@QAE@XZ
// FUNCTION: SHH 0x10faf500 ??1TSkeletonBoneGroupsDebugInfo@@QAE@XZ
// FUNCTION: SHH 0x10fb19b0 ??$XML_ElementList@UTXMLIDSRef@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLIDSRef@@@@H@Z
// FUNCTION: SHH 0x10fb2000 ??$XML_ElementList@UTXMLStrRef@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLStrRef@@@@H@Z
// FUNCTION: SHH 0x10fb21e0 ??$XML_ElementList@UTXMLBoneGroup@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTXMLBoneGroup@@@@H@Z
// FUNCTION: SHH 0x10fb3420 ??1TXMLIDSRef@@QAE@XZ
// FUNCTION: SHH 0x10fb3480 ??1TXMLBoneGroup@@QAE@XZ
// FUNCTION: SHH 0x10fb6ae0 ??1TXMLStrRef@@QAE@XZ
// FUNCTION: SHH 0x10fb6d50 ??$UninitializedCopy@PAUTBoneDebugInfo@@PAU1@@opt@@YAXPAUTBoneDebugInfo@@00@Z
// FUNCTION: SHH 0x10fb7070 ??$UninitializedCopy@PAUTBoneGroupDebugInfo@@PAU1@@opt@@YAXPAUTBoneGroupDebugInfo@@00@Z
// FUNCTION: SHH 0x10fb7450 ??$UninitializedCopy@PAUTXMLIDSRef@@PAU1@@opt@@YAXPAUTXMLIDSRef@@00@Z
// FUNCTION: SHH 0x10fb7980 ??$UninitializedCopy@PAUTXMLBoneGroup@@PAU1@@opt@@YAXPAUTXMLBoneGroup@@00@Z
// FUNCTION: SHH 0x10fb7c10 ??$UninitializedCopy@PAUTBoneInstance@@PAU1@@opt@@YAXPAUTBoneInstance@@00@Z
// FUNCTION: SHH 0x10fb8150 ??$UninitializedCopy@PAUTXMLBoneGroupSkeletonData@@PAU1@@opt@@YAXPAUTXMLBoneGroupSkeletonData@@00@Z
// FUNCTION: SHH 0x10fb83d0 ??$UninitializedCopy@PAUTHierarchicalBoneInstance@@PAU1@@opt@@YAXPAUTHierarchicalBoneInstance@@00@Z
// FUNCTION: SHH 0x10fb8ad0 ??$UninitializedCopy@PAUTSkeletonBoneGroupsDebugInfo@@PAU1@@opt@@YAXPAUTSkeletonBoneGroupsDebugInfo@@00@Z
// FUNCTION: SHH 0x10fb8bb0 ??_GTXMLBoneGroupSkeletonData@@QAEPAXI@Z
// FUNCTION: SHH 0x10fb9b10 ??$Move@PAUTXMLBoneGroupSkeletonData@@PAU1@@opt@@YAXPAUTXMLBoneGroupSkeletonData@@00@Z
// FUNCTION: SHH 0x10fba0b0 ??$MoveOpt@PAUTBoneDebugInfo@@PAU1@@detail@opt@@YAXPAUTBoneDebugInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10fba270 ??$MoveOpt@PAUTBoneGroupDebugInfo@@PAU1@@detail@opt@@YAXPAUTBoneGroupDebugInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10fba380 ??$MoveOpt@PAUTXMLIDSRef@@PAU1@@detail@opt@@YAXPAUTXMLIDSRef@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10fba480 ??$MoveOpt@PAUTXMLBoneGroup@@PAU1@@detail@opt@@YAXPAUTXMLBoneGroup@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10fba560 ??$MoveOpt@PAUTBoneInstance@@PAU1@@detail@opt@@YAXPAUTBoneInstance@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10fba730 ??$UninitializedCopy@PAUTXMLStrRef@@PAU1@@opt@@YAXPAUTXMLStrRef@@00@Z
// FUNCTION: SHH 0x10fba7f0 ??$MoveOpt@PAUTHierarchicalBoneInstance@@PAU1@@detail@opt@@YAXPAUTHierarchicalBoneInstance@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10fbac20 ??$MoveOpt@PAUTSkeletonBoneGroupsDebugInfo@@PAU1@@detail@opt@@YAXPAUTSkeletonBoneGroupsDebugInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10fbaeb0 ??$MoveOpt@PAUTXMLStrRef@@PAU1@@detail@opt@@YAXPAUTXMLStrRef@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10faeb80 ??_GTBoneGroupInstance@@UAEPAXI@Z
// FUNCTION: SHH 0x10fba8e0 ??$Serialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TBoneGroupManager::TBoneGroupXmlList>(TXMLPropertyFormatter&, const char*, TBoneGroupManager::TBoneGroupXmlList&, TArchive&);
// FUNCTION: SHH 0x10fb5f50 ??$Res_DeserializeBinary@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TBoneGroupManager::TBoneGroupXmlList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10fb6490 ??$Res_DeserializeText@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TBoneGroupManager::TBoneGroupXmlList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10fb8490 ??$XML_DeserializeBinary@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TBoneGroupManager::TBoneGroupXmlList>(TBoneGroupManager::TBoneGroupXmlList&, TArchive&);
// FUNCTION: SHH 0x10fb86e0 ??$XML_DeserializeText@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TBoneGroupManager::TBoneGroupXmlList>(char const*, TBoneGroupManager::TBoneGroupXmlList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10fb8810 ??$XML_SerializeBinary@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TBoneGroupManager::TBoneGroupXmlList>(TBoneGroupManager::TBoneGroupXmlList&, TArchive&);
// FUNCTION: SHH 0x10fb9cd0 ??$Serialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TBoneGroupManager::TBoneGroupXmlList>(char const*, TBoneGroupManager::TBoneGroupXmlList&, TArchive&);
// FUNCTION: SHH 0x10fb9de0 ??$XML_DeserializeText@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTBoneGroupXmlList@TBoneGroupManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TBoneGroupManager::TBoneGroupXmlList>(char const*, TBoneGroupManager::TBoneGroupXmlList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10fbaa40 ??$Deserialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTBoneGroupXmlList@TBoneGroupManager@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TBoneGroupManager::TBoneGroupXmlList>(char const*, TBoneGroupManager::TBoneGroupXmlList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10fb2350 ??$XML_Deserialize@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SA_NPBDAAUTBoneGroupXmlList@TBoneGroupManager@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TBoneGroupManager::TBoneGroupXmlList>(const char*, TBoneGroupManager::TBoneGroupXmlList&, const TFileName&, bool);
// FUNCTION: SHH 0x10fb60f0 ??$XML_DeserializeDelegate@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SA_NPBDAAUTBoneGroupXmlList@TBoneGroupManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TBoneGroupManager::TBoneGroupXmlList>(const char*, TBoneGroupManager::TBoneGroupXmlList&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10fb6650 ??$XML_SerializeBinaryOnlyIfNeeded@UTBoneGroupXmlList@TBoneGroupManager@@@TXMLDataLoader@@SAXAAUTBoneGroupXmlList@TBoneGroupManager@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TBoneGroupManager::TBoneGroupXmlList>(TBoneGroupManager::TBoneGroupXmlList&, const TFileName&, unsigned int);
