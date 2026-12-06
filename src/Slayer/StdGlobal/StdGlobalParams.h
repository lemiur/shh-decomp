#ifndef STDGLOBALPARAMS_H
#define STDGLOBALPARAMS_H

#include "../Standard/StdString.h"

struct TIF_Math;
struct TEngineGameDataShare;
// The PC layout. The PC build adds the members named after their TGameManager::AddConstants strings (relaunch,
// the reload* video settings, ignoreAborts, GoToLauncherOnCrash, ExitAfterLoad, the totallySweetHack_Cam* flags);
// those names are taken from the constant strings, not recorded. The X360 prototype's vidRes and
// autoDownResTextures are not in the PC struct (autoDownResTextures moved to TDynamicParams::AutoDownResTextures).
struct TStaticParams {
	TString rootDir; /* +0x000 */
	TString rpeCopyDir; /* +0x004 */
	TString strRenderDriver; /* +0x008 */
	TString strLevelName; /* +0x00C */
	TString strLoadingParams; /* +0x010 */
	TString strOutroMovie; /* +0x014 */
	TString pSound3DDevice; /* +0x018 */
	TString executableName; /* +0x01C */
	TString profile; /* +0x020 */
	TString execParams; /* +0x024 */
	TString strLoadingScreenXmlName; /* +0x028 */
	TString strLoadingScreenTip; /* +0x02C */
	bool strippedGraphics; /* +0x030 */
	bool relaunch; /* +0x031 */
	int reloadVidResWidth; /* +0x034 */
	int reloadVidResHeight; /* +0x038 */
	int reloadRefresh; /* +0x03C */
	bool reloadFullScreen; /* +0x040 */
	bool reloadLowQualityShaders; /* +0x041 */
	TString globalVariables; /* +0x044 */
	TString savedPickups; /* +0x048 */
	TString equippedPickup; /* +0x04C */
	float playerHealth; /* +0x050 */
	bool remoteDebug; /* +0x054 */
	bool disableMoviePlayer; /* +0x055 */
	bool killMovieWhenLoadingDone; /* +0x056 */
	bool allowUserSkipMovie; /* +0x057 */
	bool allowGameSkipMovie; /* +0x058 */
	TString movie_listPlayed; /* +0x05C */
	bool movie_firstTime; /* +0x060 */
	bool playLicenseMovie; /* +0x061 */
	bool detectDirectLaunch; /* +0x062 */
	bool logStaticManagerMeshes; /* +0x063 */
	bool disableKatmai; /* +0x064 */
	bool fullScreen; /* +0x065 */
	bool soundEnabled; /* +0x066 */
	bool audioDiagnosticsEnabled; /* +0x067 */
	bool dialogueEnabled; /* +0x068 */
	int antiAlias; /* +0x06C */
	int costumeIndex; /* +0x070 */
	bool quit; /* +0x074 */
	bool vsync; /* +0x075 */
	bool logBones; /* +0x076 */
	bool secretSwitch; /* +0x077 */
	bool forceBumpMapping; /* +0x078 */
	bool forceVolumeTextures; /* +0x079 */
	bool noLog; /* +0x07A */
	bool logLock; /* +0x07B */
	bool logAnims; /* +0x07C */
	bool logResourceLocks; /* +0x07D */
	bool logSounds; /* +0x07E */
	bool genBinaryXML; /* +0x07F */
	bool forceGenBinaryXML; /* +0x080 */
	bool enableBinaryXML; /* +0x081 */
	bool rebootBetweenLevels; /* +0x082 */
	bool debugAnims; /* +0x083 */
	bool disableMemoryImages; /* +0x084 */
	bool enableStreaming; /* +0x085 */
	bool emulateStreaming; /* +0x086 */
	bool testLoadAllStreamGroups; /* +0x087 */
	bool measureStreamingUsage; /* +0x088 */
	float streamingMemoryScale; /* +0x08C */
	float streamingGlobalBudget; /* +0x090 */
	bool useLetterbox; /* +0x094 */
	bool useWidescreen; /* +0x095 */
	bool stepVisemes; /* +0x096 */
	bool disableFacialAnimation; /* +0x097 */
	bool disableSunlight; /* +0x098 */
	bool disableBlendShapes; /* +0x099 */
	int skipFirstTextureMIP; /* +0x09C */
	bool convertTriStripsIntoTriLists; /* +0x0A0 */
	int highResolutionScreenshotScale; /* +0x0A4 */
	bool disableVSync; /* +0x0A8 */
	int multiplayerMode; /* +0x0AC */
	bool disableDefaultPlayerSpawn; /* +0x0B0 */
	bool logPackets; /* +0x0B1 */
	TString screenFadeColor; /* +0x0B4 */
	float screenFadeTime; /* +0x0B8 */
	TString gameName; /* +0x0BC */
	int spawnIndex; /* +0x0C0 */
	int playerMesh; /* +0x0C4 */
	int preferredWindowRes; /* +0x0C8 */
	int preferredFullscreenRes; /* +0x0CC */
	int preferredBitDepth; /* +0x0D0 */
	int idxMemoryUnit; /* +0x0D4 */
	int idxController; /* +0x0D8 */
	int variations; /* +0x0DC */
	int cheatsEnabled; /* +0x0E0 */
	int resurrected; /* +0x0E4 */
	int maxActiveCharacter; /* +0x0E8 */
	int checkpoint; /* +0x0EC */
	int fullAmmo; /* +0x0F0 */
	int SpecialDemoMode; /* +0x0F4 */
	float timeSinceInput; /* +0x0F8 */
	TString levelName; /* +0x0FC */
	TString toolDesc; /* +0x100 */
	TString toolData; /* +0x104 */
	TString strPlayerName; /* +0x108 */
	TString sessionName; /* +0x10C */
	TString objective; /* +0x110 */
	TString strPreviousLevelName; /* +0x114 */
	TString resourceManagerLoad; /* +0x118 */
	TString packfileName; /* +0x11C */
	TString display; /* +0x120 */
	bool loadPersistentData; /* +0x124 */
	bool bLoadInventory; /* +0x125 */
	bool bResetHealth; /* +0x126 */
	bool inToolMode; /* +0x127 */
	bool disableNPC; /* +0x128 */
	bool cutScene; /* +0x129 */
	bool minimizeWarnings; /* +0x12A */
	bool ignoreAborts; /* +0x12B */
	bool warnCategories[11]; /* +0x12C */
	bool logLoad; /* +0x137 */
	bool logClassUsage; /* +0x138 */
	int precacheCharacters; /* +0x13C */
	int precacheWeapons; /* +0x140 */
	bool delayInit; /* +0x144 */
	bool assertScriptErrors; /* +0x145 */
	bool dumpStrings; /* +0x146 */
	bool makePrecacheItemsList; /* +0x147 */
	bool usePrecacheItemsList; /* +0x148 */
	bool dumpData; /* +0x149 */
	bool logTransitions; /* +0x14A */
	bool bindAllAnims; /* +0x14B */
	bool optionalSequences; /* +0x14C */
	bool logMemory; /* +0x14D */
	bool logFramerate; /* +0x14E */
	bool logPS2emissionMesh; /* +0x14F */
	bool logXML; /* +0x150, the "logmemorystats" constant */
	bool logMaterialDescriptors; /* +0x151 */
	bool preserveLogFile; /* +0x152 */
	bool GoToLauncherOnCrash; /* +0x153 */
	bool noControl; /* +0x154 */
	bool cinematicCaptureMode; /* +0x155 */
	bool ExitAfterLoad; /* +0x156 */
	float cinematicCaptureFrameTime; /* +0x158 */
	int cinematicCaptureScreenHeight; /* +0x15C */
	int nextmap; /* +0x160 */
	TIF_Math* pMathLib; /* +0x164 */
	TEngineGameDataShare* pDataShare; /* +0x168 */
	bool preserveBackBuffer; /* +0x16C */
	bool allowSkippableLevelIntroMovies; /* +0x16D */
	bool useSelectScreen; /* +0x16E */
	bool logMusic; /* +0x16F */
	TString spawnEntities; /* +0x170 */
	TString strLanguage; /* +0x174 */
	int debugInputStream1; /* +0x178 */
	int debugInputStream2; /* +0x17C */
	int setPackMode; /* +0x180 */
	TString createPakMode; /* +0x184 */
	bool createGlobalPak; /* +0x188 */
	bool exitBeforePaks; /* +0x189 */
	const char* pVersion_Name; /* +0x18C */
	const char* pVersion_SubString; /* +0x190 */
	int version_major; /* +0x194 */
	int version_minor; /* +0x198 */
	float attractTriggerTime; /* +0x19C */
	float demoTimeout; /* +0x1A0 */
	float demoTimeTotal; /* +0x1A4 */
	bool autoSave; /* +0x1A8 */
	bool toShellWhenDone; /* +0x1A9 */
	unsigned int restrictorSeed; /* +0x1AC */
	TString loadScreenPrefix; /* +0x1B0 */
	bool useDirectInputAPI; /* +0x1B4 */
	bool useLiveMode; /* +0x1B5 */
	float objRampLow; /* +0x1B8 */
	float objRampHigh; /* +0x1BC */
	float tileRampLow; /* +0x1C0 */
	float tileRampHigh; /* +0x1C4 */
	float objLightFactor; /* +0x1C8 */
	float tileLightFactor; /* +0x1CC */
	int minFileSizeforCompression; /* +0x1D0 */
	bool soundCompensation; /* +0x1D4 */
	int vsyncInterval; /* +0x1D8 */
	bool startPaused; /* +0x1DC */
	TString precacheMusic; /* +0x1E0 */
	int restrictorGroup; /* +0x1E4 */
	bool milesSound; /* +0x1E8 */
	bool funcTimer; /* +0x1E9 */
	int funcTimerFrames; /* +0x1EC */
	TString strDebugPrecacheResource; /* +0x1F0 */
	TString strDebugLoadResource; /* +0x1F4 */
	TString strLooseAssetFiles; /* +0x1F8 */
	TString completedMapNames; /* +0x1FC */
	TString selectableMapNames; /* +0x200 */
	TString startingLoadout; /* +0x204 */
	bool bDisablePrecache; /* +0x208 */
	TString strLevelAudioConfig; /* +0x20C */
	bool bEnterButtonIsX; /* +0x210 */
	bool totallySweetHack_CamX; /* +0x211 */
	bool totallySweetHack_CamY; /* +0x212 */
	TStaticParams(); // stdglobalparams.h:672
	~TStaticParams(); // stdglobalparams.h:688
}; // sizeof 0x214

struct TDebugDrawOptions {
	float drawGrid; /* +0x000 */
	bool drawBoundingSpheres; /* +0x004 */
	bool drawBoxes; /* +0x005 */
	bool drawFacing; /* +0x006 */
	bool drawVelocity; /* +0x007 */
	bool drawTarget; /* +0x008 */
	bool drawSpeed; /* +0x009 */
	bool drawBoneData; /* +0x00A */
	bool drawAttachments; /* +0x00B */
	bool drawTweening; /* +0x00C */
	bool drawTargeting; /* +0x00D */
	bool drawCinematics; /* +0x00E */
	bool drawHeldPhysics; /* +0x00F */
	bool drawCapsuleTrace; /* +0x010 */
	bool drawPickupInWorldTests; /* +0x011 */
	bool drawAHO; /* +0x012 */
	bool drawBoundInfo; /* +0x013 */
	bool drawCineNodes; /* +0x014 */
	bool ignoreZ; /* +0x015 */
	bool drawNav; /* +0x016 */
	bool drawLedgeStepping; /* +0x017 */
	bool drawAimBones; /* +0x018 */
	bool drawNetworking; /* +0x019 */
	bool dummyAlwaysLast; /* +0x01A */
	TDebugDrawOptions() { Defaults(); } // stdglobalparams.h:55
	void Defaults(); // stdglobalparams.cpp:308
}; // sizeof 0x1C

struct TConRenderOptions {
	bool wire; /* +0x000 */
	bool entities; /* +0x001 */
	bool lighting; /* +0x002 */
	bool scenery; /* +0x003 */
	bool instanceMeshes; /* +0x004 */
	bool skinnedMeshes; /* +0x005 */
	bool standardMeshes; /* +0x006 */
	bool skybox; /* +0x007 */
	bool skyboxOnly; /* +0x008 */
	bool fog; /* +0x009 */
	bool hdr; /* +0x00A */
	bool colorcontrol; /* +0x00B */
	bool blendShapes; /* +0x00C */
	bool portals; /* +0x00D */
	bool lightFrustums; /* +0x00E */
	bool sectorBounds; /* +0x00F */
	bool convexHulls; /* +0x010 */
	bool gpuProfiler; /* +0x011 */
	unsigned int lightComplexity; /* +0x014 */
	unsigned int toggleVSync; /* +0x018 */
	unsigned int toggleTransparenciesAndOpaques; /* +0x01C */
	unsigned int showDepthComplexity; /* +0x020 */
	unsigned int sunlightShader; /* +0x024 */
	unsigned int projectorShader; /* +0x028 */
	unsigned int perpixelShader; /* +0x02C */
	bool singleSector; /* +0x030 */
	bool stripFX; /* +0x031 */
	int bones; /* +0x034 */
	bool particles; /* +0x038 */
	bool particleSynth; /* +0x039 */
	bool particleBoundSphere; /* +0x03A */
	bool particleAxis; /* +0x03B */
	int collision; /* +0x03C */
	bool version; /* +0x040 */
	int idOnly; /* +0x044 */
	TConRenderOptions(); // stdglobalparams.cpp:14
	~TConRenderOptions(); // stdglobalparams.cpp:68
	void Defaults(); // stdglobalparams.cpp:73
	bool operator==(const TConRenderOptions& other) const { return MemCmp(this, &other, sizeof(TConRenderOptions)) == 0; } // stdglobalparams.h:152
protected:
	static bool s_bInitialized;
}; // sizeof 0x48

struct TDynamicParams {
	bool drawDismemberment; /* +0x000 */
	bool drawShadowMesh; /* +0x001 */
	bool drawPortals; /* +0x002 */
	float drawHUD; /* +0x004 */
	float fHUDAlpha; /* +0x008 */
	bool allowFixedCharLights; /* +0x00C */
	bool bLogSplats; /* +0x00D */
	bool bLogTriggers; /* +0x00E */
	bool bLogCinematics; /* +0x00F */
	bool logMusic; /* +0x010 */
	bool bLogPickupPhysics; /* +0x011 */
	bool testDynamicLight; /* +0x012 */
	bool drawChunkBounds; /* +0x013 */
	bool drawWarning; /* +0x014 */
	bool drawPhysics; /* +0x015 */
	bool drawProjectiles; /* +0x016 */
	bool aiDebugNavmesh; /* +0x017 */
	bool aiDebugGeneral; /* +0x018 */
	bool aiDebugActions; /* +0x019 */
	bool aiDebugGoals; /* +0x01A */
	bool aiDebugPlanning; /* +0x01B */
	bool aiDebugTargeting; /* +0x01C */
	bool aiDebugSensing; /* +0x01D */
	bool aiDebugAstar; /* +0x01E */
	bool aiDebugHints; /* +0x01F */
	bool aiDebugDialog; /* +0x020 */
	bool aiOmnipotent; /* +0x021 */
	bool aiPlayerInvisible; /* +0x022 */
	bool aiPaths; /* +0x023 */
	bool aiCoverPoints; /* +0x024 */
	bool aiSuppression; /* +0x025 */
	bool aiDrawFOV; /* +0x026 */
	bool aiDrawFormations; /* +0x027 */
	int collisionWindowSettings; /* +0x028 */
	int visemeTweenCurve; /* +0x02C */
	float visemeSquaredWeight; /* +0x030 */
	float visemeDurationWeightTweenTime; /* +0x034 */
	float visemeConstantTweenTime; /* +0x038 */
	float expressionTweenTime; /* +0x03C */
	int nDifficultyLevel; /* +0x040 */
	bool alwaysHaveStake; /* +0x044 */
	bool noReactions; /* +0x045 */
	bool drawWalkable; /* +0x046 */
	bool drawHearts; /* +0x047 */
	bool drawDynamicHeights; /* +0x048 */
	bool drawPushBones; /* +0x049 */
	bool drawWatch; /* +0x04A */
	bool drawHealth; /* +0x04B */
	bool drawStaticShadows; /* +0x04C */
	bool drawAllShadows; /* +0x04D */
	bool drawStencilShadows; /* +0x04E */
	bool drawShadowVolumes; /* +0x04F */
	bool drawFPS; /* +0x050 */
	bool drawScriptInputDebug; /* +0x051 */
	bool bPlayerIsInvincible; /* +0x052 */
	bool drawHitCombos; /* +0x053 */
	bool showGameplayInfo; /* +0x054 */
	bool drawBugLog; /* +0x055 */
	bool drawMeshOrigin; /* +0x056 */
	bool drawNormals; /* +0x057 */
	bool drawCylinders; /* +0x058 */
	bool drawCharFade; /* +0x059 */
	bool drawFuturePosition; /* +0x05A */
	bool counters; /* +0x05B */
	bool drawDriverStats; /* +0x05C */
	bool flagDebug; /* +0x05D */
	bool drawScreenReferences; /* +0x05E */
	float drawScreenText; /* +0x060 */
	int drawBorderX; /* +0x064 */
	int drawBorderY; /* +0x068 */
	bool debugSprites; /* +0x06C */
	float facialAnimMaxWeight; /* +0x070 */
	TDebugDrawOptions drawDebug; /* +0x074 */
	TConRenderOptions conRenderOptions; /* +0x090 */
	float meshLOD; /* +0x0D8 */
	int maxLights; /* +0x0DC */
	bool gravity; /* +0x0E0 */
	bool chunkPhysics; /* +0x0E1 */
	bool vsync; /* +0x0E2 */
	int fpsLimit; /* +0x0E4 */
	int maxFPSLimit; /* +0x0E8 */
	bool noCinematics; /* +0x0EC */
	bool ffAllCinematics; /* +0x0ED */
	bool disableShutDownCharacters; /* +0x0EE */
	bool bKillAlliesWhenUsingShiftK; /* +0x0EF */
	bool aiDisabled; /* +0x0F0 */
	bool noMakeNoise; /* +0x0F1 */
	bool aiLearningDisabled; /* +0x0F2 */
	bool aiAttackDisabled; /* +0x0F3 */
	bool armageddon; /* +0x0F4 */
	bool godMode; /* +0x0F5 */
	bool deathMode; /* +0x0F6 */
	bool useRanges; /* +0x0F7 */
	bool useScoot; /* +0x0F8 */
	bool showAwakeCharacters; /* +0x0F9 */
	bool noCheat; /* +0x0FA */
	bool noGamepadCheat; /* +0x0FB */
	int forcedMove; /* +0x0FC */
	bool timerAveraging; /* +0x100 */
	bool timerUpdateWhileFrozen; /* +0x101 */
	bool disableSplineCams; /* +0x102 */
	bool showNoText; /* +0x103 */
	unsigned char renderSurfaces; /* +0x104 */
	float preDynamicLight; /* +0x108 */
	bool testLights; /* +0x10C */
	float ambientIntensity; /* +0x110 */
	float defaultfov; /* +0x114 */
	float fov; /* +0x118 */
	float tanfov; /* +0x11C */
	float timeScale; /* +0x120 */
	float timeScale_slow; /* +0x124 */
	float timeScale_fast; /* +0x128 */
	float fogScale; /* +0x12C */
	float magGravity; /* +0x130 */
	bool minSoundReport; /* +0x134 */
	float soundVolume; /* +0x138 */
	float soundVolumeMusic; /* +0x13C */
	float soundVolumeFX; /* +0x140 */
	float soundVolumeVoice; /* +0x144 */
	float gamma; /* +0x148 */
	bool noMusic; /* +0x14C */
	float deathTime; /* +0x150 */
	bool headphones; /* +0x154 */
	float watchRange; /* +0x158 */
	bool watchIfGosted; /* +0x15C */
	bool drawRenderBounds; /* +0x15D */
	bool rumble; /* +0x15E */
	bool logRumble; /* +0x15F */
	float rumbleScale; /* +0x160 */
	bool subTitles; /* +0x164 */
	bool tips; /* +0x165 */
	int controllerConfig; /* +0x168 */
	int video_width; /* +0x16C */
	int video_height; /* +0x170 */
	int video_bpp; /* +0x174 */
	unsigned char inputstream; /* +0x178 */
	int defaultSpawnInputStream; /* +0x17C */
	int dummy; /* +0x180 */
	int aiProfileLevel; /* +0x184 */
	int timerMaxCount; /* +0x188 */
	int microsecondMin; /* +0x18C */
	int watchMode; /* +0x190 */
	float cameraDistance; /* +0x194 */
	float cameraResetDelay; /* +0x198 */
	float cameraCombatRange; /* +0x19C */
	bool cameraInvertFirstVert; /* +0x1A0 */
	bool cameraInvertThirdVert; /* +0x1A1 */
	bool cameraInvertThirdHoriz; /* +0x1A2 */
	bool debugCamera; /* +0x1A3 */
	bool drawCameras; /* +0x1A4 */
	TString latestSaveGame; /* +0x1A8 */
	TString debugWatchScreenItem; /* +0x1AC */
	bool triggerLogUnnamed; /* +0x1B0 */
	bool earAtCam; /* +0x1B1 */
	bool everythingEquipable; /* +0x1B2 */
	bool logTransInfo; /* +0x1B3 */
	bool specialFaces; /* +0x1B4 */
	float particleTimeLimit; /* +0x1B8 */
	bool particleTimeShow; /* +0x1BC */
	bool particleDynLightsEnabled; /* +0x1BD */
	int layerRender; /* +0x1C0 */
	bool debugTest; /* +0x1C4 */
	float rMouseSpeed; /* +0x1C8 */
	bool bTriggerTest; /* +0x1CC */
	bool bCharacterSkinDamageDebug; /* +0x1CD */
	float particleAxisSize; /* +0x1D0 */
	bool bTriggerVisibleDebugRender; /* +0x1D4 */
	bool bDebugCarryRules; /* +0x1D5 */
	bool animatedFrameCapture; /* +0x1D6 */
	bool debuggerAbsent; /* +0x1D7 */
	int dbAnim; /* +0x1D8 */
	int dbCharAnim; /* +0x1DC */
	bool dhAimDebug; /* +0x1E0 */
	bool dhDisableIK; /* +0x1E1 */
	bool dhAIDebug; /* +0x1E2 */
	int dbgPrefChar; /* +0x1E4 */
	int dhAimBoneIndex; /* +0x1E8 */
	bool bDrawHavokCapsules; /* +0x1EC */
	bool bDrawHavokRagdoll; /* +0x1ED */
	bool bDrawDebugWeapon; /* +0x1EE */
	float rangedStrafeWeight; /* +0x1F0 */
	float rangedAimWeight; /* +0x1F4 */
	bool interactiveMesh; /* +0x1F8 */
	bool woundmanager; /* +0x1F9 */
	bool headTracking; /* +0x1FA */
	// PC only; the names are the console variables InitConsole registers for them, not recorded member names.
	int ScreenResWidth; /* +0x1FC */
	int ScreenResHeight; /* +0x200 */
	int ScreenRefresh; /* +0x204 */
	bool FullScreen; /* +0x208 */
	bool LowQualityShaders; /* +0x209 */
	int AutoDownResTextures; /* +0x20C */

protected:
	friend struct TGameManager;
	TDynamicParams(); // stdglobalparams.h:424
	~TDynamicParams(); // stdglobalparams.h:428
	void Defaults(); // stdglobalparams.cpp:337
	void InitConsole(); // stdglobalparams.cpp:99
}; // sizeof 0x210

inline TDynamicParams::~TDynamicParams()
{
}

#endif
