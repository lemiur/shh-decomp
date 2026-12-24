#ifndef SHV_CAMCOMALIGNEDMELEE_H
#define SHV_CAMCOMALIGNEDMELEE_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComAlignedMelee : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComAlignedMelee> /* +0x8 */ {





	RTTI_DECLARE(TCamComAlignedMelee, TCameraControlComponentBase) // FUNCTION: SHH 0x10cfaf90 // FUNCTION: SHH 0x10cfafc0 // FUNCTION: SHH 0x10cfb040 // FUNCTION: SHH 0x10cfb070 // shv_camcomalignedmelee.h:16
    CAMERA_COMPONENT_XML_DECLARE("ComponentAlignedMelee") // override, shv_camcomalignedmelee.h:17 // FUNCTION: SHH 0x10cfb090
    TCamComAlignedMelee(); // shv_camcomalignedmelee.cpp:36
    virtual ~TCamComAlignedMelee(); // override, shv_camcomalignedmelee.cpp:43
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcomalignedmelee.cpp:51
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // override, shv_camcomalignedmelee.cpp:60


    // Returns the ID by which ICameraControl::FindComponent() finds the aligned melee component.
    virtual int GetComponentId() const { return 0x15; } // override, shv_camcomalignedmelee.h:25 // FUNCTION: SHH 0x10cfb0b0
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // override, shv_camcomalignedmelee.cpp:130
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomalignedmelee.cpp:240
    virtual void Trigger(); // override, shv_camcomalignedmelee.cpp:189
    virtual void UnTrigger(); // override, shv_camcomalignedmelee.cpp:196
    void Move(const TVector& offset, float seconds); // shv_camcomalignedmelee.cpp:216
    TVector GetRelativeOffsetNear() const;
    void LockTo(int target); // shv_camcomalignedmelee.cpp:226
    void UnlockTarget(); // shv_camcomalignedmelee.cpp:231
protected:
    void InterpRelOffsets(); // shv_camcomalignedmelee.cpp:84
    float m_horzOffsetDeg; /* +0x008 */
    float m_vertOffsetDeg; /* +0x00C */
    float m_horzRotSpeedDegPerSec; /* +0x010 */
    float m_vertRotSpeedDegPerSec; /* +0x014 */
    float m_farDist; /* +0x018 */
    float m_nearDist; /* +0x01C */
    float m_curDist; /* +0x020 */
    float m_curDistAlpha; /* +0x024 */
    TVector m_outOffset; /* +0x030 */ // check alignment
    TVector m_playerToEnemy; /* +0x040 */ // check alignment
    TVector m_relativeOffsetNear; /* +0x050 */ // check alignment
    TVector m_relativeOffsetFar; /* +0x060 */ // check alignment
    TVector m_thisRelativeOffset; /* +0x070 */ // check alignment
    TVector m_thisTargetOffset; /* +0x080 */ // check alignment
    TVector m_targetOffsetNear; /* +0x090 */ // check alignment
    TVector m_targetOffsetFar; /* +0x0A0 */ // check alignment
    TVector m_stickOffset; /* +0x0B0 */ // check alignment
    TVector m_scriptedOffset; /* +0x0C0 */ // check alignment
    TVector m_lastScriptedOffset; /* +0x0D0 */ // check alignment
    TVector m_thisScriptedOffset; /* +0x0E0 */ // check alignment
    float m_scriptedOffsetInterpSecs; /* +0x0F0 */
    float m_scriptedOffsetCurTime; /* +0x0F4 */
    int m_lockedTargetID; /* +0x0F8 */
}; // sizeof 0x100
#endif
