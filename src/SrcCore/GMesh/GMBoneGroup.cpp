#include "GMBoneGroup.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdSimple.h"
#include "StdMem_Track.h"
#include "XMLDataLoader.h"
#include "StdFileName.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
const TIDString& BONE_GROUP_NAMES(int index) // FUNCTION: SHH 0x10bfebb0
{
	static const TIDString BONE_GROUP_NAMES[] = {
		TIDStringLiteral("UpperBody"),
		TIDStringLiteral("Head"),
		TIDStringLiteral("BodyNoRightArm"),
		TIDStringLiteral("BodyNoLeftArm"),
		TIDStringLiteral("RightArm"),
		TIDStringLiteral("LeftArm"),
		TIDStringLiteral("BothArms"),
		TIDStringLiteral("Torso"),
		TIDStringLiteral("Coat"),
		TIDStringLiteral("RightHand"),
		TIDStringLiteral("LeftHand"),
		TIDStringLiteral("Hair"),
		TIDStringLiteral("BothHands"),
		TIDStringLiteral("BothArmsTorso"),
		TIDStringLiteral("BothLegs"),
		TIDStringLiteral("TorsoNoSpine"),
		TIDStringLiteral("EntireBody"),
		TIDStringLiteral("UpperBodyNoSpine"),
		TIDStringLiteral("RightArmHead"),
		TIDStringLiteral("LeftArmHead"),
		TIDStringLiteral("Spine"),
		TIDStringLiteral("BothArmsClavs"),
		TIDStringLiteral("AUX1"),
		TIDStringLiteral("AUX2"),
		TIDStringLiteral("AUX3"),
		TIDStringLiteral("AUX4"),
		TIDStringLiteral("AUX5"),
		TIDStringLiteral("AUX6"),
		TIDString()
	};

	ASSERT(index>=0 && index<sizeof(BONE_GROUP_NAMES)/sizeof(BONE_GROUP_NAMES[0]));
	return BONE_GROUP_NAMES[index];
}

TBoneNameSerializer::TBoneGroupList* TGMBoneGroupFactory::m_pBoneGroupList = 0;
TArray<TGMBoneGroupFactory::TBoneGroupsEntry> TGMBoneGroupFactory::m_boneGroups;

void TBoneNameSerializer::TBoneRef::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10bfeed0
{
	formatter.XML_Attr("Name", m_name);
}

void TBoneNameSerializer::TBoneRef::GetBone(void* skelInst, TCBoneAnimTarget& target) const // FUNCTION: SHH 0x10bfef00
{
	target.m_bones[target.m_nBones++] = TAnimationAPI::Skel_GetBoneIndex(skelInst, m_name);
}

void TBoneNameSerializer::TBoneGroup::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10bfef40
{
	formatter.XML_Attr("RootRel", m_rootRel);
	formatter.XML_Attr("Name", m_name);
	formatter.XML_ElementList("BoneName", m_boneNames, 0x7fffffff);
	formatter.XML_ElementList("BoneGroupRef", m_boneGroupRefs, 0x7fffffff);
}

int L_FindBoneGroup(const TIDString& name, const TArray<TBoneNameSerializer::TBoneGroup>& groups) // FUNCTION: SHH 0x10bfefc0
{
	for (int i = 0; i < groups.Length(); i++)
		if (name == groups[i].m_name)
			return i;
	return -1;
}

void TBoneNameSerializer::TBoneGroup::LinkRefGroups(const TArray<TBoneNameSerializer::TBoneGroup>& groups) // FUNCTION: SHH 0x10bff020
{
	m_groupRefs.Clear();
	for (int i = 0; i < m_boneGroupRefs.Length(); i++)
	{
		int idx = L_FindBoneGroup(m_boneGroupRefs[i].GetName(), groups);
		if (idx >= 0)
			m_groupRefs.Add(&groups[idx]);
		else
			Warning(WARNING_Programming, TString("BoneGroupRef '%s' not found in BoneGroup '%s'", m_boneGroupRefs[i].GetName(), m_name.ToCharPtr()));
	}
}

void TBoneNameSerializer::TBoneGroup::GetBones(void* skelInst, TCBoneAnimTarget& target) const // FUNCTION: SHH 0x10bff1a0
{
	target.m_bUseRootRel |= m_rootRel;

	for (int i = 0; i < m_boneNames.Length(); i++)
		m_boneNames[i].GetBone(skelInst, target);

	for (int i = 0; i < m_groupRefs.Length(); i++)
		m_groupRefs[i]->GetBones(skelInst, target);
}

void TBoneNameSerializer::TBoneGroupList::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10bff250
{
	formatter.XML_ElementList("BoneGroup", m_groups, 0x7fffffff);
	if (formatter.XML_IsReading())
		LinkRefGroups();
}

void TBoneNameSerializer::TBoneGroupList::LinkRefGroups() // FUNCTION: SHH 0x10bff2c0
{
	int i;
	for (i = 0; i < m_groups.Length(); i++)
		m_groups[i].LinkRefGroups(m_groups);

	for (int j = 0; j < CBG_MAX; j++)
		m_refList[j] = 0;

	for (int k = 0; k < CBG_MAX && !BONE_GROUP_NAMES(k).IsEmpty(); k++)
	{
		int idx = L_FindBoneGroup(BONE_GROUP_NAMES(k), m_groups);
		if (idx >= 0)
			m_refList[k] = &m_groups[idx];
		else
			Warning(WARNING_Programming, TString("BoneGroup entry for '%s' not found in BoneGroups.xml", BONE_GROUP_NAMES(k).ToCharPtr()));
	}
}



void TBoneNameSerializer::TBoneGroupList::GetBones(void* skelInst, TCBoneGroup group, TCBoneAnimTarget& target) const // FUNCTION: SHH 0x10bff4a0
{
	if (m_refList[group])
		m_refList[group]->GetBones(skelInst, target);
}


void TGMBoneGroupFactory::InitializeTree() // FUNCTION: SHH 0x10bff4e0
{
	Mem_PushCategory("Bone Group Trees", MEMORYGROUP_CHARACTER_ART);
	ASSERTMSG(!m_pBoneGroupList, TErrorString("Bone group list already created!"));
	m_pBoneGroupList = new TBoneNameSerializer::TBoneGroupList;

	if (!TXMLDataLoader::XML_Deserialize("BoneGroupList", *m_pBoneGroupList, "GameInfo\\BoneGroups", true))
	{
		Abort(TErrorString("Couldn't open bone groups file %s!", "GameInfo\\BoneGroups"));
		delete m_pBoneGroupList;
		m_pBoneGroupList = 0;
	}
	Mem_PopCategory("Bone Group Trees");
}
#include "StdTextReader.h"
bool TGMBoneGroupFactory::GetBoneGroup(const char* boneGroupTextFile, void* skelInst, TCBoneAnimTarget& group) // STUB: SHH 0x10bff700 // Retail binds the TFileName temporary without a reference temp and stores the resource before ~TIDString.
{

	TTextReaderParams params("", "'\"", " \t", "#");
	params.bReturnSeparators = false;

	TResource<TTextReader> pReader;

	pReader.m_pResBase = IStandard->base.pIF->Res()->GetResource(TFileName(boneGroupTextFile), RESOURCETYPE_STANDARDTEXT);
	IStandard->base.pIF->Res()->Lock(pReader.m_pResBase, &params);



	if (!pReader.IsPtrValid())
	{
		Warning(WARNING_Animation, TString("WARNING: Couldn't open bone group text file '%s'", boneGroupTextFile));
		return false;
	}
	group.m_name = TIDString(boneGroupTextFile);
	group.m_nBones = 0;
	for (int i = 0; i < static_cast<int>(pReader->nLines); ++i)
	{
		if (pReader->dLine[i].indexFirstString >= 0 && pReader->dLine[i].indexStringCount > 0)
			++group.m_nBones;
	}
	group.m_bones = new int[group.m_nBones];
	int iBone = 0;




	for (int i = 0; i < static_cast<int>(pReader->nLines); ++i)
	{
		if (pReader->dLine[i].indexFirstString >= 0 && pReader->dLine[i].indexStringCount > 0)
		{
			const char* pBoneName = pReader->GetString(pReader->dLine[i].indexFirstString);
			group.m_bones[iBone] = TAnimationAPI::Skel_GetBoneIndex(skelInst, pBoneName);
			if (group.m_bones[iBone] < 0)
				Warning(WARNING_Animation, TString("Bone %s from bone group file %s is missing from skeleton.", pBoneName, boneGroupTextFile));
			iBone++;
		}
	}

	return true;
}

void TGMBoneGroupFactory::GetBoneGroup(void* skelInst, TCBoneGroup group, TCBoneAnimTarget& out) // FUNCTION: SHH 0x10bffb70
{
	m_pBoneGroupList->GetBones(skelInst, group, out);
}

// FUNCTION: SHH 0x10c00100 ?Clear@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Clear();
// FUNCTION: SHH 0x10c00180 ?Add@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEHABQBUTBoneGroup@TBoneNameSerializer@@@Z
template int TArray<TBoneNameSerializer::TBoneGroup const*>::Add(TBoneNameSerializer::TBoneGroup const* const&);
// FUNCTION: SHH 0x10c01950 ?At@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QBEABQBUTBoneGroup@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneGroup const* const& TArray<TBoneNameSerializer::TBoneGroup const*>::At(int)const ;
// FUNCTION: SHH 0x10c01a40 ?Expand@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@AAEXH@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Expand(int);
// FUNCTION: SHH 0x10c01ae0 ?MoveToNewBuffer@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@AAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c02750 ??0?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAE@XZ
template TArray<TBoneNameSerializer::TBoneGroup const*>::TArray();
// FUNCTION: SHH 0x10c027d0 ?OnHeapSwitch@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::OnHeapSwitch();
// FUNCTION: SHH 0x10c02810 ?OnHeapReset@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::OnHeapReset();
// FUNCTION: SHH 0x10c02950 ??1?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAE@XZ
template TArray<TBoneNameSerializer::TBoneGroup const*>::~TArray();
// FUNCTION: SHH 0x10c03a40 ?SetAllocLength@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXH@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::SetAllocLength(int);
// FUNCTION: SHH 0x10c03bf0 ?Allocate@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@CAPAPBUTBoneGroup@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneGroup const** TArray<TBoneNameSerializer::TBoneGroup const*>::Allocate(int);
// FUNCTION: SHH 0x10c049c0 ??0?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAE@ABU0@@Z
template TArray<TBoneNameSerializer::TBoneGroup const*>::TArray(TArray<TBoneNameSerializer::TBoneGroup const*> const&);
// FUNCTION: SHH 0x10c04a90 ?Erase@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXPAPBUTBoneGroup@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Erase(TBoneNameSerializer::TBoneGroup const**, TBoneNameSerializer::TBoneGroup const**);
// FUNCTION: SHH 0x10c05f60 ?Reset@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Reset();
// FUNCTION: SHH 0x10c06010 ??$Add@PBQBUTBoneGroup@TBoneNameSerializer@@@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXPBQBUTBoneGroup@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Add<TBoneNameSerializer::TBoneGroup const* const*>(TBoneNameSerializer::TBoneGroup const* const*, TBoneNameSerializer::TBoneGroup const* const*);

// FUNCTION: SHH 0x10c02910 ??_G?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c058c0 ?Add@?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEXABU1@@Z
template void TArray<TBoneNameSerializer::TBoneGroup const*>::Add(TArray<TBoneNameSerializer::TBoneGroup const*> const&);
// FUNCTION: SHH 0x10c057e0 ??4?$TArray@PBUTBoneGroup@TBoneNameSerializer@@@@QAEAAU0@ABU0@@Z
template TArray<TBoneNameSerializer::TBoneGroup const*>& TArray<TBoneNameSerializer::TBoneGroup const*>::operator=(TArray<TBoneNameSerializer::TBoneGroup const*> const&);

// FUNCTION: SHH 0x10c002e0 ??0?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAE@XZ
template TArray<TBoneNameSerializer::TBoneGroup>::TArray();
// FUNCTION: SHH 0x10c00360 ??1?$TArray@UTBoneGroup@TBoneNameSerializer@@@@UAE@XZ
template TArray<TBoneNameSerializer::TBoneGroup>::~TArray();
// FUNCTION: SHH 0x10c00460 ?OnHeapSwitch@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@UAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup>::OnHeapSwitch();
// FUNCTION: SHH 0x10c004a0 ?OnHeapReset@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@UAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup>::OnHeapReset();
// FUNCTION: SHH 0x10c01770 ?At@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEAAUTBoneRef@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneRef& TArray<TBoneNameSerializer::TBoneRef>::At(int);
// FUNCTION: SHH 0x10c01860 ?At@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QBEABUTBoneRef@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneRef const& TArray<TBoneNameSerializer::TBoneRef>::At(int)const ;
// FUNCTION: SHH 0x10c01b90 ?At@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEAAUTBoneGroup@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneGroup& TArray<TBoneNameSerializer::TBoneGroup>::At(int);
// FUNCTION: SHH 0x10c01c80 ?At@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QBEABUTBoneGroup@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneGroup const& TArray<TBoneNameSerializer::TBoneGroup>::At(int)const ;
// FUNCTION: SHH 0x10c01d70 ??$Destroy@PAUTBoneGroup@TBoneNameSerializer@@@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@0@Z
template void opt::Destroy<TBoneNameSerializer::TBoneGroup*>(TBoneNameSerializer::TBoneGroup*, TBoneNameSerializer::TBoneGroup*);
// FUNCTION: SHH 0x10c01dd0 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TBoneNameSerializer::TBoneRef>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneRef>&, int);
// FUNCTION: SHH 0x10c01f60 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TBoneNameSerializer::TBoneRef>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneRef>&, int);
// FUNCTION: SHH 0x10c02080 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TBoneNameSerializer::TBoneRef>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneRef>&, int);
// FUNCTION: SHH 0x10c02250 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TBoneNameSerializer::TBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneGroup>&, int);
// FUNCTION: SHH 0x10c024c0 ??0?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAE@XZ
template TArray<TBoneNameSerializer::TBoneRef>::TArray();
// FUNCTION: SHH 0x10c02540 ??1?$TArray@UTBoneRef@TBoneNameSerializer@@@@UAE@XZ
template TArray<TBoneNameSerializer::TBoneRef>::~TArray();
// FUNCTION: SHH 0x10c02640 ?OnHeapSwitch@?$TArray@UTBoneRef@TBoneNameSerializer@@@@UAEXXZ
template void TArray<TBoneNameSerializer::TBoneRef>::OnHeapSwitch();
// FUNCTION: SHH 0x10c02680 ?OnHeapReset@?$TArray@UTBoneRef@TBoneNameSerializer@@@@UAEXXZ
template void TArray<TBoneNameSerializer::TBoneRef>::OnHeapReset();
// FUNCTION: SHH 0x10c02a40 ??$Destroy@PAUTBoneRef@TBoneNameSerializer@@@opt@@YAXPAUTBoneRef@TBoneNameSerializer@@0@Z
template void opt::Destroy<TBoneNameSerializer::TBoneRef*>(TBoneNameSerializer::TBoneRef*, TBoneNameSerializer::TBoneRef*);
// FUNCTION: SHH 0x10c02aa0 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TBoneNameSerializer::TBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneGroup>&, int);
// FUNCTION: SHH 0x10c02c00 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TBoneNameSerializer::TBoneGroup>(TXMLPropertyFormatter&, char const*, TArray<TBoneNameSerializer::TBoneGroup>&, int);
// FUNCTION: SHH 0x10c03930 ?SetLength@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXHABUTBoneRef@TBoneNameSerializer@@@Z
template void TArray<TBoneNameSerializer::TBoneRef>::SetLength(int, TBoneNameSerializer::TBoneRef const&);
// FUNCTION: SHH 0x10c03c40 ??4?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEAAU0@ABU0@@Z
template TArray<TBoneNameSerializer::TBoneGroup>& TArray<TBoneNameSerializer::TBoneGroup>::operator=(TArray<TBoneNameSerializer::TBoneGroup> const&);
// FUNCTION: SHH 0x10c03d50 ?SetLength@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXHABUTBoneGroup@TBoneNameSerializer@@@Z
template void TArray<TBoneNameSerializer::TBoneGroup>::SetLength(int, TBoneNameSerializer::TBoneGroup const&);
// FUNCTION: SHH 0x10c043e0 ??0?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAE@ABU0@@Z
template TArray<TBoneNameSerializer::TBoneRef>::TArray(TArray<TBoneNameSerializer::TBoneRef> const&);
// FUNCTION: SHH 0x10c044b0 ?Add@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEHABUTBoneRef@TBoneNameSerializer@@@Z
template int TArray<TBoneNameSerializer::TBoneRef>::Add(TBoneNameSerializer::TBoneRef const&);
// FUNCTION: SHH 0x10c04660 ?Erase@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXPAUTBoneRef@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneRef>::Erase(TBoneNameSerializer::TBoneRef*, TBoneNameSerializer::TBoneRef*);
// FUNCTION: SHH 0x10c04750 ?SetAllocLength@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXH@Z
template void TArray<TBoneNameSerializer::TBoneRef>::SetAllocLength(int);
// FUNCTION: SHH 0x10c04920 ?Expand@?$TArray@UTBoneRef@TBoneNameSerializer@@@@AAEXH@Z
template void TArray<TBoneNameSerializer::TBoneRef>::Expand(int);
// FUNCTION: SHH 0x10c04b70 ?Reset@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup>::Reset();
// FUNCTION: SHH 0x10c04c30 ?Add@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXABU1@@Z
template void TArray<TBoneNameSerializer::TBoneGroup>::Add(TArray<TBoneNameSerializer::TBoneGroup> const&);
// FUNCTION: SHH 0x10c04cc0 ?Add@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEHABUTBoneGroup@TBoneNameSerializer@@@Z
template int TArray<TBoneNameSerializer::TBoneGroup>::Add(TBoneNameSerializer::TBoneGroup const&);
// FUNCTION: SHH 0x10c04f10 ?Erase@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXPAUTBoneGroup@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneGroup>::Erase(TBoneNameSerializer::TBoneGroup*, TBoneNameSerializer::TBoneGroup*);
// FUNCTION: SHH 0x10c05000 ?SetAllocLength@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXH@Z
template void TArray<TBoneNameSerializer::TBoneGroup>::SetAllocLength(int);
// FUNCTION: SHH 0x10c05170 ?Expand@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@AAEXH@Z
template void TArray<TBoneNameSerializer::TBoneGroup>::Expand(int);
// FUNCTION: SHH 0x10c05490 ??4?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEAAU0@ABU0@@Z
template TArray<TBoneNameSerializer::TBoneRef>& TArray<TBoneNameSerializer::TBoneRef>::operator=(TArray<TBoneNameSerializer::TBoneRef> const&);
// FUNCTION: SHH 0x10c05570 ?Add@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXABU1@@Z
template void TArray<TBoneNameSerializer::TBoneRef>::Add(TArray<TBoneNameSerializer::TBoneRef> const&);
// FUNCTION: SHH 0x10c05600 ?Allocate@?$TArray@UTBoneRef@TBoneNameSerializer@@@@CAPAUTBoneRef@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneRef* TArray<TBoneNameSerializer::TBoneRef>::Allocate(int);
// FUNCTION: SHH 0x10c05650 ?MoveToNewBuffer@?$TArray@UTBoneRef@TBoneNameSerializer@@@@AAEXXZ
template void TArray<TBoneNameSerializer::TBoneRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c05950 ?Allocate@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@CAPAUTBoneGroup@TBoneNameSerializer@@H@Z
template TBoneNameSerializer::TBoneGroup* TArray<TBoneNameSerializer::TBoneGroup>::Allocate(int);
// FUNCTION: SHH 0x10c059a0 ?MoveToNewBuffer@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@AAEXXZ
template void TArray<TBoneNameSerializer::TBoneGroup>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c05a20 ??$Add@PBUTBoneGroup@TBoneNameSerializer@@@?$TArray@UTBoneGroup@TBoneNameSerializer@@@@QAEXPBUTBoneGroup@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneGroup>::Add<TBoneNameSerializer::TBoneGroup const*>(TBoneNameSerializer::TBoneGroup const*, TBoneNameSerializer::TBoneGroup const*);
// FUNCTION: SHH 0x10c05e60 ?Reset@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXXZ
template void TArray<TBoneNameSerializer::TBoneRef>::Reset();
// FUNCTION: SHH 0x10c05f20 ??$Add@PBUTBoneRef@TBoneNameSerializer@@@?$TArray@UTBoneRef@TBoneNameSerializer@@@@QAEXPBUTBoneRef@TBoneNameSerializer@@0@Z
template void TArray<TBoneNameSerializer::TBoneRef>::Add<TBoneNameSerializer::TBoneRef const*>(TBoneNameSerializer::TBoneRef const*, TBoneNameSerializer::TBoneRef const*);
// FUNCTION: SHH 0x10c06110 ??0?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@QAE@XZ
template TArray<TGMBoneGroupFactory::TBoneGroupsEntry>::TArray();
// FUNCTION: SHH 0x10c06190 ?OnHeapSwitch@?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@UAEXXZ
template void TArray<TGMBoneGroupFactory::TBoneGroupsEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10c061d0 ?OnHeapReset@?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@UAEXXZ
template void TArray<TGMBoneGroupFactory::TBoneGroupsEntry>::OnHeapReset();
// FUNCTION: SHH 0x10c062f0 ??1?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@UAE@XZ
template TArray<TGMBoneGroupFactory::TBoneGroupsEntry>::~TArray();
// FUNCTION: SHH 0x10c01730 ??_G?$TArray@UTBoneGroup@TBoneNameSerializer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c028d0 ??_E?$TArray@UTBoneRef@TBoneNameSerializer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c062b0 ??_G?$TArray@UTBoneGroupsEntry@TGMBoneGroupFactory@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c02420 ??0TBoneGroup@TBoneNameSerializer@@QAE@XZ
// FUNCTION: SHH 0x10c03880 ??1TBoneRef@TBoneNameSerializer@@QAE@XZ
// FUNCTION: SHH 0x10c038a0 ??1TBoneGroup@TBoneNameSerializer@@QAE@XZ
// FUNCTION: SHH 0x10c04310 ??0TBoneGroup@TBoneNameSerializer@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10c05410 ??4TBoneGroup@TBoneNameSerializer@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10c05730 ??$Move@PAUTBoneRef@TBoneNameSerializer@@PAU12@@opt@@YAXPAUTBoneRef@TBoneNameSerializer@@00@Z
// FUNCTION: SHH 0x10c05a60 ??$UninitializedCopy@PAUTBoneGroup@TBoneNameSerializer@@PAU12@@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@00@Z
// FUNCTION: SHH 0x10c06050 ??$MoveOpt@PAUTBoneGroup@TBoneNameSerializer@@PAU12@@detail@opt@@YAXPAUTBoneGroup@TBoneNameSerializer@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x10c05b20 ??$Serialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TBoneNameSerializer::TBoneGroupList>(TXMLPropertyFormatter&, char const*, TBoneNameSerializer::TBoneGroupList&, TArchive&);
// FUNCTION: SHH 0x10c00570 ??$XML_ElementList@UTBoneRef@TBoneNameSerializer@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTBoneRef@TBoneNameSerializer@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TBoneNameSerializer::TBoneRef>(char const*, TArray<TBoneNameSerializer::TBoneRef>&, int);
// FUNCTION: SHH 0x10c00770 ??$XML_ElementList@UTBoneGroup@TBoneNameSerializer@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTBoneGroup@TBoneNameSerializer@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TBoneNameSerializer::TBoneGroup>(char const*, TArray<TBoneNameSerializer::TBoneGroup>&, int);
// FUNCTION: SHH 0x10c02dd0 ??$Res_DeserializeBinary@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeBinary<TBoneNameSerializer::TBoneGroupList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10c03350 ??$Res_DeserializeText@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TBoneNameSerializer::TBoneGroupList>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10c03e90 ??$XML_DeserializeBinary@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyArchiveHandler@@QAE_NAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TBoneNameSerializer::TBoneGroupList>(TBoneNameSerializer::TBoneGroupList&, TArchive&);
// FUNCTION: SHH 0x10c040e0 ??$XML_DeserializeText@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TBoneNameSerializer::TBoneGroupList>(char const*, TBoneNameSerializer::TBoneGroupList&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x10c04210 ??$XML_SerializeBinary@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyArchiveHandler@@QAE_NAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TBoneNameSerializer::TBoneGroupList>(TBoneNameSerializer::TBoneGroupList&, TArchive&);
// FUNCTION: SHH 0x10c05210 ??$Serialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyFormatter@@AAEXPBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TBoneNameSerializer::TBoneGroupList>(char const*, TBoneNameSerializer::TBoneGroupList&, TArchive&);
// FUNCTION: SHH 0x10c05320 ??$XML_DeserializeText@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTBoneGroupList@TBoneNameSerializer@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TBoneNameSerializer::TBoneGroupList>(char const*, TBoneNameSerializer::TBoneGroupList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10c05c80 ??$Deserialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLPropertyFormatter@@AAEXPBDAAUTBoneGroupList@TBoneNameSerializer@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TBoneNameSerializer::TBoneGroupList>(char const*, TBoneNameSerializer::TBoneGroupList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10c00970 ??$XML_Deserialize@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SA_NPBDAAUTBoneGroupList@TBoneNameSerializer@@ABUTFileName@@_N@Z
template bool TXMLDataLoader::XML_Deserialize<TBoneNameSerializer::TBoneGroupList>(const char*, TBoneNameSerializer::TBoneGroupList&, const TFileName&, bool);
// FUNCTION: SHH 0x10c02f70 ??$XML_DeserializeDelegate@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SA_NPBDAAUTBoneGroupList@TBoneNameSerializer@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
template bool TXMLDataLoader::XML_DeserializeDelegate<TBoneNameSerializer::TBoneGroupList>(const char*, TBoneNameSerializer::TBoneGroupList&, const TFileName&, unsigned int, void* (*)(TArchive&, int, const TFileName&, void*));
// FUNCTION: SHH 0x10c03510 ??$XML_SerializeBinaryOnlyIfNeeded@UTBoneGroupList@TBoneNameSerializer@@@TXMLDataLoader@@SAXAAUTBoneGroupList@TBoneNameSerializer@@ABUTFileName@@I@Z
template void TXMLDataLoader::XML_SerializeBinaryOnlyIfNeeded<TBoneNameSerializer::TBoneGroupList>(TBoneNameSerializer::TBoneGroupList&, const TFileName&, unsigned int);
