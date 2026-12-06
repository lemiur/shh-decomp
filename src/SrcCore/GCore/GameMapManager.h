#ifndef GAMEMAPMANAGER_H
#define GAMEMAPMANAGER_H

#include "StdDynArray.h"
#include "StdMathMatrix.h"
#include "StdString.h"
#include "StdTimer.h"

struct TStdFileHandle;
struct TPerformanceTracker
{
	TPerformanceTracker(); // gamemapmanager.cpp:324
	void Frame(float elapsed); // gamemapmanager.cpp:342
	void LogOutput(); // gamemapmanager.cpp:477
	void SetCameraFrame(int newFrameNumber); // gamemapmanager.cpp:639
	struct TNode
	{
		unsigned short m_averageFPS; /* +0x000 */
		unsigned short m_charCount; /* +0x002 */
		float m_timerTimes[TTimerManagerContext::TIMER_GROUP_COUNT]; /* +0x004 */ // PC has 16 timer groups.
		float m_elapsedTime; /* +0x044 */
		unsigned int m_numPolysNoShadow; /* +0x048 */
		unsigned int m_numPolysWithShadow; /* +0x04C */
		unsigned int m_numLights; /* +0x050 */
		unsigned int m_numStaticGeometriesNoShadow; /* +0x054 */
		unsigned int m_numDynamicGeometriesNoShadow; /* +0x058 */
		unsigned int m_numStaticGeometriesWithShadow; /* +0x05C */
		unsigned int m_numDynamicGeometriesWithShadow; /* +0x060 */
		unsigned int m_frameNumber; /* +0x064 */
	}; // sizeof 0x68
protected:
	bool enabled; /* +0x000 */
	bool alreadyLogged; /* +0x001 */
	float dFrameTime[256]; /* +0x004 */
	int nFrameTime; /* +0x404 */
	float accumulateElapsed; /* +0x408 */
	float timeUnderTarget; /* +0x40C */
	float timeAboveTarget; /* +0x410 */
	TArray<TPerformanceTracker::TNode> dNode; /* +0x414 */
	unsigned int m_frameNumber; /* +0x434 */
	const TStdFileHandle* m_cameraFileHandle; /* +0x438 */
	bool m_bCameraOutputReady; /* +0x43C */
	int m_randomID; /* +0x440 */
	bool m_firstLog; /* +0x444 */
	float m_timeSinceLastNode; /* +0x448 */
	TMatrix4 m_oldCameraMatrix; /* +0x450 */ // check alignment
	bool m_cameraControled; /* +0x490 */
private:
	void SetCameraOutput(); // gamemapmanager.cpp:615
}; // sizeof 0x4A0
struct IInstance;
struct TFileName;
struct IObject;
struct TGame;
struct ISectorInfo;
struct ILevelProperties;
struct TGameMapManager
{
	TGameMapManager(); // gamemapmanager.cpp:764
	~TGameMapManager(); // gamemapmanager.cpp:778
	void ManageMap_SetInstances(TArray<IInstance *>& dInstance); // gamemapmanager.cpp:782
	void ManageMap_Initialize(const TFileName& mapName); // gamemapmanager.cpp:897
	void ManageMap_ReInitialize(); // gamemapmanager.cpp:1117
	void ManageMap_ResetPersistentObject(IObject* pPersistent); // gamemapmanager.cpp:1147
	void ManageMap_Free(); // gamemapmanager.cpp:1163
	bool Query_Name(TString& name) { name = m_name; return m_isValid; } // gamemapmanager.h:105
	bool Query_IsValid() { return m_isValid; } // gamemapmanager.h:106
	bool Queue_MapChange(const TString& _name, bool persistItems, bool persistHealth, const TString& message, bool ignoreSequencer); // gamemapmanager.cpp:1198
	bool Queue_MainMenu(); // gamemapmanager.cpp:1257
	void Frame_Finalize(TGame* pGame); // gamemapmanager.cpp:1264
	void LogLoad(); // gamemapmanager.cpp:1397
	static bool IncludePreCacheStep(); // gamemapmanager.cpp:1668
	static void PreCacheGlobalSpecialCases(); // gamemapmanager.cpp:1754
	static void PreCacheLevelSpecialCases(TString); // gamemapmanager.cpp:1686
	ISectorInfo* GetSectorInfo(int indexSector) { if (indexSector < 0 || indexSector >= m_dSectorInfo.Length() || !m_dSectorInfo[indexSector]) return 0; return m_dSectorInfo[indexSector]; } // gamemapmanager.h:119 // FUNCTION: SHH 0x102498e0
	bool IsReinitializing() { return m_bReinitializing; } // gamemapmanager.h:121
	TPerformanceTracker m_performanceTracker; /* +0x000 */ // check alignment (holds TMatrix4)
	TArray<ISectorInfo *> m_dSectorInfo; /* +0x4A0 */
	ILevelProperties* m_pLevelProperties; /* +0x4C0 */
	bool m_fJustLoadedMap; /* +0x4C4 */
	bool m_sameMap; /* +0x4C5 */
protected: friend struct TGame; // TGame::GetCameraWorldTransform reads m_isValid directly.
	bool m_isValid; /* +0x4C6 */
	TString m_name; /* +0x4C8 */
	bool m_queueMainMenu; /* +0x4CC */
	bool m_queueMapChange; /* +0x4CD */
	TString m_queueMapChangeName; /* +0x4D0 */
	TString m_loadMessage; /* +0x4D4 */
	bool m_debugNextmap; /* +0x4D8 */
	bool m_bReinitializing; /* +0x4D9 */
	struct TLoadTimer
	{
		IObject* pObject; /* +0x000 */
		float elapsed; /* +0x004 */
	}; // sizeof 0x8
	TArray<TGameMapManager::TLoadTimer> m_dLoadTimeMesh; /* +0x4DC */
	void Console_Save(); // gamemapmanager.cpp:1382
	static int SortTimer(const TGameMapManager::TLoadTimer* p1, const TGameMapManager::TLoadTimer* p2); // gamemapmanager.cpp:1388
	TArray<IInstance *> m_tempInstances; /* +0x4FC */
}; // sizeof 0x520

struct TXMLPropertyFormatter;

struct TSurfacePropsPreCacher
{
	struct TBasePropertyGroupPreCache
	{
		virtual const char* XML_GetInstName() const; // vtbl slot 0, gamemapmanager.cpp:1592
		static const char* XML_GetName() { return "BasePropGroup"; } // gamemapmanager.cpp:1592
		struct THavokFacePropertyPreCache
		{
			virtual const char* XML_GetInstName() const; // vtbl slot 0, gamemapmanager.cpp:1596
			static const char* XML_GetName() { return "HavokFaceProp"; } // gamemapmanager.cpp:1596
			void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1599
		}; // sizeof 0x4
		struct TBasePropertyControllerPreCache
		{
			TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache* operator()(TXMLPropertyFormatter& f, const char* name) const; // gamemapmanager.cpp:1627
		}; // sizeof 0x1
		TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache::THavokFacePropertyPreCache *> tempArray; /* +0x004 */
		void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1635
		~TBasePropertyGroupPreCache(); // gamemapmanager.cpp:1640
	}; // sizeof 0x24
	struct TPropertyGroupControllerPreCache
	{
		TSurfacePropsPreCacher::TBasePropertyGroupPreCache* operator()(TXMLPropertyFormatter& f, const char* name) const; // gamemapmanager.cpp:1648
	}; // sizeof 0x1
	TArray<TSurfacePropsPreCacher::TBasePropertyGroupPreCache *> tempArray; /* +0x000 */
	void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1656
	~TSurfacePropsPreCacher(); // gamemapmanager.cpp:1661
}; // sizeof 0x20
struct TGameDecalsXMLPreCacher
{
	struct TSurface
	{
		virtual const char* XML_GetInstName() const; // vtbl slot 0, gamemapmanager.cpp:1431
		static const char* XML_GetName() { return "Surface"; }
		void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1434
	}; // sizeof 0x4
	struct TSurfaceController
	{
		TGameDecalsXMLPreCacher::TSurface* operator()(TXMLPropertyFormatter& f, const char* name) const; // gamemapmanager.cpp:1452
	}; // sizeof 0x1
	struct TGenericDecalTemplate
	{
		virtual const char* XML_GetInstName() const; // vtbl slot 0, gamemapmanager.cpp:1464
		static const char* XML_GetName() { return "GenericDecalTemplate"; }
		TArray<TGameDecalsXMLPreCacher::TSurface *> tempArray; /* +0x004 */
		void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1468
		~TGenericDecalTemplate(); // gamemapmanager.cpp:1473
	}; // sizeof 0x24
	struct TGenericDecalTemplateController
	{
		TGameDecalsXMLPreCacher::TGenericDecalTemplate* operator()(TXMLPropertyFormatter& f, const char* name) const; // gamemapmanager.cpp:1481
	}; // sizeof 0x1
	TArray<TGameDecalsXMLPreCacher::TGenericDecalTemplate *> tempProjTemplates; /* +0x000 */
	void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1493
	~TGameDecalsXMLPreCacher(); // gamemapmanager.cpp:1498
}; // sizeof 0x20
struct TProjectilePreCacher
{
	struct TPrimaryBlast
	{
		void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1508
	}; // sizeof 0x1
	struct TExplosiveInfo
	{
		void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1520
	}; // sizeof 0x1
	struct TRoundInformation
	{
		void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1530
	}; // sizeof 0x1
	struct TWPTemplate
	{
		virtual const char* XML_GetInstName() const; // vtbl slot 0, gamemapmanager.cpp:1553
		static const char* XML_GetName() { return "WPTemplate"; }
		void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1556
	}; // sizeof 0x4
	struct TWPTemplateController
	{
		TProjectilePreCacher::TWPTemplate* operator()(TXMLPropertyFormatter& f, const char* name) const; // gamemapmanager.cpp:1565
	}; // sizeof 0x1
	TArray<TProjectilePreCacher::TWPTemplate *> tempProjTemplates; /* +0x000 */
	void XML_Serialize(TXMLPropertyFormatter& f); // gamemapmanager.cpp:1577
	~TProjectilePreCacher(); // gamemapmanager.cpp:1583
}; // sizeof 0x20

#endif
