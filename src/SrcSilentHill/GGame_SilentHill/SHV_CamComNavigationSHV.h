#ifndef SHV_CAMCOMNAVIGATIONSHV_H
#define SHV_CAMCOMNAVIGATIONSHV_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
struct TCamComNavigationSHV : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComNavigationSHV> /* +0x8 */ {
















	RTTI_DECLARE(TCamComNavigationSHV, TCameraControlComponentBase) // FUNCTION: SHH 0x10d2fd30 // FUNCTION: SHH 0x10d2fd60 // FUNCTION: SHH 0x10d2fde0 // FUNCTION: SHH 0x10d2fe10 // shv_camcomnavigationshv.h:26
    CAMERA_COMPONENT_XML_DECLARE("ComponentNavigationSHV_20070523") // override, shv_camcomnavigationshv.h:27 // FUNCTION: SHH 0x10d2fe30
    struct TCameraMode {
        TIDString m_Name; /* +0x000 */
        TVector m_InitialOffset; /* +0x010 */ // check alignment
        TVector m_CollisionOffset; /* +0x020 */ // check alignment
        float m_PitchMin; /* +0x030 */
        float m_PitchMax; /* +0x034 */
        float m_PitchRate; /* +0x038 */
        float m_YawRate; /* +0x03C */
        float m_CameraDistance; /* +0x040 */
        TCameraMode(); // shv_camcomnavigationshv.cpp:681
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomnavigationshv.cpp:689
    }; // sizeof 0x50
protected:
    TArray<TCamComNavigationSHV::TCameraMode> m_dCameraModes; /* +0x008 */
    TVector m_InitialOffset; /* +0x030 */ // check alignment
    TVector m_CollisionOffset; /* +0x040 */ // check alignment
    TVector m_CameraFocus; /* +0x050 */ // check alignment
    TVector m_CameraFocusSmoothing; /* +0x060 */ // check alignment
    TVector m_CameraPosition; /* +0x070 */ // check alignment
    TVector m_CameraPositionSmoothing; /* +0x080 */ // check alignment
    TVector m_CameraFocusWorking; /* +0x090 */ // check alignment
    TVector m_CameraPositionWorking; /* +0x0A0 */ // check alignment
    TIDString m_CameraMode; /* +0x0B0 */
    TCollision m_CollisionInfo; /* +0x0C0 */ // check alignment (holds TVector)
    float m_Pitch; /* +0x100 */
    float m_TargetPitch; /* +0x104 */
    float m_PitchMin; /* +0x108 */
    float m_PitchMax; /* +0x10C */
    float m_PitchRate; /* +0x110 */
    float m_PitchSmoothing; /* +0x114 */
    float m_YawRate; /* +0x118 */
    float m_Yaw; /* +0x11C */
    float m_YawSmoothing; /* +0x120 */
    float m_CameraDistance; /* +0x124 */
    float m_CameraDistanceSmoothing; /* +0x128 */
    float m_TargetCameraDistance; /* +0x12C */
    float m_CameraDistanceSmoothingVelocity; /* +0x130 */
    float m_resetTimer; /* +0x134 */
    float m_resetTime; /* +0x138 */
    void ResetVariables(); // shv_camcomnavigationshv.cpp:437
    void SwitchCameraSettings(const TIDString& SettingsName); // shv_camcomnavigationshv.cpp:632
    enum EReturningFromAnimatedCameraState {
        DO_NOTHING = 0,
        GO_TO_DAVEVMODE_CAMERA = 1,
        IN_DAVEVMODE_CAMERA = 2,
        SMOOTING_TO_DAVEVMODE_CAMERA = 3,
    }; // sizeof 0x4
    TCamComNavigationSHV::EReturningFromAnimatedCameraState m_eReturningFromAnimatedCameraState; /* +0x13C */
    float m_returningFromAnimCamDistance; /* +0x140 */
    TVector m_animCamInitialOffset; /* +0x150 */ // check alignment
    TVector m_animCamInitialFocusOffset; /* +0x160 */ // check alignment
    float m_t; /* +0x170 */
    float m_interpToDaveVModeTime; /* +0x174 */
    TVector m_lastPlayerPosition; /* +0x180 */ // check alignment
    float m_interpTimePerApplication; /* +0x190 */
    TMatrix4 m_initialAnimCameraMatrixOffset; /* +0x1A0 */ // check alignment
public:
    TCamComNavigationSHV(); // shv_camcomnavigationshv.cpp:75
    virtual ~TCamComNavigationSHV(); // override, shv_camcomnavigationshv.cpp:83
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomnavigationshv.cpp:91
    virtual void Init(ICameraControl* pOwner); // override, shv_camcomnavigationshv.cpp:658
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomnavigationshv.cpp:111
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomnavigationshv.cpp:543








































    // Returns 0x19, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x19; } // override, shv_camcomnavigationshv.h:132 // FUNCTION: SHH 0x10d2fe50
    virtual void Trigger(); // override, shv_camcomnavigationshv.cpp:402
    virtual void UnTrigger(); // override, shv_camcomnavigationshv.cpp:652
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // override, shv_camcomnavigationshv.cpp:594
    virtual void Reset(TCamData& camData, float resetTime); // override, shv_camcomnavigationshv.cpp:414
}; // sizeof 0x1E0
#endif
