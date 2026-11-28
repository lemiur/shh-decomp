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
	virtual void BindPlayerToInputStream(int stream); // tgcoreinterface.h:112
	static void SetGCoreInterface(TGCoreInterface* pGCoreInterface); // tgcoreinterface.cpp:53
	static bool CoreInterfaceCreate(TIF_Standard* pIStandard); // gameentry.cpp:26
	static bool CoreInterfaceDestroy(); // gameentry.cpp:40
	virtual void GlobalPreCache(); // tgcoreinterface.cpp:59
	virtual void SortSingletonsForInit(TArray<IObject *>& dObject); // tgcoreinterface.h:126
	virtual void Init(); // tgcoreinterface.cpp:65
	virtual void InitPropertyFiles(); // tgcoreinterface.cpp:115
	virtual void DeInitPropertyFiles(); // tgcoreinterface.cpp:120
	virtual void InstanceInit(); // tgcoreinterface.cpp:87
	virtual void DeInit(); // tgcoreinterface.cpp:93
	virtual void OnMapUnload(); // PC only.
	virtual void SlayEd_Init(); // tgcoreinterface.cpp:125
	virtual void SlayEd_Deinit(); // tgcoreinterface.cpp:137
	virtual void ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName); // tgcoreinterface.cpp:147
	virtual void ScriptAllocatorDeinit(TIF_Standard* pStandard); // tgcoreinterface.cpp:153
	virtual void DisplayDialogText(int thread, localization::TText, localization::TText, IObject*, int, const char*, float); // tgcoreinterface.cpp:159
	virtual void KillDialogText(); // tgcoreinterface.cpp:168
	virtual const char** GetEnvAttackNames() = 0;
	virtual unsigned int GetEnvAttackCount() = 0;
	virtual void GetScriptBindTypeNames(const char**& ppszTypeNames, int& lNumTypes) const; // tgcoreinterface.h:148
	virtual void LevelInitScriptBind(TScriptBind& rBind); // tgcoreinterface.h:149
	virtual void InitConsole(); // tgcoreinterface.h:151
	virtual ICameraControlManager* CreateCameraManager(); // tgcoreinterface.cpp:142
	virtual ICharacter* CreateCharacter(const char*) = 0;
	virtual _UI::ILoadingScreenManager* CreateLoadingScreen(); // tgcoreinterface.cpp:183
	virtual void GetRelaunchParameters(TArray<TString>& dParam, TArray<TString>& dClearParam, const TString& mapname); // tgcoreinterface.cpp:188
	virtual void GetAllBoneGroups(void* model, TArray<TCBoneAnimTarget>& dGroups); // tgcoreinterface.cpp:172
	virtual bool GetDefaultPlayerMeshPath(TFileName& aPlayerMeshFileName); // tgcoreinterface.h:160
	virtual bool GetDefaultPlayerScript(TString& data); // tgcoreinterface.h:161
	virtual void PlayOutroMovie(); // tgcoreinterface.h:163
	virtual bool DialogTreeActive(); // tgcoreinterface.h:165
	virtual TCinEventNode* ConstructCustomCinEvents(TXMLPropertyFormatter& f, const char* name); // tgcoreinterface.h:167
	virtual TWeaponComponentBase* ConstructCustomWeaponComponents(TXMLPropertyFormatter& f, const char* name); // tgcoreinterface.h:168
	virtual TWeaponComponentBase* PrecacheCustomWeaponComponents(TXMLPropertyFormatter& f, const char* name); // tgcoreinterface.h:169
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
	virtual void GetOnscreenDebugText(TArray<TString>& dList); // tgcoreinterface.h:190
	virtual void GetGameModeNames(TArray<TString>& dModeNames, TArray<int>& dModeFlags); // tgcoreinterface.cpp:340
	virtual float GetParticleCollisionDistanceScale(); // tgcoreinterface.h:194
	virtual void PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range); // tgcoreinterface.cpp:367
	virtual void StopGlobalRumble(const char* rumbleName); // tgcoreinterface.cpp:372
	virtual void Query_Players(TArray<IObject *>& players); // tgcoreinterface.cpp:377
	virtual TGPropertyReader* GetPropReader(int readerID); // tgcoreinterface.cpp:348
	virtual const float* QueryMemoryBudgets(bool forcePS2, bool forceXbox); // tgcoreinterface.h:203
	virtual void QueryMemoryBudgets(float* pDst, bool forcePS2, bool forceXbox); // tgcoreinterface.cpp:360
	virtual void Prop_SerializeLevelProperties(TScriptDef* pScriptDef); // tgcoreinterface.h:206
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
	virtual EAIActionType AI_ActionStringToEnum(const char* actionName); // tgcoreinterface.h:237
	virtual EAIGoalType AI_GoalStringToEnum(const char* goalName); // tgcoreinterface.h:238
	virtual EAISensorType AI_SensorStringToEnum(const char* sensorName); // tgcoreinterface.h:239
	virtual EAICharClass AI_CharacterClassStringToEnum(const char* characterClassName); // tgcoreinterface.h:240
	virtual EAIState AI_StateStringToEnum(const char* stateName); // tgcoreinterface.h:241
	virtual EAIActivityType AI_ActivityStringToEnum(const char* activityName); // tgcoreinterface.h:242
	virtual EAIStimulusType AI_StimulusStringToEnum(const char* stimName); // tgcoreinterface.h:243
	virtual EAIMovementController AI_MovementControllerStringToEnum(const char* controllerName); // tgcoreinterface.h:244
	virtual const char* AI_ActionEnumToString(int eAction); // tgcoreinterface.h:246
	virtual const char* AI_GoalEnumToString(int eGoal); // tgcoreinterface.h:247
	virtual const char* AI_SensorEnumToString(int eSensor); // tgcoreinterface.h:248
	virtual const char* AI_CharacterClassEnumToString(int eCharClass); // tgcoreinterface.h:249
	virtual const char* AI_StateEnumToString(int eState); // tgcoreinterface.h:250
	virtual const char* AI_ActivityEnumToString(int eActivity); // tgcoreinterface.h:251
	virtual const char* AI_StimulusEnumToString(int eStimType); // tgcoreinterface.h:252
	virtual const char* AI_MovementControllerEnumToString(int eController); // tgcoreinterface.h:253
	virtual TNetworkManager* CreateNetworkManager(); // tgcoreinterface.cpp:567
protected:
	static TGCoreInterface* sm_pGCoreInterface;
	TGPropertyReader* m_weaponPropertyReader; /* +0x004 */
	TGPropertyReader* m_ginPropertyReader; /* +0x008 */
	TArray<TArray<TAIStateBase *> > m_dStateCache; /* +0x00C */
	bool bCachedCharacters; /* +0x02C */
}; // sizeof 0x30

#endif
