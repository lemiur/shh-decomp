#ifndef EGINTERFACE_H
#define EGINTERFACE_H

enum TCrashArea {
	CRASH_UNDEFINED = 0,
	CRASH_TICK = 1,
	CRASH_RENDER = 2,
	CRASH_INIT = 3,
	CRASH_POSTRENDER = 4,
	CRASH_USER = 5,
	CRASH_FIXEDTICK = 6,
}; // sizeof 0x4

struct TCrashDataContext {
	TCrashArea m_crashArea; /* +0x000 */
	int m_crashId; /* +0x004 */
	const char* m_pCrashData; /* +0x008 */
	TCrashDataContext(TCrashArea crashArea, int crashId, const char* pCrashData); // eginterface.h:89
	TCrashDataContext(); // eginterface.h:88
}; // sizeof 0xC

struct TStaticParams;
struct TDynamicParams;
struct TIF_Math;
struct TResourceManager;
struct TStreamManager;
struct TStdContainerManager;
struct TIF_Input;
struct TCollisionInterface;
struct TGameManager;
struct TParticleSynthInterface;
struct TConsoleInterface;
struct TMapSequencer;
struct TSessionStorageManager;
namespace Sessions { struct TSessionStorageInterface; }
struct TLoadLogInterface;
struct TDebugProfile;
struct TShellInterface;
struct THavokUtilInterface;
struct TString;
struct TInstantProfiler;
struct TFunctionProfilers;
struct TSaxParserInterface;
struct TXMLPropertyArchiveHandler;
struct TMovieSubtitleManager;
struct TStringTable;
struct TLoadingTimeProfiler;
struct TTrivialMemoryPool;
struct TEInterface {
	TStaticParams* pStaticParams; /* +0x004 */
	TDynamicParams* pDynamicParams; /* +0x008 */
	TIF_Math* pMath; /* +0x00C */
	TResourceManager* pRes; /* +0x010 */
	TStreamManager* pStreamMgr; /* +0x014 */
	TStdContainerManager* pContainerMgr; /* +0x018 */
	TIF_Input* pInput; /* +0x01C */
	TCollisionInterface* pCollision; /* +0x020 */
	TGameManager* pGame; /* +0x024 */
	TParticleSynthInterface* pParticleSynth; /* +0x028 */
	TConsoleInterface* lpConsole; /* +0x02C */
	TMapSequencer* pMapSequencer; /* +0x030 */
	TSessionStorageManager* pSessionStorageManager; /* +0x034 */
	Sessions::TSessionStorageInterface* pSessionInterface; /* +0x038 */
	TLoadLogInterface* pLoadLog; /* +0x03C */
	TDebugProfile* pProfile; /* +0x040 */
	TShellInterface* pShellInterface; /* +0x044 */
	THavokUtilInterface* pHavokUtilInterface; /* +0x048 */
	TInstantProfiler* pInstantProfiler; /* +0x04C */
	TFunctionProfilers* pFunctionProfilers; /* +0x050 */
	TSaxParserInterface* pSaxParser; /* +0x054 */
	TXMLPropertyArchiveHandler* pXMLPropertySystem; /* +0x058 */
	TMovieSubtitleManager* pMovieSubtitleManager; /* +0x05C */
	TStringTable* pStringTable; /* +0x060 */
	TLoadingTimeProfiler* pLoadingProfiler; /* +0x064 */
	static char s_rgcKEYToASCII[256];
	static char s_rgcKEYToASCII_Shifted[256];
	bool bEngineMode; /* +0x068 */
	bool bSlayEd; /* +0x069 */
	bool bIgnoreExceptionMsg; /* +0x06A */
	char szCrashReportXMLFile[260]; /* +0x06B */
	const char* pLanguageString; /* +0x170 */
	TCrashDataContext context; /* +0x174 */
	TCrashDataContext saveContext; /* +0x180 */
	int tickCrashId; /* +0x18C */
	const char* pTickCrashName; /* +0x190 */
	TCrashArea tickCrashArea; /* +0x194 */
	TTrivialMemoryPool* pCinematicPool; /* +0x198 */
	void SetCrashInfo(TCrashArea area, const char* pIdentifier, int id); // eginterface.h:188
	void AssignUserCrashInfo(TCrashArea, const char*, int);
	void RestoreCrashInfo();
	static char GetASCII(unsigned char, bool);
	TCrashDataContext PushCrashDataContext(const TCrashDataContext& _context); // eginterface.h:213
	void PopCrashDataContext(const TCrashDataContext& _context); // eginterface.h:219
	TEInterface(); // eginterface.h:224
	virtual ~TEInterface(); // vtbl slot 0, eginterface.h:278
	TIF_Math* Math();
	TResourceManager* Res() { return pRes; }
	TIF_Input* Input() { return pInput; } // eginterface.h:299
	TCollisionInterface* Collision(); // eginterface.h:311
	TGameManager* Game() { return pGame; } // eginterface.h:316
	TConsoleInterface* Console(); // eginterface.h:321
	THavokUtilInterface* HavokUtil();
}; // sizeof 0x19C

struct THavokUtilInterface
{
	virtual void CreateHavokNativeFile(int type, TString, TString, bool, bool);
};

inline TCrashDataContext::TCrashDataContext() // STUB: SHH 0x1118bda0 // The reconstructed startup path does not emit the inline default crash-context constructor.
{
}

inline TCrashDataContext::TCrashDataContext(TCrashArea crashArea, int crashId, const char* pCrashData) // STUB: SHH 0x1118bdb0 // The reconstructed startup path does not emit the inline crash-context initialization helper.
	: m_crashArea(crashArea), m_crashId(crashId), m_pCrashData(pCrashData)
{
}

inline void TEInterface::SetCrashInfo(TCrashArea area, const char* pIdentifier, int id) // STUB: SHH 0x1118bdd0 // The reconstructed startup path does not emit the inline crash-info setter.
{
	context = TCrashDataContext(area, id, pIdentifier);
	saveContext = context;
}

inline TCrashDataContext TEInterface::PushCrashDataContext(const TCrashDataContext& _context) // STUB: SHH 0x1118be20 // The reconstructed startup path does not emit the inline crash-context push.
{
	TCrashDataContext oldContext = context;
	context = _context;
	return oldContext;
}

inline void TEInterface::PopCrashDataContext(const TCrashDataContext& _context) // STUB: SHH 0x1118be70 // The reconstructed startup path does not emit the inline crash-context pop.
{
	context = _context;
}

inline TEInterface::TEInterface() // STUB: SHH 0x1118bea0 // The reconstructed startup path does not emit the inline engine-interface constructor.
{
	pHavokUtilInterface = 0;
	pStaticParams = 0;
	pDynamicParams = 0;
	pLanguageString = "";
	pCinematicPool = 0;
	pMath = 0;
	pRes = 0;
	pStreamMgr = 0;
	pInput = 0;
	pCollision = 0;
	pMovieSubtitleManager = 0;
	pGame = 0;
	pLoadLog = 0;
	bSlayEd = false;
	bEngineMode = false;
	pStringTable = 0;
	bIgnoreExceptionMsg = false;
	szCrashReportXMLFile[0] = 0;
	lpConsole = 0;
	pMapSequencer = 0;
	pSessionStorageManager = 0;
	pProfile = 0;
	pShellInterface = 0;
	pInstantProfiler = 0;
	pFunctionProfilers = 0;
	pSaxParser = 0;
	pXMLPropertySystem = 0;
	pContainerMgr = 0;
	context.m_crashArea = CRASH_UNDEFINED;
	context.m_pCrashData = 0;
	pTickCrashName = 0;
}

inline TEInterface::~TEInterface() // STUB: SHH 0x1118bf40 // The reconstructed startup path does not emit the inline engine-interface destructor.
{
}

#endif
