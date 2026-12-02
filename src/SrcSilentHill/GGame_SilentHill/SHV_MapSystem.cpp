#include "InstanceManager.h"
#include "SHV_MapSystem.h"
#include "StdArchive.h"
#include "StdFileName.h"
#include "XMLDataLoader.h"
#include "TXMLPropertyFormatter.hpp"
#include "GO.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct IMapCorner;
struct IMapPositionOffset;

// FUNCTION: SHH 0x10d7a7f0 ??1?$IInstancePtr@UIMapCorner@@@@QAE@XZ
template IInstancePtr<IMapCorner>::~IInstancePtr();
// FUNCTION: SHH 0x10d7a800 ??1?$IInstancePtr@UIMapPositionOffset@@@@QAE@XZ
template IInstancePtr<IMapPositionOffset>::~IInstancePtr();

const char* g_MapStates[2] = { "Locked", "Unlocked" }; // GLOBAL: SHH 0x118f8bbc

const char* g_MapNotationTypes[10] = { "MapNotation_OpenDoor", "MapNotation_LockedDoor", "MapNotation_DeadDoor", "MapNotation_Barrier", "MapNotation_Impassible", "MapNotation_ActionRequired", "MapNotation_IncompleteObjective", "MapNotation_CompleteObjective", "MapNotation_SavePoint", "MapNotation_Custom" }; // GLOBAL: SHH 0x118f8b64

TSilentHillMapDatabase* ISilentHillMapManager::m_pDatabase; // GLOBAL: SHH 0x11dea8ec
















































TMapNotation::TMapNotation() : m_xRotation(90.0f), m_yRotation(0.0f), m_zRotation(0.0f), m_scale(1.0f) // FUNCTION: SHH 0x10d754e0
{
}





TMapNotationText::TMapNotationText(const TIDString& notationTextTag) : m_notationTextTag(notationTextTag) // STUB: SHH 0x10d75560
{
}


void TMapNotationText::Render(float alphaValue) // STUB: SHH 0x10d755d0 // not reconstructed: text draw path not yet read
{
}

















TMapNotationMesh::TMapNotationMesh(const TString& meshFileName) : m_pMesh(0), m_meshFileName(meshFileName) // STUB: SHH 0x10d757c0 // not reconstructed: mesh constructor body not yet read
{
}


TMapNotationMesh::~TMapNotationMesh() // STUB: SHH 0x10d75840 // not reconstructed: TGMMesh release path not yet read
{
}







void TMapNotationMesh::PreCache() // STUB: SHH 0x10d75910 // not reconstructed: TGMMesh load path not yet read
{
}









void TMapNotationMesh::Init() // STUB: SHH 0x10d75a40 // not reconstructed: TGMMesh init path not yet read
{
}























void TMapNotationMesh::Tick(float elapsed) // STUB: SHH 0x10d75d70 // not reconstructed: mesh tick path not yet read
{
}
















void TMapNotationMesh::Render(float alphaValue) // STUB: SHH 0x10d75f80 // not reconstructed: mesh render path not yet read
{
}












INSTANCE_IMPLEMENT(IMapCorner, IEntity) // FUNCTION: SHH 0x10d75fe0 // FUNCTION: SHH 0x10d75ff0 // FUNCTION: SHH 0x10d76000 // FUNCTION: SHH 0x10d76010 // FUNCTION: SHH 0x10d76020

IMapCorner::IMapCorner() // FUNCTION: SHH 0x10d76060
{
}





INSTANCE_IMPLEMENT(IMapPositionOffset, IEntity) // FUNCTION: SHH 0x10d76080 // FUNCTION: SHH 0x10d76090 // FUNCTION: SHH 0x10d760a0 // FUNCTION: SHH 0x10d760b0 // FUNCTION: SHH 0x10d760c0

IMapPositionOffset::IMapPositionOffset() // FUNCTION: SHH 0x10d76100
{
}


void IMapPositionOffset::Prop_Serialize() // STUB: SHH 0x10d76120 // not reconstructed: property block not yet read
{
}




void IMapPositionOffset::Trigger() // STUB: SHH 0x10d761b0 // not reconstructed: current-map offset handoff not yet read
{
}


void IMapPositionOffset::UnTrigger() // FUNCTION: SHH 0x10d76210
{
	ICurrentMap::GetCurrentMap()->ClearCurrentOffset();
}




INSTANCE_IMPLEMENT(IMapNotation, IEntity) // FUNCTION: SHH 0x10d76230 // FUNCTION: SHH 0x10d76240 // FUNCTION: SHH 0x10d76250 // FUNCTION: SHH 0x10d76260 // FUNCTION: SHH 0x10d76270





IMapNotation::IMapNotation() : m_pMapNotation(0), m_notationScale(1.0f), m_eNotationType(MapNotation_OpenDoor), m_bGhostAtStartup(false) // STUB: SHH 0x10d762b0
{
}


IMapNotation::~IMapNotation() // STUB: SHH 0x10d76360 // not reconstructed: notation teardown not yet read
{
}



void IMapNotation::Object_Remove() // STUB: SHH 0x10d76410 // not reconstructed: notation teardown not yet read
{
}





void IMapNotation::Serialize(TArchive& aArchive) // STUB: SHH 0x10d76470 // not reconstructed: archive body not yet read
{
}
















bool IMapNotation::SerializePersistentData(TArchive& aArchive) // STUB: SHH 0x10d765e0 // not reconstructed: placeholder return
{
	return false;
}





void IMapNotation::PreCache() // STUB: SHH 0x10d76620 // not reconstructed: notation load not yet read
{
}





bool IMapNotation::Init() // STUB: SHH 0x10d76690 // not reconstructed: placeholder return
{
	return false;
}












void IMapNotation::Prop_Serialize() // STUB: SHH 0x10d76740 // not reconstructed: notation property block not yet read
{
}






void IMapNotation::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10d76830 // not reconstructed: TInstRenderData draw info not yet read
{
}



void IMapNotation::GetNotationFileName(TString& fileName) // STUB: SHH 0x10d76920 // not reconstructed: file name table not yet read
{
}





void IMapNotation::Trigger() // STUB: SHH 0x10d76970 // not reconstructed: trigger body not yet read
{
}



void IMapNotation::UnTrigger() // STUB: SHH 0x10d769a0
{
	UnGhost();
}

void IMapNotation::UnGhost() // FUNCTION: SHH 0x10d769c0
{
	IObject::UnGhost();
	m_bGhostAtStartup = false;
}


INSTANCE_IMPLEMENT(ICurrentMap, IEntity) // FUNCTION: SHH 0x10d769e0 // FUNCTION: SHH 0x10d769f0 // FUNCTION: SHH 0x10d76a00 // FUNCTION: SHH 0x10d76a10 // FUNCTION: SHH 0x10d76a20






ICurrentMap::ICurrentMap() // STUB: SHH 0x10d76a60 // not reconstructed: constructor body not yet read
{
}


void ICurrentMap::Serialize(TArchive& aArchive) // STUB: SHH 0x10d76b30 // not reconstructed: archive body not yet read
{
}











void ICurrentMap::PreCache() // FUNCTION: SHH 0x10d76c00
{
	m_pMapNotationMesh->PreCache();
}











bool ICurrentMap::Init() // STUB: SHH 0x10d76c30 // not reconstructed: init body not yet read (placeholder return)
{
	return false;
}






















void ICurrentMap::Object_Remove() // STUB: SHH 0x10d76ec0 // not reconstructed: teardown body not yet read
{
}


















void ICurrentMap::SetCurrentOffset(IInstancePtr<IMapPositionOffset> pOffset) // FUNCTION: SHH 0x10d76f40
{
	m_pPositionOffset = pOffset;
}

void ICurrentMap::ClearCurrentOffset() // FUNCTION: SHH 0x10d76f70
{
	m_pPositionOffset = IInstancePtr<IMapPositionOffset>();
}


void ICurrentMap::Trigger() // FUNCTION: SHH 0x10d76fa0
{
	IObject::Trigger();
	m_spCurrentMap = this;
	StartStreaming();
}










void ICurrentMap::UnTrigger() // FUNCTION: SHH 0x10d76fd0
{
	IObject::UnTrigger();
	if (m_spCurrentMap == this)
		m_spCurrentMap = 0;
}





void ICurrentMap::StartStreaming() // STUB: SHH 0x10d77000 // not reconstructed: streaming body not yet read
{
}










float ICurrentMap::GetMapWidth() const // STUB: SHH 0x10d770e0 // not reconstructed: corner math not yet read (placeholder return)
{
	return 0.0f;
}



float ICurrentMap::GetMapHeight() const // STUB: SHH 0x10d771f0 // not reconstructed: corner math not yet read (placeholder return)
{
	return 0.0f;
}



void ICurrentMap::GetObjectRatio(IInstancePtr<IObject> pObject, TVector2& ratio) const // STUB: SHH 0x10d77300 // not reconstructed: ratio math not yet read
{
}















void ICurrentMap::GetObjectRotation(IInstancePtr<IObject> pObject, const TVector& position, float& rotation) const // STUB: SHH 0x10d77500 // not reconstructed: rotation math not yet read
{
}












void ICurrentMap::GetOffset(TVector& offset) const // STUB: SHH 0x10d776d0 // not reconstructed: offset body not yet read
{
}









void ICurrentMap::Prop_Serialize() // STUB: SHH 0x10d77760 // not reconstructed: property block not yet read
{
}









void ICurrentMap::GetLinkedNotations(TArray<IInstancePtr<IObject> >& dNotationList) const // FUNCTION: SHH 0x10d77870
{
	dNotationList = m_dLinkedNotations;
}

void ICurrentMap::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10d77890 // not reconstructed: TInstRenderData draw info not yet read
{
}

















const char* ICurrentMap::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10d77d10
{
	return "current_map";
}



INSTANCE_IMPLEMENT(ISilentHillMapEntryTrigger, IEntity) // FUNCTION: SHH 0x10d77d20 // FUNCTION: SHH 0x10d77d30 // FUNCTION: SHH 0x10d77d40 // FUNCTION: SHH 0x10d77d50 // FUNCTION: SHH 0x10d77d60


ISilentHillMapEntryTrigger::ISilentHillMapEntryTrigger() : m_eMapState(MapState_Locked) // FUNCTION: SHH 0x10d77da0
{
}


void ISilentHillMapEntryTrigger::Prop_Serialize() // STUB: SHH 0x10d77e10 // not reconstructed: state property block not yet read
{
}

















void ISilentHillMapEntryTrigger::Trigger() // STUB: SHH 0x10d77f50 // not reconstructed: trigger body not yet read
{
}








TSilentHillMap::TSilentHillMap() : m_normalMapDepth(50), m_zoomMapDepth(10), m_eMapState(MapState_Locked) // FUNCTION: SHH 0x10d77fa0
{
}


TSilentHillMap::~TSilentHillMap() // FUNCTION: SHH 0x10d78000
{
}


void TSilentHillMap::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d78020
{
	f.XML_Attr("Name", m_entryName);
	f.XML_Attr("NormalMapDepth", m_normalMapDepth);
	f.XML_Attr("ZoomMapDepth", m_zoomMapDepth);
}

void TSilentHillMap::PreCache() // FUNCTION: SHH 0x10d78070
{
}


void TSilentHillMap::Init() // FUNCTION: SHH 0x10d78080
{
}


bool TSilentHillMap::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78090
{
	aArchive << reinterpret_cast<int&>(m_eMapState);
	return aArchive.errorMessage == 0;
}

void TSilentHillMap::Destroy() // FUNCTION: SHH 0x10d780c0
{
}





TSilentHillMapDatabase::TSilentHillMapDatabase() // FUNCTION: SHH 0x10d780d0
{
}


TSilentHillMapDatabase::~TSilentHillMapDatabase() // STUB: SHH 0x10d78100 // not reconstructed: teardown body not yet read
{
}





void TSilentHillMapDatabase::SetMapState(TIDString entryName, EMapState eState) // FUNCTION: SHH 0x10d78190
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		if (m_dEntries[i].GetMapName() == entryName)
		{
			m_dEntries[i].SetMapState(eState);
		}
	}
}

EMapState TSilentHillMapDatabase::GetMapState(TIDString entryName) const // STUB: SHH 0x10d782d0 // not reconstructed: lookup body not yet read (placeholder return)
{
	return MapState_Locked;
}









void TSilentHillMapDatabase::GetMapList(TArray<TSilentHillMap>& dMapList) // FUNCTION: SHH 0x10d78420
{
	dMapList = m_dEntries;
}

void TSilentHillMapDatabase::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d78440
{
	f.XML_ElementList<TSilentHillMap>("Map", m_dEntries, 0x7fffffff);
}

void TSilentHillMapDatabase::PreCache() // FUNCTION: SHH 0x10d78480
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].PreCache();
	}
}





void TSilentHillMapDatabase::Init() // FUNCTION: SHH 0x10d784d0
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].Init();
	}
}





bool TSilentHillMapDatabase::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78520
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SerializePersistentData(aArchive);
	}

	return aArchive.errorMessage == 0;
}

void TSilentHillMapDatabase::SlayEd_GetMapNameList(TArray<TIDString>& dMapNameList) // FUNCTION: SHH 0x10d78580
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		dMapNameList.Add(m_dEntries[i].GetMapName());
	}
}

void TSilentHillMapDatabase::Reset() // FUNCTION: SHH 0x10d78620
{
	for (int i = 0; i < m_dEntries.Length(); i++)
	{
		m_dEntries[i].SetMapState(MapState_Locked);
	}
}



INSTANCE_IMPLEMENT(ISilentHillMapManager, IEntity) // FUNCTION: SHH 0x10d78670 // FUNCTION: SHH 0x10d78680 // FUNCTION: SHH 0x10d78690 // FUNCTION: SHH 0x10d786a0 // FUNCTION: SHH 0x10d786b0




ISilentHillMapManager::ISilentHillMapManager() // FUNCTION: SHH 0x10d786f0
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}

void ISilentHillMapManager::PreCache() // STUB: SHH 0x10d78730 // not reconstructed: TResourceManager and IStandard members behind TEInterface (same blocker as the objective and journal managers)
{
}













bool ISilentHillMapManager::Init() // FUNCTION: SHH 0x10d78800
{
	if (!Parent::Init())
		return false;

	if (!m_pDatabase)
		LoadXMLFile();

	m_pDatabase->Init();
	return true;
}





void ISilentHillMapManager::ResetDatabase() // FUNCTION: SHH 0x10d78840
{
	if (m_pDatabase) m_pDatabase->Reset();
}


bool ISilentHillMapManager::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10d78860
{
	if (!m_pDatabase)
		LoadXMLFile();

	return m_pDatabase->SerializePersistentData(aArchive);
}

void ISilentHillMapManager::SlayEd_GetMapNameList(TArray<TIDString>& dMapNameList) // FUNCTION: SHH 0x10d78890
{
	if (TGO::RunningEditor() && !m_pDatabase)
		LoadXMLFile();

	if (m_pDatabase)
		m_pDatabase->SlayEd_GetMapNameList(dMapNameList);
}

void ISilentHillMapManager::Object_Remove() // FUNCTION: SHH 0x10d788d0
{
	delete m_pDatabase;
	m_pDatabase = 0;
}

void ISilentHillMapManager::LoadXMLFile() // FUNCTION: SHH 0x10d78930
{
	if (m_pDatabase)
	{
		delete m_pDatabase;
		m_pDatabase = 0;
	}

	m_pDatabase = new TSilentHillMapDatabase;

	TFileName xmlfile(TString("gameinfo\\%s", "MapDatabase.xml"), LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize(TSilentHillMapDatabase::XML_GetName(), *m_pDatabase, xmlfile, true))
	{
		Warning(WARNING_Programming, TString("Map Database %s did not deserialize correctly", "MapDatabase.xml"));
		delete m_pDatabase;
	}
}



INSTANCE_IMPLEMENT(ISilentHillTriggerMapScreen, IEntity) // FUNCTION: SHH 0x10d78b60 // FUNCTION: SHH 0x10d78b70 // FUNCTION: SHH 0x10d78b80 // FUNCTION: SHH 0x10d78b90 // FUNCTION: SHH 0x10d78ba0


ISilentHillTriggerMapScreen::ISilentHillTriggerMapScreen() // FUNCTION: SHH 0x10d78be0
{
}


void ISilentHillTriggerMapScreen::Trigger() // STUB: SHH 0x10d78c00 // not reconstructed: needs _UI::ISilentHillUIManager and TUISilentHillScriptInterface (no UI header under src)
{
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10d79ba0 ??_GTMapNotation@@UAEPAXI@Z
// FUNCTION: SHH 0x10d79c00 ??_GTMapNotationText@@UAEPAXI@Z
// FUNCTION: SHH 0x10d79c80 ??_GTMapNotationMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10d79de0 ??_GIMapCorner@@UAEPAXI@Z
// FUNCTION: SHH 0x10d79f40 ??_GIMapPositionOffset@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a0a0 ??_GIMapNotation@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a200 ??_GICurrentMap@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a420 ??_GISilentHillMapEntryTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a650 ??_GISilentHillMapManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7a7b0 ??_GISilentHillTriggerMapScreen@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7bc00 ??_G?$TArray@UTSilentHillMap@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7d210 ??4TSilentHillMap@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10d7e5c0 ??_G?$TScriptDefTemplate@UIMapCorner@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7e960 ??_G?$TScriptDefTemplate@UIMapPositionOffset@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7ed00 ??_G?$TScriptDefTemplate@UIMapNotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7f0a0 ??_G?$TScriptDefTemplate@UICurrentMap@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7f440 ??_G?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7f7e0 ??_G?$TScriptDefTemplate@UISilentHillMapManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d7fb80 ??_G?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10d7a810 ??0?$TArray@UTSilentHillMap@@@@QAE@XZ
template TArray<TSilentHillMap>::TArray();
// FUNCTION: SHH 0x10d7a890 ??1?$TArray@UTSilentHillMap@@@@UAE@XZ
template TArray<TSilentHillMap>::~TArray();
// FUNCTION: SHH 0x10d7a990 ??4?$TArray@UTSilentHillMap@@@@QAEAAU0@ABU0@@Z
template TArray<TSilentHillMap>& TArray<TSilentHillMap>::operator=(TArray<TSilentHillMap> const&);
// FUNCTION: SHH 0x10d7aa70 ?OnHeapSwitch@?$TArray@UTSilentHillMap@@@@UAEXXZ
template void TArray<TSilentHillMap>::OnHeapSwitch();
// FUNCTION: SHH 0x10d7aab0 ?OnHeapReset@?$TArray@UTSilentHillMap@@@@UAEXXZ
template void TArray<TSilentHillMap>::OnHeapReset();
// FUNCTION: SHH 0x10d7bc40 ?Reset@?$TArray@UTSilentHillMap@@@@QAEXXZ
template void TArray<TSilentHillMap>::Reset();
// FUNCTION: SHH 0x10d7bd00 ?At@?$TArray@UTSilentHillMap@@@@QAEAAUTSilentHillMap@@H@Z
template TSilentHillMap& TArray<TSilentHillMap>::At(int);
// FUNCTION: SHH 0x10d7bdf0 ?At@?$TArray@UTSilentHillMap@@@@QBEABUTSilentHillMap@@H@Z
template TSilentHillMap const& TArray<TSilentHillMap>::At(int)const ;
// FUNCTION: SHH 0x10d7bee0 ?Add@?$TArray@UTSilentHillMap@@@@QAEXABU1@@Z
template void TArray<TSilentHillMap>::Add(TArray<TSilentHillMap> const&);
// FUNCTION: SHH 0x10d7bf70 ?Add@?$TArray@UTSilentHillMap@@@@QAEHABUTSilentHillMap@@@Z
template int TArray<TSilentHillMap>::Add(TSilentHillMap const&);
// FUNCTION: SHH 0x10d7c1f0 ?Erase@?$TArray@UTSilentHillMap@@@@QAEXPAUTSilentHillMap@@0@Z
template void TArray<TSilentHillMap>::Erase(TSilentHillMap*, TSilentHillMap*);
// FUNCTION: SHH 0x10d7c2d0 ??$Destroy@PAUTSilentHillMap@@@opt@@YAXPAUTSilentHillMap@@0@Z
template void opt::Destroy<TSilentHillMap*>(TSilentHillMap*, TSilentHillMap*);
// FUNCTION: SHH 0x10d7c330 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TSilentHillMap>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillMap>&, int);
// FUNCTION: SHH 0x10d7c4c0 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TSilentHillMap>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillMap>&, int);
// FUNCTION: SHH 0x10d7c5e0 ??$XML_ElementList@UTSilentHillMap@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillMap@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TSilentHillMap>(TXMLPropertyFormatter&, char const*, TArray<TSilentHillMap>&, int);
// FUNCTION: SHH 0x10d7d280 ?SetLength@?$TArray@UTSilentHillMap@@@@QAEXHABUTSilentHillMap@@@Z
template void TArray<TSilentHillMap>::SetLength(int, TSilentHillMap const&);
// FUNCTION: SHH 0x10d7d3f0 ?Expand@?$TArray@UTSilentHillMap@@@@AAEXH@Z
template void TArray<TSilentHillMap>::Expand(int);
// FUNCTION: SHH 0x10d7d490 ?MoveToNewBuffer@?$TArray@UTSilentHillMap@@@@AAEXXZ
template void TArray<TSilentHillMap>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d7d550 ??$Add@PBUTSilentHillMap@@@?$TArray@UTSilentHillMap@@@@QAEXPBUTSilentHillMap@@0@Z
template void TArray<TSilentHillMap>::Add<TSilentHillMap const*>(TSilentHillMap const*, TSilentHillMap const*);
// FUNCTION: SHH 0x10d7da10 ?SetAllocLength@?$TArray@UTSilentHillMap@@@@QAEXH@Z
template void TArray<TSilentHillMap>::SetAllocLength(int);
// FUNCTION: SHH 0x10d7dbb0 ?Allocate@?$TArray@UTSilentHillMap@@@@CAPAUTSilentHillMap@@H@Z
template TSilentHillMap* TArray<TSilentHillMap>::Allocate(int);
// STUB: SHH 0x10d7e270 ?CreateInstance@?$TScriptDefTemplate@UIMapCorner@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMapCorner>::CreateInstance();
// FUNCTION: SHH 0x10d7e3f0 ?GetTypeInfo@?$TScriptDefTemplate@UIMapCorner@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IMapCorner>::GetTypeInfo();
// STUB: SHH 0x10d7e420 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapCorner@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMapCorner>::CreateDefaultInstance();
// STUB: SHH 0x10d7e610 ?CreateInstance@?$TScriptDefTemplate@UIMapPositionOffset@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMapPositionOffset>::CreateInstance();
// FUNCTION: SHH 0x10d7e790 ?GetTypeInfo@?$TScriptDefTemplate@UIMapPositionOffset@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IMapPositionOffset>::GetTypeInfo();
// STUB: SHH 0x10d7e7c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapPositionOffset@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMapPositionOffset>::CreateDefaultInstance();
// STUB: SHH 0x10d7e9b0 ?CreateInstance@?$TScriptDefTemplate@UIMapNotation@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMapNotation>::CreateInstance();
// FUNCTION: SHH 0x10d7eb30 ?GetTypeInfo@?$TScriptDefTemplate@UIMapNotation@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IMapNotation>::GetTypeInfo();
// STUB: SHH 0x10d7eb60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMapNotation@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMapNotation>::CreateDefaultInstance();
// STUB: SHH 0x10d7ed50 ?CreateInstance@?$TScriptDefTemplate@UICurrentMap@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICurrentMap>::CreateInstance();
// FUNCTION: SHH 0x10d7eed0 ?GetTypeInfo@?$TScriptDefTemplate@UICurrentMap@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ICurrentMap>::GetTypeInfo();
// STUB: SHH 0x10d7ef00 ?CreateDefaultInstance@?$TScriptDefTemplate@UICurrentMap@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICurrentMap>::CreateDefaultInstance();
// STUB: SHH 0x10d7f0f0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillMapEntryTrigger>::CreateInstance();
// FUNCTION: SHH 0x10d7f270 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillMapEntryTrigger>::GetTypeInfo();
// STUB: SHH 0x10d7f2a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillMapEntryTrigger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillMapEntryTrigger>::CreateDefaultInstance();
// STUB: SHH 0x10d7f490 ?CreateInstance@?$TScriptDefTemplate@UISilentHillMapManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillMapManager>::CreateInstance();
// FUNCTION: SHH 0x10d7f610 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillMapManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillMapManager>::GetTypeInfo();
// STUB: SHH 0x10d7f640 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillMapManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillMapManager>::CreateDefaultInstance();
// STUB: SHH 0x10d7f830 ?CreateInstance@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillTriggerMapScreen>::CreateInstance();
// FUNCTION: SHH 0x10d7f9b0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillTriggerMapScreen>::GetTypeInfo();
// STUB: SHH 0x10d7f9e0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillTriggerMapScreen@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillTriggerMapScreen>::CreateDefaultInstance();
