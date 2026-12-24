#ifndef SHV_CAMCOMCOMBATFIXED_H
#define SHV_CAMCOMCOMBATFIXED_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GScriptCore/Scripting.h"
struct TCamComCombatFixed : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComCombatFixed> /* +0x8 */ {















	RTTI_DECLARE(TCamComCombatFixed, TCameraControlComponentBase) // FUNCTION: SHH 0x10d08b90 // FUNCTION: SHH 0x10d08bc0 // FUNCTION: SHH 0x10d08c40 // FUNCTION: SHH 0x10d08c70 // shv_camcomcombatfixed.h:26
    CAMERA_COMPONENT_XML_DECLARE("ComponentCombatFixed_05312007") // override, shv_camcomcombatfixed.h:27 // FUNCTION: SHH 0x10d08c90
    struct TCombatTargetSequenceCategory {
        TIDString m_Name; /* +0x000 */
        TBitField<96> m_Category; /* +0x00C */
        TString Categories; /* +0x018 */
        TCombatTargetSequenceCategory(); // shv_camcomcombatfixed.cpp:375
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatfixed.cpp:383
    }; // sizeof 0x1C
    struct TCombatTargetOffset {
        TIDString m_Name; /* +0x000 */
        TVector m_PositionOffset; /* +0x010 */ // check alignment
        TVector m_FocusOffset; /* +0x020 */ // check alignment
        const TCamComCombatFixed::TCombatTargetSequenceCategory* m_pCategory; /* +0x030 */
        TCombatTargetOffset(); // shv_camcomcombatfixed.cpp:425
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatfixed.cpp:433
    }; // sizeof 0x40
    struct TCombatTarget {
        TIDString m_Name; /* +0x000 */
        TArray<TCamComCombatFixed::TCombatTargetOffset> m_dTargetOffsets; /* +0x00C */
        TCombatTarget(); // shv_camcomcombatfixed.cpp:452
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatfixed.cpp:460
    }; // sizeof 0x2C
protected:
    TArray<TCamComCombatFixed::TCombatTargetSequenceCategory> m_dTargetSequenceCategory; /* +0x008 */
    TArray<TCamComCombatFixed::TCombatTarget> m_dTargetOffsets; /* +0x028 */
    TVector m_InitialOffset; /* +0x050 */ // check alignment
    TVector m_InitialFocus; /* +0x060 */ // check alignment
    TVector m_CameraFocus; /* +0x070 */ // check alignment
    TVector m_CameraFocusSmoothing; /* +0x080 */ // check alignment
    TVector m_CameraPosition; /* +0x090 */ // check alignment
    TVector m_CameraPositionSmoothing; /* +0x0A0 */ // check alignment
    TCollision m_CollisionInfo; /* +0x0B0 */ // check alignment (holds TVector)
    void ResetVariables(); // shv_camcomcombatfixed.cpp:177
    void GetOffsets(TVector& Position, TVector& Focus); // shv_camcomcombatfixed.cpp:223
public:
    TCamComCombatFixed(); // shv_camcomcombatfixed.cpp:49
    virtual ~TCamComCombatFixed(); // override, shv_camcomcombatfixed.cpp:57
    virtual void Init(ICameraControl* pOwner); // override, shv_camcomcombatfixed.cpp:77
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomcombatfixed.cpp:65
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomcombatfixed.cpp:106
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomcombatfixed.cpp:287





















































    // Returns the ID by which ICameraControl::FindComponent() finds the fixed combat camera component.
    virtual int GetComponentId() const { return 0x1b; } // override, shv_camcomcombatfixed.h:122 // FUNCTION: SHH 0x10d08cb0
    virtual void Trigger(); // override, shv_camcomcombatfixed.cpp:160
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // override, shv_camcomcombatfixed.cpp:350
    virtual void Reset(TCamData& camData, float resetTime); // override, shv_camcomcombatfixed.cpp:169
}; // sizeof 0xF0
#endif
