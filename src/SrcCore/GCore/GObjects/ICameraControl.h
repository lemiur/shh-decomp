#ifndef ICAMERACONTROL_H
#define ICAMERACONTROL_H
#include "IEntity.h"
#include "CameraControlComponents.h"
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
    const TCamData& GetCameraData() const; // icameracontrol.h:473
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
    void SetCameraData(const TCamData& camData); // icameracontrol.h:474
    const char* GetName(); // icameracontrol.cpp:2942
    void SetPriority(ECameraPriority _priority); // icameracontrol.h:477
    ECameraPriority GetPriority(); // icameracontrol.h:478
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
    ICameraControlHelper(); // icameracontrol.cpp:2986 // STUB: SHH 0x1049a950
    virtual ~ICameraControlHelper(); // override, icameracontrol.cpp:2993 // FUNCTION: SHH 0x1049f990
    virtual bool Init(); // override, icameracontrol.cpp:2998
    virtual void Prop_Serialize(); // override, icameracontrol.cpp:3005 // STUB: SHH 0x1049aa20
    virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, icameracontrol.cpp:3013
    virtual TString GetDebugString(); // vtbl slot 130, icameracontrol.cpp:3035
    virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList); // STUB: SHH 0x1049aae0
    ICameraControl* m_pCameraControl; /* +0x220 (X360: +0x210) */
    THelperBound m_helperBound; /* +0x224 (X360: +0x214) */
}; // sizeof 0x230 (X360)

#endif
