#include "GameInfoManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdDynArray.hpp"
#include <limits.h>
#include "StdFileName.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
void TGlobalCue::XML_Serialize(TXMLPropertyFormatter& propFormatter) // FUNCTION: SHH 0x10836730 // XML attribute validation allocates a different temporary frame.
{
	propFormatter.XML_Attr("Name", mCue);
	propFormatter.XML_Attr("Path", mPath);
}

void TGlobalAudioCues::XML_Serialize(TXMLPropertyFormatter& propFormatter) // FUNCTION: SHH 0x10836770
{
	propFormatter.XML_ElementList("Cue", m_GlobalSounds, INT_MAX);
}


#include "XMLDataLoader.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"


namespace
{
	// PC command IDs used as the defaults for the camera and cheat window.
	enum
	{
		CAMERA_FORWARD = 0,
		CAMERA_BACK = 1,
		CAMERA_LEFT = 2,
		CAMERA_RIGHT = 3,
		CAMERA_LOOK_X = 19,
		CAMERA_LOOK_Y = 20,
		COMMAND_UNASSIGNED = 93
	};
}


TGameInfoManager::TGameInfoManager() // FUNCTION: SHH 0x108367b0
	: m_DEBUG_Camera_MoveSpeed(100.0f), m_DEBUG_Camera_RotateSpeed(1.0f),
	  m_CHEATWINDOW_Start1(COMMAND_UNASSIGNED), m_CHEATWINDOW_Start2(COMMAND_UNASSIGNED),
	  m_CHEATWINDOW_Start3(COMMAND_UNASSIGNED), m_CHEATWINDOW_Start4(COMMAND_UNASSIGNED),
	  m_DEBUG_CameraCommand_Forward(CAMERA_FORWARD), m_DEBUG_CameraCommand_Back(CAMERA_BACK),
	  m_DEBUG_CameraCommand_Left(CAMERA_LEFT), m_DEBUG_CameraCommand_Right(CAMERA_RIGHT),
	  m_DEBUG_CameraCommand_MoveUp(COMMAND_UNASSIGNED), m_DEBUG_CameraCommand_MoveDown(COMMAND_UNASSIGNED),
	  m_DEBUG_CameraCommand_CameraX(CAMERA_LOOK_X), m_DEBUG_CameraCommand_CameraY(CAMERA_LOOK_Y),
	  m_DEBUG_CameraCommand_PauseGame(COMMAND_UNASSIGNED), m_DEBUG_CameraCommand_SpeedUp(COMMAND_UNASSIGNED),
	  m_DEBUG_CameraCommand_SpeedDown(COMMAND_UNASSIGNED), m_DEBUG_CameraCommand_WiredOrShaded(COMMAND_UNASSIGNED),
	  m_DEBUG_CameraCommand_ShowCollision(COMMAND_UNASSIGNED), m_DEBUG_CameraCommand_LightToggle(COMMAND_UNASSIGNED),
	  m_DEBUG_CameraCommand_ShowLightSplitting(COMMAND_UNASSIGNED), m_DEBUG_CameraCommand_ShowSectors(COMMAND_UNASSIGNED),
	  m_DEBUG_CameraCommand_ShowPortals(COMMAND_UNASSIGNED), m_DEBUG_CameraCommand_ShowRealTimeLights(COMMAND_UNASSIGNED)
{
	TFileName xmlFile("gameinfo\\GameInfo.xml", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->pRes->QueryResourceExists(xmlFile, RESOURCETYPE_BINARY_XML))
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_BINARY_XML, 0);
	else
		IStandard->base.pIF->pRes->PreCache(xmlFile, RESOURCETYPE_XML, 0);
	TXMLDataLoader::XML_Deserialize(XML_GetName(), *this, xmlFile, true);
}

#include "CommandManager.h"

// The PDB gives each attribute and command conversion one source line.
#define READ_GAME_INFO_COMMAND(tag, command) \
	propFormatter.XML_Attr((tag), CommandName); \
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(reinterpret_cast<unsigned char*>(&(command)), CommandName.GetBufPtr())

void TGameInfoManager::XML_Serialize(TXMLPropertyFormatter& propFormatter) // FUNCTION: SHH 0x10836a10
{
	propFormatter.XML_Element("StdAudio", Audio, 0, "id");
	propFormatter.XML_Element("GlobalCues", GlobalAudioCues, 0, "id");

	propFormatter.XML_Attr("Camera_MoveSpeed", m_DEBUG_Camera_MoveSpeed);
	propFormatter.XML_Attr("Camera_RotateSpeed", m_DEBUG_Camera_RotateSpeed);
	propFormatter.XML_ChildValue("GammaTexture", m_GammaTexture);

	TString CommandName;

	READ_GAME_INFO_COMMAND("CheatWindow_Start1", m_CHEATWINDOW_Start1);
	READ_GAME_INFO_COMMAND("CheatWindow_Start2", m_CHEATWINDOW_Start2);
	READ_GAME_INFO_COMMAND("CheatWindow_Start3", m_CHEATWINDOW_Start3);
	READ_GAME_INFO_COMMAND("CheatWindow_Start4", m_CHEATWINDOW_Start4);

	READ_GAME_INFO_COMMAND("CameraCommand_Forward", m_DEBUG_CameraCommand_Forward);
	READ_GAME_INFO_COMMAND("CameraCommand_Back", m_DEBUG_CameraCommand_Back);
	READ_GAME_INFO_COMMAND("CameraCommand_Left", m_DEBUG_CameraCommand_Left);
	READ_GAME_INFO_COMMAND("CameraCommand_Right", m_DEBUG_CameraCommand_Right);
	READ_GAME_INFO_COMMAND("CameraCommand_MoveUp", m_DEBUG_CameraCommand_MoveUp);
	READ_GAME_INFO_COMMAND("CameraCommand_MoveDown", m_DEBUG_CameraCommand_MoveDown);
	READ_GAME_INFO_COMMAND("CameraCommand_CameraX", m_DEBUG_CameraCommand_CameraX);
	READ_GAME_INFO_COMMAND("CameraCommand_CameraY", m_DEBUG_CameraCommand_CameraY);
	READ_GAME_INFO_COMMAND("CameraCommand_PauseGame", m_DEBUG_CameraCommand_PauseGame);
	READ_GAME_INFO_COMMAND("CameraCommand_SpeedUp", m_DEBUG_CameraCommand_SpeedUp);
	READ_GAME_INFO_COMMAND("CameraCommand_SpeedDown", m_DEBUG_CameraCommand_SpeedDown);
	READ_GAME_INFO_COMMAND("CameraCommand_WiredOrShaded", m_DEBUG_CameraCommand_WiredOrShaded);
	READ_GAME_INFO_COMMAND("CameraCommand_ShowCollision", m_DEBUG_CameraCommand_ShowCollision);
	READ_GAME_INFO_COMMAND("CameraCommand_LightToggle", m_DEBUG_CameraCommand_LightToggle);
	READ_GAME_INFO_COMMAND("CameraCommand_ShowLightSplitting", m_DEBUG_CameraCommand_ShowLightSplitting);
	READ_GAME_INFO_COMMAND("CameraCommand_ShowSectors", m_DEBUG_CameraCommand_ShowSectors);
	READ_GAME_INFO_COMMAND("CameraCommand_ShowPortals", m_DEBUG_CameraCommand_ShowPortals);
	READ_GAME_INFO_COMMAND("CameraCommand_ShowRealTimeLights", m_DEBUG_CameraCommand_ShowRealTimeLights);

}

#undef READ_GAME_INFO_COMMAND

// FUNCTION: SHH 0x10839ae0 ??1TGlobalCue@@QAE@XZ

// FUNCTION: SHH 0x10837300 ??0?$TArray@UTGlobalCue@@@@QAE@XZ
template TArray<TGlobalCue>::TArray();
// FUNCTION: SHH 0x10838610 ??$XML_ElementList@UTGlobalCue@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTGlobalCue@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TGlobalCue>(TXMLPropertyFormatter&, char const*, TArray<TGlobalCue>&, int);
// FUNCTION: SHH 0x10838840 ??$XML_ElementList@UTGlobalCue@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTGlobalCue@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TGlobalCue>(TXMLPropertyFormatter&, char const*, TArray<TGlobalCue>&, int);
// FUNCTION: SHH 0x10838970 ??$XML_ElementList@UTGlobalCue@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTGlobalCue@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TGlobalCue>(TXMLPropertyFormatter&, char const*, TArray<TGlobalCue>&, int);
// FUNCTION: SHH 0x10839d70 ??4?$TArray@UTGlobalCue@@@@QAEAAU0@ABU0@@Z
template TArray<TGlobalCue>& TArray<TGlobalCue>::operator=(TArray<TGlobalCue> const&);
// FUNCTION: SHH 0x10839e50 ?SetLength@?$TArray@UTGlobalCue@@@@QAEXHABUTGlobalCue@@@Z
template void TArray<TGlobalCue>::SetLength(int, TGlobalCue const&);
// FUNCTION: SHH 0x1083a440 ?Reset@?$TArray@UTGlobalCue@@@@QAEXXZ
template void TArray<TGlobalCue>::Reset();
// FUNCTION: SHH 0x1083a500 ?Add@?$TArray@UTGlobalCue@@@@QAEXABU1@@Z
template void TArray<TGlobalCue>::Add(TArray<TGlobalCue> const&);
// FUNCTION: SHH 0x1083a590 ?Add@?$TArray@UTGlobalCue@@@@QAEHABUTGlobalCue@@@Z
template int TArray<TGlobalCue>::Add(TGlobalCue const&);
// FUNCTION: SHH 0x1083a7d0 ?Erase@?$TArray@UTGlobalCue@@@@QAEXPAUTGlobalCue@@0@Z
template void TArray<TGlobalCue>::Erase(TGlobalCue*, TGlobalCue*);
// FUNCTION: SHH 0x1083a8d0 ?SetAllocLength@?$TArray@UTGlobalCue@@@@QAEXH@Z
template void TArray<TGlobalCue>::SetAllocLength(int);
// FUNCTION: SHH 0x1083aa40 ?Expand@?$TArray@UTGlobalCue@@@@AAEXH@Z
template void TArray<TGlobalCue>::Expand(int);
// FUNCTION: SHH 0x1083ace0 ?Allocate@?$TArray@UTGlobalCue@@@@CAPAUTGlobalCue@@H@Z
template TGlobalCue* TArray<TGlobalCue>::Allocate(int);
// FUNCTION: SHH 0x1083ad30 ?MoveToNewBuffer@?$TArray@UTGlobalCue@@@@AAEXXZ
template void TArray<TGlobalCue>::MoveToNewBuffer();
// FUNCTION: SHH 0x1083adb0 ??$Add@PBUTGlobalCue@@@?$TArray@UTGlobalCue@@@@QAEXPBUTGlobalCue@@0@Z
template void TArray<TGlobalCue>::Add<TGlobalCue const*>(TGlobalCue const*, TGlobalCue const*);

// FUNCTION: SHH 0x1083adf0 ??$UninitializedCopy@PAUTGlobalCue@@PAU1@@opt@@YAXPAUTGlobalCue@@00@Z
template void opt::UninitializedCopy<TGlobalCue*, TGlobalCue*>(TGlobalCue*, TGlobalCue*, TGlobalCue*);

// FUNCTION: SHH 0x10837380 ??$XML_ElementList@UTGlobalCue@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTGlobalCue@@@@H@Z
template void TXMLPropertyFormatter::XML_ElementList<TGlobalCue>(const char*, TArray<TGlobalCue>&, int);
// FUNCTION: SHH 0x10838320 ??$XML_Element@UTGlobalAudioInfo@@@TXMLPropertyFormatter@@QAEXPBDAAUTGlobalAudioInfo@@00@Z
template void TXMLPropertyFormatter::XML_Element<TGlobalAudioInfo>(const char*, TGlobalAudioInfo&, const char*, const char*);
// FUNCTION: SHH 0x108384d0 ??$XML_Element@UTGlobalAudioCues@@@TXMLPropertyFormatter@@QAEXPBDAAUTGlobalAudioCues@@00@Z
template void TXMLPropertyFormatter::XML_Element<TGlobalAudioCues>(const char*, TGlobalAudioCues&, const char*, const char*);
// FUNCTION: SHH 0x10839580 ??$XML_Element@UTGlobalAudioInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTGlobalAudioInfo@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TGlobalAudioInfo>(TXMLPropertyFormatter&, const char*, TGlobalAudioInfo&, const char*, const char*);
// FUNCTION: SHH 0x10839840 ??$XML_Element@UTGlobalAudioCues@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTGlobalAudioCues@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TGlobalAudioCues>(TXMLPropertyFormatter&, const char*, TGlobalAudioCues&, const char*, const char*);
// FUNCTION: SHH 0x1083aed0 ??$Serialize@UTGameInfoManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTGameInfoManager@@AAUTArchive@@@Z
template void TXMLPropertyTextStreamWriter::Serialize<TGameInfoManager>(TXMLPropertyFormatter&, char const*, TGameInfoManager&, TArchive&);
// FUNCTION: SHH 0x10838b40 ??$Res_DeserializeBinary@UTGameInfoManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TGameInfoManager>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10839050 ??$Res_DeserializeText@UTGameInfoManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TGameInfoManager>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x10839fc0 ??$XML_DeserializeBinary@UTGameInfoManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTGameInfoManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TGameInfoManager>(TGameInfoManager&, TArchive&);
// FUNCTION: SHH 0x1083a210 ??$XML_DeserializeText@UTGameInfoManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTGameInfoManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TGameInfoManager>(char const*, TGameInfoManager&, TArchive&, int, TSaxParserInterface*);
// FUNCTION: SHH 0x1083a340 ??$XML_SerializeBinary@UTGameInfoManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTGameInfoManager@@AAUTArchive@@@Z
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TGameInfoManager>(TGameInfoManager&, TArchive&);
// FUNCTION: SHH 0x1083aae0 ??$Serialize@UTGameInfoManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTGameInfoManager@@AAUTArchive@@@Z
template void TXMLPropertyFormatter::Serialize<TGameInfoManager>(char const*, TGameInfoManager&, TArchive&);
// FUNCTION: SHH 0x1083abf0 ??$XML_DeserializeText@UTGameInfoManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTGameInfoManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TGameInfoManager>(char const*, TGameInfoManager&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x1083b030 ??$Deserialize@UTGameInfoManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTGameInfoManager@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TGameInfoManager>(char const*, TGameInfoManager&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x10837560 ??$XML_Deserialize@UTGameInfoManager@@@TXMLDataLoader@@SA_NPBDAAUTGameInfoManager@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10838ce0 ??$XML_DeserializeDelegate@UTGameInfoManager@@@TXMLDataLoader@@SA_NPBDAAUTGameInfoManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x10839210 ??$XML_SerializeBinaryOnlyIfNeeded@UTGameInfoManager@@@TXMLDataLoader@@SAXAAUTGameInfoManager@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x10839b40 ??4TGameInfoManager@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1083b210 ??$MoveOpt@PAUTGlobalCue@@PAU1@@detail@opt@@YAXPAUTGlobalCue@@00U?$IsPODTag@$0A@@01@@Z
