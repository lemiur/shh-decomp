#ifndef TGCOREINTERFACE_H
#define TGCOREINTERFACE_H

#include "AIEnumValues.h"
#include "../../Slayer/Standard/StdDynArray.h"

struct TIF_Standard;
struct IObject;
struct TString;
namespace localization { struct TText; }
struct TScriptBind;
struct ICameraControlManager;
struct ICharacter;
namespace _UI { struct ILoadingScreenManager; }
struct TCBoneAnimTarget;
struct TFileName;
struct TXMLPropertyFormatter;
struct TCinEventNode;
struct TWeaponComponentBase;
template <int N> struct TBitField;
struct TGPropertyReader;
struct TScriptDef;
struct TAIConditionMgr;
struct TAIActionBase;
struct TAIGoalBase;
struct TAISensorBase;
struct TIDString;
struct TAIStateBase;
struct TAIXMLAttributeSetList;
struct TAIDB_AttributeSetRecord;
struct TAIDB_ConstantsRecord;
struct TAIActivity;
struct TAIMovementControllerBase;
struct TAIEventDef;
struct TNetworkManager;
struct TGCoreInterface
{
	static TGCoreInterface* GetGCoreInterface() { return sm_pGCoreInterface; } // tgcoreinterface.h:110
	virtual void BindPlayerToInputStream(int stream) {} // FUNCTION: SHH 0x10dedd20
	static void SetGCoreInterface(TGCoreInterface* pGCoreInterface); // tgcoreinterface.cpp:53
	static bool CoreInterfaceCreate(TIF_Standard* pIStandard); // gameentry.cpp:26
	static bool CoreInterfaceDestroy(); // gameentry.cpp:40
	virtual void GlobalPreCache(); // tgcoreinterface.cpp:59
	virtual void SortSingletonsForInit(TArray<IObject *>& dObject) {} // FUNCTION: SHH 0x10dedd30
	virtual void Init(); // tgcoreinterface.cpp:65
	virtual void InitPropertyFiles(); // tgcoreinterface.cpp:115
	virtual void DeInitPropertyFiles(); // tgcoreinterface.cpp:120
	virtual void InstanceInit(); // tgcoreinterface.cpp:87
	virtual void DeInit(); // tgcoreinterface.cpp:93
	virtual void OnMapUnload() {} // FUNCTION: SHH 0x10dedd40
	virtual void SlayEd_Init(); // tgcoreinterface.cpp:125
	virtual void SlayEd_Deinit(); // tgcoreinterface.cpp:137
	virtual void ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName); // tgcoreinterface.cpp:147
	virtual void ScriptAllocatorDeinit(TIF_Standard* pStandard); // tgcoreinterface.cpp:153
	virtual void DisplayDialogText(int thread, localization::TText, localization::TText, IObject*, int, const char*, float); // tgcoreinterface.cpp:159
	virtual void KillDialogText(); // tgcoreinterface.cpp:168
	virtual const char** GetEnvAttackNames() = 0;
	virtual unsigned int GetEnvAttackCount() = 0;
	virtual void GetScriptBindTypeNames(const char**& ppszTypeNames, int& lNumTypes) const // FUNCTION: SHH 0x10dedd50
	{
		ppszTypeNames = 0;
		lNumTypes = 0;
	}
	virtual void LevelInitScriptBind(TScriptBind& rBind) {} // FUNCTION: SHH 0x10dedd80
	virtual void InitConsole() {} // FUNCTION: SHH 0x10dedd90
	virtual ICameraControlManager* CreateCameraManager(); // tgcoreinterface.cpp:142
	virtual ICharacter* CreateCharacter(const char*) = 0;
	virtual _UI::ILoadingScreenManager* CreateLoadingScreen(); // tgcoreinterface.cpp:183
	virtual void GetRelaunchParameters(TArray<TString>& dParam, TArray<TString>& dClearParam, const TString& mapname); // tgcoreinterface.cpp:188
	virtual void GetAllBoneGroups(void* model, TArray<TCBoneAnimTarget>& dGroups); // tgcoreinterface.cpp:172
	virtual bool GetDefaultPlayerMeshPath(TFileName& aPlayerMeshFileName) { return false; } // FUNCTION: SHH 0x10dedda0
	virtual bool GetDefaultPlayerScript(TString& data) { return false; } // FUNCTION: SHH 0x10deddc0
	virtual void PlayOutroMovie() {} // FUNCTION: SHH 0x10dedde0
	virtual bool DialogTreeActive() { return false; } // FUNCTION: SHH 0x10deddf0
	virtual TCinEventNode* ConstructCustomCinEvents(TXMLPropertyFormatter& f, const char* name) { return 0; } // FUNCTION: SHH 0x10dede00
	virtual TWeaponComponentBase* ConstructCustomWeaponComponents(TXMLPropertyFormatter& f, const char* name) { return 0; } // FUNCTION: SHH 0x10dede20
	virtual TWeaponComponentBase* PrecacheCustomWeaponComponents(TXMLPropertyFormatter& f, const char* name) { return 0; } // FUNCTION: SHH 0x10dede40
	virtual const char* GetGameName() const = 0;
	virtual char* GetVersionNumber() = 0;
	virtual void UnDeadstrip(bool bAlwaysTrue); // tgcore_deadstrip.cpp:121
	virtual int ConvertStringToRank(const char* pString); // tgcoreinterface.cpp:270
	virtual const char* ConvertRankToString(int rank); // tgcoreinterface.cpp:275
	virtual unsigned int StateNameToBit(const char* StateName); // tgcoreinterface.cpp:579
	virtual unsigned int SequenceCategoryToBit(const char* pCategoryName); // tgcoreinterface.cpp:609
	virtual TString BitsToSequenceCategoryString(TBitField<96>); // tgcoreinterface.cpp:667
	virtual void PrecacheCharacters(); // tgcoreinterface.cpp:280
	virtual void UncacheCharacters(); // tgcoreinterface.cpp:325
	virtual bool SetSequencerMap(const char* pMap, int spawnIndex); // tgcoreinterface.cpp:330
	virtual void Nextmap(); // tgcoreinterface.cpp:335
	virtual void GetOnscreenDebugText(TArray<TString>& dList) {} // FUNCTION: SHH 0x10dede60
	virtual void GetGameModeNames(TArray<TString>& dModeNames, TArray<int>& dModeFlags); // tgcoreinterface.cpp:340
	virtual float GetParticleCollisionDistanceScale() { return 1.0f; } // FUNCTION: SHH 0x10dede70
	virtual void PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range); // tgcoreinterface.cpp:367
	virtual void StopGlobalRumble(const char* rumbleName); // tgcoreinterface.cpp:372
	virtual void Query_Players(TArray<IObject *>& players); // tgcoreinterface.cpp:377
	virtual TGPropertyReader* GetPropReader(int readerID); // tgcoreinterface.cpp:348
	virtual const float* QueryMemoryBudgets(bool forcePS2, bool forceXbox) { return 0; } // FUNCTION: SHH 0x10dede80
	virtual void QueryMemoryBudgets(float* pDst, bool forcePS2, bool forceXbox); // tgcoreinterface.cpp:360
	virtual void Prop_SerializeLevelProperties(TScriptDef* pScriptDef) {} // FUNCTION: SHH 0x10dedea0
	virtual TAIConditionMgr* AI_AllocateConditionManager(); // tgcoreinterface.cpp:389
	virtual TAIActionBase* AI_AllocateAction(int eAction); // tgcoreinterface.cpp:32
	virtual TAIGoalBase* AI_AllocateGoal(int eGoal); // tgcoreinterface.cpp:98
	virtual TAISensorBase* AI_AllocateSensor(int eSensor); // tgcoreinterface.cpp:129
	virtual TAIStateBase* AI_AllocateState(int eState, TIDString); // tgcoreinterface.cpp:434
	virtual void AI_PreAllocateStates(); // tgcoreinterface.cpp:454
	virtual TAIXMLAttributeSetList* AI_AllocateAttributeXmlTemplate(); // tgcoreinterface.cpp:490
	virtual TAIDB_AttributeSetRecord* AI_AllocateAttributeDBRecord(); // tgcoreinterface.cpp:495
	virtual TAIDB_ConstantsRecord* AI_AllocateConstantsRecord(); // tgcoreinterface.cpp:500
	virtual TAIActivity* AI_AllocateActivity(int eActivityType); // tgcoreinterface.cpp:163
	virtual TAIMovementControllerBase* AI_AllocateMovementController(int eController); // tgcoreinterface.cpp:154
	virtual int AI_GetNumberOfActions(); // tgcoreinterface.cpp:505
	virtual int AI_GetNumberOfSensors(); // tgcoreinterface.cpp:510
	virtual int AI_GetNumberOfGoals(); // tgcoreinterface.cpp:515
	virtual int AI_GetNumberOfCharacterClasses(); // tgcoreinterface.cpp:520
	virtual int AI_GetNumberOfStates(); // tgcoreinterface.cpp:525
	virtual int AI_GetNumberOfActivities(); // tgcoreinterface.cpp:530
	virtual int AI_GetNumberOfWorldStateProps(); // tgcoreinterface.cpp:535
	virtual void AI_GetEvents(TArray<TAIEventDef>& dEventDefs); // tgcoreinterface.cpp:540
	virtual EAIActionType AI_ActionStringToEnum(const char* actionName) { return ACTIONTYPE_INVALID; } // FUNCTION: SHH 0x10dedeb0
	virtual EAIGoalType AI_GoalStringToEnum(const char* goalName) { return GOALTYPE_INVALID; } // FUNCTION: SHH 0x10deded0
	virtual EAISensorType AI_SensorStringToEnum(const char* sensorName) { return SENSORTYPE_INVALID; } // FUNCTION: SHH 0x10dedef0
	virtual EAICharClass AI_CharacterClassStringToEnum(const char* characterClassName) { return CHARCLASS_INVALID; } // FUNCTION: SHH 0x10dedf10
	virtual EAIState AI_StateStringToEnum(const char* stateName) { return STATE_INVALID; } // FUNCTION: SHH 0x10dedf30
	virtual EAIActivityType AI_ActivityStringToEnum(const char* activityName) { return ACTIVITYTYPE_INVALID; } // FUNCTION: SHH 0x10dedf50
	virtual EAIStimulusType AI_StimulusStringToEnum(const char* stimName) { return STIMTYPE_INVALID; } // FUNCTION: SHH 0x10dedf70
	virtual EAIMovementController AI_MovementControllerStringToEnum(const char* controllerName) { return MOVEMENTCONTROLLER_INVALID; } // FUNCTION: SHH 0x10dedf90
	virtual const char* AI_ActionEnumToString(int eAction) { return ""; } // FUNCTION: SHH 0x10dedfb0
	virtual const char* AI_GoalEnumToString(int eGoal) { return ""; } // FUNCTION: SHH 0x10dedfd0
	virtual const char* AI_SensorEnumToString(int eSensor) { return ""; } // FUNCTION: SHH 0x10dedff0
	virtual const char* AI_CharacterClassEnumToString(int eCharClass) { return ""; } // FUNCTION: SHH 0x10dee010
	virtual const char* AI_StateEnumToString(int eState) { return ""; } // FUNCTION: SHH 0x10dee030
	virtual const char* AI_ActivityEnumToString(int eActivity) { return ""; } // FUNCTION: SHH 0x10dee050
	virtual const char* AI_StimulusEnumToString(int eStimType) { return ""; } // FUNCTION: SHH 0x10dee070
	virtual const char* AI_MovementControllerEnumToString(int eController) { return ""; } // FUNCTION: SHH 0x10dee090
	virtual TNetworkManager* CreateNetworkManager(); // tgcoreinterface.cpp:567
protected:
	static TGCoreInterface* sm_pGCoreInterface;
	TGPropertyReader* m_weaponPropertyReader; /* +0x004 */
	TGPropertyReader* m_ginPropertyReader; /* +0x008 */
	TArray<TArray<TAIStateBase *> > m_dStateCache; /* +0x00C */
	bool bCachedCharacters; /* +0x02C */
}; // sizeof 0x30

#endif
