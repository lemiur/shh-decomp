#ifndef SHV_CAMCOMAIM_H
#define SHV_CAMCOMAIM_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
struct TCamComAim : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComAim> /* +0x8 */ {




















	RTTI_DECLARE(TCamComAim, TCameraControlComponentBase) // FUNCTION: SHH 0x10cf3e10 // FUNCTION: SHH 0x10cf3e40 // FUNCTION: SHH 0x10cf3ec0 // FUNCTION: SHH 0x10cf3ef0 // shv_camcomaim.h:30
    CAMERA_COMPONENT_XML_DECLARE("ComponentAim") // override, shv_camcomaim.h:31 // FUNCTION: SHH 0x10cf3f10
    bool m_IsBlending; /* +0x008 */
    struct TSHVCamComAimWaypoint {
        TString m_name; /* +0x000 */
        TVector m_offset; /* +0x010 */ // check alignment
        float m_pitch; /* +0x020 */
        float m_yaw; /* +0x024 */
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomaim.cpp:1025
        TSHVCamComAimWaypoint(); // shv_camcomaim.cpp:1034
    }; // sizeof 0x30
    struct TSHVCamComAimPathPoint {
        TString m_waypointName; /* +0x000 */
        float m_locationInRange; /* +0x004 */
        int m_waypointIndex; /* +0x008 */
        TString m_interpName; /* +0x00C */
        TINTERPTYPE m_eInterpType; /* +0x010 */
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomaim.cpp:1039
        bool CheckPathPoint(TArray<TCamComAim::TSHVCamComAimWaypoint>& dWaypoints); // shv_camcomaim.cpp:1052
        bool m_bAlreadyChecked; /* +0x014 */
        TSHVCamComAimPathPoint(); // shv_camcomaim.cpp:1047
    }; // sizeof 0x18
    struct TSHVCamComAimPath {
        TString m_weaponName; /* +0x000 */
        TArray<TCamComAim::TSHVCamComAimPathPoint> m_dPath; /* +0x004 */
        float m_rangeMin; /* +0x024 */
        float m_rangeMax; /* +0x028 */
        float m_lengthToTarget; /* +0x02C */
        float m_yawSmoothingTime; /* +0x030 */
        float m_collisionSmoothingTime; /* +0x034 */
        bool m_bPathValid; /* +0x038 */
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomaim.cpp:1091
        bool CheckPath(TArray<TCamComAim::TSHVCamComAimWaypoint>& dWaypoints); // shv_camcomaim.cpp:1102
        TSHVCamComAimPath(); // shv_camcomaim.cpp:1178
    }; // sizeof 0x3C
protected:
    TArray<TCamComAim::TSHVCamComAimPath> m_dPaths; /* +0x00C */
    TArray<TCamComAim::TSHVCamComAimWaypoint> m_dWaypoints; /* +0x02C */
    int m_path; /* +0x04C */
    int m_defaultPath; /* +0x050 */
    int m_pathPointIndex; /* +0x054 */
    TVector m_currentCameraPosition; /* +0x060 */ // check alignment
    float m_currentYaw; /* +0x070 */
    TCameraInterpPRF m_interp; /* +0x080 */ // check alignment (holds TCameraPRF)
    float m_yawSmoothingVelocity; /* +0x0F0 */
    TVector m_positionSmoothingVelocity; /* +0x100 */ // check alignment
    bool m_bColliding; /* +0x110 */
    bool m_bRotatePlayerToFaceCamera; /* +0x111 */
    float m_playerRotationTime; /* +0x114 */
    float m_timer; /* +0x118 */
    float m_scaledRotationTime; /* +0x11C */
    TVector m_oldCameraZForPlayerPositioning; /* +0x120 */ // check alignment
    TVector m_oldPlayerzForPlayerPositioning; /* +0x130 */ // check alignment
    void ResetVariables(); // shv_camcomaim.cpp:575
    void SwitchCameraSettings(const TIDString& SettingsName); // shv_camcomaim.cpp:979
public:
    TCamComAim(); // shv_camcomaim.cpp:164
    virtual ~TCamComAim(); // override, shv_camcomaim.cpp:172
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomaim.cpp:180
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomaim.cpp:208
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomaim.cpp:709































































































































    // Returns the ID by which ICameraControl::FindComponent() finds the aim component.
    virtual int GetComponentId() const { return 0x18; } // override, shv_camcomaim.h:219 // FUNCTION: SHH 0x10cf3f30
    virtual void BlendFinal(bool BlendingIn); // override, shv_camcomaim.cpp:787
    virtual void Trigger(); // override, shv_camcomaim.cpp:533
    virtual void UnTrigger(); // override, shv_camcomaim.cpp:547
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // override, shv_camcomaim.cpp:800
    virtual void Reset(TCamData& camData, float resetTime); // override, shv_camcomaim.cpp:560
    virtual void Init(ICameraControl* pOwner); // override, shv_camcomaim.cpp:1002
}; // sizeof 0x140
#endif
