#ifndef SHV_CAMCOMCONSTPOSFOCOFFSET_H
#define SHV_CAMCOMCONSTPOSFOCOFFSET_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComConstPosFocOffset : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComConstPosFocOffset> /* +0x8 */ {
    TCamComConstPosFocOffset(); // shv_camcomconstposfocoffset.cpp:16
    virtual ~TCamComConstPosFocOffset(); // override, shv_camcomconstposfocoffset.cpp:20











	RTTI_DECLARE(TCamComConstPosFocOffset, TCameraControlComponentBase) // FUNCTION: SHH 0x10d23260 // FUNCTION: SHH 0x10d23290 // FUNCTION: SHH 0x10d23310 // FUNCTION: SHH 0x10d23340 // shv_camcomconstposfocoffset.h:24
    CAMERA_COMPONENT_XML_DECLARE("ComponentConstPosFocOffset") // override, shv_camcomconstposfocoffset.h:25 // FUNCTION: SHH 0x10d23360
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomconstposfocoffset.cpp:24
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomconstposfocoffset.cpp:60
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomconstposfocoffset.cpp:80
    // Returns 0x23, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x23; } // override, shv_camcomconstposfocoffset.h:30 // FUNCTION: SHH 0x10d23380
    virtual void Trigger(); // override, shv_camcomconstposfocoffset.cpp:53
protected:
    bool IsGunOut(); // shv_camcomconstposfocoffset.cpp:33
    TVector m_camRelOffsetGun; /* +0x010 */ // check alignment
    TVector m_camRelOffsetNoGun; /* +0x020 */ // check alignment
    TVector m_curCamRelOffset; /* +0x030 */ // check alignment
    TVector m_camRelOffsetVel; /* +0x040 */ // check alignment
    float m_smoothTimeGunOut; /* +0x050 */
    float m_smoothTimeGunAway; /* +0x054 */
}; // sizeof 0x60
#endif
