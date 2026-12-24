#ifndef SHV_CAMCOMPLAYEROPACITY_H
#define SHV_CAMCOMPLAYEROPACITY_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComPlayerOpacity : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComPlayerOpacity> /* +0x8 */ {





	RTTI_DECLARE(TCamComPlayerOpacity, TCameraControlComponentBase) // FUNCTION: SHH 0x10d31890 // FUNCTION: SHH 0x10d318c0 // FUNCTION: SHH 0x10d31940 // FUNCTION: SHH 0x10d31970 // shv_camcomplayeropacity.h:16
    CAMERA_COMPONENT_XML_DECLARE("ComponentPlayerOpacity") // override, shv_camcomplayeropacity.h:17 // FUNCTION: SHH 0x10d31990
    TCamComPlayerOpacity(); // shv_camcomplayeropacity.cpp:19
    virtual ~TCamComPlayerOpacity(); // override, shv_camcomplayeropacity.cpp:27
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcomplayeropacity.cpp:35
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // override, shv_camcomplayeropacity.cpp:44


    // Returns 0x1e, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x1e; } // override, shv_camcomplayeropacity.h:25 // FUNCTION: SHH 0x10d319b0
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // override, shv_camcomplayeropacity.cpp:56
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomplayeropacity.cpp:78
    virtual void Trigger(); // override, shv_camcomplayeropacity.cpp:66
    virtual void UnTrigger(); // override, shv_camcomplayeropacity.cpp:70
protected:
    float m_opacity; /* +0x008 */
}; // sizeof 0xC
#endif
