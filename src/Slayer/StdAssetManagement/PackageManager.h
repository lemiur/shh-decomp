#ifndef PACKAGEMANAGER_H
#define PACKAGEMANAGER_H

#include "AssetTree.h"
#include "../StdGlobal/StdGlobalResource.h"

namespace PackageSystem
{
struct TPackage
{
	static void SetToolMode();
	static void SetEngineMode();
	struct TAssetReference
	{
		bool operator<(const TAssetReference& rhs) const // FUNCTION: SHH 0x10bec550
		{
			if (m_type != rhs.m_type)
				return m_type < rhs.m_type;
			if (m_streamSegment != rhs.m_streamSegment)
				return m_streamSegment < rhs.m_streamSegment;
			if (StrCmp(m_pName, rhs.m_pName) < 0)
				return true;
			return false;
		}
		bool operator==(const TAssetReference& rhs) const
		{
			return StrCmp(m_pName, rhs.m_pName) == 0 && m_type == rhs.m_type && m_streamSegment == rhs.m_streamSegment;
		}
		const char* m_pName;
		unsigned int m_type;
		short m_streamSegment;
	};
	typedef TArray<TAssetReference> TAssetRefList;
	TPackage();
	~TPackage();
	const char* Name() const;
	int QueryAssetCountB(bool includeChildren) const;
	int QueryAssetCount(unsigned int type, bool includeChildren) const;
	void QueryAssetList(TArray<TAssetReference>& dList, unsigned int type, bool includeChildren, bool removeDuplicates) const;
	int QueryChildPackageCount() const;
	const char* QueryChildPackageName(const int idx) const;
	void XML_Serialize(TXMLPropertyFormatter& formatter);
	static bool XML_Serialize(const char* filename, TPackage& package, const TAssetTree* tree, bool serializeChildren);
	static bool XML_Deserialize(const char* filename, TPackage*& pPackage, const TAssetTree* tree, bool serializeChildren);
	bool Create(const TAssetTree* tree, const char* name);
	bool AddPackage(const char* name, TPackage* parent);
	bool RemovePackage(const char* name);
	bool IsChild(const char* name) const;
	bool IsInParentTree(const char* name) const;
	bool AddAsset(const char* name, const RESOURCETYPE, const short);
	bool RemoveAsset(const char* name, const RESOURCETYPE, const short);
	bool IsAssetInTree(const char* name, unsigned int type) const;
	struct TAssetReference_Internal
	{
		virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10be7170
		static const char* XML_GetName() { return "TAssetReference_Internal"; }
		void XML_Serialize(TXMLPropertyFormatter& formatter);
		unsigned short m_nameIndex;
		short m_streamSegment;
	};
	typedef TArray<TAssetReference_Internal> TAssetRefInternalList;
	typedef TArray<TPackage*> TPackagePtrList;
	struct TAssetRefSerializer
	{
		virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10be7130
		static const char* XML_GetName() { return "TAssetRefSerializer"; }
		void XML_Serialize(TXMLPropertyFormatter& formatter);
		TAssetRefSerializer() : m_Type(0) {}
		TAssetRefSerializer(const unsigned int type, TArray<TAssetReference_Internal>* pList)
			: m_Type(type)
		{
			if (pList)
				m_List = *pList;
		}
		unsigned int m_Type;
		TArray<TAssetReference_Internal> m_List;
	};
	typedef TArray<TAssetRefSerializer> TAssetRefSerializerList;
protected:
	enum { ASSET_LIST_COUNT = 61 };
	void OptimizeStrings();
	TPackage* m_pParent;
	unsigned short m_packageName;
	TStrTable m_stringTable;
	TArray<TAssetReference_Internal>* m_dAsset[ASSET_LIST_COUNT];
	TArray<TPackage*> m_dChildren;
	const TAssetTree* m_pAssetTree;
	TArray<TString> m_dChildrenNames;
	static bool m_InToolMode;
};
}

#endif
