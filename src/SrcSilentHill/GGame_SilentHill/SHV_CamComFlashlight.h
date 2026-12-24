#ifndef SHV_CAMCOMFLASHLIGHT_H
#define SHV_CAMCOMFLASHLIGHT_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct IPoint;
struct TSHVCamComFlashlight : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TSHVCamComFlashlight> /* +0x8 */ {



	RTTI_DECLARE(TSHVCamComFlashlight, TCameraControlComponentBase) // FUNCTION: SHH 0x10d23a40 // FUNCTION: SHH 0x10d23a70 // FUNCTION: SHH 0x10d23af0 // FUNCTION: SHH 0x10d23b20 // shv_camcomflashlight.h:15
    CAMERA_COMPONENT_XML_DECLARE("ComponentSHVFlashlight") // override, shv_camcomflashlight.h:16 // FUNCTION: SHH 0x10d23b40
    TSHVCamComFlashlight(); // shv_camcomflashlight.cpp:13
    virtual ~TSHVCamComFlashlight(); // override, shv_camcomflashlight.cpp:18
    virtual void Trigger(); // override, shv_camcomflashlight.cpp:23
    virtual void UnTrigger(); // override, shv_camcomflashlight.cpp:42
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcomflashlight.cpp:50
    virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, ICameraControl* pOwner);
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) {} // FUNCTION: SHH 0x10d23b60
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomflashlight.cpp:66




    // Returns 0x27, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x27; } // override, shv_camcomflashlight.h:30 // FUNCTION: SHH 0x10d23b70
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomflashlight.cpp:71
private:
    IInstancePtr<IPoint> m_pointSource; /* +0x008 */
    IInstancePtr<IPoint> m_pointTarget; /* +0x00C */
}; // sizeof 0x10
#endif
