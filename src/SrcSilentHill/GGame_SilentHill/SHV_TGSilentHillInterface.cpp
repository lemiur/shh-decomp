#include "SHV_TGSilentHillInterface.h"
#include "SHV_AIDatabaseSHV.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdString.h"
#include "TXMLPropertyFormatter.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "SHV_TSilentHillOptions.h"
#include "GO.h"
#include "ICharacter.h"
struct TResource_Base;
// GLOBAL: SHH 0x11debd84
TGSilentHillInterface g_GSilentHillInterface;

// GLOBAL: SHH 0x118f9db8
const char* g_envAttackNames[8] =
{
	"None", "default", "Steam", "Fire", "Electrical", "Acid", "Explosion", 0
};

static const char* sg_ScriptBindTypeNames[] = { "Level", "Character", "IMS", "Weapon" };


























































































































































































































































































































void ResourcePreLoadCallback(TResource_Base&) // FUNCTION: SHH 0x10de7170
{















}


void ResourcePostLoadCallback(TResource_Base&) // FUNCTION: SHH 0x10de7180
{


















}






















void GameManager_CompleteSilentHillLoad(float&, unsigned int&) {} // FUNCTION: SHH 0x10de7300



void GameManager_TermSilentHill(float&, unsigned int&) // FUNCTION: SHH 0x10de7310
{
	TGCoreInterface::CoreInterfaceDestroy();
}







































































































TGSilentHillInterface::TGSilentHillInterface() // FUNCTION: SHH 0x10de7600
{
	SetGCoreInterface(this);
	m_pSilentHillOptions = 0;
}



TGSilentHillInterface::~TGSilentHillInterface() // FUNCTION: SHH 0x10de7670
{
	SetGCoreInterface(0);
	if (m_pSilentHillOptions)
		delete m_pSilentHillOptions;
}




void TGSilentHillInterface::SortSingletonsForInit(TArray<IObject*>&) // FUNCTION: SHH 0x10de7720
{
}




















void TGSilentHillInterface::DeInit() // FUNCTION: SHH 0x10de7860
{
	TGCoreInterface::DeInit();
}



void TGSilentHillInterface::SlayEd_Init() // FUNCTION: SHH 0x10de7880
{
	TGCoreInterface::SlayEd_Init();
}



void TGSilentHillInterface::SlayEd_Deinit() // FUNCTION: SHH 0x10de78a0
{
	TGCoreInterface::SlayEd_Deinit();
}



void TGSilentHillInterface::ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName) // FUNCTION: SHH 0x10de78c0
{
	StdInterfaceAssign(pStandard->base);
	TGCoreInterface::ScriptAllocatorInit(pStandard, gameName);
}



void TGSilentHillInterface::ScriptAllocatorDeinit(TIF_Standard* pStandard) // FUNCTION: SHH 0x10de78f0
{
	TGCoreInterface::ScriptAllocatorDeinit(pStandard);
	StdInterfaceAssign(pStandard->base);
}
















bool TConsoleCommandTest::Execute(const TArray<TString>&) // FUNCTION: SHH 0x10de7920
{
	return true;
}



void TGSilentHillInterface::GetScriptBindTypeNames(const char**& ppszTypeNames, int& lNumTypes) const // FUNCTION: SHH 0x10de7930
{
	ppszTypeNames = sg_ScriptBindTypeNames;
	lNumTypes = sizeof(sg_ScriptBindTypeNames) / sizeof(*sg_ScriptBindTypeNames);
}






















void TGSilentHillInterface::InitConsole() // STUB: SHH 0x10de7a60
{
	m_pSilentHillOptions = new TSilentHillOptions;

	TConsoleCommandSpawnNew* pCmd = new TConsoleCommandSpawnNew;
	pCmd->m_pOldCmd = static_cast<TConsoleCommandSpawn*>(IStandard->base.pIF->lpConsole->Commands().Get("s"));
	IStandard->base.pIF->lpConsole->Commands().AddCommand("s", pCmd, true, false);

	pCmd = new TConsoleCommandSpawnNew;
	pCmd->m_pOldCmd = static_cast<TConsoleCommandSpawn*>(IStandard->base.pIF->lpConsole->Commands().Get("spawn"));
	IStandard->base.pIF->lpConsole->Commands().AddCommand("spawn", pCmd, true, false);


























	IStandard->base.pIF->lpConsole->Commands().AddCommand("test", new TConsoleCommandTest);
	// The remaining gameplay and renderer console registrations are open.



























































}




void TGSilentHillInterface::InstanceInit() // FUNCTION: SHH 0x10de8ef0
{
	TGCoreInterface::InstanceInit();
}







































































void TGSilentHillInterface::AddRelaunchParameters(const TString&) // FUNCTION: SHH 0x10de9610
{
}



void TGSilentHillInterface::GetRelaunchParameters(TArray<TString>& dOutputParam, TArray<TString>& dClearParam, const TString& mapname) // FUNCTION: SHH 0x10de9620
{
	TGCoreInterface::GetRelaunchParameters(dOutputParam, dClearParam, mapname);
}













bool TGSilentHillInterface::GetDefaultPlayerScript(TString& data) // FUNCTION: SHH 0x10de96a0
{
	data = "SilentHill";
	return true;
}



const char** TGSilentHillInterface::GetEnvAttackNames() // FUNCTION: SHH 0x10de96c0
{
	return g_envAttackNames;
}




TGSilentHillInterface* TGSilentHillInterface::GetInterface() // FUNCTION: SHH 0x10de96d0
{
	return &g_GSilentHillInterface;
}
















































IWeapon* TGSilentHillInterface::SpawnWeapon(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10de9b60
{
	return SpawnWeapon(dArgs[1].GetBufPtr());
}














































































const float* TGSilentHillInterface::QueryMemoryBudgets(bool forcePS2, bool forceXbox) // FUNCTION: SHH 0x10dea0e0
{
	return S_GetEp3Budgets(forcePS2, forceXbox);
}




const float* TGSilentHillInterface::S_GetEp3Budgets(bool, bool) // FUNCTION: SHH 0x10dea100
{
	static const float s_Budgets[] = { 133, 30, 25, 3, 5, 15, 20, 15, 0, 0, 0 };
	return s_Budgets;
}


































































































































































































TAIXMLAttributeSetList* TGSilentHillInterface::AI_AllocateAttributeXmlTemplate() // FUNCTION: SHH 0x10deafc0
{
	return new TAIXMLAttributeSetListSHV;
}

TAIDB_AttributeSetRecord* TGSilentHillInterface::AI_AllocateAttributeDBRecord() // FUNCTION: SHH 0x10deb060
{
	return new TAIDB_AttributeSetRecordSHV;
}

TAIDB_ConstantsRecord* TGSilentHillInterface::AI_AllocateConstantsRecord() // FUNCTION: SHH 0x10deb0e0
{
	return new TAIDB_ConstantsRecordSHV;
}














int TGSilentHillInterface::AI_GetNumberOfActions() // FUNCTION: SHH 0x10deb2d0
{
	return 62;
}























int TGSilentHillInterface::AI_GetNumberOfSensors() // FUNCTION: SHH 0x10deb2e0
{
	return 29;
}



int TGSilentHillInterface::AI_GetNumberOfGoals() // FUNCTION: SHH 0x10deb2f0
{
	return 27;
}



int TGSilentHillInterface::AI_GetNumberOfWorldStateProps() // FUNCTION: SHH 0x10deb300
{
	return 22;
}

int TGSilentHillInterface::AI_GetNumberOfCharacterClasses() // FUNCTION: SHH 0x10deb310
{
	return 26;
}





































































bool TConsoleCommandSpawnNew::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x10deb4d0
{
	if (args.Length() < 2)
		return true;

	if (TGSilentHillInterface::SpawnWeapon(args))
		return true;

	if (m_pOldCmd)
		return m_pOldCmd->Execute(args);

	return false;
}





void TGSilentHillInterface::PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range) // FUNCTION: SHH 0x10deb530
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pCharacter)
		pCharacter->Rumble(rumbleName, duration, fadeUpTime, fadeDownTime, loop, rumbleSource, range);
}










unsigned int TGSilentHillInterface::StateNameToBit(const char* StateName) // FUNCTION: SHH 0x10deb590
{
	return TGCoreInterface::StateNameToBit(StateName);
}

struct TAIStateBase;
struct IInstance;

// FUNCTION: SHH 0x10dee9c0 ??0?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAE@XZ
// FUNCTION: SHH 0x10deea40 ??1?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAE@XZ
// FUNCTION: SHH 0x10deeb70 ?OnHeapSwitch@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEXXZ
// FUNCTION: SHH 0x10deebb0 ?OnHeapReset@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEXXZ
// FUNCTION: SHH 0x10deecb0 ?InsertAtIndex@?$TArray@PAUIInstance@@@@QAEXHABQAUIInstance@@@Z
// FUNCTION: SHH 0x10def580 ??_G?$TArray@U?$TArray@PAUTAIStateBase@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10def600 ?SetLength@?$TArray@PAUIInstance@@@@QAEXHABQAUIInstance@@@Z

template TArray<TArray<TAIStateBase*> >::TArray();
template TArray<TArray<TAIStateBase*> >::~TArray();
template void TArray<TArray<TAIStateBase*> >::OnHeapSwitch();
template void TArray<TArray<TAIStateBase*> >::OnHeapReset();
template void TArray<IInstance*>::InsertAtIndex(int, IInstance* const&);
template void TArray<IInstance*>::SetLength(int, IInstance* const&);

// FUNCTION: SHH 0x10deedb0 ??0?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAE@XZ
template TArray<TAIDB_AttributeSetRecordSHV>::TArray();
// FUNCTION: SHH 0x10deee30 ??1?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAE@XZ
template TArray<TAIDB_AttributeSetRecordSHV>::~TArray();
// FUNCTION: SHH 0x10deef30 ?OnHeapSwitch@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEXXZ
template void TArray<TAIDB_AttributeSetRecordSHV>::OnHeapSwitch();
// FUNCTION: SHH 0x10deef70 ?OnHeapReset@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEXXZ
template void TArray<TAIDB_AttributeSetRecordSHV>::OnHeapReset();
// FUNCTION: SHH 0x10def9c0 ?At@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEAAUTAIDB_AttributeSetRecordSHV@@H@Z
template TAIDB_AttributeSetRecordSHV& TArray<TAIDB_AttributeSetRecordSHV>::At(int);
// FUNCTION: SHH 0x10defac0 ??$Destroy@PAUTAIDB_AttributeSetRecordSHV@@@opt@@YAXPAUTAIDB_AttributeSetRecordSHV@@0@Z
template void opt::Destroy<TAIDB_AttributeSetRecordSHV*>(TAIDB_AttributeSetRecordSHV*, TAIDB_AttributeSetRecordSHV*);
// FUNCTION: SHH 0x10defc00 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIDB_AttributeSetRecordSHV>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecordSHV>&, int);
// FUNCTION: SHH 0x10defdd0 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIDB_AttributeSetRecordSHV>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecordSHV>&, int);
// FUNCTION: SHH 0x10deff30 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIDB_AttributeSetRecordSHV>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecordSHV>&, int);
// FUNCTION: SHH 0x10df0100 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIDB_AttributeSetRecordSHV>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecordSHV>&, int);
// FUNCTION: SHH 0x10df01c0 ?SetLength@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXHABUTAIDB_AttributeSetRecordSHV@@@Z
template void TArray<TAIDB_AttributeSetRecordSHV>::SetLength(int, TAIDB_AttributeSetRecordSHV const&);
// FUNCTION: SHH 0x10df0360 ?Add@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEHABUTAIDB_AttributeSetRecordSHV@@@Z
template int TArray<TAIDB_AttributeSetRecordSHV>::Add(TAIDB_AttributeSetRecordSHV const&);
// FUNCTION: SHH 0x10df06a0 ?Erase@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXPAUTAIDB_AttributeSetRecordSHV@@0@Z
template void TArray<TAIDB_AttributeSetRecordSHV>::Erase(TAIDB_AttributeSetRecordSHV*, TAIDB_AttributeSetRecordSHV*);
// FUNCTION: SHH 0x10df07d0 ?SetAllocLength@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@QAEXH@Z
template void TArray<TAIDB_AttributeSetRecordSHV>::SetAllocLength(int);
// FUNCTION: SHH 0x10df0950 ?Expand@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@AAEXH@Z
template void TArray<TAIDB_AttributeSetRecordSHV>::Expand(int);
// FUNCTION: SHH 0x10df09f0 ?Allocate@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@CAPAUTAIDB_AttributeSetRecordSHV@@H@Z
template TAIDB_AttributeSetRecordSHV* TArray<TAIDB_AttributeSetRecordSHV>::Allocate(int);
// FUNCTION: SHH 0x10df0a40 ?MoveToNewBuffer@?$TArray@UTAIDB_AttributeSetRecordSHV@@@@AAEXXZ
template void TArray<TAIDB_AttributeSetRecordSHV>::MoveToNewBuffer();
// FUNCTION: SHH 0x10def5c0 ??_G?$TArray@UTAIDB_AttributeSetRecordSHV@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10dee0f0 ??_ETGSilentHillInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10dee130 ??1TGCoreInterface@@QAE@XZ
// FUNCTION: SHH 0x10dee640 ??_E?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEPAXI@Z
// STUB: SHH 0x10dee920 ?XML_Serialize@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x10dee970 ?GetNumAttribSets@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEHXZ
// FUNCTION: SHH 0x10dee990 ?GetRecordByIndex@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecordSHV@@@@UAEPAUTAIDB_AttributeSetRecord@@H@Z

// STUB: SHH 0x10de7190 ?GameManager_CreateSilentHill@@YAXAAMAAI@Z // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10de7320 ?GameManager_TickSilentHill@@YAXAAMAAI@Z // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10de7360 ?SlayEdScene_Serialize@@YAPAXAAUTArchive@@HABUTFileName@@PAX@Z // Needs the level-properties type and editor scene/archive loader.
// STUB: SHH 0x10de7580 ?SetupGameSpecificModules@TGameManager@@SA_NXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10de7730 ?Init@TGSilentHillInterface@@UAEXXZ // Needs the script-bind type and its registration helpers.
// STUB: SHH 0x10de7820 ?OnMapUnload@TGSilentHillInterface@@UAEXXZ // Needs the UI class declarations and lifecycle helpers for the retail calls.
// STUB: SHH 0x10de7950 ?LevelInitScriptBind@TGSilentHillInterface@@UAEXAAUTScriptBind@@@Z // Needs the script-bind type and its registration helpers.
// STUB: SHH 0x10de8f10 ?CreateCameraManager@TGSilentHillInterface@@UAEPAUICameraControlManager@@XZ // Needs the camera lane's camera-manager class and singleton helpers.
// STUB: SHH 0x10de8f90 ?CreateCharacter@TGSilentHillInterface@@UAEPAUICharacter@@PBD@Z // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10de93e0 ?CreateLoadingScreen@TGSilentHillInterface@@UAEPAUILoadingScreenManager@_UI@@XZ // Needs the UI class declarations and lifecycle helpers for the retail calls.
// STUB: SHH 0x10de9460 ?DisplayDialogText@TGSilentHillInterface@@UAEXHUTText@localization@@0PAUIObject@@HPBDM@Z // Needs the dialogue engine declarations and retail dispatch.
// STUB: SHH 0x10de9650 ?GetDefaultPlayerMeshPath@TGSilentHillInterface@@UAE_NAAUTFileName@@@Z // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10de96e0 ?SpawnWeapon@TGSilentHillInterface@@SAPAUIWeapon@@PBD@Z // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10de9b90 ?ConstructCustomWeaponComponents@TGSilentHillInterface@@UAEPAUTWeaponComponentBase@@AAUTXMLPropertyFormatter@@PBD@Z // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10de9da0 ?PrecacheCustomWeaponComponents@TGSilentHillInterface@@UAEPAUTWeaponComponentBase@@AAUTXMLPropertyFormatter@@PBD@Z // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10de9e80 ?GetGameModeNames@TGSilentHillInterface@@UAEXAAU?$TArray@UTString@@@@AAU?$TArray@H@@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// STUB: SHH 0x10de9f80 ?GetVersionNumber@TGSilentHillInterface@@UAEPADXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dea110 ?AI_AllocateAction@TGSilentHillInterface@@UAEPAUTAIActionBase@@H@Z // Needs concrete AI classes and the retail allocation or state-cache dispatch.
// STUB: SHH 0x10dea500 ?AI_AllocateGoal@TGSilentHillInterface@@UAEPAUTAIGoalBase@@H@Z // Needs concrete AI classes and the retail allocation or state-cache dispatch.
// STUB: SHH 0x10dea680 ?AI_AllocateSensor@TGSilentHillInterface@@UAEPAUTAISensorBase@@H@Z // Needs concrete AI classes and the retail allocation or state-cache dispatch.
// STUB: SHH 0x10deac00 ?AI_PreAllocateStates@TGSilentHillInterface@@UAEXXZ // Needs concrete AI classes and the retail allocation or state-cache dispatch.
// STUB: SHH 0x10dead60 ?AI_ActionStringToEnum@TGSilentHillInterface@@UAE?AW4EAIActionType@@PBD@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deadb0 ?AI_ActionEnumToString@TGSilentHillInterface@@UAEPBDH@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deade0 ?AI_SensorStringToEnum@TGSilentHillInterface@@UAE?AW4EAISensorType@@PBD@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deae40 ?AI_SensorEnumToString@TGSilentHillInterface@@UAEPBDH@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deae70 ?AI_GoalStringToEnum@TGSilentHillInterface@@UAE?AW4EAIGoalType@@PBD@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deaed0 ?AI_GoalEnumToString@TGSilentHillInterface@@UAEPBDH@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deaf00 ?AI_StimulusStringToEnum@TGSilentHillInterface@@UAE?AW4EAIStimulusType@@PBD@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deaf60 ?AI_StimulusEnumToString@TGSilentHillInterface@@UAEPBDH@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deb1b0 ?AI_AllocateMovementController@TGSilentHillInterface@@UAEPAUTAIMovementControllerBase@@H@Z // Needs concrete AI classes and the retail allocation or state-cache dispatch.
// STUB: SHH 0x10deb320 ?AI_CharacterClassStringToEnum@TGSilentHillInterface@@UAE?AW4EAICharClass@@PBD@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deb370 ?AI_CharacterClassEnumToString@TGSilentHillInterface@@UAEPBDH@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deb3a0 ?AI_MovementControllerStringToEnum@TGSilentHillInterface@@UAE?AW4EAIMovementController@@PBD@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deb3f0 ?AI_MovementControllerEnumToString@TGSilentHillInterface@@UAEPBDH@Z // Needs the SHV enum extensions and the retail name table.
// STUB: SHH 0x10deb420 ?PlayOutroMovie@TGSilentHillInterface@@UAEXXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10deb4b0 ?DialogTreeActive@TGSilentHillInterface@@UAE_NXZ // Needs the dialogue engine declarations and retail dispatch.

// STUB: SHH 0x10deb5b0 ?SequenceCategoryToBit@TGSilentHillInterface@@UAEIPBD@Z // Needs the category or state name table and its bit conversion.
// STUB: SHH 0x10deb8d0 ?BitsToSequenceCategoryString@TGSilentHillInterface@@UAE?AUTString@@U?$TBitField@$0GA@@@@Z // Needs the category or state name table and its bit conversion.
// STUB: SHH 0x10dee150 ?ClearAll@TScriptBindInstanceCounter@@UAEXXZ // Needs the script-bind type and its registration helpers.
// STUB: SHH 0x10dee180 ??1TScriptBindNameList@@QAE@XZ // Needs the script-bind type and its registration helpers.
// STUB: SHH 0x10dee3a0 ?GetDescription@TConsoleCommandPhysicsSnapshot@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee3c0 ?GetDescription@TConsoleCommandEmo@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee3e0 ?GetDescription@TConsoleCommandResetDialogueTrees@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee400 ?GetDescription@TConsoleCommandCreateMapScreenshots@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee420 ?GetDescription@TConsoleCommandSetMomKilled@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee440 ?GetDescription@TConsoleCommandSetDadForgiven@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee460 ?GetDescription@TConsoleCommandSetWheelerSaved@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee480 ?GetDescription@TConsoleCommandShowEndingVars@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee4a0 ?GetDescription@TConsoleCommandLoadCinematic@@UBEPBDXZ // Needs reconstruction of the retail body and its call sequence.
// STUB: SHH 0x10dee4c0 ??_GTAIActionEvadeBackpedal@@UAEPAXI@Z // Needs its owning class layout and the retail constructor, destructor or assignment expansion.
// STUB: SHH 0x10dee500 ??_GTAISensorPartnerPosition@@UAEPAXI@Z // Needs its owning class layout and the retail constructor, destructor or assignment expansion.
// STUB: SHH 0x10dee540 ??_GTAISensorApproachingCharacter@@UAEPAXI@Z // Needs its owning class layout and the retail constructor, destructor or assignment expansion.
// STUB: SHH 0x10dee580 ??_GTAISensorNeedlerRetreatPosition@@UAEPAXI@Z // Needs its owning class layout and the retail constructor, destructor or assignment expansion.
// FUNCTION: SHH 0x10dee5c0 ??_GTAIXMLAttributeSetListSHV@@UAEPAXI@Z // Needs the retail record serializer or its remaining special-member expansion.
// STUB: SHH 0x10dee8e0 ??_GTAIMovementControllerFormationScript@@UAEPAXI@Z // Needs its owning class layout and the retail constructor, destructor or assignment expansion.
// STUB: SHH 0x10def040 ??$?6UILevelProperties@@@@YAAAUTArchive@@AAU0@AAPAUILevelProperties@@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// STUB: SHH 0x10def2f0 ??$?6PAUIInstance@@@@YAAAUTArchive@@AAU0@AAU?$TArray@PAUIInstance@@@@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// STUB: SHH 0x10def410 ??$XML_ElementList@UTAIDB_AttributeSetRecordSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIDB_AttributeSetRecordSHV@@@@H@Z // Needs the retail record serializer or its remaining special-member expansion.
// STUB: SHH 0x10def700 ?Insert@?$TArray@PAUIInstance@@@@QAEPAPAUIInstance@@PAPAU2@ABQAU2@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// STUB: SHH 0x10defb40 ??$WriteArrayHeader@PAUIInstance@@@detail@@YAXAAUTArchive@@ABU?$TArray@PAUIInstance@@@@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x10df0190 ??1TAIDB_AttributeSetRecordSHV@@QAE@XZ // Needs the retail record serializer or its remaining special-member expansion.
// FUNCTION: SHH 0x10df0ac0 ??$UninitializedCopy@PAUTAIDB_AttributeSetRecordSHV@@PAU1@@opt@@YAXPAUTAIDB_AttributeSetRecordSHV@@00@Z // Needs the retail record serializer or its remaining special-member expansion.
// FUNCTION: SHH 0x10df0bd0 ??$MoveOpt@PAUTAIDB_AttributeSetRecordSHV@@PAU1@@detail@opt@@YAXPAUTAIDB_AttributeSetRecordSHV@@00U?$IsPODTag@$0A@@01@@Z // Needs the retail record serializer or its remaining special-member expansion.
