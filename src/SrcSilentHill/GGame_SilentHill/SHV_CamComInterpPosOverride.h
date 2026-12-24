#ifndef SHV_CAMCOMINTERPPOSOVERRIDE_H
#define SHV_CAMCOMINTERPPOSOVERRIDE_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComInterpPosOverride : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComInterpPosOverride> /* +0x8 */ {







	RTTI_DECLARE(TCamComInterpPosOverride, TCameraControlComponentBase) // FUNCTION: SHH 0x10d29380 // FUNCTION: SHH 0x10d293b0 // FUNCTION: SHH 0x10d29430 // FUNCTION: SHH 0x10d29460 // shv_camcominterpposoverride.h:18
    CAMERA_COMPONENT_XML_DECLARE("ComponentInterpPosOverride") // override, shv_camcominterpposoverride.h:19 // FUNCTION: SHH 0x10d29480
    TCamComInterpPosOverride(); // shv_camcominterpposoverride.cpp:19
    virtual ~TCamComInterpPosOverride(); // override, shv_camcominterpposoverride.cpp:28
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcominterpposoverride.cpp:36
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // override, shv_camcominterpposoverride.cpp:45


    // Returns 0x1d, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x1d; } // override, shv_camcominterpposoverride.h:27 // FUNCTION: SHH 0x10d294a0
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // override, shv_camcominterpposoverride.cpp:55
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcominterpposoverride.cpp:90
    virtual void Trigger(); // override, shv_camcominterpposoverride.cpp:76
    virtual void UnTrigger(); // override, shv_camcominterpposoverride.cpp:80
    virtual void SetStartPosAndFoc(const TVector& startPos, const TVector& startFoc); // vtbl slot 21, shv_camcominterpposoverride.cpp:67
protected:
    TVector m_startPos; /* +0x010 */ // check alignment
    TVector m_startFoc; /* +0x020 */ // check alignment
}; // sizeof 0x30
#endif
