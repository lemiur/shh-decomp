#ifndef ICHARACTERMANAGER_H
#define ICHARACTERMANAGER_H

#include "IEntity.h"
#include "../IInstancePtr.hpp"
#include "StdColor.h"
#include "StdDynArray.h"
#include "StdMathMatrix.h"
#include "StdString.h"

struct IAIHint;
struct ICharacter;
struct ICharacterGoto;
struct ICharacterManager;
struct ICharacterSpawnLocation;
struct IContainmentRegion;
struct ITriggerForceTarget;
struct TCharacterTemplate;
struct TColorString;
struct TSpawnEngine;
struct TSpawnLocation;
struct TTriggerThrottle;

enum ESpawnState {
	STE_DISABLED = 0,
	STE_UNTRIGGERED = 1,
	STE_NORMAL = 2,
	STE_DEFERRING = 3,
	STE_DEFFERED = 4,
	STE_SPAWN = 5,
};

enum ECharManCommand {
	CMC_PAUSE_ENGINES = 0,
	CMC_RESUME_ENGINES = 1,
	CMC_ADJUST_SHUTDOWN = 2,
};

enum ETriggerType {
	TT_TRIGGER = 0,
	TT_UNTRIGGER = 1,
};
























// A character spawned by an ICharacterManager, with the engine, template and location it came from and its
// shutdown score.
struct TManagedCharacter
{
	TManagedCharacter();
	~TManagedCharacter() {} // FUNCTION: SHH 0x1026d470
	IInstancePtr<ICharacter> m_pCharacter;
	int m_id;
	TSpawnEngine* m_engine;
	TCharacterTemplate* m_template;
	TSpawnLocation* m_location;
	float m_score;
};



// A debug text color that jumps to a brighter color and slowly fades back to a darker one.
struct TColorFlash
{
	TColorFlash() { m_lastColor = g_colorBlack; }
	~TColorFlash() {} // FUNCTION: SHH 0x1026cc40
	void Set(TRGBA& color);

	TRGBA Get() { return m_lastColor; }
	TRGBA m_lastColor;
};


// A named list of time-stamped text lines, used for the errors and events on the character manager's debug
// display.
struct TLogEngine
{
	TLogEngine() {}
	~TLogEngine() {} // FUNCTION: SHH 0x1026cc50

	void SetName(TString name) { m_name = name; }
	void Add(TString string, bool bDumpToLogFile, IObject* pObject);
	void GetColorStrings(TArray<TColorString>& dStrings, const TRGBA color, const int max, const float maxElapsed);
	int NumEntries() { return m_dEntries.Length(); }
	struct TLogEntry
	{

		TLogEntry(const TString& string, float time) { m_string = string; m_timeAdded = time; }
		TString m_string;
		float m_timeAdded;
	};
	TArray<TLogEngine::TLogEntry> m_dEntries;
	TString m_name;
};




// Picks an ID at random, with a chance in proportion to its weight.
struct TOddsEngine
{
	TOddsEngine() {}
	~TOddsEngine() {} // FUNCTION: SHH 0x1026cd80
	void RegisterOdds(float weight, int id);
	int GetRandomOddsId();
	bool Init();
	struct TOddsEntry
	{


		TOddsEntry(float weight, int id) : m_weight(weight), m_id(id) {}
		float m_weight;
		int m_id;
	};
	TArray<TOddsEngine::TOddsEntry> m_dOdds;
};

// What a character does right after it spawns: a sequence, cinematic, hint, containment region or forced
// target.
struct TPostSpawnSettings
{
	TPostSpawnSettings();
	~TPostSpawnSettings() {} // FUNCTION: SHH 0x1026ccb0
	bool ValidSettings();
	void GatherSequences(TSequenceUsageTracker* pSequences);
	void Prop_Serialize(TScriptDef* pScriptDef);
	bool InitSequence(ICharacter* pCharacter);
	bool InitGoto(ICharacter* pCharacter);
	bool InitCinematic(ICharacter* pCharacter);
	bool InitContainToRegion(ICharacter* pCharacter);
	bool InitTriggerForcedTarget(ICharacter* pCharacter);
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject);
	TString m_initialSequenceName;
	IInstancePtr<ICharacterGoto> m_pGoto;
	TString m_initialCinematic;
	IInstancePtr<IContainmentRegion> m_pContainToRegion;
	TArray<IInstancePtr<IAIHint> > m_dRandomHints;
	TArray<IInstancePtr<IContainmentRegion> > m_dRandomContainRegions;
	TArray<IInstancePtr<ITriggerForceTarget> > m_dRandomForceTargetTriggers;
	int m_iPrevHint;
	int m_iPrevRegion;
	int m_iPrevTargetTrigger;
	bool m_bDelayContainmentUntilTriggered;
};












// A command that the character manager runs when a certain object triggers or untriggers it.
struct TReceiveTriggerEvent
{
	TReceiveTriggerEvent();
	~TReceiveTriggerEvent() {} // FUNCTION: SHH 0x102734d0
	void Prop_Serialize(TScriptDef* pScriptDef);
	bool TestEvent(ICharacterManager* pManager, IObject* pEventSender, bool bTrigger);
	ETriggerType m_triggerType;
	IInstancePtr<IObject> m_pEventSender;
	ECharManCommand m_command;
	int m_minActiveCount;
	int m_maxActiveCount;
};





// Triggers an object when a spawn or kill condition is met, such as "all killed" or "5 spawned".
struct TTriggerEvent
{
	TTriggerEvent();
	~TTriggerEvent() {} // FUNCTION: SHH 0x10272b70
	void Prop_Serialize(TScriptDef* pScriptDef);





	void Reset() { m_bTriggered = false; }
	void Validate(IObject* pObject);
	bool TestTrigger(TTriggerThrottle& tt, bool bSpawned);
	bool Trigger();

	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject);
	IInstancePtr<IObject> m_pTriggerTarget;
	enum
	{
		ET_SPAWN = 0,
		ET_NSPAWN = 1,
		ET_EXHAUSTED = 2,
		ET_NKILLED = 3,
		ET_ALLKILLED = 4,
		ET_KILLED = 5,
	} m_eventType;
	ETriggerType m_triggerType;
	int m_number;
	bool m_bTriggered;
};





// Limits how many characters may spawn, live at once and how quickly they follow each other, and sends triggers
// as the counts change.
struct TTriggerThrottle
{
	TTriggerThrottle();
	~TTriggerThrottle() {} // FUNCTION: SHH 0x1026cd60
	void Prop_Serialize(TScriptDef* pScriptDef);
	void Validate(IObject* pObject);
	void TestTriggers(bool bSpawned);
	void IncSpawned();
	void IncKilled();
	void Reset();





	// Returns true if no spawn is allowed now: the total is used up, too many are alive, or the last spawn is
	// too recent.
	bool Blocked() { return Exhausted() || MaxAlive() || TimeLocked(); } // FUNCTION: SHH 0x1026cda0
	bool Exhausted() { return m_maxToSpawn > 0 && m_spawned == m_maxToSpawn; }
	bool TimeLocked();
	bool MaxAlive() { return m_maxAliveAtOnce > 0 && NumAlive() >= m_maxAliveAtOnce; }
	bool AllKilled() { return m_maxToSpawn > 0 && m_killed == m_maxToSpawn; }
	int NumSpawned() { return m_spawned; }
	int NumKilled() { return m_killed; }
	int NumAlive() { return m_spawned - m_killed; }
	TString GetDebugString();

	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject);
	int m_maxToSpawn;
	int m_maxAliveAtOnce;
	float m_minSpawnTime;
	float m_lastSpawnTime;
	int m_spawned;
	int m_killed;
	int m_triggersSent;
	TArray<TTriggerEvent> m_dEvents;
};









// A place where characters can appear, with its own rules, spawn limits and post-spawn settings.
struct TSpawnLocation
{
	TSpawnLocation();
	~TSpawnLocation();
	void Init(ICharacterManager* pManager, int index);
	void Prop_Serialize(TScriptDef* pScriptDef);

	void Reset() { m_triggerThrottle.Reset(); }
	void IncSpawned() { m_triggerThrottle.IncSpawned(); }
	void IncKilled() { m_triggerThrottle.IncKilled(); }
	bool InitSequence(ICharacter* pCharacter) { return m_postSpawnSettings.InitSequence(pCharacter); }
	bool InitGoto(ICharacter* pCharacter) { return m_postSpawnSettings.InitGoto(pCharacter); }
	bool InitCinematic(ICharacter* pCharacter) { return m_postSpawnSettings.InitCinematic(pCharacter); }
	bool InitContainToRegion(ICharacter* pCharacter) { return m_postSpawnSettings.InitContainToRegion(pCharacter); }
	bool Blocked(bool bSpecificListed) { return m_bDisabled || m_triggerThrottle.Blocked() || (!bSpecificListed && m_bOnlyUseIfSpecific); } // FUNCTION: SHH 0x1026ce60
	bool TestTemplate(TCharacterTemplate* pTemplate, bool bOnlyUseExclusiveCharacter, bool bSpawnOnscreenOK);
	TMatrix4& GetMat() { return m_mat; }
	float CalcDistanceToPoint(TVector& pos);
	float GetDistanceToPoint() { return m_distanceToPoint; }
	int GetClosetindex() { return m_nextClosestIndex; }
	void SetClosestIndex(int index) { m_nextClosestIndex = index; }
	void GetDebugStrings(TArray<TColorString>& dStrings);

	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject);
	IInstancePtr<ICharacter> m_exclusiveCharacter;
	bool m_canSpawnOnscreen;
	bool m_bOnlyUseIfSpecific;
	TTriggerThrottle m_triggerThrottle;
	TPostSpawnSettings m_postSpawnSettings;
	TMatrix4 m_mat;
	TCharacterTemplate* m_specificTemplate;
	int m_nextClosestIndex;
	float m_distanceToPoint;
	float m_spawnDistance;
	bool m_bDisabled;
	ICharacterManager* m_manager;
	ESpawnState m_lastState;
	TColorFlash m_colorFlash;
	TLogEngine m_errors;
	int m_numId;
	IInstancePtr<IObject> m_pTriggerWhenSpawned;
};











// A character to make copies of. It keeps that character's saved properties, so that each new one starts with
// the same settings.
struct TCharacterTemplate
{
	TCharacterTemplate();
	~TCharacterTemplate();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void SerializeProperties(TArchive& aArchive);
	bool Init(ICharacterManager* pManager, int index);
	void PreCache();


	void Reset() { m_triggerThrottle.Reset(); }
	bool Blocked() { return m_bDisabled || m_triggerThrottle.Blocked(); }
	ICharacter* Spawn(TSpawnLocation* pLocation);
	void IncSpawned() { m_triggerThrottle.IncSpawned(); }
	void IncKilled() { m_triggerThrottle.IncKilled(); }
	bool InitSequence(ICharacter* pCharacter) { return m_postSpawnSettings.InitSequence(pCharacter); }
	bool InitGoto(ICharacter* pCharacter) { return m_postSpawnSettings.InitGoto(pCharacter); }
	bool InitCinematic(ICharacter* pCharacter) { return m_postSpawnSettings.InitCinematic(pCharacter); }
	bool InitContainToRegion(ICharacter* pCharacter) { return m_postSpawnSettings.InitContainToRegion(pCharacter); }
	void GetDebugStrings(TArray<TColorString>& dStrings);
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject);
	IInstancePtr<ICharacter> m_pCharacter;
	TTriggerThrottle m_triggerThrottle;
	TPostSpawnSettings m_postSpawnSettings;
	bool m_bDisabled;
	unsigned char* m_pTemplateData;
	int m_nTemplateSize;
	TTypeInfoPrim m_nRuntimeID;
	ICharacterManager* m_manager;
	ESpawnState m_lastState;
	TColorFlash m_colorFlash;
	TLogEngine m_errors;
};









// Decides when to spawn, how many, and which template and location to use. A manager can run several engines
// side by side.
struct TSpawnEngine
{
	TSpawnEngine();
	~TSpawnEngine();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void Init(ICharacterManager* pManager, int index);
	void Reset();
	void Tick(float totalElapsed, bool bJustUpdateState);
	int Spawn(bool bFirstTime, unsigned int numToSpawn);



	bool Blocked() { return m_triggerThrottle.Blocked(); }
	void IncSpawned() { m_triggerThrottle.IncSpawned(); }
	void IncKilled() { m_triggerThrottle.IncKilled(); }
	bool InitSequence(ICharacter* pCharacter) { return m_postSpawnSettings.InitSequence(pCharacter); }
	bool InitGoto(ICharacter* pCharacter) { return m_postSpawnSettings.InitGoto(pCharacter); }
	bool InitCinematic(ICharacter* pCharacter) { return m_postSpawnSettings.InitCinematic(pCharacter); }
	bool InitContainToRegion(ICharacter* pCharacter) { return m_postSpawnSettings.InitContainToRegion(pCharacter); }
	bool InitTriggerForcedTarget(ICharacter* pCharacter) { return m_postSpawnSettings.InitTriggerForcedTarget(pCharacter); }
	bool Trigger(IObject* pSender);
	bool UnTrigger(IObject* pSender);
	bool IsTriggerValid(IObject* pSender);
	void GetDebugStrings(TArray<TColorString>& dStrings);
	TCharacterTemplate* GetTemplateUsingIndex(int index);
	int NumTemplates();
	TSpawnLocation* GetLocationUsingIndex(int index);
	int NumLocations();
	int SortLocationsByDistanceToPlayer();
	int GetNextClosestLocationIndex(int currentIndex);
	int FindClosest(int closest);
	void ConvertLocationPointersToIndices(ICharacterSpawnLocation* object, int index);

	void ClearSpecificSpawnLocations() { m_dSpecificLocationIndices.Clear(); }
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject, int count, int index);
	float m_startDelay;
	float m_minElapsedTime;
	float m_maxElapsedTime;
	int m_numberToSpawnFirst;
	int m_numberToSpawnSubsequent;
	bool m_bOnlySpawnEveryTrigger;
	TArray<IInstancePtr<IObject> > m_dSpecificTriggerSenders;
	float m_nextLocationWeight;
	float m_randomLocationWeight;
	float m_closestLocationWeight;
	bool m_onlyUseExclusiveCharacter;
	TArray<IInstancePtr<ICharacterSpawnLocation> > m_dSpecificCharacterLocations;
	float m_nextTemplateWeight;
	float m_randomTemplateWeight;
	TArray<IInstancePtr<ICharacter> > m_dSpecificCharacters;
	TTriggerThrottle m_triggerThrottle;
	TPostSpawnSettings m_postSpawnSettings;
	TArray<int> m_dSpecificLocationIndices;
	TArray<int> m_dSpecificTemplateIndices;
	int m_lastUsedLocationIndex;
	int m_lastUsedTemplateIndex;
	ICharacterManager* m_manager;
	TOddsEngine m_characterOdds;
	TOddsEngine m_locationOdds;
	int m_deferred;
	float m_nextSpawnTime;
	int m_triggerReceivedCount;
	bool m_bTriggered;
	bool m_bDisabled;
	int m_specificLocationCount;
	ESpawnState m_lastState;
	TColorFlash m_colorFlash;
	TLogEngine m_errors;
};

















// Spawns and looks after groups of enemies or other characters. Its engines choose from its templates and
// locations; it tracks who is alive, sends triggers on the way and shuts down surplus characters to limit how
// many are active.
struct ICharacterManager : public IEntity
{
	INSTANCE_DECLARE(ICharacterManager, IEntity, true) // FUNCTION: SHH 0x1026d310 // FUNCTION: SHH 0x1026d340 // FUNCTION: SHH 0x1026d3d0 // FUNCTION: SHH 0x1026d400 // FUNCTION: SHH 0x1026d420
	ICharacterManager();
	virtual ~ICharacterManager();
	virtual bool Init();
	void Reset();
	virtual void InitInLevel();
	virtual void PreCache();
	virtual void Tick(const TGTickParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Prop_Serialize();
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void ReceiveMessage(TTriggerMessage* pMessage);
	virtual void QueryMessages(TArray<TString>& dMessageList);
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);










	void IncSpawned() { m_triggerThrottle.IncSpawned(); }
	void IncKilled() { m_triggerThrottle.IncKilled(); }
	bool Blocked() { return m_triggerThrottle.Blocked(); }
	int FindCharacter(int id);
	void AddCharacter(ICharacter* pCharacter, TCharacterTemplate* pTemplate, TSpawnLocation* pLocation, TSpawnEngine* pEngine);
	void RemoveCharacter(unsigned int index);
	void GetSpawnedCharacters(TArray<unsigned int>& dChars);
	int FindTemplateIndexUsingCharacter(ICharacter* pCharacter);
	TCharacterTemplate* GetTemplateUsingIndex(int index);

	int NumTemplates() { return m_dCharacterTemplates.Length(); }
	void ClearSpawnLocations();
	void AddSpawnLocation(ICharacterSpawnLocation* object, TSpawnLocation& location);
	TSpawnLocation* GetLocationUsingIndex(int index);

	int NumLocations() { return m_dSpawnLocations.Length(); }
	int SortLocationsByDistanceToPlayer();
	int GetNextClosestLocationIndex(int currentIndex) { return m_dSpawnLocations[currentIndex].GetClosetindex(); }
	int FindTemplateIndex(TCharacterTemplate* pTemplate);
	int FindLocationIndex(TSpawnLocation* pLocation);
	int FindEngineIndex(TSpawnEngine* pEngine);
	void ReceiveCommand(ECharManCommand command, float minActive, float maxActive);
	float ScoreCharacter(ICharacter* pCharacter);
	void UpdateList();
	void ShutdownList();
	void GetDebugStrings(TArray<TColorString>& dStrings);





	bool Active() { return m_bTriggered; }
	bool UnTriggered() { return m_bUnTriggered; }
	float GetTotalElapsed() { return m_elapsed; }
	virtual void Ghost();
	virtual void UnGhost();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);

protected:
	enum
	{
		UTT_DESTROY_RESET = 0,
		UTT_RELEASE_RESET = 1,
	} m_UnTriggerType;
	bool m_bTriggered;
	bool m_bUnTriggered;
	bool m_bExecuting;
	bool m_bEnginesPaused;
	bool m_bSortedLocationsThisTick;
	bool m_bPaused;
	int m_closestLocationIndex;
	int m_messageRecieved;
	float m_elapsed;
	int m_minActiveCount;
	int m_maxActiveCount;
	TArray<TSpawnEngine> m_dSpawnEngines;
	TArray<TSpawnLocation> m_dSpawnLocations;
	TArray<TCharacterTemplate> m_dCharacterTemplates;
	TArray<TManagedCharacter> m_dManagedCharacters;
	TArray<TReceiveTriggerEvent> m_dReceiveTriggerEvents;
	TTriggerThrottle m_triggerThrottle;
	TLogEngine m_events;
	TLogEngine m_errors;
	void OnMessageRestart();
	void OnMessagePause();
	void OnMessageReset();
	void OnMessageDestroy();
};






// The editor object that marks a spawn location. AddDataToManager() copies its data into the linked
// ICharacterManager; the object itself should be stripped at export, and its Init() fails.
struct ICharacterSpawnLocation : public IEntity
{
	INSTANCE_DECLARE(ICharacterSpawnLocation, IEntity, true) // FUNCTION: SHH 0x1026ced0 // FUNCTION: SHH 0x1026cf00 // FUNCTION: SHH 0x1026cf90 // FUNCTION: SHH 0x1026cfc0 // FUNCTION: SHH 0x1026cfe0
	ICharacterSpawnLocation();
	virtual ~ICharacterSpawnLocation();
	virtual bool Init();
	virtual void Prop_Serialize();
	void AddDataToManager();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);

	IInstancePtr<ICharacterManager> m_manager;
	TSpawnLocation m_data;
};

extern TLogEngine* g_logEventEngine;
extern TLogEngine* g_logErrorEngine;
extern const char* g_strTriggerType[];
extern const char* g_strEventType[];
extern const char* g_strTriggerCommand[];
extern TRGBA g_spawnDebugColors[];
#endif
