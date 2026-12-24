// include: c:\slayer\PC\Slayer\StdOs
#include <limits.h>
#include "SHV_IXboxPresence.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "XMLDataLoader.h"
#include "StdArchive.h"
#include "StdFileName.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdGlobalResource.h"
#include "../../SrcCore/GCore/GObjects/TInstRenderData.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "SHV_CharClassNames.h"
struct TSilentHillRP_LocationEntry;
struct TSilentHillRP_Mode;
struct TXMLPropertyFormatter;






















































































INSTANCE_IMPLEMENT(ISilentHillRichPresence, IEntity) // FUNCTION: SHH 0x10e44270 // FUNCTION: SHH 0x10e44280 // FUNCTION: SHH 0x10e44290 // FUNCTION: SHH 0x10e442a0 // FUNCTION: SHH 0x10e442b0

TSilentHillRichPresenceDatabase ISilentHillRichPresence::m_Database;
TArray<const char*> ISilentHillRichPresence::m_dRichPresenceList;
TArray<const char*> ISilentHillRichPresence::m_dLocationList;

























































































































































































































































































































































































































































































































































































































































































































































































// Compiler-generated in this object:



// Template instances and helpers emitted by this object:





#include "XMLDataLoader.hpp"
// Defaults to presence 1 (the normal world) at location 0.
ISilentHillRichPresence::ISilentHillRichPresence() // FUNCTION: SHH 0x10e442f0
{
	m_RichPresenceId = 1;
	m_LocationId = 0;
	m_EnemyId = 0;
	m_bNightmare = false;
}
// Releases nothing: the clean-up function it calls is empty.
ISilentHillRichPresence::~ISilentHillRichPresence() // FUNCTION: SHH 0x10e44340
{
	CleanupSingleton();
}
// Loads RichPresence.xml ahead of time, in its binary form if that is enabled and exists.
void ISilentHillRichPresence::PreCache() // FUNCTION: SHH 0x10e443a0
{
	TFileName RichPresenceXMLFile("RichPresence.xml", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(RichPresenceXMLFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(RichPresenceXMLFile, RESOURCETYPE_BINARY_XML, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(RichPresenceXMLFile, RESOURCETYPE_XML))
	{
		IStandard->base.pIF->pRes->PreCache(RichPresenceXMLFile, RESOURCETYPE_XML, 0);
	}
}
// Reads the presence database if it is not loaded yet. Returns false only if the base set-up fails.
bool ISilentHillRichPresence::Init() // FUNCTION: SHH 0x10e44480
{
	if (!Parent::Init())
		return false;
	LoadIfNeeded();
	return true;
}
// Exposes the presence, the location and a nightmare switch. In the editor, fills the lists from the XML.
void ISilentHillRichPresence::Prop_Serialize() // FUNCTION: SHH 0x10e444b0
{
	IObject::Prop_Serialize();
	if (TGO::RunningEditor())
	{
		SlayEd_GetNameList(m_dRichPresenceList);
		if (m_dRichPresenceList.Length() == 0)
			m_dRichPresenceList.Add("(None)");
	}
	GetClassScriptDef()->Prop_AddDrp("RichPresence", m_RichPresenceId, 0, m_dRichPresenceList);
	if (TGO::RunningEditor())
	{
		SlayEd_GetLocationList(m_dLocationList);
		if (m_dLocationList.Length() == 0)
			m_dLocationList.Add("(None)");
	}
	GetClassScriptDef()->Prop_AddDrp("Location", m_LocationId, 0, m_dLocationList);
	GetClassScriptDef()->Prop_AddBool("Nightmare", m_bNightmare, 0);
}
// Saves or loads the presence settings. For levels exported before these existed, only gives a warning.
void ISilentHillRichPresence::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10e445c0
{
	Parent::Serialize(aArchive);
	if (aArchive.version > 0xb0035)
	{
		aArchive << m_RichPresenceId;
		aArchive << m_LocationId;
		aArchive << m_EnemyId;
		aArchive << m_bNightmare;
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Rich Presence for this level may not work correctly.  Please re-export this level."));
	}
}
// Reads RichPresence.xml unless that has already been done.
void ISilentHillRichPresence::LoadIfNeeded() // FUNCTION: SHH 0x10e44700
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
}
// Returns true if the presence ID exists in RichPresence.xml. Reads the file first if needed.
bool ISilentHillRichPresence::VerifyPresence(unsigned int nPresenceId) // FUNCTION: SHH 0x10e44730
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
	if (m_Database.HasLocations())
		return m_Database.VerifyPresence(nPresenceId);
	return false;
}
// Returns true if the location ID exists in RichPresence.xml. Reads the file first if needed.
bool ISilentHillRichPresence::VerifyLocation(unsigned int nLocationId) // FUNCTION: SHH 0x10e44790
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
	if (m_Database.HasLocations())
		return m_Database.VerifyLocation(nLocationId);
	return false;
}
// Does nothing: the presence database stays loaded.
void ISilentHillRichPresence::CleanupSingleton() // FUNCTION: SHH 0x10e447f0
{
}
// Reads the presence database from RichPresence.xml, with a warning if that fails.
void ISilentHillRichPresence::LoadXMLFile() // FUNCTION: SHH 0x10e44800
{
	if (m_Database.HasLocations())
		return;

	TFileName xmlFilename(TString("gameinfo\\%s", "RichPresence.xml"), LOWERCASE);
	if (!TXMLDataLoader::XML_Deserialize("RichPresence", m_Database, xmlFilename, true))
		Warning(WARNING_Programming, TString("RichPresence Database %s did not deserialize correctly", "RichPresence.xml"));
}
// Fills the list with the names of the presences, or with an error message, one word per entry.
void ISilentHillRichPresence::SlayEd_GetNameList(TArray<const char*>& aList) // FUNCTION: SHH 0x10e44950
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
	if (m_Database.HasLocations())
	{
		m_Database.SlayEd_GetNameList(aList);
	}
	else
	{
		aList.Add("ERROR!");
		aList.Add("You");
		aList.Add("dont");
		aList.Add("have");
		aList.Add("the");
		aList.Add("RichPresence");
		aList.Add("XML");
		aList.Add("file");
	}
}
// Fills the list with the names of the locations, or with an error message, one word per entry.
void ISilentHillRichPresence::SlayEd_GetLocationList(TArray<const char*>& aList) // FUNCTION: SHH 0x10e44a40
{
	if (!m_Database.HasLocations())
		LoadXMLFile();
	if (m_Database.HasLocations())
	{
		m_Database.SlayEd_GetLocationList(aList);
	}
	else
	{
		aList.Add("ERROR!");
		aList.Add("You");
		aList.Add("dont");
		aList.Add("have");
		aList.Add("the");
		aList.Add("RichPresence");
		aList.Add("XML");
		aList.Add("file");
	}
}
// Marks the object in the editor with the "InterestPoints" icon.
void ISilentHillRichPresence::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10e44b30
{
	dList.Add(new TInstRenderDataSprite("InterestPoints", 32.0f));
	Parent::SlayEd_QueryDrawInfo(dList);
}
// Reports the chosen presence and location as the player's online status. Has no effect on PC.
void ISilentHillRichPresence::Trigger() // FUNCTION: SHH 0x10e44c50
{
	Parent::Trigger();
	if (m_Database.HasLocations())
		m_Database.Set(m_RichPresenceId, m_LocationId, m_bNightmare);
}
// Starts without a name and with ID 0.
TSilentHillRP_Mode::TSilentHillRP_Mode() : m_Name("") // FUNCTION: SHH 0x10e44cb0
{
	m_Id = 0;
}
// Reads the presence's name and ID.
void TSilentHillRP_Mode::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e44cf0
{
	f.XML_Attr("Name", m_Name);
	f.XML_Attr("ID", m_Id);
}
// Reports this presence without a location. The PC version ignores the call.
void TSilentHillRP_Mode::Set() // FUNCTION: SHH 0x10e44d30
{
	Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RichPresence(m_Id, 0, false);
}
// Starts as an unnamed location with ID 0.
TSilentHillRP_LocationEntry::TSilentHillRP_LocationEntry() : m_Name("") // FUNCTION: SHH 0x10e44d70
{
	m_Id = 0;
}
// Reads the location's name and ID.
void TSilentHillRP_LocationEntry::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e44db0
{
	f.XML_Attr("Name", m_Name);
	f.XML_Attr("ID", m_Id);
}
// Reports this location, in its normal or nightmare version. The PC version ignores the call.
void TSilentHillRP_LocationEntry::Set(bool bNightmare) // FUNCTION: SHH 0x10e44df0
{
	if (bNightmare)
		Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RichPresence(2, m_Id, true);
	else
		Sessions::TSilentHillLoadSaveInterface::Instance()->GetStorageManager()->RichPresence(1, m_Id, false);
}
// Starts with no presences and no locations.
TSilentHillRichPresenceDatabase::TSilentHillRichPresenceDatabase() // FUNCTION: SHH 0x10e44e70
{
	m_dLocation.Clear();
	m_dMode.Clear();
}
// Reads the lists of presences and locations.
void TSilentHillRichPresenceDatabase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10e44ef0
{
	f.XML_ElementList("Presence", m_dMode, INT_MAX);
	f.XML_ElementList("Location", m_dLocation, INT_MAX);
}
// Returns true if there is a presence with this ID.
bool TSilentHillRichPresenceDatabase::VerifyPresence(unsigned int modeId) // FUNCTION: SHH 0x10e44f50
{
	for (unsigned int i = 0; i < (unsigned int)m_dMode.Length(); ++i)
	{
		if (m_dMode[i].GetId() == modeId)
			return true;
	}
	return false;
}
// Returns true if there is a location with this ID.
bool TSilentHillRichPresenceDatabase::VerifyLocation(unsigned int locationId) // FUNCTION: SHH 0x10e44fb0
{
	for (unsigned int i = 0; i < (unsigned int)m_dLocation.Length(); ++i)
	{
		if (m_dLocation[i].GetId() == locationId)
			return true;
	}
	return false;
}
// Reports a location, or just the presence if modeId is 0. Presence 2 is the nightmare; bNightmare is ignored.
void TSilentHillRichPresenceDatabase::Set(unsigned int modeId, unsigned int locationId, bool bNightmare) // FUNCTION: SHH 0x10e45010
{
	unsigned int i = 0;
	for (i = 0; i < (unsigned int)m_dMode.Length(); ++i)
	{
		if (m_dMode[i].GetId() == modeId)
		{
			if (modeId > 0)
			{
				for (unsigned int j = 0; j < (unsigned int)m_dLocation.Length(); ++j)
				{
					if (m_dLocation[j].GetId() == locationId)
					{
						if (modeId == 2)
							bNightmare = true;
						else
							bNightmare = false;
						m_dLocation[j].Set(bNightmare);
						break;
					}
				}
			}
			else
			{
				m_dMode[i].Set();
				break;
			}
		}
	}
}
// Fills the list with the names of all presences.
void TSilentHillRichPresenceDatabase::SlayEd_GetNameList(TArray<const char*>& dEntryNameList) // FUNCTION: SHH 0x10e45110
{
	dEntryNameList.Clear();
	for (int i = 0; i < m_dMode.Length(); ++i)
		dEntryNameList.Add(m_dMode[i].GetName());
}
// Fills the list with the names of all locations.
void TSilentHillRichPresenceDatabase::SlayEd_GetLocationList(TArray<char const *>& dEntryNameList) // FUNCTION: SHH 0x10e45180
{
	dEntryNameList.Clear();
	for (int i = 0; i < m_dLocation.Length(); ++i)
		dEntryNameList.Add(m_dLocation[i].GetName());
}


// FUNCTION: SHH 0x10e45900 ??0?$TArray@UTSilentHillRP_LocationEntry@@@@QAE@XZ
// FUNCTION: SHH 0x10e45980 ??1?$TArray@UTSilentHillRP_LocationEntry@@@@UAE@XZ
// FUNCTION: SHH 0x10e45a80 ?Clear@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXXZ
// FUNCTION: SHH 0x10e45b10 ?OnHeapSwitch@?$TArray@UTSilentHillRP_LocationEntry@@@@UAEXXZ
// FUNCTION: SHH 0x10e45b50 ?OnHeapReset@?$TArray@UTSilentHillRP_LocationEntry@@@@UAEXXZ
// FUNCTION: SHH 0x10e45c20 ??0?$TArray@UTSilentHillRP_Mode@@@@QAE@XZ
// FUNCTION: SHH 0x10e45ca0 ??1?$TArray@UTSilentHillRP_Mode@@@@UAE@XZ
// FUNCTION: SHH 0x10e45da0 ?Clear@?$TArray@UTSilentHillRP_Mode@@@@QAEXXZ
// FUNCTION: SHH 0x10e45e30 ?OnHeapSwitch@?$TArray@UTSilentHillRP_Mode@@@@UAEXXZ
// FUNCTION: SHH 0x10e45e70 ?OnHeapReset@?$TArray@UTSilentHillRP_Mode@@@@UAEXXZ
// FUNCTION: SHH 0x10e47180 ?At@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEAAUTSilentHillRP_LocationEntry@@H@Z
// FUNCTION: SHH 0x10e47270 ??$Destroy@PAUTSilentHillRP_LocationEntry@@@opt@@YAXPAUTSilentHillRP_LocationEntry@@0@Z
// FUNCTION: SHH 0x10e472e0 ?At@?$TArray@UTSilentHillRP_Mode@@@@QAEAAUTSilentHillRP_Mode@@H@Z
// FUNCTION: SHH 0x10e473d0 ??$Destroy@PAUTSilentHillRP_Mode@@@opt@@YAXPAUTSilentHillRP_Mode@@0@Z
// FUNCTION: SHH 0x10e488d0 ?SetLength@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXHABUTSilentHillRP_LocationEntry@@@Z
// FUNCTION: SHH 0x10e48b20 ?SetLength@?$TArray@UTSilentHillRP_Mode@@@@QAEXHABUTSilentHillRP_Mode@@@Z
// FUNCTION: SHH 0x10e45740 ?GetTypeInfo@ISilentHillRichPresence@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e45770 ?IsTypeOf@ISilentHillRichPresence@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e4a410 ??$Serialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10e49110 ?Reset@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXXZ
// FUNCTION: SHH 0x10e49260 ?Add@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEHABUTSilentHillRP_LocationEntry@@@Z
// FUNCTION: SHH 0x10e49480 ?Erase@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXPAUTSilentHillRP_LocationEntry@@0@Z
// FUNCTION: SHH 0x10e49580 ?SetAllocLength@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXH@Z
// FUNCTION: SHH 0x10e496f0 ?Expand@?$TArray@UTSilentHillRP_LocationEntry@@@@AAEXH@Z
// FUNCTION: SHH 0x10e49790 ?Reset@?$TArray@UTSilentHillRP_Mode@@@@QAEXXZ
// FUNCTION: SHH 0x10e498e0 ?Add@?$TArray@UTSilentHillRP_Mode@@@@QAEHABUTSilentHillRP_Mode@@@Z
// FUNCTION: SHH 0x10e49b00 ?Erase@?$TArray@UTSilentHillRP_Mode@@@@QAEXPAUTSilentHillRP_Mode@@0@Z
// FUNCTION: SHH 0x10e49c00 ?SetAllocLength@?$TArray@UTSilentHillRP_Mode@@@@QAEXH@Z
// FUNCTION: SHH 0x10e49d70 ?Expand@?$TArray@UTSilentHillRP_Mode@@@@AAEXH@Z
// FUNCTION: SHH 0x10e4a010 ?Allocate@?$TArray@UTSilentHillRP_LocationEntry@@@@CAPAUTSilentHillRP_LocationEntry@@H@Z
// FUNCTION: SHH 0x10e4a060 ?MoveToNewBuffer@?$TArray@UTSilentHillRP_LocationEntry@@@@AAEXXZ
// FUNCTION: SHH 0x10e4a0e0 ??$Add@PBUTSilentHillRP_LocationEntry@@@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXPBUTSilentHillRP_LocationEntry@@0@Z
// FUNCTION: SHH 0x10e4a210 ?Allocate@?$TArray@UTSilentHillRP_Mode@@@@CAPAUTSilentHillRP_Mode@@H@Z
// FUNCTION: SHH 0x10e4a260 ?MoveToNewBuffer@?$TArray@UTSilentHillRP_Mode@@@@AAEXXZ
// FUNCTION: SHH 0x10e4a2e0 ??$Add@PBUTSilentHillRP_Mode@@@?$TArray@UTSilentHillRP_Mode@@@@QAEXPBUTSilentHillRP_Mode@@0@Z
// FUNCTION: SHH 0x10e47100 ??_G?$TArray@UTSilentHillRP_LocationEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e47140 ??_G?$TArray@UTSilentHillRP_Mode@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e491d0 ?Add@?$TArray@UTSilentHillRP_LocationEntry@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10e49850 ?Add@?$TArray@UTSilentHillRP_Mode@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10e487f0 ??4?$TArray@UTSilentHillRP_LocationEntry@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e48a40 ??4?$TArray@UTSilentHillRP_Mode@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10e47eb0 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z
// FUNCTION: SHH 0x10e48040 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z
// FUNCTION: SHH 0x10e48160 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z
// FUNCTION: SHH 0x10e48330 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z
// FUNCTION: SHH 0x10e484c0 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z
// FUNCTION: SHH 0x10e485e0 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z
// FUNCTION: SHH 0x10e45800 ?GetParentTypeInfo@ISilentHillRichPresence@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e45830 ?GetTypeName@ISilentHillRichPresence@@UAEPBDXZ
// FUNCTION: SHH 0x10e45850 ?IsEditorType@ISilentHillRichPresence@@UBE_NXZ
// FUNCTION: SHH 0x10e45860 ??_GISilentHillRichPresence@@UAEPAXI@Z
// FUNCTION: SHH 0x10e4a930 ?CreateInstance@?$TScriptDefTemplate@UISilentHillRichPresence@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e4aab0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillRichPresence@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e4aae0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillRichPresence@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e4ac80 ??_G?$TScriptDefTemplate@UISilentHillRichPresence@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e487b0 ??1TSilentHillRP_Mode@@QAE@XZ
// FUNCTION: SHH 0x10e487d0 ??1TSilentHillRP_LocationEntry@@QAE@XZ
// FUNCTION: SHH 0x10e4a120 ??$UninitializedCopy@PAUTSilentHillRP_LocationEntry@@PAU1@@opt@@YAXPAUTSilentHillRP_LocationEntry@@00@Z
// FUNCTION: SHH 0x10e4a320 ??$UninitializedCopy@PAUTSilentHillRP_Mode@@PAU1@@opt@@YAXPAUTSilentHillRP_Mode@@00@Z
// FUNCTION: SHH 0x10e4a750 ??$MoveOpt@PAUTSilentHillRP_LocationEntry@@PAU1@@detail@opt@@YAXPAUTSilentHillRP_LocationEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e4a840 ??$MoveOpt@PAUTSilentHillRP_Mode@@PAU1@@detail@opt@@YAXPAUTSilentHillRP_Mode@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10e46d00 ??$XML_ElementList@UTSilentHillRP_Mode@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillRP_Mode@@@@H@Z
// FUNCTION: SHH 0x10e46f00 ??$XML_ElementList@UTSilentHillRP_LocationEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSilentHillRP_LocationEntry@@@@H@Z
// FUNCTION: SHH 0x10e47440 ??$Res_DeserializeBinary@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10e47980 ??$Res_DeserializeText@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10e48c90 ??$XML_DeserializeBinary@UTSilentHillRichPresenceDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10e48ee0 ??$XML_DeserializeText@UTSilentHillRichPresenceDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x10e49010 ??$XML_SerializeBinary@UTSilentHillRichPresenceDatabase@@@TXMLPropertyArchiveHandler@@QAE_NAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10e49e10 ??$Serialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillRichPresenceDatabase@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10e49f20 ??$XML_DeserializeText@UTSilentHillRichPresenceDatabase@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTSilentHillRichPresenceDatabase@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x10e4a570 ??$Deserialize@UTSilentHillRichPresenceDatabase@@@TXMLPropertyFormatter@@AAEXPBDAAUTSilentHillRichPresenceDatabase@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH 0x10e45f40 ??$XML_Deserialize@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillRichPresenceDatabase@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10e475e0 ??$XML_DeserializeDelegate@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SA_NPBDAAUTSilentHillRichPresenceDatabase@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10e47b40 ??$XML_SerializeBinaryOnlyIfNeeded@UTSilentHillRichPresenceDatabase@@@TXMLDataLoader@@SAXAAUTSilentHillRichPresenceDatabase@@ABUTFileName@@I@Z
