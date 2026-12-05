#include "SurfaceMaterial.h"
#include "../../Standard/StdAssert.h"
#include "../../Standard/StdDynArray.hpp"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/TXMLPropertyFormatter.hpp"
#include "../../Standard/StdSimple.h"
#include "../../Standard/XMLDataLoader.h"
#include "../../StdGlobal/EGInterface.h"
#include "../../StdGlobal/StdGlobalParams.h"
#include "../../StdGlobal/StdGlobalResource.h"
#include <limits.h>
// GLOBAL: SHH 0x11aa5200
TSurfaceEdgePropertyManager* TSurfaceEdgePropertyManager::m_instance;

// The XML factory macro's original name is unknown.
#define XML_CREATE_PROPERTY(Base, Property, Type) \
	if (StrICmp(name, Property::XML_GetName()) == 0) \
	{ \
		Base* p = new Property(Type); \
		p->XML_Serialize(f); \
		return p; \
	}
TBaseProperty* TBasePropertyController::operator()(TXMLPropertyFormatter& f, const char* name) const // STUB: SHH 0x108b7320 // The special-face allocation branch expands a different constructor chain.
{

	XML_CREATE_PROPERTY(TBaseProperty, TBaseEdgeProperty, PROPERTY_EDGE_BASE)
	XML_CREATE_PROPERTY(TBaseProperty, TNavMeshEdgeFlag1, PROPERTY_EDGE_NAVMESH_FLAGS1)
	XML_CREATE_PROPERTY(TBaseProperty, TNavMeshEdgeCost1, PROPERTY_EDGE_NAVMESH_COST1)
	XML_CREATE_PROPERTY(TBaseProperty, TNavMeshEdgeAssoc1, PROPERTY_EDGE_NAVMESH_ASSOC1)
	XML_CREATE_PROPERTY(TBaseProperty, TBaseFaceProperty, PROPERTY_FACE_BASE)
	XML_CREATE_PROPERTY(TBaseProperty, THavokFaceProperty, PROPERTY_FACE_HAVOK)
	XML_CREATE_PROPERTY(TBaseProperty, TSpecialFaceProperty, PROPERTY_FACE_SPECIAL)
	XML_CREATE_PROPERTY(TBaseProperty, TGameFaceProperty, PROPERTY_FACE_GAME)
	XML_CREATE_PROPERTY(TBaseProperty, TNavMeshFaceFlag, PROPERTY_FACE_NAVMESH)

	return 0;
}
void TBaseProperty::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108b7910 // Retail reserves a larger frame and initializes one additional XML helper local.
{
	f.XML_Attr("name", m_name);
}



void TNavMeshEdgeFlag1::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108b7940
{
	TBaseProperty::XML_Serialize(f);
}
void TNavMeshEdgeCost1::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108b7960 // Retail initializes an additional XML helper local before writing the cost attribute.
{
	TBaseProperty::XML_Serialize(f);
	f.XML_Attr("cost", m_fVal);
}
void TNavMeshEdgeAssoc1::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108b79a0 // Retail initializes an additional XML helper local before writing the link attribute.
{
	TBaseProperty::XML_Serialize(f);
	f.XML_Attr("link", m_String);
}



void THavokFaceProperty::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108b79e0 // The attribute call sequence agrees, but the shared formatter expansion leaves a larger frame.
{
	TBaseProperty::XML_Serialize(f);
	f.XML_Attr("bulletImpactSound", m_bulletImpactSound);
	f.XML_Attr("bulletImpactVFX", m_idsBulletImpactVFX);
	f.XML_Attr("shotgunImpactSound", m_shotgunImpactSound);
	f.XML_Attr("shotgunImpactVFX", m_idsShotgunImpactVFX);
	f.XML_Attr("rifleImpactSound", m_rifleImpactSound);
	f.XML_Attr("rifleImpactVFX", m_idsRifleImpactVFX);
	f.XML_Attr("laserImpactSound", m_laserImpactSound);
	f.XML_Attr("laserImpactVFX", m_idsLaserImpactVFX);
}


void TNavMeshFaceFlag::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108b7aa0
{
	TBaseProperty::XML_Serialize(f);
}

void TNavMeshFacePropertyGroupDisallowChars::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x108b7ac0
{
	TNavMeshFacePropertyGroup::XML_Serialize(f);
}


void TBasePropertyGroup::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x108b7ae0 // The property group stream needs the retail controller and formatter temporary layout.
{
	f.XML_Attr("name", m_name);
	f.XML_ElementInstanceList(TBasePropertyController(), m_properties, INT_MAX);
}


void TNavMeshFacePropertyGroup::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x108b7b40 // The face group stream needs the retail controller and formatter temporary layout.
{
	f.XML_Attr("name", m_name);
	f.XML_ElementInstanceList(TBasePropertyController(), m_properties, INT_MAX);
}


void TNavMeshEdgePropertyGroup::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x108b7ba0 // The edge group stream needs the retail controller and formatter temporary layout.
{
	f.XML_Attr("name", m_name);
	f.XML_ElementInstanceList(TBasePropertyController(), m_properties, INT_MAX);
}












TBasePropertyGroup* TPropertyGroupController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x108bb1a0
{

	XML_CREATE_PROPERTY(TBasePropertyGroup, TBasePropertyGroup, GROUP_BASE)
	XML_CREATE_PROPERTY(TBasePropertyGroup, TNavMeshFacePropertyGroup, FACE_GROUP_NAVMESH)
	XML_CREATE_PROPERTY(TBasePropertyGroup, TNavMeshEdgePropertyGroup, EDGE_PROP_GROUP_NAVMESH)
	XML_CREATE_PROPERTY(TBasePropertyGroup, TNavMeshFacePropertyGroupDisallowChars, FACE_GROUP_NAVMESH_DISALLOWCHARS)

	return 0;
}









void TSurfaceEdgePropertyManager::TPropertyGroupList::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x108b7c00 // Retail reserves a larger frame and initializes a local before constructing the group controller.
{
	f.XML_ElementInstanceList(TPropertyGroupController(), m_dGroups, INT_MAX);
}











TSurfaceEdgePropertyManager::TSurfaceEdgePropertyManager() // FUNCTION: SHH 0x108b7c40
{
}


TSurfaceEdgePropertyManager::~TSurfaceEdgePropertyManager() // FUNCTION: SHH 0x108b7cd0
{
}


void TSurfaceEdgePropertyManager::CreateInstance() // FUNCTION: SHH 0x108b7d50
{
	ASSERT(!m_instance);
	m_instance = new TSurfaceEdgePropertyManager;
}


void TSurfaceEdgePropertyManager::DeleteInstance() // FUNCTION: SHH 0x108b7e00
{
	ASSERT(m_instance);
	delete m_instance;
	m_instance = 0;
}


TSurfaceEdgePropertyManager* TSurfaceEdgePropertyManager::GetInstance() // FUNCTION: SHH 0x108b7e90
{
	ASSERT(m_instance);
	return m_instance;
}

void PreCacheXML(const char* szFilename) // STUB: SHH 0x108b7ed0 // The shared TStaticParams layout places enableBinaryXML at a different offset than retail.
{
	if (IStandard->base.pIF->pStaticParams &&
		IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->Res()->QueryResourceExists(TFileName(szFilename, LOWERCASE), RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->Res()->PreCache(TFileName(szFilename, LOWERCASE), RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->Res()->QueryResourceExists(TFileName(szFilename, LOWERCASE), RESOURCETYPE_XML))
	{
		IStandard->base.pIF->Res()->PreCache(TFileName(szFilename, LOWERCASE), RESOURCETYPE_XML, 0);
	}
}
void TSurfaceEdgePropertyManager::PreCache() // FUNCTION: SHH 0x108b8070
{
	PreCacheXML("gameinfo\\SurfaceProps");
	PreCacheXML("gameinfo\\NavProps");
}

void SerializeXML(const char* szFilename, const char* szNodeName, TSurfaceEdgePropertyManager::TPropertyGroupList& groupList) // STUB: SHH 0x108b8090 // The shared TStaticParams layout and XML data loader template are incomplete.
{
	TFileName file(szFilename, LOWERCASE);
	file.SetExt("xmb");
	TFileName filePath;
	if ((IStandard->base.pIF->pStaticParams &&
		IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->Res()->QueryPath(file.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_XML, filePath)) ||
		IStandard->base.pIF->Res()->QueryPath(file.GetFile(REMOVE_EXT), RESOURCETYPE_XML, filePath))
	{
		TXMLDataLoader::XML_Deserialize(szNodeName, groupList, filePath, true);
	}
}
bool TSurfaceEdgePropertyManager::Init() // STUB: SHH 0x108b81b0 // Verify the fallback loops and array calls against retail.
{
	CRASH_TRACE();

	m_DefaultMaterial.m_name = TIDStringLiteral("Default");

	SerializeXML("gameinfo\\SurfaceProps", "SurfacePropList", m_SurfaceMaterials);
	SerializeXML("gameinfo\\NavProps", "NavPropList", m_NavMeshProps);

	m_SurfaceMaterials.m_dGroups.Add(m_NavMeshProps.m_dGroups);



	TBaseProperty* pDefault = FindMaterial(TIDStringLiteral("Default"));
	if (pDefault && pDefault->GetType() == PROPERTY_FACE_HAVOK)
	{
		THavokFaceProperty* pDefaultHavok = static_cast<THavokFaceProperty*>(pDefault);


		if (pDefaultHavok->m_bulletImpactSound.IsEmpty())
			pDefaultHavok->m_bulletImpactSound = pDefaultHavok->m_shotgunImpactSound;
		if (pDefaultHavok->m_idsBulletImpactVFX.IsEmpty())
			pDefaultHavok->m_idsBulletImpactVFX = pDefaultHavok->m_idsShotgunImpactVFX;
		if (pDefaultHavok->m_shotgunImpactSound.IsEmpty())
			pDefaultHavok->m_shotgunImpactSound = pDefaultHavok->m_bulletImpactSound;
		if (pDefaultHavok->m_idsShotgunImpactVFX.IsEmpty())
			pDefaultHavok->m_idsShotgunImpactVFX = pDefaultHavok->m_idsBulletImpactVFX;
		if (pDefaultHavok->m_rifleImpactSound.IsEmpty())
			pDefaultHavok->m_rifleImpactSound = pDefaultHavok->m_bulletImpactSound;
		if (pDefaultHavok->m_idsRifleImpactVFX.IsEmpty())
			pDefaultHavok->m_idsRifleImpactVFX = pDefaultHavok->m_idsBulletImpactVFX;
		if (pDefaultHavok->m_laserImpactSound.IsEmpty())
			pDefaultHavok->m_laserImpactSound = pDefaultHavok->m_bulletImpactSound;
		if (pDefaultHavok->m_idsLaserImpactVFX.IsEmpty())
			pDefaultHavok->m_idsLaserImpactVFX = pDefaultHavok->m_idsBulletImpactVFX;

		for (int iGroup = 0, GroupCount = m_SurfaceMaterials.m_dGroups.Length(); iGroup < GroupCount; ++iGroup)
		{
			const TBasePropertyGroup* pGroup = m_SurfaceMaterials.m_dGroups[iGroup];

			for (int iEntry = 0, EntryCount = pGroup->m_properties.Length(); iEntry < EntryCount; ++iEntry)
			{
				TBaseProperty* pMaterial = pGroup->m_properties[iEntry];
				if (pMaterial->GetType() != PROPERTY_FACE_HAVOK)
					continue;

				THavokFaceProperty* pHavok = static_cast<THavokFaceProperty*>(pMaterial);

				if (pHavok->m_bulletImpactSound.IsEmpty())
					pHavok->m_bulletImpactSound = pDefaultHavok->m_bulletImpactSound;
				if (pHavok->m_idsBulletImpactVFX.IsEmpty())
					pHavok->m_idsBulletImpactVFX = pDefaultHavok->m_idsBulletImpactVFX;
				if (pHavok->m_shotgunImpactSound.IsEmpty())
					pHavok->m_shotgunImpactSound = pDefaultHavok->m_shotgunImpactSound;
				if (pHavok->m_idsShotgunImpactVFX.IsEmpty())
					pHavok->m_idsShotgunImpactVFX = pDefaultHavok->m_idsShotgunImpactVFX;
				if (pHavok->m_rifleImpactSound.IsEmpty())
					pHavok->m_rifleImpactSound = pDefaultHavok->m_rifleImpactSound;
				if (pHavok->m_idsRifleImpactVFX.IsEmpty())
					pHavok->m_idsRifleImpactVFX = pDefaultHavok->m_idsRifleImpactVFX;
				if (pHavok->m_laserImpactSound.IsEmpty())
					pHavok->m_laserImpactSound = pDefaultHavok->m_laserImpactSound;
				if (pHavok->m_idsLaserImpactVFX.IsEmpty())
					pHavok->m_idsLaserImpactVFX = pDefaultHavok->m_idsLaserImpactVFX;
			}
		}
	}

	for (int iGroup = 0, GroupCount = m_SurfaceMaterials.m_dGroups.Length(); iGroup < GroupCount; ++iGroup)
	{
		const TBasePropertyGroup* pGroup = m_SurfaceMaterials.m_dGroups[iGroup];

		for (int iEntry = 0, EntryCount = pGroup->m_properties.Length(); iEntry < EntryCount; ++iEntry)
		{
			const TBaseProperty* pMaterial = pGroup->m_properties[iEntry];
			if (pMaterial->GetType() == PROPERTY_FACE_BASE ||
				pMaterial->GetType() == PROPERTY_FACE_HAVOK ||
				pMaterial->GetType() == PROPERTY_FACE_GAME ||
				pMaterial->GetType() == PROPERTY_FACE_SPECIAL)
			{
				unk54.Add(pMaterial->m_name.ToCharPtr());
			}
		}
	}







	return true;
}


TBaseProperty* TSurfaceEdgePropertyManager::FindMaterial(const TIDString& propertyName) const // FUNCTION: SHH 0x108b8a90
{
	CRASH_TRACE();
	for (int iGroup = 0, GroupCount = m_SurfaceMaterials.m_dGroups.Length(); iGroup < GroupCount; ++iGroup)
	{
		TBasePropertyGroup* pGroup = m_SurfaceMaterials.m_dGroups[iGroup];
		for (int iEntry = 0, EntryCount = pGroup->m_properties.Length(); iEntry < EntryCount; ++iEntry)
		{
			TBaseProperty* pMaterial = pGroup->m_properties[iEntry];
			if (propertyName == pMaterial->m_name)
				return pMaterial;
		}
	}
	return 0;
}




const TBaseProperty* TSurfaceEdgePropertyManager::GetBaseProperty(unsigned int MaterialId) const // FUNCTION: SHH 0x108b8c30
{
	if (MaterialId == 0)
		return &m_DefaultMaterial;

	return reinterpret_cast<const TBaseProperty*>(MaterialId);
}

TSurfaceEdgePropertyManager* TSurfaceEdgePropertyManager::GetToolInstance() // FUNCTION: SHH 0x108b8c50
{
	if (!m_instance)
	{
		CreateInstance();
		GetInstance()->Init();
	}
	return GetInstance();
}

inline THavokFaceProperty::THavokFaceProperty(unsigned int type) : TBaseFaceProperty(type) // FUNCTION: SHH 0x108b9570
{
}

#undef XML_CREATE_PROPERTY

// FUNCTION: SHH 0x108b94f0 ??1TBaseEdgeProperty@@QAE@XZ
// FUNCTION: SHH 0x108b96b0 ??1TBaseFaceProperty@@QAE@XZ
// FUNCTION: SHH 0x108b9730 ??1TBaseProperty@@QAE@XZ
// FUNCTION: SHH 0x108b9750 ??1TPropertyGroupList@TSurfaceEdgePropertyManager@@QAE@XZ


// FUNCTION: SHH 0x108b9770 ??0?$TArray@PAUTBasePropertyGroup@@@@QAE@XZ
// FUNCTION: SHH 0x108b97f0 ??1?$TArray@PAUTBasePropertyGroup@@@@UAE@XZ
// FUNCTION: SHH 0x108b98e0 ?OnHeapSwitch@?$TArray@PAUTBasePropertyGroup@@@@UAEXXZ
// FUNCTION: SHH 0x108b9920 ?OnHeapReset@?$TArray@PAUTBasePropertyGroup@@@@UAEXXZ
// FUNCTION: SHH 0x108b99e0 ?Add@?$TArray@PAUTBasePropertyGroup@@@@QAEXABU1@@Z
template void TArray<TBasePropertyGroup*>::Add(const TArray<TBasePropertyGroup*>&);
// STUB: SHH 0x108b9a70 ??$XML_ElementInstanceList@UTBaseProperty@@UTBasePropertyController@@@TXMLPropertyFormatter@@QAEXABUTBasePropertyController@@AAU?$TArray@PAUTBaseProperty@@@@H@Z // The formatter template dispatch uses different inlined locals and stack slots.
// STUB: SHH 0x108b9bd0 ??$XML_ElementInstanceList@UTBasePropertyGroup@@UTPropertyGroupController@@@TXMLPropertyFormatter@@QAEXABUTPropertyGroupController@@AAU?$TArray@PAUTBasePropertyGroup@@@@H@Z // The formatter template dispatch uses different inlined locals and stack slots.
// STUB: SHH 0x108b9d30 ??$XML_Deserialize@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLDataLoader@@SA_NPBDAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@ABUTFileName@@_N@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
// FUNCTION: SHH 0x108baaf0 ??_G?$TArray@PAUTBasePropertyGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108bab30 ??$Add@PBQAUTBasePropertyGroup@@@?$TArray@PAUTBasePropertyGroup@@@@QAEXPBQAUTBasePropertyGroup@@0@Z
template void TArray<TBasePropertyGroup*>::Add<TBasePropertyGroup* const*>(TBasePropertyGroup* const*, TBasePropertyGroup* const*);
// FUNCTION: SHH 0x108bab70 ??$XML_ElementInstanceList@UTBaseProperty@@UTBasePropertyController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTBasePropertyController@@AAU?$TArray@PAUTBaseProperty@@@@H@Z
// FUNCTION: SHH 0x108bac60 ??$XML_ElementInstanceList@UTBaseProperty@@UTBasePropertyController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTBasePropertyController@@AAU?$TArray@PAUTBaseProperty@@@@H@Z // The owning XML stream dispatch does not yet instantiate this template.
// STUB: SHH 0x108bad80 ??$XML_ElementInstanceList@UTBaseProperty@@UTBasePropertyController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTBasePropertyController@@AAU?$TArray@PAUTBaseProperty@@@@H@Z // The owning XML stream dispatch does not yet instantiate this template.
// STUB: SHH 0x108baf80 ??$XML_ElementInstanceList@UTBaseProperty@@UTBasePropertyController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTBasePropertyController@@AAU?$TArray@PAUTBaseProperty@@@@H@Z // The owning XML stream dispatch does not yet instantiate this template.
// STUB: SHH 0x108bb0b0 ??$XML_ElementInstanceList@UTBasePropertyGroup@@UTPropertyGroupController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyGroupController@@AAU?$TArray@PAUTBasePropertyGroup@@@@H@Z // The owning XML stream dispatch does not yet instantiate this template.
// FUNCTION: SHH 0x108bb5e0 ??0?$TArray@PAUTBaseProperty@@@@QAE@XZ
// FUNCTION: SHH 0x108bb660 ?OnHeapSwitch@?$TArray@PAUTBaseProperty@@@@UAEXXZ
// FUNCTION: SHH 0x108bb6a0 ?OnHeapReset@?$TArray@PAUTBaseProperty@@@@UAEXXZ
// FUNCTION: SHH 0x108bb760 ??_G?$TArray@PAUTBaseProperty@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108bb7a0 ??1?$TArray@PAUTBaseProperty@@@@UAE@XZ
// STUB: SHH 0x108bb890 ??$XML_ElementInstanceList@UTBasePropertyGroup@@UTPropertyGroupController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyGroupController@@AAU?$TArray@PAUTBasePropertyGroup@@@@H@Z // The owning XML stream dispatch does not yet instantiate this template.
// STUB: SHH 0x108bb9b0 ??$XML_ElementInstanceList@UTBasePropertyGroup@@UTPropertyGroupController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyGroupController@@AAU?$TArray@PAUTBasePropertyGroup@@@@H@Z // The owning XML stream dispatch does not yet instantiate this template.
// STUB: SHH 0x108bbbb0 ??$XML_ElementInstanceList@UTBasePropertyGroup@@UTPropertyGroupController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyGroupController@@AAU?$TArray@PAUTBasePropertyGroup@@@@H@Z // The owning XML stream dispatch does not yet instantiate this template.
// STUB: SHH 0x108bbce0 ??$Res_DeserializeBinary@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TSurfaceEdgePropertyManager::TPropertyGroupList>(TArchive&, int, TFileName const&, void*);
// STUB: SHH 0x108bbe80 ??$XML_DeserializeDelegate@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLDataLoader@@SA_NPBDAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
// FUNCTION: SHH 0x108bc200 ??$Res_DeserializeText@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
template void* TXMLDataLoader::Res_DeserializeText<TSurfaceEdgePropertyManager::TPropertyGroupList>(TArchive&, int, TFileName const&, void*);
// STUB: SHH 0x108bc3c0 ??$XML_SerializeBinaryOnlyIfNeeded@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLDataLoader@@SAXAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@ABUTFileName@@I@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
// FUNCTION: SHH 0x108bc730 ?Add@?$TArray@PAUTBaseProperty@@@@QAEHABQAUTBaseProperty@@@Z
template int TArray<TBaseProperty*>::Add(TBaseProperty* const&);
// FUNCTION: SHH 0x108bc890 ??4?$TArray@PAUTBasePropertyGroup@@@@QAEAAU0@ABU0@@Z
template TArray<TBasePropertyGroup*>& TArray<TBasePropertyGroup*>::operator=(const TArray<TBasePropertyGroup*>&);
// FUNCTION: SHH 0x108bc970 ?Add@?$TArray@PAUTBasePropertyGroup@@@@QAEHABQAUTBasePropertyGroup@@@Z
template int TArray<TBasePropertyGroup*>::Add(TBasePropertyGroup* const&);
// FUNCTION: SHH 0x108bcad0 ?SetAllocLength@?$TArray@PAUTBasePropertyGroup@@@@QAEXH@Z
template void TArray<TBasePropertyGroup*>::SetAllocLength(int);
// STUB: SHH 0x108bcc80 ??$XML_DeserializeBinary@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@AAUTArchive@@@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TSurfaceEdgePropertyManager::TPropertyGroupList>(TSurfaceEdgePropertyManager::TPropertyGroupList&, TArchive&);
// FUNCTION: SHH 0x108bced0 ??$XML_DeserializeText@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSurfaceEdgePropertyManager::TPropertyGroupList>(char const*, TSurfaceEdgePropertyManager::TPropertyGroupList&, TArchive&, int, TSaxParserInterface*);
// STUB: SHH 0x108bd000 ??$XML_SerializeBinary@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@AAUTArchive@@@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TSurfaceEdgePropertyManager::TPropertyGroupList>(TSurfaceEdgePropertyManager::TPropertyGroupList&, TArchive&);
// FUNCTION: SHH 0x108bd100 ?Expand@?$TArray@PAUTBaseProperty@@@@AAEXH@Z
template void TArray<TBaseProperty*>::Expand(int);
// FUNCTION: SHH 0x108bd1a0 ?MoveToNewBuffer@?$TArray@PAUTBaseProperty@@@@AAEXXZ
template void TArray<TBaseProperty*>::MoveToNewBuffer();
// FUNCTION: SHH 0x108bd250 ?Reset@?$TArray@PAUTBasePropertyGroup@@@@QAEXXZ
template void TArray<TBasePropertyGroup*>::Reset();
// FUNCTION: SHH 0x108bd300 ?Erase@?$TArray@PAUTBasePropertyGroup@@@@QAEXPAPAUTBasePropertyGroup@@0@Z
template void TArray<TBasePropertyGroup*>::Erase(TBasePropertyGroup**, TBasePropertyGroup**);
// FUNCTION: SHH 0x108bd3e0 ?Expand@?$TArray@PAUTBasePropertyGroup@@@@AAEXH@Z
template void TArray<TBasePropertyGroup*>::Expand(int);
// FUNCTION: SHH 0x108bd480 ?Allocate@?$TArray@PAUTBasePropertyGroup@@@@CAPAPAUTBasePropertyGroup@@H@Z
template TBasePropertyGroup** TArray<TBasePropertyGroup*>::Allocate(int);
// FUNCTION: SHH 0x108bd4d0 ?MoveToNewBuffer@?$TArray@PAUTBasePropertyGroup@@@@AAEXXZ
template void TArray<TBasePropertyGroup*>::MoveToNewBuffer();
// FUNCTION: SHH 0x108bd580 ??$Serialize@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@AAUTArchive@@@Z // The owning XML stream dispatch does not yet instantiate this template.
template void TXMLPropertyFormatter::Serialize<TSurfaceEdgePropertyManager::TPropertyGroupList>(char const*, TSurfaceEdgePropertyManager::TPropertyGroupList&, TArchive&);
// FUNCTION: SHH 0x108bd690 ??$XML_DeserializeText@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // The shared XML data loader templates still need their serialization and archive dispatch paths.
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TSurfaceEdgePropertyManager::TPropertyGroupList>(char const*, TSurfaceEdgePropertyManager::TPropertyGroupList&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x108bd780 ?SetAllocLength@?$TArray@PAUTBaseProperty@@@@QAEXH@Z
template void TArray<TBaseProperty*>::SetAllocLength(int);
// FUNCTION: SHH 0x108bd930 ?Allocate@?$TArray@PAUTBaseProperty@@@@CAPAPAUTBaseProperty@@H@Z
template TBaseProperty** TArray<TBaseProperty*>::Allocate(int);
// FUNCTION: SHH 0x108bd980 ??$Serialize@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@AAUTArchive@@@Z // The owning XML stream dispatch does not yet instantiate this template.
template void TXMLPropertyTextStreamWriter::Serialize<TSurfaceEdgePropertyManager::TPropertyGroupList>(TXMLPropertyFormatter&, char const*, TSurfaceEdgePropertyManager::TPropertyGroupList&, TArchive&);
// FUNCTION: SHH 0x108bdae0 ??$Deserialize@UTPropertyGroupList@TSurfaceEdgePropertyManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTPropertyGroupList@TSurfaceEdgePropertyManager@@PBUTXMLPropNodeLink@@@Z // The owning XML stream dispatch does not yet instantiate this template.
template void TXMLPropertyFormatter::Deserialize<TSurfaceEdgePropertyManager::TPropertyGroupList>(char const*, TSurfaceEdgePropertyManager::TPropertyGroupList&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x108bdcc0 ?Erase@?$TArray@PAUTBaseProperty@@@@QAEXPAPAUTBaseProperty@@0@Z
template void TArray<TBaseProperty*>::Erase(TBaseProperty**, TBaseProperty**);
// FUNCTION: SHH 0x108b8c80 static ValidateName
