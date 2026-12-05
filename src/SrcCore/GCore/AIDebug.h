#ifndef AIDEBUG_H
#define AIDEBUG_H

struct TAI;
template <class T> struct TArray;
template <class K, class V> struct TMap;
struct TString;
struct TAIDebugMsg;

struct TAIObjectBase
{
	TAIObjectBase() {}
	virtual ~TAIObjectBase() {} // FUNCTION: SHH 0x105ffc60
	virtual void NotifyDatabaseRefreshed() {} // FUNCTION: SHH 0x105d8260
	virtual void RenderDebug(TAI* pAI) const {} // FUNCTION: SHH 0x105d8270
	virtual void DebugText(TArray<TString>& text, TAI* pAI) const {} // FUNCTION: SHH 0x105d8280
}; // sizeof 0x4

struct TAIDebugMgr
{
	static unsigned int m_nDebugLevelFlags;
	static unsigned int m_nRenderDebugFlags;
	static TMap<TAI*, unsigned int> m_dCloseNodeCounts;
	static TMap<TAI*, unsigned int> m_dPathCounts;
	static TMap<TAI*, unsigned int> m_dPlanCounts;
	static TMap<TAI*, unsigned int> m_dWalkableCounts;
	static void RegisterDebugRenderObject(TAIObjectBase* pObject);
	static void RegisterDebugTextObject(TAIObjectBase* pObject);
	static void UnregisterDebugRenderObject(TAIObjectBase* pObject);
	static void UnregisterDebugTextObject(TAIObjectBase* pObject);
	static void AddMessage(unsigned int debugLevel, TAI* pAI, char* category, const TString& msg, char* fileName, int lineNum);
	static void AddMessage(unsigned int debugLevel, TAI* pAI, char* category, char* pMsg, char* fileName, int lineNum);
	static void IncrementPathCounter(TAI* pAI);
	static void IncrementClosestNodesCounter(TAI* pAI);
	static void IncrementPlanCounter(TAI* pAI);
	static void IncrementWalkableCounter(TAI* pAI);
	static unsigned int GetNumClosestNodes(TAI* pAI);
	static unsigned int GetNumPaths(TAI* pAI);
	static unsigned int GetNumPlans(TAI* pAI);
	static unsigned int GetNumWalkable(TAI* pAI);
	static void Update();
	static void OnMapUnload();
	static void Initialize(unsigned int msgHashSize, char* logFileName); // aidebug.cpp:54
	static void Cleanup(); // aidebug.cpp:38
	static TString GetAIDebugSummary(); // aidebug.cpp:469
	static void RenderDebug(); // aidebug.cpp:496
	static void ClearMessages(); // aidebug.cpp:169
	static void ClearMessages(TAI* pAI); // aidebug.cpp:205
	static int GetNumMessages(TAI* pAI); // aidebug.cpp:249
	static TAIDebugMsg* GetMessages(TAI* pAI); // aidebug.cpp:278
	static void DeleteOldMessages(float fSecondsOld, TAI* pAI, unsigned int nMaxNumMessages); // aidebug.cpp:301
	static void DumpMessagesToFile(TAI* pAI); // aidebug.cpp:366
	static TString TimeAsString(__int64 time, bool bIncludeDate); // aidebug.cpp:510
protected:
	static TMap<TAI*, TAIDebugMsg*>* m_pMessageStorage;
	static char* m_logFilename;
	static TMap<void*, TAIObjectBase*> m_dDebugRenderObjects;
	static TMap<void*, TAIObjectBase*> m_dDebugTextObjects;
	static void InsertMessage(TAIDebugMsg* pMsg); // aidebug.cpp:139
};
#define AI_DEBUG_MSG(level, pAI, cat, msg) \
	if ((TAIDebugMgr::m_nDebugLevelFlags & (level)) > 0) \
		TAIDebugMgr::AddMessage((level), (pAI), (cat), (msg), __FILE__, __LINE__)

#include "StdString.h"

struct TAIDebugMsg
{
	TString m_debugMsg;
	char* m_fileName;
	char* m_category;
	int m_lineNum;
	int m_debugLevel;
	TAI* m_pAI;
	float m_fTime;
	TAIDebugMsg* m_pNext;

	TAIDebugMsg(int, TAI*, char*, char*, int);
	TAIDebugMsg(int nDebugLevel, TAI* pAI, char* category, char* msg, char* fileName, int lineNum);
	TAIDebugMsg(int nDebugLevel, TAI* pAI, char* category, const TString& msg, char* fileName, int lineNum);
	TAIDebugMsg& operator+(TString&);
};
enum EAIDebugLevelFlags
{
	AIDEBUG_FLAG_OFF = 0,
	AIDEBUG_FLAG_SHOWGENERAL = 1,
	AIDEBUG_FLAG_SHOWACTIONS = 2,
	AIDEBUG_FLAG_SHOWGOALS = 4,
	AIDEBUG_FLAG_SHOWPLANNING = 8,
	AIDEBUG_FLAG_SHOWTARGETING = 16,
	AIDEBUG_FLAG_SHOWSENSING = 32,
	AIDEBUG_FLAG_SHOWASTAR = 64,
	AIDEBUG_FLAG_DEBUGDIALOG = 128,
	AIDEBUG_FLAG_ALL = -1,
};

enum EAIDebugRenderFlags
{
	AIDEBUGRND_NONE = 0,
	AIDEBUGRND_SHOWHINTS = 1,
	AIDEBUGRND_NAVMESH = 2,
};
#endif
