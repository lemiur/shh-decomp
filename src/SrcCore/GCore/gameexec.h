#ifndef GAMEEXEC_H
#define GAMEEXEC_H

#include "StdDynArray.h"
#include "StdMathMatrix.h"
#include "StdSimple.h"
#include "Manager_Base.h"

enum TGAMESTATE
{
	TGAMESTATE_MENU = 0,
	TGAMESTATE_INVENTORY = 1,
	TGAMESTATE_GAME = 2,
}; // sizeof 0x4

struct TStartupParameters;
struct TFragReport;
struct TVector;
struct ICharacter;
struct TGameInterface;
struct TGameLaunchScreen;
struct TGameMapManager;
struct TManager_Base;
struct TManager_Object;
struct TManager_Time;
struct TDialogueEngine;
struct TNetworkManager;
struct TInteractiveMeshManager;
struct TGTool_Material;
struct TResource_Base;
struct TScriptDef;
struct IObject;
struct TConRenderOptions;
struct TGame
{
	TGame(); // gameexec.cpp:510
	~TGame(); // gameexec.cpp:637
	bool ExecFrame(float& elapsed, bool isActive); // gameexec.cpp:2519
	void Render(bool drawGame, bool bufferSwap, float elapsed); // gameexec.cpp:2957
	void RenderVersion(); // gameexec.cpp:3346
	void RenderWatermark(); // gameexec.cpp:3282
	bool LoadFirstMap(); // gameexec.cpp:4131
	bool PreCacheGlobalBegin(); // gameexec.cpp:4299
	bool PreCacheGlobalEnd(); // gameexec.cpp:4305
	bool PreCacheBegin(); // gameexec.cpp:4319
	bool PreCacheEnd(); // gameexec.cpp:4324
	bool PreMapStart(const TStartupParameters& params); // gameexec.cpp:5016
	bool PostMapStart(const TStartupParameters& params); // gameexec.cpp:5032
	void Map_QueueReset(); // gameexec.cpp:1306
	void Map_QueueChange(const char* szName); // gameexec.cpp:1313
	static void RenderSynchronize(); // gameexec.cpp:717
	bool IsInGlobalPreCache();
	static void AttemptToFreePhysicsMemory(); // gameexec.cpp:5111
	bool InitGameInstance(); // gameexec.cpp:3995
protected:
	void OutputMemoryStats(bool bOutputStats, bool bGenFragReport, bool bMapLoaded); // gameexec.cpp:1234
	void CreateLevelHeap(); // gameexec.cpp:1113
	void ResetLevelHeap(); // gameexec.cpp:1209
	bool InitDebug(); // gameexec.cpp:5142
	bool DoMapLoad(const char* szMapName, TString* pOutputMessage, bool bLog); // gameexec.cpp:4380
	void DoMapUnload(const TString& newMapName); // gameexec.cpp:1348
	void InitPersistentSystems(); // gameexec.cpp:4329
	bool m_bFirstLoad; /* +0x000 */
	bool m_bInGlobalPrecache; /* +0x001 */
	bool ShouldUseLoadingScreen(); // gameexec.cpp:4084
	bool StartLoadingScreenIfEnabled(); // gameexec.cpp:4092
	void PumpRendererForSynch(unsigned int nFrames); // gameexec.cpp:4112
	static void GameLoadLogDrawCallback(float x, float y, void* pData); // gameexec.cpp:1161
	static void LogFragReport(TFragReport* pReport); // gameexec.cpp:1156
	void Map_Clear(); // gameexec.cpp:1655
public:
	void Map_Completed() { m_status.mapCompleted = true; } // gameexec.h:193
	void NotifyRenderFrameComplete(); // gameexec.cpp:1301
	void GetCameraWorldTransform(float elapsed); // gameexec.cpp:3393
	TMatrix4* GetListenerTransform();
	int GetListenerZone();
	void ToggleInputStreams(); // gameexec.cpp:3574
	void SwapForAIStream(int inputStreamId); // gameexec.cpp:3596
	void BindPlayerToInputStream(int inputStreamId); // gameexec.cpp:3428
	void BindTargetToInputStream(int inputStreamId); // gameexec.cpp:3493
	int GetPlayerInputStreamBinding(); // gameexec.cpp:3615
	float GetGravity(); // gameexec.cpp:3662
	void GetGravity(TVector& gravity); // gameexec.cpp:3670
	float GetRandomNormalizedFloat(); // gameexec.cpp:3641
	void SetControlledCharacter(ICharacter*);
	TGAMESTATE GetGameState() { return m_eGameState; } // gameexec.h:215
	void SetGameState(TGAMESTATE newState); // gameexec.cpp:728
	unsigned int ProcessRenderFlags(); // gameexec.cpp:2890
	void CheckSoftReboot(); // gameexec.cpp:2400
	void FrameUpdate_Sound(float elapsed); // gameexec.cpp:2432
	void FrameUpdate_Input(float elapsed, bool isActive); // gameexec.cpp:1765
	static float QueryTimeScale(); // gameexec.cpp:459
	static void TimeScaleChange(void* value); // gameexec.cpp:466
	static void LightChange(void* value); // gameexec.cpp:471
	TGameInterface* m_pUI; /* +0x004 */
	TGameLaunchScreen* m_lpLaunchScreen; /* +0x008 */
	bool m_bFrozen; /* +0x00C */
	bool m_bSoundFrozen; /* +0x00D */
	bool m_bDialogFrozen; /* +0x00E */
	bool m_bMusicFrozen; /* +0x00F */
	TString m_frameCapture_name; /* +0x010 */
	int m_frameCapture_frame; /* +0x014 */
	unsigned int m_sceneVersion; /* +0x018 */
	static void OnChangeInputStream(void* lpvData); // gameexec.cpp:3678
	static void OnChangeTargetInputStream(void* lpvData); // gameexec.cpp:3683
	bool CaptureNearestAI(int inputStreamId); // gameexec.cpp:3437
	bool ReleaseAI(int inputStreamId); // gameexec.cpp:3474
	void ToggleAllAICharsFreeze(); // gameexec.cpp:3955
	static bool Static_CaptureNearestAI(int inputStreamId); // gameexec.cpp:3688
	static bool Static_ReleaseAI(int inputStreamId); // gameexec.cpp:3693
	ICharacter* GetPrimaryCharacter(); // gameexec.cpp:3509
	ICharacter* GetSecondaryCharacter(); // gameexec.cpp:3535
	ICharacter* GetSelectedPlayer(); // gameexec.cpp:3569
	static void SwapForAI(void* lpvData); // gameexec.cpp:3698
	static void ToggleStreams(void* lpvData); // gameexec.cpp:3703
	ICharacter* GetNearestCharacterToCamera(bool bGetGhostedOnly, bool bEnemiesOnly, bool bAliveOnly); // gameexec.cpp:3718
	TArray<TString *> m_dDisplayGameInfo; /* +0x01C */
	TArray<int> m_dIDDeleted; /* +0x03C */
	TGameMapManager* m_pManager_Map; /* +0x05C */
	bool m_fullFrameElapsed; /* +0x060 */
	bool m_bNoPlayer; /* +0x061 */
	bool m_bPendingMapReset; /* +0x062 */
	bool m_bPendingMapChange; /* +0x063 */
	char m_szPendingMapChange[32]; /* +0x064 */
	TArray<TManager_Base *> m_dManager; /* +0x084 */
	TManager_Object* m_pManagerObject; /* +0x0A4 */
	TManager_Time* m_pManagerTime; /* +0x0A8 */
	TDialogueEngine* m_pDialogueEngine; /* +0x0AC */
	TNetworkManager* m_pNetworkManager; /* +0x0B0 */
	TInteractiveMeshManager* m_pInteractiveMeshManager; /* +0x0B4 */
	TGTool_Material* pTool_CharMaterial; /* +0x0B8 */
	TGTool_Material* pTool_PropMaterial; /* +0x0BC */
	unsigned __int64 fpslimit_start; /* +0x0C0 */
	float m_elapsed; /* +0x0C8 */
	float m_targetLOD; /* +0x0CC */
	float m_soundScale; /* +0x0D0 */
	float m_SFXScale; /* +0x0D4 */
	float m_musicScale; /* +0x0D8 */
	float m_VoiceScale; /* +0x0DC */
	float m_prevSoundScale; /* +0x0E0 */
	float m_prevSFXScale; /* +0x0E4 */
	float m_prevMusicScale; /* +0x0E8 */
	float m_prevVoiceScale; /* +0x0EC */
	bool m_notifiedHeadphonesEnabled; /* +0x0F0 */
	bool m_relaunch; /* +0x0F1 */
	TString m_initScript; /* +0x0F4 */
	int m_initMesh; /* +0x0F8 */
	TArray<TResource_Base *> mWaveBankData; /* +0x0FC */
	TArray<TResource_Base *> mSoundBankData; /* +0x11C */
	void* mpGlobalSoundSettingsData; /* +0x13C */
	volatile bool m_bInRenderSync; /* +0x140 */ // volatile: checked by the render synchronization callback
	static void InterceptWarning(TWarningCategory category, const char* pDesc); // gameexec.cpp:3960
	static void InterceptNetLog(const char* category, const char* pDesc); // gameexec.cpp:3967
	static bool InterceptAbort(const char* pDesc); // gameexec.cpp:3971
	static void (*EngineWarning)(TWarningCategory, const char*);
	static bool (*EngineAbort)(const char*);
protected: friend struct TConsoleCommandKill; friend struct TConsoleCommandKillAll; friend struct TKillAllCheatDisplay; friend struct TKillNearestCheatDisplay; friend struct TKillAllButNearestCheatDisplay; friend struct TGameMapManager; friend struct TGameInterface;
	void UniversalInput(); // gameexec.cpp:1709
	void ForcePlanForNearestCharacterToCamera(); // gameexec.cpp:3770
	void KillNearestCharacterToCamera(bool bDeleteChar); // gameexec.cpp:3781
	void KillAllButNearestCharacterToPlayer(); // gameexec.cpp:3814
	void KillAllVisibleCharacters(); // gameexec.cpp:3872
	void WoundNearestCharacterToPlayer(); // gameexec.cpp:3913
	void SaveAllPositions(); // gameexec.cpp:3708
	void RestoreAllPositions(); // gameexec.cpp:3713
	void UnghostAllCharacters(); // gameexec.cpp:3937
	void UnghostNearestCharacterToPlayer(); // gameexec.cpp:3928
	void UpdateRenderEnabledStatus(); // gameexec.cpp:3975
	bool ReloadMap(TString& outputMessage, bool log); // gameexec.cpp:1329
	void EndFrame(bool swap, bool vsync); // gameexec.cpp:2853
	bool InMenuState() { return (m_eGameState == TGAMESTATE_INVENTORY || m_eGameState == TGAMESTATE_MENU); } // gameexec.h:345
	static bool AddSingletonsToInstanceContainer(TScriptDef* pScriptDef, int depth, void* pAppData); // gameexec.cpp:974
	static bool IncludePreCacheStep(); // gameexec.cpp:873
	void PreCacheGlobalSound(); // gameexec.cpp:897
	void PreCacheLevelSound(); // gameexec.cpp:920
	void TestLoadAllStreamGroups(); // gameexec.cpp:991
	void StartInitialStreamGroupLoading(); // gameexec.cpp:1032
	void EndInitialStreamGroupLoading(); // gameexec.cpp:1073
	void WaitForInitialStreamGroups(); // gameexec.cpp:1091
	void ShutdownSound(); // gameexec.cpp:954
	unsigned int m_levelLoadSound; /* +0x144 */
	void LoadSpecialFX(bool reload); // gameexec.cpp:746
	void PreCacheSpecialFX(); // gameexec.cpp:832
	bool m_disabledNextmap; /* +0x148 */
	TGAMESTATE m_eGameState; /* +0x14C */
	bool m_bInterceptedState; /* +0x150 */
	float m_mapElapsed; /* +0x154 */
	TGameStatus m_status; /* +0x158 */
	void* m_hndCheat; /* +0x16C */
	ICharacter* m_dummyBinding; /* +0x170 */
	IObject* m_pSelectedPlayer; /* +0x174 */
	int m_selectedIndex; /* +0x178 */
	TMatrix4 m_earMatrix; /* +0x180 */ // check alignment
	int m_listenerZone; /* +0x1C0 */
	TConRenderOptions* m_renderOptionsDirty; /* +0x1C4 */
	TArray<IObject *> m_dSingleton; /* +0x1C8 */
private:
	int unk1E8; /* +0x1E8, PC only: PostMapStart clears it */
	bool m_consoleFrozen; /* +0x1EC, X360 +0x1E8; ExecFrame and DoMapUnload use the PC offsets */
	bool m_wasCameraLocked; /* +0x1ED, X360 +0x1E9 */
}; // sizeof 0x1F0

extern TGame* gGame;
bool BootToLauncher();

struct TXMLPropertyFormatter;
// Goes through a special effects file only to load the weather textures that it names ahead of time.
struct TSpecialFXXMLPreCacher
{
	struct TWeatherTextures
	{
		virtual const char* XML_GetInstName() const; // vtbl slot 0, gameexec.cpp:782
		static const char* XML_GetName() { return "WeatherTextures"; }
		void XML_Serialize(TXMLPropertyFormatter& f); // gameexec.cpp:785
	}; // sizeof 0x4
	struct TController
	{
		TSpecialFXXMLPreCacher::TWeatherTextures* operator()(TXMLPropertyFormatter& f, const char* name) const; // gameexec.cpp:809
	}; // sizeof 0x1
	void XML_Serialize(TXMLPropertyFormatter& f); // gameexec.cpp:825
}; // sizeof 0x1

// The debug-key modifier tests (GameExec.cpp)
bool L_HoldingControl();
bool L_HoldingShift();
bool L_HoldingAlt();
bool L_QueryInputDebugMode(ICharacter* pCharacter);
struct TProfilePoly
{
	int nVertexBuffer;
	int nIndexBuffer;
	int nDrawPrimitive;
	int nDrawPrimitiveUp;
	int nDrawPrimitiveMs;
	int nClipped;
	int nLocked;

	TProfilePoly operator+(TProfilePoly& other); // stdglobal3dtypes.h:225
};
// Adds up two sets of render counters. Neither of the two is changed.
inline TProfilePoly TProfilePoly::operator+(TProfilePoly& other) // FUNCTION: SHH 0x10197d20
{
	TProfilePoly result;
	result.nVertexBuffer = nVertexBuffer + other.nVertexBuffer;
	result.nIndexBuffer = nIndexBuffer + other.nIndexBuffer;
	result.nDrawPrimitive = nDrawPrimitive + other.nDrawPrimitive;
	result.nDrawPrimitiveUp = nDrawPrimitiveUp + other.nDrawPrimitiveUp;
	result.nDrawPrimitiveMs = nDrawPrimitiveMs + other.nDrawPrimitiveMs;
	result.nClipped = nClipped + other.nClipped;
	result.nLocked = nLocked + other.nLocked;
	return result;
}
// Render statistics about textures: overdraw, memory use and switches.
struct TProfileTexture
{
	float overdraw;
	int nTextureUnit;
	int totalMemTextureUnit[4];
	int allocMemtextureUnit[4];
	int frameMemTextureUnit[4];
	int frameCountTextureUnit[4];
	int nContextSwitch[4];
	int nPaletteSwitch;
};
// Render statistics for each kind of object, such as particles or water. Nothing fills them in; all stay 0.
struct TProfileSystem
{
	int nScenePoly;
	int nSectorPoly;
	int nOtherPoly;
	TProfilePoly scene;
	TProfilePoly character;
	TProfilePoly mesh;
	TProfilePoly effects;
	TProfilePoly particles;
	TProfilePoly lighting;
	TProfilePoly shadow;
	TProfilePoly welded;
	TProfilePoly water;
	TProfilePoly other;
	TProfileTexture texture;
};

extern TProfileSystem profileInfo;

#endif
