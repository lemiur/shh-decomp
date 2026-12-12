#ifndef BONEGROUP_H
#define BONEGROUP_H

#include "../../Standard/StdDynArray.h"
#include "../../Standard/StdIDString.hpp"
#include "../../Standard/StdString.h"

struct TXMLPropertyFormatter;
struct TSkeletonBoneGroupsDebugInfo;
namespace HavokAnimationAPI { struct THavokSkeletonData; }

struct TXMLIDSRef
{
	TXMLIDSRef();
	TXMLIDSRef(const TXMLIDSRef& other);
	void XML_Serialize(TXMLPropertyFormatter& f);
	const TIDString& GetName() const { return m_name; } // Name inferred from the inline accessor in the bone-name readers.

	TIDString m_name;
};

struct TXMLStrRef
{
	TXMLStrRef();
	TXMLStrRef(const TXMLStrRef& other);
	void XML_Serialize(TXMLPropertyFormatter& f);
	const TString& GetName() const { return m_idsName; }
protected:
	TString m_idsName;
};
struct TXMLBoneGroup
{
	TXMLBoneGroup();
	TXMLBoneGroup(const TXMLBoneGroup& other);
	TXMLBoneGroup& operator=(const TXMLBoneGroup& other);
	bool operator==(const TXMLBoneGroup& other) const { return m_name == other.m_name; }
	bool operator!=(const TXMLBoneGroup& other) const { return m_name != other.m_name; }
	virtual const char* XML_GetInstName() const { return "\"BoneGroup\""; } // FUNCTION: SHH 0x10faeb10
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	void GetName(TString& name) const;
	void GetBoneNames(TArray<TString>& names) const;
	void GetExcludedBoneNames(TArray<TString>& names) const;
	void GetHierarchicalBoneNames(TArray<TString>& names) const;
	void GetExcludedHierarchicalBoneNames(TArray<TString>& names) const;
	void GetBoneGroupRefNames(TArray<TString>& names) const;
	const TArray<TXMLIDSRef>& GetBones() const { return m_bones; }
	const TArray<TXMLIDSRef>& GetExcludedBones() const { return m_excludedBones; }
	const TArray<TXMLIDSRef>& GetHierarchicalBones() const { return m_hierarchicalBones; }
	const TArray<TXMLIDSRef>& GetExcludedHierarchicalBones() const { return m_excludedHierarchicalBones; }
	const TArray<TXMLIDSRef>& GetBoneGroupRefs() const { return m_boneGroupRefs; }
	const TIDString& GetName() const { return m_name; }

	TArray<TXMLIDSRef> m_bones;
	TArray<TXMLIDSRef> m_excludedBones;
	TArray<TXMLIDSRef> m_hierarchicalBones;
	TArray<TXMLIDSRef> m_excludedHierarchicalBones;
	TArray<TXMLIDSRef> m_boneGroupRefs;
	TIDString m_name;
};

struct TXMLBoneGroupSkeletonData
{
	TXMLBoneGroupSkeletonData(const char* name);
	TXMLBoneGroupSkeletonData(const TString& name);
	TXMLBoneGroupSkeletonData(const TXMLBoneGroupSkeletonData& other);
	TXMLBoneGroupSkeletonData& operator=(const TXMLBoneGroupSkeletonData& other);
	bool operator==(const TXMLBoneGroupSkeletonData& other);
	bool operator!=(const TXMLBoneGroupSkeletonData& other);
	void AddBoneGroup(const TXMLBoneGroup& group);
	void AddFileName(const char* name);
	void AddFileName(const TString& name);
	const int GetBoneGroupHandle(const char* name) const;
	const int GetBoneGroupHandle(const TString& name) const;
	const int GetBoneGroupHandle(const TIDString& name) const;
	const TXMLBoneGroup& GetBoneGroup(int handle) const;
	const TIDString& GetName() const { return m_name; }
	const TArray<TString>& GetFileNames() const { return m_dFileNames; }

	TArray<TXMLBoneGroup> m_dBoneGroups;
	TIDString m_name;
	TArray<TString> m_dFileNames;
};

struct TBoneInstance
{
	TBoneInstance(const TIDString& name, int index);
	TBoneInstance(const TXMLIDSRef& bone, int index);
	TBoneInstance(const TBoneInstance& other);

	TIDString m_name;
	int m_index;

	const TIDString& GetName() const { return m_name; }
	int GetIndex() const { return m_index; }
	void SetIndex(int index) { m_index = index; }

	bool operator==(const TBoneInstance& other) const { return m_name == other.m_name && m_index == other.m_index; }
	bool operator!=(const TBoneInstance& other) const { return !(*this == other); }
};

struct THierarchicalBoneInstance
{
	THierarchicalBoneInstance(const TIDString& name);
	THierarchicalBoneInstance(const THierarchicalBoneInstance& other);
	THierarchicalBoneInstance& operator=(const THierarchicalBoneInstance& other);
	bool operator==(const THierarchicalBoneInstance& other) const;
	bool operator!=(const THierarchicalBoneInstance& other) const;
	virtual bool Init(HavokAnimationAPI::THavokSkeletonData* skeleton);
	const TBoneInstance& GetRoot() const { return m_root; }
	const TArray<TBoneInstance>& GetChildBones() const;

	TBoneInstance m_root;
	TArray<TBoneInstance> m_bones;
	bool m_bBonesFound;
};

struct TCBoneAnimTarget;

struct TBoneGroupInstance
{
	TBoneGroupInstance(int boneGroup, HavokAnimationAPI::THavokSkeletonData* skeleton, int skeletonData);
	TBoneGroupInstance(const TBoneGroupInstance& other);
	virtual ~TBoneGroupInstance();
protected:
	virtual void GetBonesFromSkeleton(int group);
public:
	virtual bool Init();
	virtual bool FinishInit();
	virtual bool InitComplete() const { return m_dUnfinishedGroups.Length() == 0; } // FUNCTION: SHH 0x10faeb50
protected:
	virtual void ResolveReference(const TBoneGroupInstance* group);
	void CreateTCBoneAnimTarget();
	bool IsExcluded(const TIDString& name) const;
	bool IsExcluded(const TIDString& name, const TArray<TIDString>& exclusions) const;
public:
	TBoneGroupInstance& operator=(const TBoneGroupInstance& other);
	int GetBoneIndex(const TIDString& name) const;
	void GetBoneIndices(TArray<int>& indices) const;
	const int GetBoneHandle(const TIDString& name) const;
	const TIDString& GetName() const;
	const HavokAnimationAPI::THavokSkeletonData* GetSkeleton() const { return m_pSkeleton; }
	const int GetBoneGroupSkeletonDataHandle() const { return m_iSkeletonData; }
	void GetBonesFromSkeleton();
	void RemoveReferences();
	void CleanupLevelData();
	const TCBoneAnimTarget& GetTCBoneAnimTarget() const;
	TArray<TBoneInstance>& GetBoneInstances();
protected:
	int m_iSkeletonData;
	int m_iBoneGroup;
	TArray<TBoneInstance> m_dBones;
	TArray<TBoneGroupInstance*> m_dUnfinishedGroups;
	TArray<TIDString> m_dExcludedBones;
	TCBoneAnimTarget* m_pAnimTarget;
	HavokAnimationAPI::THavokSkeletonData* m_pSkeleton;
	bool m_bBonesFound;
};

struct TBoneGroupManager
{
	struct TBoneGroupXmlList
	{
		TBoneGroupXmlList();
		void XML_Serialize(TXMLPropertyFormatter& f);

		TArray<TXMLBoneGroup> m_dBoneGroups;
		TArray<TXMLStrRef> m_dFiles;
	};

	static TBoneGroupManager* Instance();
	static void DeleteInstance();
	void AddSkeleton(const TString& name);
	void GetAllBoneGroupFileNames(const char* name, TArray<TString>& files);
	void GetBoneGroupDebugInfo(TArray<TSkeletonBoneGroupsDebugInfo>& debugInfo);
	void AddBoneGroupSkeletonData(const TXMLBoneGroupSkeletonData& skeletonData);
	const int GetBoneGroupSkeletonDataHandle(const TIDString& name) const;
	const int GetBoneGroupSkeletonDataHandle(const TString& name) const { return GetBoneGroupSkeletonDataHandle(TIDString(name)); }
	const int GetBoneGroupInstanceHandle(const TIDString& name, const HavokAnimationAPI::THavokSkeletonData* skeleton) const;
	const int RegisterBoneGroupInstance(const TIDString& name, HavokAnimationAPI::THavokSkeletonData* skeleton, const TString& skeletonName);
	void GetAttachedBoneGroupInstances(HavokAnimationAPI::THavokSkeletonData* skeleton, TArray<int>& indices);
	void HandleSkeletonDestruction(HavokAnimationAPI::THavokSkeletonData* skeleton);
	TXMLBoneGroupSkeletonData& GetBoneGroupSkeletonData(int index);
	TBoneGroupInstance* GetBoneGroupInstance(const int& index);
	TBoneGroupInstance* GetBoneGroupInstance(const TIDString& name, TArray<int>& indices);

protected:
	TBoneGroupManager();
	virtual ~TBoneGroupManager();
	virtual const int CreateBoneGroupInstance(int group, HavokAnimationAPI::THavokSkeletonData* skeleton, const TString& name, bool recurse);
	void InsertNewEntries(TBoneGroupXmlList& groups, int index);
	static TBoneGroupManager* ms_pInstance;

	TArray<TXMLBoneGroupSkeletonData> m_dBoneGroupSkeletonData;
	TArray<TBoneGroupInstance*> m_dBoneGroupInstances;
	TArray<TBoneGroupInstance*> m_dLevelInstances;
};

#endif
