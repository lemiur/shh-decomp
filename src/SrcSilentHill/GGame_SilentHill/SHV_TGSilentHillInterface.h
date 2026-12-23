#ifndef SHV_TGSILENTHILLINTERFACE_H
#define SHV_TGSILENTHILLINTERFACE_H
#include "SHV_CharClassNames.h"
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "../../SrcCore/GCore/GameConsoleCommands.h"
#include "StdAssert.h"

struct IWeapon;
struct TSilentHillOptions;

class TGSilentHillInterface : public TGCoreInterface
{
public:
	TSilentHillOptions* m_pSilentHillOptions;
	TGSilentHillInterface(); // shv_tgsilenthillinterface.cpp:510
	virtual ~TGSilentHillInterface(); // shv_tgsilenthillinterface.cpp:518
	virtual void SortSingletonsForInit(TArray<IObject *>& dObject); // shv_tgsilenthillinterface.cpp:528
	virtual void Init(); // shv_tgsilenthillinterface.cpp:535
	virtual void DeInit(); // shv_tgsilenthillinterface.cpp:551
	virtual void OnMapUnload();
	virtual void InstanceInit(); // shv_tgsilenthillinterface.cpp:738
	virtual void InitConsole(); // shv_tgsilenthillinterface.cpp:635
	virtual void UnDeadstrip(bool bAlwaysTrue); // shv_tgsilenthill_deadstrip.cpp:57
	virtual void ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName); // shv_tgsilenthillinterface.cpp:572
	virtual void ScriptAllocatorDeinit(TIF_Standard* pStandard); // shv_tgsilenthillinterface.cpp:580
	virtual ICharacter* CreateCharacter(const char* ClassName); // shv_tgsilenthillinterface.cpp:753
	virtual _UI::ILoadingScreenManager* CreateLoadingScreen(); // shv_tgsilenthillinterface.cpp:797
	virtual ICameraControlManager* CreateCameraManager(); // shv_tgsilenthillinterface.cpp:746
	virtual void SlayEd_Init(); // shv_tgsilenthillinterface.cpp:558
	virtual void SlayEd_Deinit(); // shv_tgsilenthillinterface.cpp:565
	virtual void GetScriptBindTypeNames(const char**& ppszTypeNames, int& lNumTypes) const; // shv_tgsilenthillinterface.cpp:608
	virtual void LevelInitScriptBind(TScriptBind& rBind); // shv_tgsilenthillinterface.cpp:615
	virtual void AddRelaunchParameters(const TString& Params); // shv_tgsilenthillinterface.cpp:813
	virtual void GetRelaunchParameters(TArray<TString>& dOutputParam, TArray<TString>& dClearParam, const TString& mapname); // shv_tgsilenthillinterface.cpp:819
	virtual TCinEventNode* ConstructCustomCinEvents(TXMLPropertyFormatter& f, const char* name); // shv_cinevents.cpp:8
	virtual TWeaponComponentBase* ConstructCustomWeaponComponents(TXMLPropertyFormatter& f, const char* name); // shv_tgsilenthillinterface.cpp:911
	virtual TWeaponComponentBase* PrecacheCustomWeaponComponents(TXMLPropertyFormatter& f, const char* name); // shv_tgsilenthillinterface.cpp:922
	virtual void DisplayDialogText(int thread, localization::TText, localization::TText, IObject*, int, const char*, float); // shv_tgsilenthillinterface.cpp:804
	virtual void PlayOutroMovie(); // shv_tgsilenthillinterface.cpp:1321
	virtual bool DialogTreeActive(); // shv_tgsilenthillinterface.cpp:1332
	virtual bool GetDefaultPlayerMeshPath(TFileName& playerMeshFileName); // shv_tgsilenthillinterface.cpp:826
	virtual bool GetDefaultPlayerScript(TString& data); // shv_tgsilenthillinterface.cpp:836
	virtual const char* GetGameName() const { return "SilentHill"; } // FUNCTION: SHH 0x10dee0b0
	virtual char* GetVersionNumber(); // shv_tgsilenthillinterface.cpp:942
	virtual const char** GetEnvAttackNames(); // shv_tgsilenthillinterface.cpp:844
	virtual unsigned int GetEnvAttackCount() { return 7; } // FUNCTION: SHH 0x10dee0d0
	virtual void GetGameModeNames(TArray<TString>& modeNames, TArray<int>& modeFlags); // shv_tgsilenthillinterface.cpp:930
	virtual void PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range); // shv_tgsilenthillinterface.cpp:1358
	virtual const float* QueryMemoryBudgets(bool forcePS2, bool forceXbox); // shv_tgsilenthillinterface.cpp:986
	static TGSilentHillInterface* GetInterface(); // shv_tgsilenthillinterface.cpp:852
	static IWeapon* SpawnWeapon(const char* TypeName); // shv_tgsilenthillinterface.cpp:860
	static IWeapon* SpawnWeapon(const TArray<TString>& dArgs); // shv_tgsilenthillinterface.cpp:904
	static const float* S_GetEp3Budgets(bool forcePS2, bool forceXbox); // shv_tgsilenthillinterface.cpp:994
	virtual unsigned int StateNameToBit(const char* StateName); // shv_tgsilenthillinterface.cpp:1374
	virtual unsigned int SequenceCategoryToBit(const char* pCategoryName); // shv_tgsilenthillinterface.cpp:1393
	virtual TString BitsToSequenceCategoryString(TBitField<96>); // shv_tgsilenthillinterface.cpp:1440
	const TSilentHillOptions& GetOptions() const;
	TSilentHillOptions& GetOptions(); // shv_tgsilenthillinterface.h:131
	virtual TAIMovementControllerBase* AI_AllocateMovementController(int eController); // shv_tgsilenthillinterface.cpp:71
	virtual TAIActionBase* AI_AllocateAction(int eAction); // shv_tgsilenthillinterface.cpp:31
	virtual TAIGoalBase* AI_AllocateGoal(int eGoal); // shv_tgsilenthillinterface.cpp:45
	virtual TAISensorBase* AI_AllocateSensor(int eSensor); // shv_tgsilenthillinterface.cpp:54
	virtual void AI_PreAllocateStates(); // shv_tgsilenthillinterface.cpp:1087
	virtual TAIXMLAttributeSetList* AI_AllocateAttributeXmlTemplate(); // shv_tgsilenthillinterface.cpp:1193
	virtual TAIDB_AttributeSetRecord* AI_AllocateAttributeDBRecord(); // shv_tgsilenthillinterface.cpp:1198
	virtual TAIDB_ConstantsRecord* AI_AllocateConstantsRecord(); // shv_tgsilenthillinterface.cpp:1203
	virtual EAICharClass AI_CharacterClassStringToEnum(const char* characterClassName); // shv_tgsilenthillinterface.cpp:1272
	virtual const char* AI_CharacterClassEnumToString(int eCharClass); // shv_tgsilenthillinterface.cpp:1285
	virtual EAIMovementController AI_MovementControllerStringToEnum(const char* movementControllerName); // shv_tgsilenthillinterface.cpp:1295
	virtual const char* AI_MovementControllerEnumToString(int eController); // shv_tgsilenthillinterface.cpp:1308
	virtual int AI_GetNumberOfActions(); // shv_tgsilenthillinterface.cpp:1221
	virtual int AI_GetNumberOfSensors(); // shv_tgsilenthillinterface.cpp:1248
	virtual int AI_GetNumberOfGoals(); // shv_tgsilenthillinterface.cpp:1255
	virtual int AI_GetNumberOfCharacterClasses(); // shv_tgsilenthillinterface.cpp:1267
	virtual int AI_GetNumberOfWorldStateProps(); // shv_tgsilenthillinterface.cpp:1262
	virtual EAIActionType AI_ActionStringToEnum(const char* actionName); // shv_tgsilenthillinterface.cpp:1094
	virtual const char* AI_ActionEnumToString(int eAction); // shv_tgsilenthillinterface.cpp:1109
	virtual EAISensorType AI_SensorStringToEnum(const char* sensorName); // shv_tgsilenthillinterface.cpp:1121
	virtual const char* AI_SensorEnumToString(int eSensor); // shv_tgsilenthillinterface.cpp:1134
	virtual EAIGoalType AI_GoalStringToEnum(const char* goalName); // shv_tgsilenthillinterface.cpp:1144
	virtual const char* AI_GoalEnumToString(int eGoal); // shv_tgsilenthillinterface.cpp:1157
	virtual EAIStimulusType AI_StimulusStringToEnum(const char* string); // shv_tgsilenthillinterface.cpp:1167
	virtual const char* AI_StimulusEnumToString(int eStimType); // shv_tgsilenthillinterface.cpp:1180
}; // sizeof 0x34

extern TGSilentHillInterface g_GSilentHillInterface;
extern const char* g_envAttackNames[];

struct TConsoleCommandSpawnNew : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Spawn an IInstance"; } // FUNCTION: SHH 0x10dee360
	TConsoleCommandSpawnNew() : m_pOldCmd(0) {}
	virtual bool Execute(const TArray<TString>& args);
	TConsoleCommandSpawn* m_pOldCmd;
};

struct TConsoleCommandTest : public TConsoleCommand
{
	virtual const char* GetDescription() const { return "Stub to test/debug situational code."; } // FUNCTION: SHH 0x10dee380
	virtual bool Execute(const TArray<TString>& dArguments);
};




























inline TSilentHillOptions& TGSilentHillInterface::GetOptions()
{
	ASSERT(m_pSilentHillOptions);
	return *m_pSilentHillOptions;
}

#endif
