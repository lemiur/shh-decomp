#include "PackageManager.h"
#include "PackageUtilities.h"
#include "../Standard/StdAssert.h"
#include "../Standard/StdDynArray.hpp"
#include "../Standard/TXMLPropertyFormatter.hpp"
#include <algorithm>
#include <limits.h>

using namespace PackageSystem;

// GLOBAL: SHH 0x11b7a35b
bool TPackage::m_InToolMode;











void PackageSystem::TPackage::SetToolMode() // FUNCTION: SHH 0x10be4310
{
	m_InToolMode = true;
}

void PackageSystem::TPackage::SetEngineMode() // FUNCTION: SHH 0x10be4320
{
	ASSERTMSG(!m_InToolMode, "No setting engine mode once we've entered tool mode!");
	m_InToolMode = false;
}






bool TPackage::XML_Serialize(const char* filename, TPackage& package, const TAssetTree* tree, bool serializeChildren) // STUB: SHH 0x10be43c0 // Recursive path handling and argument setup differ.
{
	ASSERTMSG(serializeChildren ? tree!=NULL : TRUE, "Can't serialize children without a valid AssetTree!");
	if (serializeChildren)
	{
		for (int i = 0; i < package.m_dChildren.Length(); ++i)
		{
			TString name(package.m_dChildren.At(i)->Name());
			TFileName path;
			if (tree->QueryAssetPath(*name, RESOURCETYPE_PACKAGE, path))
			{
				name += ".apk";
				TString fullPathName(path.GetAllComponents());
				fullPathName += name;
				// Retail passes the asset name even after constructing the full path.
				if (!XML_Serialize(*name, *package.m_dChildren.At(i), tree, serializeChildren))
					return false;
			}
		}
	}
	return Serialize(filename, "AssetPackage", package, false);
}

bool TPackage::XML_Deserialize(const char* filename, TPackage*& pPackage, const TAssetTree* tree, bool serializeChildren) // STUB: SHH 0x10be4610 // The recursive child branch and path temporary lifetime differ.
{
	ASSERTMSG(serializeChildren ? tree!=NULL : TRUE, "Can't serialize children without a valid AssetTree!");

	pPackage = new TPackage;
	if (Deserialize(filename, "AssetPackage", *pPackage, true))
	{
		if (serializeChildren)
		{
			for (int i = 0; i < pPackage->m_dChildrenNames.Length(); ++i)
			{
				TString name(pPackage->m_dChildrenNames.At(i));
				TFileName path;
				if (tree->QueryAssetPath(*name, RESOURCETYPE_PACKAGE, path))
				{
					name += ".apk";
					TString fullPathName(path.GetAllComponents());
					fullPathName += name;
					TPackage* newPackage = 0;
					// Retail passes the asset name even after constructing the full path.
					if (!XML_Deserialize(*name, newPackage, tree, serializeChildren))
					{
						delete pPackage;
						pPackage = 0;
						return false;
					}
					newPackage->m_pParent = pPackage;
					pPackage->m_dChildren.Add(newPackage);
				}
			}
			pPackage->m_dChildrenNames.Reset();
		}
		return true;
	}
	delete pPackage;
	pPackage = 0;
	return false;
}


void TPackage::XML_Serialize(TXMLPropertyFormatter& formatter) // STUB: SHH 0x10be49b0 // Serializer temporaries and exception cleanup differ.
{
	if (!formatter.XML_IsReading())
		OptimizeStrings();

	formatter.XML_Attr("NameIndex", m_packageName);
	TArray<TString> strings;
	if (!formatter.XML_IsReading())
	{
		for (int i = 0; i < m_stringTable.StringCount(); ++i)
			strings.Add(TString(m_stringTable[i]));
	}

	formatter.XML_ChildValueList("Strings", strings);
	if (formatter.XML_IsReading())
	{
		m_stringTable.Reset();
		for (int i = 0; i < strings.Length(); ++i)
			m_stringTable.Insert(*strings[i], false);
	}

	if (formatter.XML_IsReading())
	{
		TAssetRefSerializerList data;
		formatter.XML_ElementList("AssetRefs", data, INT_MAX);
		for (int i = 0; i < data.Length(); ++i)
		{
			if (data[i].m_List.Length() > 0)
				m_dAsset[i] = new TAssetRefInternalList(data[i].m_List);
			else
				m_dAsset[i] = 0;
		}
	}
	else
	{
		TAssetRefSerializerList data;
		for (int i = 0; i < ASSET_LIST_COUNT; ++i)
			data.Add(TAssetRefSerializer(i, m_dAsset[i]));
		formatter.XML_ElementList("AssetRefs", data, INT_MAX);
	}

	if (formatter.XML_IsReading())
		formatter.XML_ChildValueList("Children", m_dChildrenNames);
	else
	{
		for (int i = 0; i < m_dChildren.Length(); ++i)
			m_dChildrenNames.Add(TString(m_dChildren[i]->Name()));
		formatter.XML_ChildValueList("Children", m_dChildrenNames);
		m_dChildrenNames.Reset();
	}
}










TPackage::TPackage() : m_pParent(0), m_packageName(static_cast<unsigned short>(-1)), m_pAssetTree(0) // STUB: SHH 0x10be4f90 // Member construction order changes the exception cleanup.
{
	MemSet(m_dAsset, 0, sizeof(m_dAsset));
}


PackageSystem::TPackage::~TPackage() // STUB: SHH 0x10be5040 // The member destructor unwind funclet differs.
{


	for (int i = 0; i < ASSET_LIST_COUNT; ++i)
		delete m_dAsset[i];
}


const char* TPackage::Name() const // FUNCTION: SHH 0x10be5100
{

	ASSERTMSG(m_packageName>=0, "How bout initializing this before asking for the name, hmm?");
	ASSERTMSG(m_stringTable.StringCount()>0, "How bout initializing this before asking for the name, hmm?");
	ASSERTMSG(m_packageName<m_stringTable.StringCount(), "How bout initializing this before asking for the name, hmm?");
	return m_stringTable[m_packageName];
}



int PackageSystem::TPackage::QueryAssetCountB(bool includeChildren) const // FUNCTION: SHH 0x10be52e0
{

	int count = 0;
	if (includeChildren)
	{
		for (TPackagePtrList::const_iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
			count += (*child)->QueryAssetCountB(includeChildren);
	}

	for (int type = 0; type < ASSET_LIST_COUNT; ++type)
		count += QueryAssetCount(type, includeChildren);
	return count;
}

int PackageSystem::TPackage::QueryAssetCount(unsigned int type, bool includeChildren) const // FUNCTION: SHH 0x10be5390
{
	if (m_dAsset[type])
		return m_dAsset[type]->Length();
	return 0;
}


void PackageSystem::TPackage::QueryAssetList(TArray<PackageSystem::TPackage::TAssetReference>& dList, unsigned int type, bool includeChildren, bool removeDuplicates) const // FUNCTION: SHH 0x10be53d0
{
	if (includeChildren)
	{
		for (TPackagePtrList::const_iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
			(*child)->QueryAssetList(dList, type, includeChildren, true);
	}

	if (m_dAsset[type])
	{
		const TAssetRefInternalList* list = m_dAsset[type];
		for (TAssetRefInternalList::const_iterator asset = list->Begin(); asset != list->End(); ++asset)
		{
			TAssetReference ref;
			ref.m_pName = m_stringTable[asset->m_nameIndex];
			ref.m_type = type;
			ref.m_streamSegment = asset->m_streamSegment;
			dList.Add(ref);
		}
	}

	if (removeDuplicates)
	{
		std::sort(dList.Begin(), dList.End());

		for (TAssetRefList::iterator ref = dList.Begin(); ref != dList.End(); ++ref)
		{
			TAssetRefList::iterator next = ref;
			++next;

			if (next != dList.End())
			{
				while (*ref == *next)
					dList.Erase(next, next + 1);
			}
		}
	}
}

int PackageSystem::TPackage::QueryChildPackageCount() const // FUNCTION: SHH 0x10be5620
{
	return m_dChildren.Length();
}


const char* PackageSystem::TPackage::QueryChildPackageName(const int idx) const // FUNCTION: SHH 0x10be5640
{
	ASSERTMSG(idx>0 && idx<m_dChildren.Length(), "Package index out of range!");
	ASSERTMSG(m_dChildren[idx], "Internal error! NULL package, huh?");
	return m_dChildren[idx]->Name();
}







bool PackageSystem::TPackage::Create(const PackageSystem::TAssetTree* tree, const char* name) // STUB: SHH 0x10be5790 // The path temporary uses a different stack slot.
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");

	m_pAssetTree = tree;
	m_packageName = m_stringTable.Insert(name, false);
	return m_pAssetTree != 0;
}


bool TPackage::AddPackage(const char* name, TPackage* parent) // FUNCTION: SHH 0x10be5870
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");
	ASSERTMSG(m_pAssetTree, "Create the package with a valid asset tree!");

	if (IsChild(name))
		return false;

	if (IsInParentTree(name))
		return false;

	if (m_pAssetTree->QueryAssetExists(name, RESOURCETYPE_PACKAGE))
	{
		TPackage* pPackage = 0;
		TFileName path;
		m_pAssetTree->QueryAssetPath(name, RESOURCETYPE_PACKAGE, path);
		TString filePath(path.GetFullFilePath());
		filePath += name;
		filePath += ".apk";

		XML_Deserialize(*filePath, pPackage, m_pAssetTree, true);
		if (pPackage)
		{
			pPackage->m_pParent = parent;
			m_dChildren.Add(pPackage);
			return true;
		}
	}

	return false;
}





bool TPackage::RemovePackage(const char* name) // FUNCTION: SHH 0x10be5af0
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");
	ASSERTMSG(m_pAssetTree, "Create the package with a valid asset tree!");

	for (TPackagePtrList::iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
	{
		if (StrCmp((*child)->Name(), name) == 0)
		{
			delete *child;
			m_dChildren.Erase(child, child + 1);
			return true;
		}
	}
	return false;
}


bool PackageSystem::TPackage::IsAssetInTree(const char* name, unsigned int type) const // FUNCTION: SHH 0x10be5cc0
{
	if (m_dAsset[type])
	{
		for (TAssetRefInternalList::const_iterator asset = m_dAsset[type]->Begin(); asset != m_dAsset[type]->End(); ++asset)
		{
			if (StrCmp(m_stringTable[asset->m_nameIndex], name) == 0)
				return true;
		}
	}

	for (TPackagePtrList::const_iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
	{
		if ((*child)->IsAssetInTree(name, type))
			return true;
	}

	return false;
}



bool PackageSystem::TPackage::IsChild(const char* name) const // FUNCTION: SHH 0x10be5df0
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");

	for (TPackagePtrList::const_iterator child = m_dChildren.Begin(); child != m_dChildren.End(); ++child)
	{
		if (StrCmp((*child)->Name(), name) == 0)
			return true;
	}
	return false;
}


bool PackageSystem::TPackage::IsInParentTree(const char* name) const // FUNCTION: SHH 0x10be5ef0
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");

	const TPackage* package = m_pParent;
	while (package)
	{
		if (package->IsChild(name))
			return true;
		package = package->m_pParent;
	}

	return false;
}

bool TPackage::AddAsset(const char* name, const RESOURCETYPE type, const short streamSegment) // STUB: SHH 0x10be5fc0 // The asset name temporary uses a different stack slot.
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");
	ASSERTMSG(m_pAssetTree, "Create the package with a valid asset tree!");

	if (m_pAssetTree->QueryAssetExists(name, type))
	{
		TAssetReference_Internal asset;
		asset.m_nameIndex = m_stringTable.Insert(name, false);
		asset.m_streamSegment = streamSegment;

		if (!m_dAsset[type])
			m_dAsset[type] = new TAssetRefInternalList;

		m_dAsset[type]->Add(asset);
		return true;
	}
	return false;
}



bool TPackage::RemoveAsset(const char* name, const RESOURCETYPE type, const short streamSegment) // FUNCTION: SHH 0x10be6190
{
	ASSERTMSG(m_InToolMode, "No editing in non-tool mode!");
	ASSERTMSG(m_pAssetTree, "Create the package with a valid asset tree!");

	if (m_dAsset[type])
	{
		TAssetRefInternalList* list = m_dAsset[type];
		for (TAssetRefInternalList::iterator asset = list->Begin(); asset != list->End(); ++asset)
		{
			if (StrCmp(m_stringTable[asset->m_nameIndex], name) == 0 && asset->m_streamSegment == streamSegment)
			{
				list->Erase(asset, asset + 1);
				return true;
			}
		}
	}

	return false;
}







void TPackage::OptimizeStrings() // STUB: SHH 0x10be6380 // The body still differs and the map extent includes the following file-static routine.
{
	ASSERTMSG(m_stringTable.StringCount()>0, "Don't know what we're doing here!  Internal logic error!");

	TStrTable newTable;
	m_packageName = newTable.Insert(m_stringTable[m_packageName], false);
	for (int type = 0; type < ASSET_LIST_COUNT; ++type)
	{
		if (m_dAsset[type])
		{
			TAssetRefInternalList* newList = new TAssetRefInternalList;
			TAssetRefInternalList* list = m_dAsset[type];
			for (TAssetRefInternalList::iterator item = list->Begin(); item != list->End(); ++item)
			{
				TAssetReference_Internal asset;
				asset.m_nameIndex = newTable.Insert(m_stringTable[item->m_nameIndex], false);
				asset.m_streamSegment = item->m_streamSegment;
				newList->Add(asset);
			}
			delete m_dAsset[type];
			m_dAsset[type] = newList;
		}
	}
	m_stringTable = newTable;
}







// FUNCTION: SHH 0x10bed340 // void std::_Push_heap<PackageSystem::TPackage::TAssetReference *,int,PackageSystem::TPackage::TAssetReference>(PackageSystem::TPackage::TAssetReference* _First, int _Hole, int _Top, PackageSystem::TPackage::TAssetReference). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10bed090 // void std::_Adjust_heap<PackageSystem::TPackage::TAssetReference *,int,PackageSystem::TPackage::TAssetReference>(PackageSystem::TPackage::TAssetReference* _First, int _Hole, int _Bottom, PackageSystem::TPackage::TAssetReference). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10bed1b0 // void std::pop_heap<PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10bec5f0 // void std::make_heap<PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10becf60 // void std::_Insertion_sort1<PackageSystem::TPackage::TAssetReference *,PackageSystem::TPackage::TAssetReference>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last, PackageSystem::TPackage::TAssetReference* __formal). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10bec7a0 // void std::_Median<PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Mid, PackageSystem::TPackage::TAssetReference* _Last). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10bec000 // std::pair<PackageSystem::TPackage::TAssetReference *,PackageSystem::TPackage::TAssetReference *> std::_Unguarded_partition<PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10beba40 // void std::_Sort<PackageSystem::TPackage::TAssetReference *,int>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last, int _Ideal). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10bed270 // PackageSystem::TPackage::TAssetReference* stdext::unchecked_copy_backward<PackageSystem::TPackage::TAssetReference *,PackageSystem::TPackage::TAssetReference *>(PackageSystem::TPackage::TAssetReference* _First, PackageSystem::TPackage::TAssetReference* _Last, PackageSystem::TPackage::TAssetReference* _Dest). Implementation still requires reconstruction from the PC assembly.
// FUNCTION: SHH 0x10be9360 (no PDB evidence: ??0TXMLPropertyFormatter@@QAE@AAUTArchive@@@Z)
// Compiler-generated in this object:
// FUNCTION: SHH 0x10be7150 ??1TAssetRefSerializer@TPackage@PackageSystem@@QAE@XZ
// FUNCTION: SHH 0x10be89d0 ??_G?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10be8a10 ??_G?$TArray@PAUTPackage@PackageSystem@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10be8a50 ??_E?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@UAEPAXI@Z

// Header-owned functions emitted by this object.
// FUNCTION: SHH 0x10be7190 ??4TStrTable@@QAEAAU0@ABU0@@Z
// STUB: SHH 0x10be7260 ??0?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAE@ABU0@@Z // The compiler does not emit this out-of-line array copy constructor.
// FUNCTION: SHH 0x10be7330 ??0?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10be73b0 ??1?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@UAE@XZ // The shared array emits different heap cleanup or unwind referents.
// STUB: SHH 0x10be74c0 ??4?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEAAU0@ABU0@@Z // The shared array assignment emits different element copy or cleanup code.
// FUNCTION: SHH 0x10be75a0 ?OnHeapSwitch@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10be75e0 ?OnHeapReset@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@UAEXXZ // The shared array emits different heap cleanup or unwind referents.
// STUB: SHH 0x10be76c0 ?Add@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEHABUTAssetReference_Internal@TPackage@PackageSystem@@@Z // The shared array emits different element construction and insertion code.
// FUNCTION: SHH 0x10be7860 ??0?$TArray@PAUTPackage@PackageSystem@@@@QAE@XZ
// STUB: SHH 0x10be78e0 ??1?$TArray@PAUTPackage@PackageSystem@@@@UAE@XZ // The shared array emits different heap cleanup or unwind referents.
// FUNCTION: SHH 0x10be79d0 ?OnHeapSwitch@?$TArray@PAUTPackage@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10be7a10 ?OnHeapReset@?$TArray@PAUTPackage@PackageSystem@@@@UAEXXZ // The shared array emits different heap cleanup or unwind referents.
// STUB: SHH 0x10be7ad0 ?Add@?$TArray@PAUTPackage@PackageSystem@@@@QAEHABQAUTPackage@PackageSystem@@@Z // The shared array emits different element construction and insertion code.
// STUB: SHH 0x10be7c30 ??$Serialize@UTPackage@PackageSystem@@@PackageSystem@@YA_NPBD0AAUTPackage@0@_N@Z // The package XML archive template body is still missing.
// STUB: SHH 0x10be7e10 ??$Deserialize@UTPackage@PackageSystem@@@PackageSystem@@YA_NPBD0AAUTPackage@0@_N@Z // The package XML archive template body is still missing.
// STUB: SHH 0x10be82c0 ??1?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@UAE@XZ // The shared array emits different heap cleanup or unwind referents.
// FUNCTION: SHH 0x10be83c0 ?OnHeapSwitch@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@UAEXXZ
// STUB: SHH 0x10be8400 ?OnHeapReset@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@UAEXXZ // The shared array emits different heap cleanup or unwind referents.
// STUB: SHH 0x10be84d0 ?Add@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEHABUTAssetRefSerializer@TPackage@PackageSystem@@@Z // The shared array emits different element construction and insertion code.
// STUB: SHH 0x10be86f0 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // The formatter list dispatch and stream call setup differ.
// STUB: SHH 0x10be8860 ?Add@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAEHABUTAssetReference@TPackage@PackageSystem@@@Z // The shared array emits different element construction and insertion code.
// STUB: SHH 0x10be8a90 ?Reset@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXXZ // The shared array emits different heap cleanup or unwind referents.
// STUB: SHH 0x10be8b60 ?Add@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXABU1@@Z // The shared array emits different element construction and insertion code.
// FUNCTION: SHH 0x10be8bf0 ?Erase@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXPAUTAssetReference_Internal@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH 0x10be8d00 ?Expand@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10be8da0 ?MoveToNewBuffer@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10be8e20 ?At@?$TArray@PAUTPackage@PackageSystem@@@@QAEAAPAUTPackage@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be8f10 ?At@?$TArray@PAUTPackage@PackageSystem@@@@QBEABQAUTPackage@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be9000 ?Erase@?$TArray@PAUTPackage@PackageSystem@@@@QAEXPAPAUTPackage@PackageSystem@@0@Z
// FUNCTION: SHH 0x10be90e0 ?Expand@?$TArray@PAUTPackage@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10be9180 ?MoveToNewBuffer@?$TArray@PAUTPackage@PackageSystem@@@@AAEXXZ
// STUB: SHH 0x10be9230 ??$XML_SerializeBinary@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPackage@PackageSystem@@ABUTFileName@@@Z // The package XML archive template body is still missing.
// STUB: SHH 0x10be93d0 ??$XML_DeserializeBinary@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPackage@PackageSystem@@ABUTFileName@@@Z // The package XML archive template body is still missing.
// STUB: SHH 0x10be9680 ??$XML_DeserializeText@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTPackage@PackageSystem@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // The package XML archive template body is still missing.
// FUNCTION: SHH 0x10be9770 ?At@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEAAUTAssetRefSerializer@TPackage@PackageSystem@@H@Z
// FUNCTION: SHH 0x10be9860 ?Expand@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10be9900 ?MoveToNewBuffer@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10be9980 ??$Destroy@PAUTAssetRefSerializer@TPackage@PackageSystem@@@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@0@Z
// STUB: SHH 0x10be99f0 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // The text list reader differs in iteration and element setup.
// STUB: SHH 0x10be9bc0 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // The formatter list dispatch and stream call setup differ.
// STUB: SHH 0x10be9d20 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // The text list reader differs in iteration and element setup.
// STUB: SHH 0x10be9e90 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // The binary list reader differs in element construction and read setup.
// STUB: SHH 0x10be9f80 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // The text list writer differs in iteration and formatter calls.
// STUB: SHH 0x10bea170 ??$XML_ElementList@UTAssetReference_Internal@TPackage@PackageSystem@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@H@Z // The binary list writer differs in iteration and argument setup.
// STUB: SHH 0x10bea220 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // The binary list reader differs in element construction and read setup.
// STUB: SHH 0x10bea390 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // The text list writer differs in iteration and formatter calls.
// STUB: SHH 0x10bea590 ??$XML_ElementList@UTAssetRefSerializer@TPackage@PackageSystem@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@H@Z // The binary list writer differs in iteration and argument setup.
// FUNCTION: SHH 0x10bea650 ?Erase@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAEXPAUTAssetReference@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bea760 ?Expand@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@AAEXH@Z
// FUNCTION: SHH 0x10bea800 ?MoveToNewBuffer@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@AAEXXZ
// FUNCTION: SHH 0x10bea8e0 ?SetLength@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXHABUTAssetReference_Internal@TPackage@PackageSystem@@@Z
// STUB: SHH 0x10beaa10 ?SetAllocLength@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// STUB: SHH 0x10beab70 ?Allocate@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@CAPAUTAssetReference_Internal@TPackage@PackageSystem@@H@Z // The shared array allocation uses a different branch and size calculation.
// FUNCTION: SHH 0x10beabc0 ??$Add@PBUTAssetReference_Internal@TPackage@PackageSystem@@@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEXPBUTAssetReference_Internal@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH 0x10beac00 ??$UninitializedCopy@PAUTAssetReference_Internal@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetReference_Internal@TPackage@PackageSystem@@00@Z
// STUB: SHH 0x10beaca0 ?SetAllocLength@?$TArray@PAUTPackage@PackageSystem@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// STUB: SHH 0x10beae50 ?Allocate@?$TArray@PAUTPackage@PackageSystem@@@@CAPAPAUTPackage@PackageSystem@@H@Z // The shared array allocation uses a different branch and size calculation.
// STUB: SHH 0x10beaea0 ??$SerializeMain@UTPackage@PackageSystem@@@TXMLPropertyArchiveHandler@@AAE_NPBDAAUTPackage@PackageSystem@@ABUTString@@ABUTFileName@@PAUTSaxParserInterface@@@Z // The package XML archive template body is still missing.
// STUB: SHH 0x10beb0a0 ??$Serialize@UTPackage@PackageSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTPackage@PackageSystem@@AAUTArchive@@@Z // The package XML archive template body is still missing.
// STUB: SHH 0x10beb1b0 ??$Deserialize@UTPackage@PackageSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTPackage@PackageSystem@@PBUTXMLPropNodeLink@@@Z // The package XML archive template body is still missing.
// FUNCTION: SHH 0x10beb390 ?SetLength@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEXHABUTAssetRefSerializer@TPackage@PackageSystem@@@Z
// STUB: SHH 0x10beb500 ?SetAllocLength@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// STUB: SHH 0x10beb670 ?Allocate@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@CAPAUTAssetRefSerializer@TPackage@PackageSystem@@H@Z // The shared array allocation uses a different branch and size calculation.
// FUNCTION: SHH 0x10beb6c0 ??$UninitializedCopy@PAUTAssetRefSerializer@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@00@Z
// STUB: SHH 0x10beb7b0 ?SetAllocLength@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@QAEXH@Z // The shared array emits different growth and cleanup branches.
// STUB: SHH 0x10beb9f0 ?Allocate@?$TArray@UTAssetReference@TPackage@PackageSystem@@@@CAPAUTAssetReference@TPackage@PackageSystem@@H@Z // The shared array allocation uses a different branch and size calculation.
// FUNCTION: SHH 0x10bebc10 ?At@?$TArray@UTAssetReference_Internal@TPackage@PackageSystem@@@@QAEAAUTAssetReference_Internal@TPackage@PackageSystem@@H@Z
// FUNCTION: SHH 0x10bebd00 ??$Move@PAUTAssetReference_Internal@TPackage@PackageSystem@@PAU123@@opt@@YAXPAUTAssetReference_Internal@TPackage@PackageSystem@@00@Z
// STUB: SHH 0x10bebda0 ??$Serialize@UTPackage@PackageSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTPackage@PackageSystem@@AAUTArchive@@@Z // The package XML archive template body is still missing.
// FUNCTION: SHH 0x10bebf00 ?Erase@?$TArray@UTAssetRefSerializer@TPackage@PackageSystem@@@@QAEXPAUTAssetRefSerializer@TPackage@PackageSystem@@0@Z
// FUNCTION: SHH 0x10bec6b0 ??$MoveOpt@PAUTAssetRefSerializer@TPackage@PackageSystem@@PAU123@@detail@opt@@YAXPAUTAssetRefSerializer@TPackage@PackageSystem@@00U?$IsPODTag@$0A@@01@@Z

template TArray<PackageSystem::TPackage::TAssetReference_Internal>::TArray(const TArray<PackageSystem::TPackage::TAssetReference_Internal>& srcArray);
template TArray<PackageSystem::TPackage::TAssetReference_Internal>& TArray<PackageSystem::TPackage::TAssetReference_Internal>::operator=(const TArray<PackageSystem::TPackage::TAssetReference_Internal>& srcArray);
template int TArray<PackageSystem::TPackage *>::Add(PackageSystem::TPackage* const& value);
template TArray<PackageSystem::TPackage::TAssetRefSerializer>::~TArray();
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::OnHeapSwitch();
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::OnHeapReset();
template int TArray<PackageSystem::TPackage::TAssetRefSerializer>::Add(const PackageSystem::TPackage::TAssetRefSerializer& value);
template void TArray<PackageSystem::TPackage::TAssetReference_Internal>::Reset();
template void TArray<PackageSystem::TPackage::TAssetReference_Internal>::Add(const TArray<PackageSystem::TPackage::TAssetReference_Internal>& other);
template PackageSystem::TPackage*& TArray<PackageSystem::TPackage *>::At(int _idx);
template void TArray<PackageSystem::TPackage *>::Erase(PackageSystem::TPackage** first, PackageSystem::TPackage** last);
template void TArray<PackageSystem::TPackage *>::Expand(int newCount);
template void TArray<PackageSystem::TPackage *>::MoveToNewBuffer();
template PackageSystem::TPackage::TAssetRefSerializer& TArray<PackageSystem::TPackage::TAssetRefSerializer>::At(int _idx);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::Expand(int newCount);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::MoveToNewBuffer();
template void opt::Destroy<PackageSystem::TPackage::TAssetRefSerializer *>(PackageSystem::TPackage::TAssetRefSerializer* first, PackageSystem::TPackage::TAssetRefSerializer* last);
template void TArray<PackageSystem::TPackage::TAssetReference_Internal>::SetLength(int nElement, const PackageSystem::TPackage::TAssetReference_Internal& value);
template void TArray<PackageSystem::TPackage::TAssetReference_Internal>::Add<PackageSystem::TPackage::TAssetReference_Internal const *>(const PackageSystem::TPackage::TAssetReference_Internal* first, const PackageSystem::TPackage::TAssetReference_Internal* last);
template void TArray<PackageSystem::TPackage *>::SetAllocLength(int nElement);
template PackageSystem::TPackage** TArray<PackageSystem::TPackage *>::Allocate(int numElements);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::SetLength(int nElement, const PackageSystem::TPackage::TAssetRefSerializer& value);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::SetAllocLength(int nElement);
template PackageSystem::TPackage::TAssetRefSerializer* TArray<PackageSystem::TPackage::TAssetRefSerializer>::Allocate(int numElements);
template void opt::UninitializedCopy<PackageSystem::TPackage::TAssetRefSerializer *,PackageSystem::TPackage::TAssetRefSerializer *>(PackageSystem::TPackage::TAssetRefSerializer* first, PackageSystem::TPackage::TAssetRefSerializer* last, PackageSystem::TPackage::TAssetRefSerializer* where);
template PackageSystem::TPackage::TAssetReference_Internal& TArray<PackageSystem::TPackage::TAssetReference_Internal>::At(int _idx);
template void TArray<PackageSystem::TPackage::TAssetRefSerializer>::Erase(PackageSystem::TPackage::TAssetRefSerializer* first, PackageSystem::TPackage::TAssetRefSerializer* last);
template void opt::detail::MoveOpt<PackageSystem::TPackage::TAssetRefSerializer *,PackageSystem::TPackage::TAssetRefSerializer *>(PackageSystem::TPackage::TAssetRefSerializer* first, PackageSystem::TPackage::TAssetRefSerializer* last, PackageSystem::TPackage::TAssetRefSerializer* where, opt::detail::IsPODTag<0>);

inline void TPackage::TAssetReference_Internal::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	formatter.XML_Attr("NameIndex", m_nameIndex);
	formatter.XML_Attr("Stream", m_streamSegment);
}

inline void TPackage::TAssetRefSerializer::XML_Serialize(TXMLPropertyFormatter& formatter)
{
	formatter.XML_ElementList("AssetRefList", m_List, INT_MAX);
}

TXMLPropertyFormatter::TXMLPropertyFormatter(TArchive& archive)
	: m_format(archive.IsReading() ? FORMAT_BinaryRead : FORMAT_BinaryWrite),
	  m_binaryReader(&archive), m_binaryWriter(&archive)
{
}

TStrTable& TStrTable::operator=(const TStrTable& other)
{
	m_bytesTotal = other.m_bytesTotal;
	m_bytesFree = other.m_bytesFree;
	m_offsetCur = other.m_offsetCur;
	m_dString = other.m_dString;
	// Retail allocates the replacement without releasing the previous buffer.
	m_pBuffer = new char[other.m_bytesTotal];
	MemCpy(m_pBuffer, other.m_pBuffer, other.m_bytesTotal);
	m_baseSize = other.m_baseSize;
	m_trackNullString = other.m_trackNullString;
	return *this;
}
// STUB: SHH 0x10be66d0 static ValidateName // The assertion header path has different capitalization.
