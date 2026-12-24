#ifndef SHV_CAMCOMANCHOR_H
#define SHV_CAMCOMANCHOR_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComAnchor : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComAnchor> /* +0x8 */ {
    TCamComAnchor(); // shv_camcomanchor.cpp:12
    virtual ~TCamComAnchor(); // override, shv_camcomanchor.cpp:16











	RTTI_DECLARE(TCamComAnchor, TCameraControlComponentBase) // FUNCTION: SHH 0x10cfb9b0 // FUNCTION: SHH 0x10cfb9e0 // FUNCTION: SHH 0x10cfba60 // FUNCTION: SHH 0x10cfba90 // shv_camcomanchor.h:24
    CAMERA_COMPONENT_XML_DECLARE("ComponentAnchor") // override, shv_camcomanchor.h:25 // FUNCTION: SHH 0x10cfbab0
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomanchor.cpp:20
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomanchor.cpp:27
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomanchor.cpp:45
    // Returns the ID by which ICameraControl::FindComponent() finds the anchor component.
    virtual int GetComponentId() const { return 0x17; } // override, shv_camcomanchor.h:30 // FUNCTION: SHH 0x10cfbad0
protected:
    TVector m_Offset; /* +0x010 */ // check alignment
    bool m_bRotateWithCharacter; /* +0x020 */
}; // sizeof 0x30
#endif
