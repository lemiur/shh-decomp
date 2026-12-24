#ifndef SHV_CAMCOMUNROLLER_H
#define SHV_CAMCOMUNROLLER_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComUnroller : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComUnroller> /* +0x8 */ {
    TCamComUnroller(); // shv_camcomunroller.cpp:12
    virtual ~TCamComUnroller(); // override, shv_camcomunroller.cpp:16











	RTTI_DECLARE(TCamComUnroller, TCameraControlComponentBase) // FUNCTION: SHH 0x10d32b10 // FUNCTION: SHH 0x10d32b40 // FUNCTION: SHH 0x10d32bc0 // FUNCTION: SHH 0x10d32bf0 // shv_camcomunroller.h:24
    CAMERA_COMPONENT_XML_DECLARE("ComponentUnroller") // override, shv_camcomunroller.h:25 // FUNCTION: SHH 0x10d32c10
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomunroller.cpp:20
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomunroller.cpp:26
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomunroller.cpp:36
    // Returns 0x21, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x21; } // override, shv_camcomunroller.h:30 // FUNCTION: SHH 0x10d32c30
protected:
    float m_divisor; /* +0x008 */
    float m_curRoll; /* +0x00C */
}; // sizeof 0x10
#endif
