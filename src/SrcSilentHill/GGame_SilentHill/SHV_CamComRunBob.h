#ifndef SHV_CAMCOMRUNBOB_H
#define SHV_CAMCOMRUNBOB_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComRunBob : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComRunBob> /* +0x8 */ {
    TCamComRunBob(); // shv_camcomrunbob.cpp:14
    virtual ~TCamComRunBob(); // override, shv_camcomrunbob.cpp:18









	RTTI_DECLARE(TCamComRunBob, TCameraControlComponentBase) // FUNCTION: SHH 0x10d323d0 // FUNCTION: SHH 0x10d32400 // FUNCTION: SHH 0x10d32480 // FUNCTION: SHH 0x10d324b0 // shv_camcomrunbob.h:22
    CAMERA_COMPONENT_XML_DECLARE("ComponentRunBob") // override, shv_camcomrunbob.h:23 // FUNCTION: SHH 0x10d324d0
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomrunbob.cpp:27
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomrunbob.cpp:34
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomrunbob.cpp:50
    // Returns 0x22, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x22; } // override, shv_camcomrunbob.h:28 // FUNCTION: SHH 0x10d324f0
    virtual void Trigger(); // override, shv_camcomrunbob.cpp:22
protected:
    float m_curHeight; /* +0x008 */
    float m_ctrlSpeed; /* +0x00C */
    float m_period; /* +0x010 */
    float m_amplitude; /* +0x014 */
    float m_cumulative; /* +0x018 */
}; // sizeof 0x1C
#endif
