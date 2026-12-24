#ifndef SHV_CAMCOMCOCKPITHAT_H
#define SHV_CAMCOMCOCKPITHAT_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComCockpitHat : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComCockpitHat> /* +0x8 */ {
	RTTI_DECLARE(TCamComCockpitHat, TCameraControlComponentBase) // FUNCTION: SHH 0x10d05e50 // FUNCTION: SHH 0x10d05e80 // FUNCTION: SHH 0x10d05f00 // FUNCTION: SHH 0x10d05f30 // shv_camcomcockpithat.h:11
    CAMERA_COMPONENT_XML_DECLARE("ComponentCockpitHat") // override, shv_camcomcockpithat.h:12 // FUNCTION: SHH 0x10d05f50
    TCamComCockpitHat(); // shv_camcomcockpithat.cpp:29
    virtual ~TCamComCockpitHat(); // override, shv_camcomcockpithat.cpp:33
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcomcockpithat.cpp:37
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // override, shv_camcomcockpithat.cpp:53


    // Returns the ID by which ICameraControl::FindComponent() finds the cockpit hat component.
    virtual int GetComponentId() const { return 0x1f; } // override, shv_camcomcockpithat.h:20 // FUNCTION: SHH 0x10d05f70
    virtual void Init(ICameraControl* pOwner); // override, shv_camcomcockpithat.cpp:72
    virtual void Trigger(); // override, shv_camcomcockpithat.cpp:77
    virtual void UnTrigger(); // override, shv_camcomcockpithat.cpp:82
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // override, shv_camcomcockpithat.cpp:86
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomcockpithat.cpp:186
    float m_lookLeft; /* +0x008 */
    float m_lookRight; /* +0x00C */
    float m_lookUp; /* +0x010 */
    float m_lookDown; /* +0x014 */
    float m_dip; /* +0x018 */
    float m_slideOutWhileLookingDown; /* +0x01C */
    float m_slideInWhileLookingUp; /* +0x020 */
    float m_distAwayFromPlayer; /* +0x024 */
    TVector2 m_curLookDeg; /* +0x028 */
    TVector2 m_targetLookDeg; /* +0x030 */
    bool m_useAltFocusLogic; /* +0x038 */
    float m_altFocusHorzDeg; /* +0x03C */
    float m_altFocusVertDeg; /* +0x040 */
    float m_curAltFocusVertDeg; /* +0x044 */
    float m_curAltFocusHorzDeg; /* +0x048 */
    TVector m_altFocusFullLookLeftTargetPos; /* +0x050 */ // check alignment
    TVector m_altFocusFullLookRightTargetPos; /* +0x060 */ // check alignment
    float m_smoothHorzVel; /* +0x070 */
    float m_smoothVertVel; /* +0x074 */
    TVector2 m_curLookVel; /* +0x078 */
    float m_smoothTime; /* +0x080 */
    float m_yawRotSpeed; /* +0x084 */
    float m_pitchRotSpeed; /* +0x088 */
}; // sizeof 0x90
#endif
