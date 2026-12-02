#ifndef CAMERACONTROLCOMPONENTS_H
#define CAMERACONTROLCOMPONENTS_H

#include "StdRTTI.h"
#include "TProperty.h"
#include "../TCameraInterp.h"
#include "StdCollision.h"
#include "StdMathBound.h"
#include "../IInstancePtr.hpp"

struct TTypeInfoPrim;
struct ICameraControl;
struct TCamData;
struct TCameraControlComponentBase;
struct TScriptDef;
struct TScriptMessage;
struct TXMLPropertyFormatter;
struct TControlInput;
struct TColorString;
struct TInstRenderData;
struct TString;

// The XML name accessors share one PDB line. This macro name is reconstructed.
#define CAMERA_COMPONENT_XML_DECLARE(Name) \
	virtual const char* XML_GetInstName() const { return XML_GetName(); } \
	static const char* XML_GetName() { return Name; }

struct TPropVector {
    TPropVector(); // cameracontrolcomponents.cpp:1660
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1667
    TVector& Get(); // cameracontrolcomponents.h:91
    TString GetDebugString(); // cameracontrolcomponents.cpp:1676
    TVector m_v; /* +0x000 */ // check alignment
}; // sizeof 0x10

struct TObjectPoint {
    TObjectPoint(); // cameracontrolcomponents.cpp:1694
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1706
    void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1717
    bool Init(); // cameracontrolcomponents.cpp:1747
    void InitObjects(); // cameracontrolcomponents.cpp:1760
    bool Update(); // cameracontrolcomponents.cpp:1773
    void GetPoint(TVector& point); // cameracontrolcomponents.h:109
    float GetRadius(); // cameracontrolcomponents.h:110
    void GetBoundBox(TBoundBox&);
    void GetBoundSphere(TSphere&);
    TString GetDebugString(); // cameracontrolcomponents.cpp:1835
    IObject* GetObject(); // cameracontrolcomponents.cpp:1847
    bool m_bUsePlayer; /* +0x000 */
    IInstancePtr<IObject> m_pObject; /* +0x004 */
    int m_objId; /* +0x008 */
    TPropVector m_offset; /* +0x010 */ // check alignment
    unsigned int m_objectOrWorldRelative; /* +0x020 */
    TSphere m_sphere; /* +0x024 */
    TBoundBox m_box; /* +0x034 */
    bool m_bInitializedObjects; /* +0x04C */
}; // sizeof 0x50

struct TPrimaryFocus {
    TPrimaryFocus(); // cameracontrolcomponents.cpp:1858
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1867
    void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1877
    bool Init(); // cameracontrolcomponents.cpp:1886
    void Update(TVector* center); // cameracontrolcomponents.cpp:1893












































































    void GetFocalPoint(TVector& point) { point = m_focalPoint; } // cameracontrolcomponents.h:141
    float GetRadius(); // cameracontrolcomponents.h:142
    void GetBoundBox(TBoundBox&);
    void GetBoundSphere(TSphere& sphere); // cameracontrolcomponents.h:144
    bool IsActive(); // cameracontrolcomponents.h:145
    TString GetDebugString(); // cameracontrolcomponents.cpp:1922
    TObjectPoint m_point; /* +0x000 */ // check alignment (holds TPropVector)
    TVector m_focalPoint; /* +0x050 */ // check alignment
    bool m_bActive; /* +0x060 */
    float m_rejectDistance; /* +0x064 */
    float m_clampDistance; /* +0x068 */
}; // sizeof 0x70

struct TCameraControlComponentBase : public TRTTI /* +0x0 */ {







































































































































































	RTTI_DECLARE(TCameraControlComponentBase, TRTTI) // FUNCTION: SHH 0x1047fcd0 // FUNCTION: SHH 0x1047fd00 // FUNCTION: SHH 0x1047fd30 // cameracontrolcomponents.h:322
    CAMERA_COMPONENT_XML_DECLARE("ComponentBase") // cameracontrolcomponents.h:323 // FUNCTION: SHH 0x1047fd50
    TCameraControlComponentBase(); // cameracontrolcomponents.cpp:92
    virtual ~TCameraControlComponentBase(); // override, cameracontrolcomponents.cpp:98
    virtual void Init(ICameraControl* pOwner); // vtbl slot 6, cameracontrolcomponents.cpp:103


    virtual void Reset(TCamData& camData, float resetTime) {} // vtbl slot 7, cameracontrolcomponents.h:329
    virtual void Trigger() {} // vtbl slot 8, cameracontrolcomponents.h:330 // FUNCTION: SHH 0x1047fd70
    virtual void UnTrigger() {} // vtbl slot 9, cameracontrolcomponents.h:331 // FUNCTION: SHH 0x1047fd80
    virtual void SetCameraMode(int mode) {} // vtbl slot 10, cameracontrolcomponents.h:332
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 11, cameracontrolcomponents.cpp:109
    virtual void PreCache(ICameraControl* pOwner) {} // vtbl slot 12, cameracontrolcomponents.h:334
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner);




    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) {} // vtbl slot 13, cameracontrolcomponents.h:340

    virtual void XML_Serialize(TXMLPropertyFormatter& formatter) {} // vtbl slot 14, cameracontrolcomponents.h:342 // FUNCTION: SHH 0x1047fd90
    virtual int GetComponentId() const = 0; // vtbl slot 15
    virtual void ModifyCameraData(TCamData&, TControlInput&, bool) = 0; // vtbl slot 16

    virtual void PostBlendCameraData(const TCamData& camData) {} // vtbl slot 17, cameracontrolcomponents.h:346
    virtual void BlendFinal(bool BlendingIn) {} // vtbl slot 18, cameracontrolcomponents.h:347 // FUNCTION: SHH 0x1047fda0
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // vtbl slot 19, cameracontrolcomponents.cpp:123
    virtual void RenderCameraDebug() {} // vtbl slot 20, cameracontrolcomponents.h:349
    ICameraControl* m_pOwner; /* +0x004 */
}; // sizeof 0x8

struct TCamData : public TCameraPFFR /* +0x0 */ {
    TCamData(); // cameracontrolcomponents.cpp:1640
    TString GetDebugString(); // cameracontrolcomponents.cpp:1649
    float m_elapsed; /* +0x040 */
}; // sizeof 0x50

struct TCameraControlComponentController : public TControllerInterface<unsigned int,TCameraControlComponentBase> /* +0x0 */ {
    TCameraControlComponentController(); // cameracontrolcomponents.cpp:2476
    TCameraControlComponentController(const TCameraControlComponentController& aController); // cameracontrolcomponents.cpp:2482
    ~TCameraControlComponentController(); // cameracontrolcomponents.cpp:2488
    TCameraControlComponentController& operator=(const TCameraControlComponentController& aController); // cameracontrolcomponents.cpp:2502
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:2512
    void SetData(unsigned int Trait, TCameraControlComponentBase* pInfo); // cameracontrolcomponents.cpp:2520
}; // sizeof 0x8

#endif
