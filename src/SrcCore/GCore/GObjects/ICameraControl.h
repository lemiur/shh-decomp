#ifndef ICAMERACONTROL_H
#define ICAMERACONTROL_H
#include "IEntity.h"
#include "CameraControlComponents.h"
#include "StdStack.h"
enum ECameraPriority {
    CAM_PRIO_DEF = 0,
    CAM_PRIO_NAV = 1,
    CAM_PRIO_LD = 2,
    CAM_PRIO_SPECIAL = 3,
}; // sizeof 0x4
struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TGTickParams;
struct IObject;
struct TWatchText;
struct TVector;
struct TXMLPropertyFormatter;
struct TScriptMessage;
struct ICameraControlTriggerBound;
struct TControlInput;
struct TCameraControlComponentBase;
struct TColorString;
struct TCameraControlBlenderData;
struct TCameraControlComponentController;
struct ICameraControl : public IEntity /* +0x0 */ {















































































































































































































































































































































































































	INSTANCE_DECLARE(ICameraControl, IEntity, true) // FUNCTION: SHH 0x1049f700 // FUNCTION: SHH 0x1049f730 // FUNCTION: SHH 0x1049f7c0 // FUNCTION: SHH 0x1049f7f0 // FUNCTION: SHH 0x1049f810
    ICameraControl(); // icameracontrol.cpp:2346
    virtual ~ICameraControl(); // override, icameracontrol.cpp:2360
    virtual bool Init(); // override, icameracontrol.cpp:2379
    virtual void Tick(const TGTickParams& params); // override, icameracontrol.cpp:2428
    virtual void PreCache(); // override, icameracontrol.cpp:2415
    virtual void Trigger(); // override, icameracontrol.cpp:2455
    virtual void TriggerComponents(); // vtbl slot 130, icameracontrol.cpp:2475
    virtual void UnTrigger(); // override, icameracontrol.cpp:2485
    virtual void UnTriggerComponents(); // vtbl slot 131, icameracontrol.cpp:2500
    virtual bool ValidTouch(IObject* pObject); // vtbl slot 132, icameracontrol.cpp:2448
    virtual void Prop_Serialize(); // override, icameracontrol.cpp:2526
    virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
    virtual int SlayEd_Tick(float elapsed);
    virtual bool SlayEd_QueryIsCamera() const { return true; } // FUNCTION: SHH 0x1049f820
    virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, icameracontrol.cpp:2719
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // vtbl slot 133, icameracontrol.cpp:2564
    void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // icameracontrol.cpp:2601
    virtual void ControlledTrigger(ICameraControlTriggerBound* pCameraControlTriggerBound); // vtbl slot 134, icameracontrol.cpp:2510
    virtual void ControlledUnTrigger(ICameraControlTriggerBound* pCameraControlTriggerBound); // vtbl slot 135, icameracontrol.cpp:2518
    virtual bool CheckForPresetSwitch(); // vtbl slot 136, icameracontrol.cpp:2634
    virtual void GetCameraData(TControlInput& input); // vtbl slot 137, icameracontrol.cpp:2737
    const TCamData& GetCameraData() const { return m_camData; } // icameracontrol.h:473
    virtual void Event_PostBlendCamera(const TCamData& camData); // vtbl slot 138, icameracontrol.cpp:2814
    virtual void Event_BlendFinal(bool BlendingIn); // vtbl slot 139, icameracontrol.cpp:2827
    virtual void AddDefaultPrimaryFocus(); // vtbl slot 140, icameracontrol.cpp:2614
    virtual void AddDefaultPositioning(int type); // vtbl slot 141, icameracontrol.cpp:2625
    virtual TCameraControlComponentBase* AddComponent(unsigned int trait); // vtbl slot 143, icameracontrol.cpp:2840
    virtual void AddComponent(unsigned int Trait, TCameraControlComponentBase* pComponent); // vtbl slot 142, icameracontrol.cpp:2849
    virtual bool GetComponents(unsigned int trait, TArray<TCameraControlComponentBase *>& dList); // vtbl slot 144, icameracontrol.cpp:2856
    virtual void Reset(float resetTime); // vtbl slot 145, icameracontrol.cpp:2867
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // vtbl slot 146, icameracontrol.cpp:2876
    virtual void RenderCameraDebug(); // vtbl slot 147, icameracontrol.cpp:2905
    virtual void FindBestBlender(ICameraControl* from, ICameraControl* to, int& bestScore, TCameraControlBlenderData** bestBlender); // vtbl slot 148, icameracontrol.cpp:2915
    TCameraControlComponentBase* FindComponent(int CameraId); // icameracontrol.cpp:2929
    void SetCameraData(const TCamData& camData) { m_camData = camData; } // icameracontrol.h:474
    const char* GetName(); // icameracontrol.cpp:2942
    void SetPriority(ECameraPriority _priority) { m_priority = _priority; } // icameracontrol.h:477
    ECameraPriority GetPriority() { return m_priority; } // icameracontrol.h:478
    void NormalizeCameraData(); // icameracontrol.cpp:2968
    TArray<TCameraControlComponentController> m_dComponentList; /* +0x210 */
    bool m_bTriggered; /* +0x230 */
    bool m_bFirstTime; /* +0x231 */
    float m_elapsed; /* +0x234 */
    unsigned int m_controlledTriggerCount; /* +0x238 */
    ECameraPriority m_priority; /* +0x23C */
    int m_preset; /* +0x240 */
    int m_oldPreset; /* +0x244 */
    TString m_name; /* +0x248 */
    static ECameraPriority GetPriorityByString(const char* priority); // icameracontrol.cpp:2956
    TString priority; /* +0x24C */
    TArray<TCameraControlComponentBase *> dComponentList; /* +0x250 */
protected:
    TCamData m_camData; /* +0x270 */ // check alignment
}; // sizeof 0x2C0



































struct ICameraControlHelper : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ICameraControlHelper, IEntity, true) // FUNCTION: SHH 0x1049f870 // FUNCTION: SHH 0x1049f8a0 // FUNCTION: SHH 0x1049f930 // FUNCTION: SHH 0x1049f960 // FUNCTION: SHH 0x1049f980
    ICameraControlHelper(); // icameracontrol.cpp:2986
    virtual ~ICameraControlHelper(); // override, icameracontrol.cpp:2993 // FUNCTION: SHH 0x1049f990
    virtual bool Init(); // override, icameracontrol.cpp:2998
    virtual void Prop_Serialize(); // override, icameracontrol.cpp:3005
    virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, icameracontrol.cpp:3013
    virtual TString GetDebugString(); // vtbl slot 130, icameracontrol.cpp:3035
    virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
    ICameraControl* m_pCameraControl; /* +0x220 (X360: +0x210) */
    THelperBound m_helperBound; /* +0x224 (X360: +0x214) */
}; // sizeof 0x230 (X360)

struct IScreenShake;
struct TRndCamera;
struct TDebugDrawOptions;
struct ICharacter;

struct ICameraControlManager : public IEntity {
	INSTANCE_DECLARE(ICameraControlManager, IEntity, false) // FUNCTION: SHH 0x1049ebb0 // FUNCTION: SHH 0x1049ebe0 // FUNCTION: SHH 0x1049ec70 // FUNCTION: SHH 0x1049eca0 // FUNCTION: SHH 0x1049ecc0
	ICameraControlManager(); // icameracontrol.cpp:155
	virtual ~ICameraControlManager(); // override, icameracontrol.cpp:181
	virtual bool Init(); // override, icameracontrol.cpp:197
	virtual void Tick(const TGTickParams& params); // override, icameracontrol.cpp:217
	virtual void Render_Debug(const TDebugDrawOptions& options); // override, icameracontrol.cpp:1280
	virtual void PreCache(); // override, icameracontrol.cpp:208
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags); // override, icameracontrol.cpp:1711
	virtual void Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies); // override, icameracontrol.cpp:1239
	void GetControlInput(); // icameracontrol.cpp:1301
	virtual void GetCameraControlData(TCamData& newData); // vtbl slot 130, icameracontrol.cpp:1318
	bool AddCamera(ICameraControl* pCamera); // icameracontrol.cpp:1485
	void RemoveCamera(ICameraControl* pCamera); // icameracontrol.cpp:1559
	int FindCamera(ICameraControl* pCamera); // icameracontrol.cpp:1543
	void AddDefaultCamera(ICameraControl* pCamera); // icameracontrol.cpp:1888
	ICameraControl* FindDefaultCamera(const char* queryName); // icameracontrol.cpp:1924
	void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // icameracontrol.cpp:1397
	void Reset(float resetTime); // icameracontrol.cpp:1582
	void GetDebugStrings(TArray<TColorString>& dStrings); // icameracontrol.cpp:1602
	void SetDefaultCamera(ICameraControl* newDefault); // icameracontrol.cpp:1896
	ICameraControl* GetDefaultCamera();
	void SetBlending(ICameraControl* oldPrimary); // icameracontrol.cpp:1415
	void ApplyBlending(); // icameracontrol.cpp:1457
	ICameraControl* GetPrimaryCamera(); // icameracontrol.cpp:1471
	void TriggerDefaultCamera(const char* queryName, bool shouldUntriggerAllOthers, bool bSmoothTransition); // icameracontrol.cpp:1940
	void UnTriggerDefaultCamera(const char* queryName); // icameracontrol.cpp:1988
	void PushDefaultCamera(const char* queryName); // icameracontrol.cpp:2005
	void PopDefaultCamera(); // icameracontrol.cpp:2027
	bool IsDefaultCameraActive(const char* queryName); // icameracontrol.cpp:2037
	static void Debug_AdjustFrozenCamera(float time, TMatrix4& mat); // icameracontrol.cpp:344
	virtual void Debug_CameraUpdate(float elapsed, TMatrix4& CameraMatrix); // vtbl slot 131, icameracontrol.cpp:780
	virtual void Debug_ObjectCameraUpdate(float elapsed, TMatrix4& CameraMatrix); // vtbl slot 132, icameracontrol.cpp:526
	bool Debug_ObjectCameraUpdate_UpdateFocus(); // icameracontrol.cpp:747
	const char* Debug_ObjectCameraUpdate_GetFocusMeshName(); // icameracontrol.cpp:722
	virtual void Debug_CameraCheck(float elapsed); // vtbl slot 133, icameracontrol.cpp:408
	bool Debug_IsDebugMode() const { return m_CameraMode != 0; } // icameracontrol.h:288
	void Debug_SetCameraMode(int mode); // icameracontrol.cpp:972
	const char* Debug_GetCameraModeName(); // icameracontrol.cpp:946
	bool Debug_IsCameraLocked() const { return m_Debug_IsCameraLocked; } // icameracontrol.h:291
	void Debug_SetCameraLocked(bool Enable); // icameracontrol.cpp:494
	bool Debug_GetLockDebugCameraChange() const;
	void Debug_SetLockDebugCameraChange(bool LockDebugCameraChange); // icameracontrol.cpp:1039
	void Debug_UpdateObjectCameraTarget(bool Increment); // icameracontrol.cpp:1049
	void Debug_UpdateObjectCameraTarget(int& Index); // icameracontrol.cpp:1092
	int Debug_GetObjectCameraTarget() const; // icameracontrol.cpp:1109
	void Debug_SetLockedCameraMatrix(const TMatrix4&);
	virtual void GetCameraInput(bool& isMouse, TVector& move, TVector2& rot, TVector2& fovZoom, bool bFirstPerson, bool bBuffered, unsigned char eIS); // vtbl slot 134, icameracontrol.cpp:1618
	virtual void AddDefaultCameras(); // vtbl slot 135, icameracontrol.cpp:1730
	virtual void ReloadDefaultCameras(); // vtbl slot 136, icameracontrol.cpp:1818
	virtual void PrecacheDefaultCameras(); // vtbl slot 137, icameracontrol.cpp:1667
	virtual void SetTrait(unsigned int nTrait, TCameraControlComponentController& Dst); // vtbl slot 138, icameracontrol.cpp:2089
	virtual void CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst); // vtbl slot 139, icameracontrol.cpp:2142
	virtual TCameraControlComponentBase* SetupInstanceController(TXMLPropertyFormatter& f, const char* name); // vtbl slot 140, icameracontrol.cpp:2316
	virtual short Prop_SerializeNumberOfControllerItems() { return 18; } // vtbl slot 141, icameracontrol.h:312 // FUNCTION: SHH 0x1049ecd0
	virtual void Prop_SerializeControllerItems(TScriptDef* pScriptDef); // vtbl slot 142, icameracontrol.cpp:2045
	virtual void InitCombatEffectCamera(); // vtbl slot 143, icameracontrol.cpp:2196
	virtual void SetCombatEffectCamera(bool bOn, float zoomLevel, float distVsFOV, float interpTime, bool bIncludePlayer, float playerYOff, ICharacter* pEnemy, float enemyYOff, float maxRelDegrees); // vtbl slot 144, icameracontrol.cpp:2207
	virtual void TickCombatEffectCamera(float elapsed); // vtbl slot 145, icameracontrol.cpp:2282
	static ICameraControlManager* GetCameraControlManager() { return m_pSingleton; } // icameracontrol.h:320
	static void SetCameraControlManager(ICameraControlManager* pCameraControlManager) { m_pSingleton = pCameraControlManager; } // icameracontrol.h:321
	void SortCameras(); // icameracontrol.cpp:2171
	void EnableTraceLineFading(bool b); // icameracontrol.h:326
	const TCamData& GetCameraData();
	void SetCameraData(const TCamData&);
	float GetFOVForRenderer(); // icameracontrol.cpp:1178
	float GetFOV(); // icameracontrol.cpp:1200
	TRndCamera* GetRenderCamera(); // icameracontrol.h:337
	void AddScreenShake(IScreenShake* pShake); // icameracontrol.cpp:1214
	void RemoveScreenShake(IScreenShake* pShake); // icameracontrol.cpp:1226
	bool IsCameraLocked() const { return m_IsCameraLocked; } // icameracontrol.h:342
	void SetCameraLocked(bool value); // icameracontrol.cpp:1131
	bool IsCameraInputLocked() const { return m_IsCameraInputLocked; } // icameracontrol.h:345
	void SetCameraInputLocked(bool value) { m_IsCameraInputLocked = value; } // icameracontrol.h:346
	const TMatrix4& GetLockedCameraMatrix() const;
	void SetLockedCameraMatrix(const TMatrix4& LockedMatrix); // icameracontrol.cpp:1162
	float GetLockedFOV() const;
	void SetLockedFOV(float FOV) { m_LockedCameraFOV = FOV; } // icameracontrol.h:352
	void SetTempFOV(float FOV) { m_IsFOVTemp = true; m_LockedCameraFOV = FOV; } // icameracontrol.h:353
	const TMatrix4& GetCachedCameraMatrix() const { return m_CachedCameraMatrix; } // icameracontrol.h:355
	TRndCamera* m_pRenderCamera;
	TArray<IInstancePtr<IScreenShake> > m_activeScreenShakes;
	int m_CameraMode;
	bool m_SlayEdCameraSlowMode;
	bool m_Debug_IsCameraLocked;
	bool m_Debug_LockedInObjectCamera;
	bool m_DebugKeyHeld;
	bool m_LockDebugCameraChange;
	bool m_InputStreamWasLocked;
	TMatrix4 m_Debug_LockedCameraMatrix;
	int m_Debug_ObjectCameraFocusId;
	TVector m_Debug_Focus;
	TArray<IObject *> m_dDebug_FocusObjects;
	float m_Debug_Zoom;
	float m_Debug_Pitch;
	float m_Debug_Yaw;
	float m_MovementScale;
	float m_RotationScale;
	static const char* s_MASTERCAMERA_MODE_NAMES[];
	TControlInput m_controlInput;
	TArray<TActiveCameraControl> m_dActiveCameras;
	TArray<ICameraControl *> m_dDefaultCameras;
	ICameraControl* m_pDefaultCamera;
	TCameraControlBlender m_blender;
	TFullscreenEffect m_effect;
	bool m_bEnableTraceLineFading;
	float m_inputSmoothing;
	static bool s_bBlendToNewCamera;
protected:
	TCamData m_camData;
	bool m_IsCameraCached;
	TMatrix4 m_CachedCameraMatrix;
private:
	static ICameraControlManager* m_pSingleton;
	TStack<char const *> m_cameraStack;
	bool mPendingUnTrigger;
	char* mPendingUnTriggerName;
	ICameraControl* mPendingUnTriggerCamera;
	float m_LockedCameraFOV;
	TMatrix4 m_LockedCameraMatrix;
	bool m_IsCameraLocked;
	bool m_IsCameraInputLocked;
	bool m_IsFOVTemp;
	ECameraPriority m_maxPriority;
}; // sizeof 0x530 (X360: 0x520)

struct ICameraControlTriggerBound : public IEntity
{
	INSTANCE_DECLARE(ICameraControlTriggerBound, IEntity, true) // FUNCTION: SHH 0x1049f9d0 // FUNCTION: SHH 0x1049fa00 // FUNCTION: SHH 0x1049fa90 // FUNCTION: SHH 0x1049fac0 // FUNCTION: SHH 0x1049fae0
	ICameraControlTriggerBound();
	virtual ~ICameraControlTriggerBound();
	virtual bool Init();
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	virtual void Prop_Serialize();
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual bool ValidTouch(IObject* pObject);
	virtual void Resize(float units);
	IInstancePtr<ICameraControl> m_pCameraControl;
	TCollisionBound m_bound;
	bool m_bTriggerOnceOnly;
	unsigned int m_triggerCount;
}; // sizeof 0x250 (X360: 0x240)

inline TRndCamera* ICameraControlManager::GetRenderCamera()
{
	return m_pRenderCamera;
}
extern const char* g_pPresetDesc[10];
#endif
