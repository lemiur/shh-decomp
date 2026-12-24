#ifndef CAMERACONTROLCOMPONENTS_H
#define CAMERACONTROLCOMPONENTS_H

#include "StdRtti.h"
#include "TProperty.h"
#include "../TCameraInterp.h"
#include "StdCollision.h"
#include "StdMathBound.h"
#include "../IInstancePtr.hpp"
#include "CameraTools.h"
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
struct ICameraControlHelper;
// The XML name accessors share one PDB line. This macro name is reconstructed.
#define CAMERA_COMPONENT_XML_DECLARE(Name) \
	virtual const char* XML_GetInstName() const { return XML_GetName(); } \
	static const char* XML_GetName() { return Name; }
// A vector that can be edited in the property editor.
struct TPropVector {
    TPropVector(); // cameracontrolcomponents.cpp:1660
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1667
    TVector& Get() { return m_v; } // cameracontrolcomponents.h:91
    TString GetDebugString(); // cameracontrolcomponents.cpp:1676
    TVector m_v; /* +0x000 */ // check alignment
}; // sizeof 0x10
// A point in the world given by an object (or the player) and an offset from it.
struct TObjectPoint {
    TObjectPoint(); // cameracontrolcomponents.cpp:1694
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1706
    void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1717
    bool Init(); // cameracontrolcomponents.cpp:1747
    void InitObjects(); // cameracontrolcomponents.cpp:1760
    bool Update(); // cameracontrolcomponents.cpp:1773
    void GetPoint(TVector& point) { point = m_sphere.center; } // cameracontrolcomponents.h:109
    float GetRadius() { return m_sphere.radius; } // cameracontrolcomponents.h:110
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
// A focus point for the camera, with limits on its distance from the first focus.
struct TPrimaryFocus { // FUNCTION: SHH 0x10483690
    TPrimaryFocus(); // cameracontrolcomponents.cpp:1858
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1867
    void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1877
    bool Init(); // cameracontrolcomponents.cpp:1886
    void Update(TVector* center); // cameracontrolcomponents.cpp:1893












































































    void GetFocalPoint(TVector& point) { point = m_focalPoint; } // cameracontrolcomponents.h:141
    float GetRadius() { return m_point.GetRadius(); } // cameracontrolcomponents.h:142
    void GetBoundBox(TBoundBox&);
    void GetBoundSphere(TSphere& sphere) { sphere.center = m_focalPoint; sphere.radius = m_point.GetRadius(); } // cameracontrolcomponents.h:144
    bool IsActive() { return m_bActive; } // cameracontrolcomponents.h:145
    TString GetDebugString(); // cameracontrolcomponents.cpp:1922
    TObjectPoint m_point; /* +0x000 */ // check alignment (holds TPropVector)
    TVector m_focalPoint; /* +0x050 */ // check alignment
    bool m_bActive; /* +0x060 */
    float m_rejectDistance; /* +0x064 */
    float m_clampDistance; /* +0x068 */
}; // sizeof 0x70
// Camera position, focal point, roll and field of view, plus the frame time.
struct TCamData : public TCameraPFFR /* +0x0 */ { // FUNCTION: SHH 0x104800f0
    TCamData(); // cameracontrolcomponents.cpp:1640
    TString GetDebugString(); // cameracontrolcomponents.cpp:1649
    float m_elapsed; /* +0x040 */
}; // sizeof 0x50
// Fades objects that stand between the camera and its focus, and blends camera matrices.
struct TCameraUtility {
    static TArray<int> m_dFadedObjectIds;
    static void Set_FadeOpacity(IObject* pObject, float opacity, float elapsed); // cameracontrolcomponents.cpp:2553
    static void AddFadingObject(float elapsed, IObject* pObject, float opacity); // cameracontrolcomponents.cpp:2567
    static void ManageFadingObjects(float elapsed); // cameracontrolcomponents.cpp:2580
    static bool TraceLineFadeObjects(float elapsed, const TVector& _focus, const TVector& _target, float radius); // cameracontrolcomponents.cpp:2603
    static bool InterpolateCameraMatrix(float t, const TMatrix4& From, TMatrix4& To); // cameracontrolcomponents.cpp:2533
}; // sizeof 0x1
extern const char* g_pDescBounds[6];
struct THelperBound {
    THelperBound(); // cameracontrolcomponents.cpp:1943
    void Init(IObject* pOwner); // cameracontrolcomponents.cpp:1954
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1960
    bool ContainsPoint(const TVector& v) const; // cameracontrolcomponents.cpp:2015
    void ConstrainPoint(TVector& pos, TVector* foc); // cameracontrolcomponents.cpp:2037
    TString GetDebugString(); // cameracontrolcomponents.cpp:2106
    float m_radius; /* +0x000 */
    float m_height; /* +0x004 */
    float m_width; /* +0x008 */
    float m_length; /* +0x00C */
    enum {
        HB_POINT = 0,
        HB_CYLINDER = 1,
        HB_SPHERE = 2,
        HB_BOX = 3,
        HB_PLANE = 4,
    } m_type; /* +0x010 */
    IObject* m_pOwner; /* +0x014 */
    void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, unsigned int flags);
}; // sizeof 0x18 on PC and Xbox 360




























// Settings of a full-screen effect for a camera switch. Defaults to no effect and a duration of 1 second.
struct TFullscreenEffectData { // FUNCTION: SHH 0x10483100
    TFullscreenEffectData() { m_type = FED_NONE; m_dir = FED_LEFTTORIGHT; m_duration = 1.0f; } // cameracontrolcomponents.h:220
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:2367
    void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:2377
    bool Toggle(bool bOn); // cameracontrolcomponents.cpp:2422
    enum EFED_TYPE {
        FED_NONE = 0,
        FED_XFADE = 1,
        FED_WIPE = 2,
        FED_BLUR = 3,
        FED_RADIAL_BLUR = 4,
    };
    EFED_TYPE m_type; /* +0x000 */
    enum {
        FED_LEFTTORIGHT = 0,
        FED_RIGHTTOLEFT = 1,
        FED_TOPTOBOTTOM = 2,
        FED_BOTTOMTOTOP = 3,
    } m_dir; /* +0x004 */
    float m_duration; /* +0x008 */
    TString m_EffectName; /* +0x00C */
}; // sizeof 0x10







// Runs a full-screen effect during a camera switch. The effects are not implemented, so nothing is shown.
struct TFullscreenEffect {
    TFullscreenEffect() { m_bActive = false; } // cameracontrolcomponents.h:250

    bool IsActive() { return m_bActive; } // cameracontrolcomponents.h:252
    void Tick(float elapsed); // cameracontrolcomponents.cpp:2319
    void Set(TFullscreenEffectData& effect); // cameracontrolcomponents.cpp:2334
    bool m_bActive; /* +0x000 */
    float m_elapsed; /* +0x004 */
    TFullscreenEffectData m_data; /* +0x008 */
}; // sizeof 0x18





// Runs the blend from one camera control to another.
struct TCameraControlBlender {
    TCameraControlBlender() { m_bActive = false; m_bCacheActive = false; m_from = 0; m_to = 0; } // cameracontrolcomponents.h:266 // FUNCTION: SHH 0x1049eb00

    bool IsActive() { return m_bActive; } // cameracontrolcomponents.h:268
    void Tick(float elapsed); // cameracontrolcomponents.cpp:2167
    void Set(TInterpTime& time, ICameraControl* from, ICameraControl* to, TCamData& current); // cameracontrolcomponents.cpp:2180
    void GetData(TCamData& data); // cameracontrolcomponents.cpp:2197
    bool StillTicking() { return m_elapsed <= m_time.GetDuration(); } // cameracontrolcomponents.h:272
    bool m_bActive; /* +0x000 */
    bool m_bCacheActive; /* +0x001 */
    float m_elapsed; /* +0x004 */
    TInterpTime m_time; /* +0x008 */
    TCamData m_cache; /* +0x010 */ // check alignment
    ICameraControl* m_from; /* +0x060 */
    ICameraControl* m_to; /* +0x064 */
}; // sizeof 0x70






// Describes when and how to blend to or from a camera control.
struct TCameraControlBlenderData {
    TCameraControlBlenderData(); // cameracontrolcomponents.h:289

    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:2221
    void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:2234
    TString GetDebugString(); // cameracontrolcomponents.cpp:2262
    int ScoreBlender(ICameraControl* owner, ICameraControl* from, ICameraControl* to); // cameracontrolcomponents.cpp:2273
    enum {
        BLEND_IN = 0,
        BLEND_OUT = 1,
        BLEND_INANDOUT = 2,
    } m_dir; /* +0x000 */
    bool m_bScoreBoost; /* +0x004 */
    IInstancePtr<ICameraControl> m_specificCamera; /* +0x008 */
    TInterpTime m_interpTime; /* +0x00C */
    TFullscreenEffectData m_effectData; /* +0x014 */
    TString m_specificCameraName; /* +0x024 */
}; // sizeof 0x28













// One step in computing a camera's view. A camera control runs its components in order, and each one changes
// the camera data that the previous one left.
struct TCameraControlComponentBase : public TRTTI /* +0x0 */ {
	RTTI_DECLARE(TCameraControlComponentBase, TRTTI) // FUNCTION: SHH 0x1047fcd0 // FUNCTION: SHH 0x1047fd00 // FUNCTION: SHH 0x1047fd30 // FUNCTION: SHH 0x10471940 // cameracontrolcomponents.h:322
    CAMERA_COMPONENT_XML_DECLARE("ComponentBase") // cameracontrolcomponents.h:323 // FUNCTION: SHH 0x1047fd50
    TCameraControlComponentBase(); // cameracontrolcomponents.cpp:92
    virtual ~TCameraControlComponentBase(); // override, cameracontrolcomponents.cpp:98
    virtual void Init(ICameraControl* pOwner); // vtbl slot 6, cameracontrolcomponents.cpp:103

    // Called when the camera is reset; does nothing unless a component overrides it.
    virtual void Reset(TCamData& camData, float resetTime) {} // vtbl slot 7, cameracontrolcomponents.h:329 // FUNCTION: SHH 0x10471830
    virtual void Trigger() {} // vtbl slot 8, cameracontrolcomponents.h:330 // FUNCTION: SHH 0x1047fd70
    virtual void UnTrigger() {} // vtbl slot 9, cameracontrolcomponents.h:331 // FUNCTION: SHH 0x1047fd80
    virtual void SetCameraMode(int mode) {} // vtbl slot 10, cameracontrolcomponents.h:332 // FUNCTION: SHH 0x10471840
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 11, cameracontrolcomponents.cpp:109
    virtual void PreCache(ICameraControl* pOwner) {} // vtbl slot 12, cameracontrolcomponents.h:334 // FUNCTION: SHH 0x10471850
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // vtbl slot 13



    // Called for script messages sent to the camera; ignores them unless a component overrides it.
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) {} // vtbl slot 14, cameracontrolcomponents.h:340 // FUNCTION: SHH 0x10471860
    // Has nothing to read or write unless a component overrides it.
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter) {} // vtbl slot 15, cameracontrolcomponents.h:342 // FUNCTION: SHH 0x1047fd90
    virtual int GetComponentId() const = 0; // vtbl slot 16
    virtual void ModifyCameraData(TCamData&, TControlInput&, bool) = 0; // vtbl slot 17
    // Receives the camera data after blending; ignored by default.
    virtual void PostBlendCameraData(const TCamData& camData) {} // vtbl slot 18, cameracontrolcomponents.h:346 // FUNCTION: SHH 0x10471870
    virtual void BlendFinal(bool BlendingIn) {} // vtbl slot 19, cameracontrolcomponents.h:347 // FUNCTION: SHH 0x1047fda0
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // vtbl slot 20, cameracontrolcomponents.cpp:123
    virtual void RenderCameraDebug() {} // vtbl slot 21, cameracontrolcomponents.h:349 // FUNCTION: SHH 0x10471880
    ICameraControl* m_pOwner; /* +0x004 */
}; // sizeof 0x8






// Holds one camera component of a type that can be chosen in the editor, and owns it.
struct TCameraControlComponentController : public TControllerInterface<unsigned int,TCameraControlComponentBase> /* +0x0 */ {
    TCameraControlComponentController(); // cameracontrolcomponents.cpp:2476
    TCameraControlComponentController(const TCameraControlComponentController& aController); // cameracontrolcomponents.cpp:2482
    ~TCameraControlComponentController(); // cameracontrolcomponents.cpp:2488
    TCameraControlComponentController& operator=(const TCameraControlComponentController& aController); // cameracontrolcomponents.cpp:2502
    void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:2512
    void SetData(unsigned int Trait, TCameraControlComponentBase* pInfo); // cameracontrolcomponents.cpp:2520
}; // sizeof 0x8








// Keeps the list of objects that the camera looks at, and the sphere around them.
struct TCamComPrimaryFocusList : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComPrimaryFocusList> /* +0x8 */ {
    RTTI_DECLARE(TCamComPrimaryFocusList, TCameraControlComponentBase) // FUNCTION: SHH 0x1047fdf0 // FUNCTION: SHH 0x1047fe20 // FUNCTION: SHH 0x1047fea0 // FUNCTION: SHH 0x1047fed0 // cameracontrolcomponents.h:377
    CAMERA_COMPONENT_XML_DECLARE("ComponentPrimaryFocusList") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:378 // FUNCTION: SHH 0x1047fef0
    TCamComPrimaryFocusList(); // cameracontrolcomponents.cpp:174
    virtual ~TCamComPrimaryFocusList(); // cameracontrolcomponents.cpp:179 // FUNCTION: SHH 0x1047ff30
    virtual void Init(ICameraControl* pOwner); // cameracontrolcomponents.cpp:184
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:196
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:213





    // Identifies the "Focus Primary" component, which other components look up by this id.
    virtual int GetComponentId() const { return 1; } // cameracontrolcomponents.h:390 // FUNCTION: SHH 0x1047ff10
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:221
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:274
    virtual void RenderCameraDebug(); // cameracontrolcomponents.cpp:288


    float GetRadius() { return m_sphere.radius; } // cameracontrolcomponents.h:396
    TObjectPoint* GetPrimaryFocusPoint(); // cameracontrolcomponents.cpp:268
    TSphere m_sphere; /* +0x008 */
    TArray<TPrimaryFocus> m_dFocusList; /* +0x018 */
}; // sizeof 0x38





// Places the camera, at a fixed point, relative to the focus, or along a keyframed rail.
struct TCamComPositioning : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComPositioning> /* +0x8 */ {
    RTTI_DECLARE(TCamComPositioning, TCameraControlComponentBase) // FUNCTION: SHH 0x1047ff70 // FUNCTION: SHH 0x1047ffa0 // FUNCTION: SHH 0x10480020 // FUNCTION: SHH 0x10480050 // cameracontrolcomponents.h:408
    CAMERA_COMPONENT_XML_DECLARE("ComponentPositioning") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:409 // FUNCTION: SHH 0x10480070
    TCamComPositioning(); // cameracontrolcomponents.cpp:305
    virtual ~TCamComPositioning(); // cameracontrolcomponents.cpp:313 // FUNCTION: SHH 0x104800b0
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:318
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:338





    // Identifies the "Positioning" component.
    virtual int GetComponentId() const { return 2; } // cameracontrolcomponents.h:420 // FUNCTION: SHH 0x10480090
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:364
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:441
    unsigned int m_type; /* +0x008 */
    float m_keyTime; /* +0x00C */
    IInstancePtr<ICameraControlHelper> m_helper; /* +0x010 */
}; // sizeof 0x14






// Keeps the camera within a minimum and maximum distance of its focus.
struct TCamComConstrainDistance : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComConstrainDistance> /* +0x8 */ {
    RTTI_DECLARE(TCamComConstrainDistance, TCameraControlComponentBase) // FUNCTION: SHH 0x10480100 // FUNCTION: SHH 0x10480130 // FUNCTION: SHH 0x104801b0 // FUNCTION: SHH 0x104801e0 // cameracontrolcomponents.h:435
    CAMERA_COMPONENT_XML_DECLARE("ComponentConstrainDistance") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:436 // FUNCTION: SHH 0x10480200
    TCamComConstrainDistance(); // cameracontrolcomponents.cpp:484
    virtual ~TCamComConstrainDistance(); // cameracontrolcomponents.cpp:492 // FUNCTION: SHH 0x10480240
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:497
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:515





    // Identifies the "Constrain Distance" component.
    virtual int GetComponentId() const { return 3; } // cameracontrolcomponents.h:447 // FUNCTION: SHH 0x10480220
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:524
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:553
    float m_min; /* +0x008 */
    float m_max; /* +0x00C */
    bool m_bUseRanged; /* +0x010 */
}; // sizeof 0x14






// Keeps the camera inside the bounding shape of a helper object.
struct TCamComConstrainPosition : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComConstrainPosition> /* +0x8 */ {
    RTTI_DECLARE(TCamComConstrainPosition, TCameraControlComponentBase) // FUNCTION: SHH 0x10480280 // FUNCTION: SHH 0x104802b0 // FUNCTION: SHH 0x10480330 // FUNCTION: SHH 0x10480360 // cameracontrolcomponents.h:462
    CAMERA_COMPONENT_XML_DECLARE("ComponentConstrainPosition") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:463 // FUNCTION: SHH 0x10480380
    TCamComConstrainPosition(); // cameracontrolcomponents.cpp:566
    virtual ~TCamComConstrainPosition(); // cameracontrolcomponents.cpp:572 // FUNCTION: SHH 0x104803c0
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:577
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:596





    // Identifies the "Constrain Position" component.
    virtual int GetComponentId() const { return 4; } // cameracontrolcomponents.h:474 // FUNCTION: SHH 0x104803a0
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:602
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:614
    IInstancePtr<ICameraControlHelper> m_helper; /* +0x008 */
}; // sizeof 0xC






// Limits how far the view can turn away from the axis of the camera object or a helper object.
struct TCamComConstrainRotation : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComConstrainRotation> /* +0x8 */ {
    RTTI_DECLARE(TCamComConstrainRotation, TCameraControlComponentBase) // FUNCTION: SHH 0x10480400 // FUNCTION: SHH 0x10480430 // FUNCTION: SHH 0x104804b0 // FUNCTION: SHH 0x104804e0 // cameracontrolcomponents.h:487
    CAMERA_COMPONENT_XML_DECLARE("ComponentConstrainRotation") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:488 // FUNCTION: SHH 0x10480500
    TCamComConstrainRotation(); // cameracontrolcomponents.cpp:627
    virtual ~TCamComConstrainRotation(); // cameracontrolcomponents.cpp:636 // FUNCTION: SHH 0x10480540
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:641
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:663





    // Identifies the "Constrain Rotation" component.
    virtual int GetComponentId() const { return 5; } // cameracontrolcomponents.h:499 // FUNCTION: SHH 0x10480520
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:673
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:721
    IInstancePtr<ICameraControlHelper> m_helper; /* +0x008 */
    float m_maxYaw; /* +0x00C */
    float m_maxPitch; /* +0x010 */
    bool m_bKeepPositionFixed; /* +0x014 */
}; // sizeof 0x18





// Keeps the field of view within limits that a script message can change.
struct TCamComConstrainFOV : public TCameraControlComponentBase, public TControllerItemInterface<TCamComConstrainFOV>
{
    RTTI_DECLARE(TCamComConstrainFOV, TCameraControlComponentBase) // FUNCTION: SHH 0x10480580 // FUNCTION: SHH 0x104805b0 // FUNCTION: SHH 0x10480630 // FUNCTION: SHH 0x10480660
    CAMERA_COMPONENT_XML_DECLARE("ComponentConstrainFOV") // FUNCTION: SHH 0x10480680
    TCamComConstrainFOV();
    virtual ~TCamComConstrainFOV();
    virtual void Prop_Serialize(TScriptDef* pScriptDef);
    virtual void Init(ICameraControl* pOwner);
    virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner);
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter);





    // Identifies the "Constrain FOV" component.
    virtual int GetComponentId() const { return 6; } // FUNCTION: SHH 0x104806a0
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime);
    virtual void GetDebugStrings(TArray<TColorString>& dStrings);


    void SetNewFOVLimits(float newMin, float newMax) { m_min.SetNewTarget(newMin); m_max.SetNewTarget(newMax); }
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage);

    float m_MinFOV;
    float m_MaxFOV;
    float m_SmoothTime;
    TSmoother<float> m_min;
    TSmoother<float> m_max;
};






// Lets the player orbit the camera around its focus.
struct TCamComControlOrientation : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComControlOrientation> /* +0x8 */ {
    RTTI_DECLARE(TCamComControlOrientation, TCameraControlComponentBase) // FUNCTION: SHH 0x10480700 // FUNCTION: SHH 0x10480730 // FUNCTION: SHH 0x104807b0 // FUNCTION: SHH 0x104807e0 // cameracontrolcomponents.h:551
    CAMERA_COMPONENT_XML_DECLARE("ComponentControlOrientation") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:552 // FUNCTION: SHH 0x10480800
    TCamComControlOrientation(); // cameracontrolcomponents.cpp:832
    virtual ~TCamComControlOrientation(); // cameracontrolcomponents.cpp:839 // FUNCTION: SHH 0x10480840
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:844
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:862





    // Identifies the "Control Orientation" component.
    virtual int GetComponentId() const { return 7; } // cameracontrolcomponents.h:563 // FUNCTION: SHH 0x10480820
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:870
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:910
    float m_yawRate; /* +0x008 */
    float m_pitchRate; /* +0x00C */
}; // sizeof 0x10






// Lets the player look around from the camera's position, within angle limits.
struct TCamComControlPivot : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComControlPivot> /* +0x8 */ {
    RTTI_DECLARE(TCamComControlPivot, TCameraControlComponentBase) // FUNCTION: SHH 0x104808f0 // FUNCTION: SHH 0x10480920 // FUNCTION: SHH 0x104809a0 // FUNCTION: SHH 0x104809d0 // cameracontrolcomponents.h:577
    CAMERA_COMPONENT_XML_DECLARE("ComponentControlPivot") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:578 // FUNCTION: SHH 0x104809f0
    TCamComControlPivot(); // cameracontrolcomponents.cpp:937
    virtual ~TCamComControlPivot(); // cameracontrolcomponents.cpp:942 // FUNCTION: SHH 0x10480a30
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:947
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:969





    // Identifies the "Control Pivot" component.
    virtual int GetComponentId() const { return 8; } // cameracontrolcomponents.h:589 // FUNCTION: SHH 0x10480a10
    virtual void Trigger(); // cameracontrolcomponents.cpp:981
    virtual void Reset(TCamData& camData, float resetTime); // cameracontrolcomponents.cpp:992
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:1003
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:1040
    float m_TargetPitch; /* +0x008 */
    float m_TargetYaw; /* +0x00C */
    float m_PitchSmooth; /* +0x010 */
    float m_YawSmooth; /* +0x014 */
    float m_yawRate; /* +0x018 */
    float m_pitchRate; /* +0x01C */
    float m_yawMax; /* +0x020 */
    float m_pitchMax; /* +0x024 */
    float m_yaw; /* +0x028 */
    float m_pitch; /* +0x02C */
    bool m_AutoCenter; /* +0x030 */
}; // sizeof 0x34











// Pulls the camera towards its focus when geometry is in the way.
struct TCamComCollideGeometry : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComCollideGeometry> /* +0x8 */ {
    RTTI_DECLARE(TCamComCollideGeometry, TCameraControlComponentBase) // FUNCTION: SHH 0x10480a70 // FUNCTION: SHH 0x10480aa0 // FUNCTION: SHH 0x10480b20 // FUNCTION: SHH 0x10480b50 // cameracontrolcomponents.h:619
    CAMERA_COMPONENT_XML_DECLARE("ComponentCollideGeometry") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:620 // FUNCTION: SHH 0x10480b70
    TCamComCollideGeometry(); // cameracontrolcomponents.cpp:1067
    virtual ~TCamComCollideGeometry(); // cameracontrolcomponents.cpp:1072 // FUNCTION: SHH 0x10480bb0
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1077
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1094





    // Identifies the "Collide Geometry" component.
    virtual int GetComponentId() const { return 9; } // cameracontrolcomponents.h:631 // FUNCTION: SHH 0x10480b90
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:1102
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:1135
    bool m_IsColliding; /* +0x008 */
    float m_traceRadius; /* +0x00C */
    float m_t0to1; /* +0x010 */
    TVector m_wallNormal; /* +0x020 */ // check alignment
}; // sizeof 0x30







// Makes the camera follow its position, focus and field of view with a delay.
struct TCamComSmoothing : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComSmoothing> /* +0x8 */ {
    RTTI_DECLARE(TCamComSmoothing, TCameraControlComponentBase) // FUNCTION: SHH 0x10480bf0 // FUNCTION: SHH 0x10480c20 // FUNCTION: SHH 0x10480ca0 // FUNCTION: SHH 0x10480cd0 // cameracontrolcomponents.h:648
    CAMERA_COMPONENT_XML_DECLARE("ComponentSmoothing") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:649 // FUNCTION: SHH 0x10480cf0
    TCamComSmoothing(); // cameracontrolcomponents.cpp:1153
    virtual ~TCamComSmoothing(); // cameracontrolcomponents.cpp:1161 // FUNCTION: SHH 0x10480d30
    virtual void Reset(TCamData& camData, float resetTime); // cameracontrolcomponents.cpp:1185
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1166
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1192





    // Identifies the "Smoothing" component.
    virtual int GetComponentId() const { return 10; } // cameracontrolcomponents.h:661 // FUNCTION: SHH 0x10480d10
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:1201
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:1218
    float m_focusSmoothing; /* +0x008 */
    float m_positionSmoothing; /* +0x00C */
    float m_fovSmoothing; /* +0x010 */
    TCamData m_lastData; /* +0x020 */ // check alignment
}; // sizeof 0x70






// Frames the focus objects by changing the camera's distance and field of view.
struct TCamComFraming : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComFraming> /* +0x8 */ {
    RTTI_DECLARE(TCamComFraming, TCameraControlComponentBase) // FUNCTION: SHH 0x10480d70 // FUNCTION: SHH 0x10480da0 // FUNCTION: SHH 0x10480e20 // FUNCTION: SHH 0x10480e50 // cameracontrolcomponents.h:677
    CAMERA_COMPONENT_XML_DECLARE("ComponentFraming") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:678 // FUNCTION: SHH 0x10480e70
    TCamComFraming(); // cameracontrolcomponents.cpp:1231
    virtual ~TCamComFraming(); // cameracontrolcomponents.cpp:1240 // FUNCTION: SHH 0x10480eb0
    virtual void Init(ICameraControl* pOwner); // cameracontrolcomponents.cpp:1245
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1256
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1275





    // Identifies the "Framing" component.
    virtual int GetComponentId() const { return 11; } // cameracontrolcomponents.h:690 // FUNCTION: SHH 0x10480e90
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:1284
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:1341
    TCamComPrimaryFocusList* m_focusList; /* +0x008 */
    float m_frameSize; /* +0x00C */
    float m_distVsFov; /* +0x010 */
    float m_defaultFov; /* +0x014 */
}; // sizeof 0x18






// Holds the blend settings for switching to or from this camera; never changes the camera data itself.
struct TCamComBlending : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComBlending> /* +0x8 */ {
    RTTI_DECLARE(TCamComBlending, TCameraControlComponentBase) // FUNCTION: SHH 0x10480ef0 // FUNCTION: SHH 0x10480f20 // FUNCTION: SHH 0x10480fa0 // FUNCTION: SHH 0x10480fd0 // cameracontrolcomponents.h:706
    CAMERA_COMPONENT_XML_DECLARE("ComponentBlending") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:707 // FUNCTION: SHH 0x10480ff0
    TCamComBlending(); // cameracontrolcomponents.cpp:1353
    virtual ~TCamComBlending(); // cameracontrolcomponents.cpp:1358 // FUNCTION: SHH 0x10481030
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1363
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1380





    // Identifies the "Blending" component. ICameraControl::FindBestBlender looks for this id.
    virtual int GetComponentId() const { return 13; } // cameracontrolcomponents.h:718 // FUNCTION: SHH 0x10481010
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:1390
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:1395
    void FindBestBlender(ICameraControl* from, ICameraControl* to, int& bestScore, TCameraControlBlenderData** bestBlender); // cameracontrolcomponents.cpp:1403
    TArray<TCameraControlBlenderData> m_dBlenderList; /* +0x008 */
}; // sizeof 0x28







// Shifts the view to the side that the focus object faces, to show more of the way ahead.
struct TCamComLookAhead : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComLookAhead> /* +0x8 */ {
    RTTI_DECLARE(TCamComLookAhead, TCameraControlComponentBase) // FUNCTION: SHH 0x10481070 // FUNCTION: SHH 0x104810a0 // FUNCTION: SHH 0x10481120 // FUNCTION: SHH 0x10481150 // cameracontrolcomponents.h:733
    CAMERA_COMPONENT_XML_DECLARE("ComponentLookAhead") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:734 // FUNCTION: SHH 0x10481170
    TCamComLookAhead(); // cameracontrolcomponents.cpp:1420
    virtual ~TCamComLookAhead(); // cameracontrolcomponents.cpp:1430 // FUNCTION: SHH 0x104811b0
    virtual void Init(ICameraControl* pOwner); // cameracontrolcomponents.cpp:1435
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1449
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1467





    // Identifies the "Look Ahead" component.
    virtual int GetComponentId() const { return 12; } // cameracontrolcomponents.h:746 // FUNCTION: SHH 0x10481190
    virtual void Reset(TCamData& camData, float resetTime); // cameracontrolcomponents.cpp:1474
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:1481
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:1526
    float m_lookAngle; /* +0x008 */
    float m_minPlayerVelocity; /* +0x00C */
    TObjectPoint* m_objectPoint; /* +0x010 */
    float m_accel; /* +0x014 */
    float m_relDot; /* +0x018 */
}; // sizeof 0x1C







// Films from the position of the focus object, and hides it if it is a character.
struct TCamComFirstPerson : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComFirstPerson> /* +0x8 */ {
    RTTI_DECLARE(TCamComFirstPerson, TCameraControlComponentBase) // FUNCTION: SHH 0x104811f0 // FUNCTION: SHH 0x10481220 // FUNCTION: SHH 0x104812a0 // FUNCTION: SHH 0x104812d0 // cameracontrolcomponents.h:765
    CAMERA_COMPONENT_XML_DECLARE("ComponentFirstPerson") virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner); // cameracontrolcomponents.h:766 // FUNCTION: SHH 0x104812f0
    TCamComFirstPerson(); // cameracontrolcomponents.cpp:1538
    virtual ~TCamComFirstPerson(); // cameracontrolcomponents.cpp:1544 // FUNCTION: SHH 0x10481330
    virtual void Init(ICameraControl* pOwner); // cameracontrolcomponents.cpp:1549
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // cameracontrolcomponents.cpp:1557
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // cameracontrolcomponents.cpp:1575





    // Identifies the "First Person" component.
    virtual int GetComponentId() const { return 14; } // cameracontrolcomponents.h:778 // FUNCTION: SHH 0x10481310
    virtual void Trigger(); // cameracontrolcomponents.cpp:1602
    virtual void UnTrigger(); // cameracontrolcomponents.cpp:1613
    virtual void Reset(TCamData& camData, float resetTime); // cameracontrolcomponents.cpp:1582
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // cameracontrolcomponents.cpp:1587
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // cameracontrolcomponents.cpp:1626
    TPrimaryFocus m_Focus; /* +0x010 */ // check alignment (holds TPropVector)
}; // sizeof 0x80
// One triggered camera in the camera manager's list. Only m_camera is used; nothing ever reads the weight.
struct TActiveCameraControl { // FUNCTION: SHH 0x1049ee00
    TActiveCameraControl(); // cameracontrolcomponents.cpp:2148
    TActiveCameraControl(ICameraControl* pCamera); // cameracontrolcomponents.cpp:2155
    float m_weight; /* +0x000 */
    ICameraControl* m_camera; /* +0x004 */
    TCamData m_camData; /* +0x010 */ // check alignment
}; // sizeof 0x60
// The player's camera input for one frame: movement, rotation and zoom.
struct TControlInput
{
	TControlInput();
	void GetInput(float smooth);
	void Interpolate(TControlInput& to, float t);
	bool m_bUsingMouse;
	TVector m_moveInput;
	TVector2 m_rotInput;
	TVector2 m_fovZoom;
};

#endif
