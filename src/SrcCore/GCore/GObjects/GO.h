#ifndef GO_H
#define GO_H

#include "../../../Slayer/Standard/StdDynArray.h"
#include "../../../Slayer/Standard/StdMathVector.h"
#include "../AIEnumValues.h"

template <class T> struct TParticlePool;
template <class T> struct IInstancePtr;
struct TFXParticleBasic;
struct SaveState {
	bool Game; /* +0x000 */
	bool Sound; /* +0x001 */
	bool Dialog; /* +0x002 */
	bool Music; /* +0x003 */
	SaveState(bool game, bool sound, bool dialog, bool music) : Game(game), Sound(sound), Dialog(dialog), Music(music) {} // go.h:168
}; // sizeof 0x4


union COMMAND {
	struct {
		unsigned int INT_DIS : 1; /* +0x000 bit 10 */
		unsigned int FAST_B2B_EN : 1; /* +0x000 bit 9 */
		unsigned int SERR_EN : 1; /* +0x000 bit 8 */
		unsigned int AD_STEPPING : 1; /* +0x000 bit 7 */
		unsigned int PARITY_ERROR_EN : 1; /* +0x000 bit 6 */
		unsigned int PAL_SNOOP_EN : 1; /* +0x000 bit 5 */
		unsigned int MEM_WRITE_INVALIDATE_EN : 1; /* +0x000 bit 4 */
		unsigned int SPECIAL_CYCLE_EN : 1; /* +0x000 bit 3 */
		unsigned int BUS_MASTER_EN : 1; /* +0x000 bit 2 */
		unsigned int MEM_ACCESS_EN : 1; /* +0x000 bit 1 */
		unsigned int IO_ACCESS_EN : 1; /* +0x000 bit 0 */
	} bitfields; /* +0x000, sizeof 0x4 */
	struct {
		unsigned int INT_DIS : 1; /* +0x000 bit 10 */
		unsigned int FAST_B2B_EN : 1; /* +0x000 bit 9 */
		unsigned int SERR_EN : 1; /* +0x000 bit 8 */
		unsigned int AD_STEPPING : 1; /* +0x000 bit 7 */
		unsigned int PARITY_ERROR_EN : 1; /* +0x000 bit 6 */
		unsigned int PAL_SNOOP_EN : 1; /* +0x000 bit 5 */
		unsigned int MEM_WRITE_INVALIDATE_EN : 1; /* +0x000 bit 4 */
		unsigned int SPECIAL_CYCLE_EN : 1; /* +0x000 bit 3 */
		unsigned int BUS_MASTER_EN : 1; /* +0x000 bit 2 */
		unsigned int MEM_ACCESS_EN : 1; /* +0x000 bit 1 */
		unsigned int IO_ACCESS_EN : 1; /* +0x000 bit 0 */
	} bits; /* +0x000, sizeof 0x4 */
	unsigned int u32All; /* +0x000 */
	int i32All; /* +0x000 */
	float f32All; /* +0x000 */
}; // sizeof 0x4

enum INPUT_STREAM {
	INPUT_STREAM_INVALID = -1,
	INPUT_STREAM_0 = 0,
	INPUT_STREAM_1 = 1,
	INPUT_STREAM_2 = 2,
	INPUT_STREAM_3 = 3,
	INPUT_STREAM_COUNT = 4,
}; // sizeof 0x4

struct TGameMapManager;
struct ICameraControlManager;
struct TDialogueEngine;
struct TMapSequencer;
struct TString;
struct TRGBA;
struct TReactionDesc;
struct TReactionDescDetailed;
struct IObject;
struct TVector;
struct TAttackCollision;
namespace scripting { struct TSequence; }
struct TParamsMapSet;
struct TIDString;
struct TVector2;
struct TMatrix4;
struct TRotation;
struct TIMER_HANDLE {
	unsigned __int64 mark; /* +0x000 */
}; // sizeof 0x8
struct TScriptDef;
struct TTypeInfoPrim;
struct TGDamage;
struct TBoundBox;
struct ICharacter;
struct TNetworkManager;
struct TFontManager;
struct TCollision;
namespace physics { namespace tests { struct TWorldTraceOutput; } }
struct TProximity
{
	TProximity() { ignoreProximity = true; } // go.h:108
	TProximity(const TVector& _location, float _radius) { type = PROX_SPHERE; ignoreProximity = false; location = _location; range.x = _radius; } // go.h:110
	TProximity(const TVector& _location, float _cylinderRadius, float _cylinderHeight) { type = PROX_CYLINDER; ignoreProximity = false; location = _location; range.x = _cylinderRadius; range.y = _cylinderHeight; } // go.h:112
	TProximity(const TVector&, float, float, float);
	bool InProximity(const TVector& pos) const; // go.h:121

	enum
	{
		PROX_CYLINDER = 0,
		PROX_SPHERE = 1,
		PROX_BOX = 2
	} type;
	bool ignoreProximity;
	TVector location;
	TVector range;
};
struct TStreamCinematicStatus;
struct TGO_Editor
{
	virtual IObject* GetObject(int) = 0;
};
struct TTriggerInfo;
struct TFileName;
struct TSaxXMLHandlerInterface;
#ifndef GCORE_API
#ifdef GCORE_IMPORT
#define GCORE_API __declspec(dllimport)
#else
#define GCORE_API
#endif
#endif
// Static access to the engine for game code: time, objects, spawning, movement, collision tests and cutscenes.
struct TGO {
	static void Init(); // go.cpp:140
	static void Term(); // go.cpp:195
	static void CreateFontManager(); // go.cpp:187
	static TGameMapManager* Interface_GameMapManager(); // go.cpp:227
	static ICameraControlManager* Interface_MasterCamera(); // go.cpp:234
	static TDialogueEngine* Interface_DialogueEngine(); // go.cpp:242
	static const char* Interface_GetGameName(); // go.cpp:250
	static const char* Interface_GetVersionNumber(); // go.cpp:260
	static const char* Interface_GetLevelName(); // go.cpp:270
	static TMapSequencer* Interface_GetMapSequencer(); // go.cpp:278
	static unsigned int GetSceneVersion(); // go.cpp:282
	static float QueryTargetLOD(); // go.cpp:286
	static TParticlePool<TFXParticleBasic>* ParticlePool(); // go.h:203
	static GCORE_API void UIMessage(const TString& message, bool warning, float messageAdjustTime, const TRGBA& color, bool treatAsGameplay); // go.cpp:310
	static void UIMessage(const char* message, bool warning, float messageAdjustTime, const TRGBA& color, bool treatAsGameplay); // go.cpp:297
	static void UIAddReaction(const TReactionDesc& desc); // go.cpp:318
	static TReactionDescDetailed& GetDetailedReaction(); // go.cpp:325
	static void UIGameInfo(const TString& text, bool add); // go.cpp:333
	static scripting::TSequence* EnvironmentalAttack(IObject* pTarget, IObject* attacker, const char* attackName, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity, TAttackCollision* pData); // go.cpp:374
	static scripting::TSequence* EnvironmentalAttack(IObject* pTarget, IObject* pAttacker, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity); // go.cpp:342
	static void TogglePlayerOnly(); // go.h:236
	static bool PlayerOnly() { return s_bPlayerOnly; } // go.h:237
	static void ScaleTime(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks); // go.cpp:421
	static void TimeScalePush(int nInterpTicks, float scaleTimeSpeed); // go.cpp:436
	static void TimeScalePop(int nInterpTicks); // go.cpp:444
	static void TimeScaleSetOneTick(float fScale); // go.cpp:451
	static float TimeScaleGet(); // go.cpp:457
	static float TimeGetTotalElapsed(); // go.cpp:465
	static float TimeGetTotalElapsedWithPause(); // go.cpp:473
	static void TimeScaleReset(); // go.cpp:429
	static bool InShellMode(); // go.cpp:485
	static bool Map_IsValid(); // go.cpp:493
	static bool Map_QueryName(TString& dst); // go.cpp:506
	static bool Map_Set(const TParamsMapSet& params); // go.cpp:518
	static TArray<TString>& GetCurrentLaunchParameterList(); // go.cpp:539
	static bool PlayerDeathReload(const char* message); // go.cpp:560
	static void WakeObject(IObject* pObject); // go.cpp:547
	static IObject* GetObjectByName(const TIDString& name); // go.cpp:1918
	static void GetObjectsByName(TArray<IObject *>, const TArray<TIDString>&); // go.cpp:1927
	static bool RunningEngine(); // go.cpp:580
	static bool RunningEditor(); // go.cpp:586
	static bool GameShuttingDown(); // go.cpp:591
	static bool IsMapUnloading(); // go.cpp:598
	static void RandSeed(unsigned int seed); // go.cpp:612
	static GCORE_API float Rand(float max); // go.cpp:619
	static float RandUnit(); // go.cpp:625
	static int RandInt(int max); // go.cpp:631
	static TVector RandInRange(const TVector& min, const TVector& max); // go.cpp:652
	static float RandInRange(float min, float max); // go.cpp:638
	static float RandPlusMinus(float baseline, float percent); // go.cpp:645
	static TVector2 RandNormal2(); // go.cpp:658
	static TVector RandNormal(); // go.cpp:664
	static TVector2 RandInUnitCircle(); // go.cpp:671
	static TVector RandInUnitSphere(); // go.cpp:679
	static TVector Interpolate(const TVector& v1, const TVector& v2, float t) { return v1 * (1.0f - t) + v2 * t; } // go.h:314
	static float Interpolate(float a, float b, float t) { return a * (1.0f - t) + b * t; } // go.h:310
	static TVector InterpolateNormal(const TVector& normal1, const TVector& normal2, float t); // go.cpp:686
	static void Transform_GetDelta(const TMatrix4& matrixFrom, const TMatrix4& matrixTo, TVector& output_delta, TRotation& output_rotation); // go.cpp:705
	static float GetElapsedTimeThisFrame(); // go.cpp:721
	static GCORE_API float GetTotalElapsedGameTime(); // go.cpp:729
	static float GetTotalElapsedGameTimeWithPause(); // go.cpp:737
	static bool InTimeFreezeMode(); // go.cpp:745
	static void SetTimeFreezeMode(bool bOn); // go.cpp:753
	static float Time_GetModifiedElapsed(); // go.cpp:774
	static float Time_GetTrueElapsed(); // go.cpp:760
	static bool FullFrameHasElapsed(); // go.cpp:768
	static TIMER_HANDLE TimerBegin(); // go.cpp:782
	static float TimerElapsed(const TIMER_HANDLE& handle); // go.cpp:793
	static float TimerElapsedAndReset(TIMER_HANDLE& handle); // go.cpp:800
	static void CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat); // go.cpp:813
	static bool DestroyObjectTimer(IObject* pObject, int handle); // go.cpp:819
	static void DumpTimerHierarchy(); // go.cpp:1584
	static bool WasRenderedThisFrame(IObject* pObject); // go.cpp:1593
	static bool WasRenderedLastFrame(IObject* pObject); // go.cpp:1600
	static bool ConsideredOnscreen(IObject* pObject); // go.cpp:1607
	static bool Object_IsPersistent(IObject* pObject); // go.cpp:829
	static void Object_UpdateManagerFlags(IObject* pObject, bool bForceUpdate); // go.cpp:835
	static IObject* Object_Spawn(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix); // go.cpp:890
	static IObject* Object_Spawn(TTypeInfoPrim, IObject*, const TMatrix4&); // go.cpp:843
	static IObject* Object_SpawnBegin(TScriptDef* pDef); // go.cpp:919
	static IObject* Object_SpawnBegin(TTypeInfoPrim); // go.cpp:903
	static bool Object_SpawnAbort(IObject* pObject); // go.cpp:928
	static bool Object_SpawnEnd(IObject* pObject, IObject* pOwner, const TMatrix4& matrix, bool allowInitInLevel); // go.cpp:935
	static bool Object_Damage(IObject* pObject, const TGDamage& damage); // go.cpp:986
	static bool Object_Destroy(IObject* pObject, IObject* pKilledBy, const TGDamage& damage, bool forceDeath); // go.cpp:1030
	static bool Object_DestroyDelayed(IObject* pObject, float time, const TGDamage& damage); // go.cpp:1071
	static bool Object_DestroyAllOwned(IObject* pObject); // go.cpp:1093
	static void Object_Delete(IObject* pObject); // go.cpp:1053
	static bool TypeQuery_GetClassNames(TArray<TString>& dList, TTypeInfoPrim, bool); // go.cpp:1114
	static TVector GetCenter(IObject* pObject); // go.cpp:1226
	static TVector GetEyeDirection(IObject* pObject); // go.cpp:1175
	static TVector GetEyeLocation(IObject* pObject); // go.cpp:1146
	static float GetChestOffset(IObject* pObject); // go.cpp:1194
	static TVector GetChestLocation(IObject* pObject); // go.cpp:1217
	static void GetBoundBox(IObject* pObject, TBoundBox& box); // go.cpp:1233
	static IObject* GetCamera(); // go.cpp:1243
	static ICameraControlManager* GetCameraManager(); // go.cpp:1250
	static GCORE_API IObject* GetPlayer(); // go.cpp:1258
	static ICharacter* GetPrimaryCharacter(); // go.cpp:1274
	static ICharacter* GetSecondaryCharacter(); // go.cpp:1281
	static void SetPlayer(ICharacter* player); // go.cpp:1288
	static GCORE_API IObject* GetObject(int id, bool bIncludeDisabled = false); // go.cpp:1316
	static bool AIDisabled(); // go.cpp:1335
	static void ToggleAI(); // go.cpp:1341
	static int GetMaxLights(); // go.cpp:1348
	static bool GodMode(); // go.cpp:1354
	static bool UseAttackRanges(); // go.cpp:1360
	static bool UseHighResMesh();
	static void RecomputeSceneAmbient(); // go.cpp:1367
	static bool PlayCinematics(); // go.cpp:1372
	static bool ParticlesEnabled(); // go.cpp:1377
	static bool MPServer(); // go.cpp:1384
	static bool MPDedicatedServer(); // go.cpp:1402
	static bool MPClient(); // go.cpp:1390
	static bool MPLocalClient(int);
	static bool MPDedicatedClient(); // go.cpp:1396
	static bool MPServerOrClient(); // go.cpp:1408
	static bool MPServerAndClient(); // go.cpp:1414
	static bool DisableDefaultPlayerSpawn(); // go.cpp:1420
	static bool ShouldLogPackets(); // go.cpp:1426
	static TNetworkManager* NetworkManager(); // go.cpp:1432
	static TFontManager* GetFontManager() { return m_spFontManager; } // go.h:488
	static bool GetWorldBoundBox(TBoundBox& aWorldBound); // go.cpp:1437
	static bool InViewFrustum(const TBoundBox& box); // go.cpp:1458
	static bool InViewFrustum(const TVector& position, float radius); // go.cpp:1446
	static bool InViewFrustumEntirely(const TVector& position, float radius); // go.cpp:1465
	static bool WorldToScreen(TVector2& screen, const TVector& world, const bool ignoreFrustrum); // go.cpp:1477
	static bool ScreenToWorld(TVector& world, const TVector2& screen, const bool clipNearDepth, const float depth); // go.cpp:1486
	static void ResetCamera(float resetTime); // go.cpp:1756
	static bool TestCollision_LineTrace(IObject* pTestAgainst, TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int nPhysicsClassesToTestFor, bool bCollideIfGhosted); // go.cpp:1874
	static bool TestCollision_LineTrace(IObject* pTestAgainst, physics::tests::TWorldTraceOutput& output, const TVector& p1, const TVector& p2, float radius, unsigned int nPhysicsClassesToTestFor, bool bCollideIfGhosted); // go.cpp:1857
	static bool TestCollision_LineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TArray<IObject *>* pdpIgnore); // go.cpp:1827
	static bool TestCollision_LineTrace(physics::tests::TWorldTraceOutput& output, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TArray<IObject *>* pdpIgnore); // go.cpp:1775
	static bool TestCollision_CylinderTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, float height, unsigned int physicsClass, IObject** pHitObject, TArray<IObject *>* pdpIgnore); // go.cpp:1897
	static bool ProjectileLineTrace(TArray<physics::tests::TWorldTraceOutput>& dOutputs, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, TArray<IObject *>* pdpObjectsHits, TArray<IObject *>* pdpIgnore); // go.cpp:1797
	static IObject* Hier_GetParent(IObject* pObject); // go.cpp:1953
	static bool Hier_SetParent(IObject* pParent, IObject* pChild); // go.cpp:1961
	static void Hier_FreeChildren(IObject* pObject); // go.cpp:2050
	static bool Hier_IsChildOf(IObject* pParent, IObject* pChild); // go.cpp:2067
	static void MoveRelative(IObject* pObject, float dynamicsTime, const TVector& worldDelta, const TRotation* pExtraRotation, bool checkForCollisions); // go.cpp:2078
	static void MoveRotate(IObject* pObject, const TRotation& rotation); // go.cpp:2188
	static void MoveRotatePan(IObject* pObject, float angle); // go.cpp:2196
	static void MoveTo(IObject* pObject, float dynamicsTime, const TVector& worldPos, const TRotation& rotation, bool checkForCollisions); // go.cpp:2214
	static void MoveTo(IObject* pObject, float dynamicsTime, const TMatrix4& matrix, bool checkForCollisions); // go.cpp:2204
	static bool RenderEnabled(IObject* pObject); // go.cpp:2237
	static bool RenderHUDEnabled(); // go.cpp:2303
	static void List_GetNearPhysics(TArray<IObject *>&, unsigned int, float, float, float, float, IObject*, int);
	static void List_GetNearObject(TArray<IObject *>& dList, const TProximity& proximity, unsigned int managerFlag); // go.cpp:2430
	static void List_GetNearObject(TArray<IObject *>& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted); // go.cpp:2387
	static void List_GetNearObject(TArray<IInstancePtr<IObject> >& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted); // go.cpp:2344
	static void List_SortByDistance(TArray<IObject *>& dList, const TVector& location); // go.cpp:2315
	static void List_GetTypeNames(TArray<char const *>& dName, TTypeInfoPrim, bool); // go.cpp:2492
	static void List_GetTypeNames(TArray<TString>& dName, TTypeInfoPrim, bool); // go.cpp:2471
	static void List_GetAllObjects(TArray<IObject *>& dOutput); // go.cpp:2513
	static void List_DeleteAllObjects(const char* pName); // go.cpp:2521
	static void UpdateTouchList(IObject* pObject); // go.cpp:2537
	static TTypeInfoPrim TypeIdFromString(const char* string); // go.cpp:2544
	static bool Cine_IsCutsceneRunning(); // go.cpp:1501
	static void Cine_UserCutSceneRunning_Lock(); // go.cpp:1517
	static void Cine_UserCutSceneRunning_UnLock(); // go.cpp:1524
	static bool Cine_IsCutsceneSkipping(); // go.cpp:1533
	static bool Cine_IsCutsceneFastForwarding(); // go.cpp:1540
	static bool Cine_WasLastCutsceneSkipped(); // go.cpp:1547
	static bool Cine_GetStreamingStatus(TStreamCinematicStatus* pOutputData); // go.cpp:1554
	static void Cine_SetStreamTime(float t); // go.cpp:1577
	static float Cine_GetStreamTime();
	static void FreezeGame(bool bPauseGame, bool bPauseSound, bool bPauseDialog, bool bPauseMusic); // go.cpp:1645
	static void OverrideFreezeState(bool bPauseGame, bool bPauseSound, bool bPauseDialog, bool bPauseMusic); // go.cpp:1622
	static void ResumeFreezeState(); // go.cpp:1632
	static bool IsGameFrozen(); // go.cpp:1708
	static bool IsSoundFrozen(); // go.cpp:1714
	static bool IsMusicFrozen(); // go.cpp:1720
	static bool IsFrozenTimeStepped(); // go.cpp:1726
	static void EnableRender(bool);
	static void EnableHUD(bool enabled); // go.cpp:1732
	static bool IsHUDEnabled(); // go.cpp:1738
	static bool SetRelativeObjectTickOrder(IObject* pTickFirst, IObject* pTickAfter); // go.cpp:1745
	static void MakeNoise(IObject* pNoiseMaker, const TVector& location, const float volume, EAIStimulusType eStimType, unsigned int nDetectionFlags); // go.cpp:2643
	static void SetEditorInterface(TGO_Editor* pInterface); // go.cpp:2680
	static TGO_Editor* GetEditorInterface(); // go.cpp:2686
	static unsigned int AddNewTriggerEvent(const TTriggerInfo& aInfo); // go.cpp:2696
	static bool GetButton(COMMAND com, INPUT_STREAM is, bool debounce); // go.cpp:2714
	static float GetControl(COMMAND com, INPUT_STREAM is); // go.cpp:2734
	static bool GetButton(unsigned char com, unsigned char is, bool debounce);
	static float GetControl(unsigned char com, unsigned char is);
	static void AppendLanguageString(TString& strFile); // go.cpp:2868
	static bool ParseXMLFile(const TFileName& xmlFileName, TSaxXMLHandlerInterface* pParseHandler); // go.cpp:2880
protected: friend struct TGame;
	static void SceneShutdown(); // go.cpp:2749
	static void PostRender(); // go.cpp:2759
	static void RenderCollisionInfo(); // go.cpp:2813
	static void RenderAwakeCharacters(); // go.cpp:2817
	static THash<IObject *>* HashedInstances(); // go.cpp:2861
	static TArray<IObject *> s_dDummyList;
	static float s_streamCinematicTime;
	static bool s_hudEnabled;
	static int s_userCineIsRunningLock;
	static int s_nRunningDirectorCount;
	static bool s_bPlayerOnly;
	static TGO_Editor* s_pEditor;
	static TArray<SaveState> s_saveStates;
private:
	static TParticlePool<TFXParticleBasic> s_MasterParticleList;
	static TFontManager* m_spFontManager;
public: template <class T> static T InterpolateArbitrary(const T& from, const T& to, float t);
}; // sizeof 0x1
inline TParticlePool<TFXParticleBasic>* TGO::ParticlePool()
{
	return &s_MasterParticleList;
}
// Blends linearly between two values of any type; t = 0 gives from and t = 1 gives to.
template <class T>
T TGO::InterpolateArbitrary(const T& from, const T& to, float t)
{
	return from * (1.0 - t) + to * t;
}

#include "../../../Slayer/Standard/StdMathTrig.h"
// Returns true if the position lies inside the cylinder, sphere or box, or if no volume was set.
inline bool TProximity::InProximity(const TVector& pos) const // FUNCTION: SHH 0x1021c080
{
	if (!ignoreProximity)
	{
		TVector delta = location - pos;
		switch (type)
		{
		case PROX_CYLINDER:
			return MAbs(delta.y) <= range.y && delta.LengthHorizSquared() <= range.x * range.x;
		case PROX_SPHERE:
			return delta.LengthSquared() <= range.x * range.x;
		case PROX_BOX:
			return MAbs(delta.x) <= range.x && MAbs(delta.y) <= range.y && MAbs(delta.z) <= range.z;
		}
	}
	return true;
}

#endif
