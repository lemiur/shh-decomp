#ifndef SHV_CAMCOMFOCUS_H
#define SHV_CAMCOMFOCUS_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComFocus : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComFocus> /* +0x8 */ {






	RTTI_DECLARE(TCamComFocus, TCameraControlComponentBase) // FUNCTION: SHH 0x10d24bf0 // FUNCTION: SHH 0x10d24c20 // FUNCTION: SHH 0x10d24ca0 // FUNCTION: SHH 0x10d24cd0 // shv_camcomfocus.h:17
    CAMERA_COMPONENT_XML_DECLARE("ComponentFocus") // override, shv_camcomfocus.h:18 // FUNCTION: SHH 0x10d24cf0
    TCamComFocus(); // shv_camcomfocus.cpp:20
    virtual ~TCamComFocus(); // override, shv_camcomfocus.cpp:36
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcomfocus.cpp:44
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // override, shv_camcomfocus.cpp:64


    // Returns 0x12, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x12; } // override, shv_camcomfocus.h:26 // FUNCTION: SHH 0x10d24d10
    virtual void Init(ICameraControl* pOwner); // override, shv_camcomfocus.cpp:84
    virtual void Trigger(); // override, shv_camcomfocus.cpp:97
    virtual void Reset(TCamData& camData, float resetTime); // override, shv_camcomfocus.cpp:107
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // override, shv_camcomfocus.cpp:116
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomfocus.cpp:166
    virtual void RenderCameraDebug(); // override, shv_camcomfocus.cpp:182
    TPrimaryFocus m_Focus; /* +0x010 */ // check alignment (holds TPropVector)
    TVector m_FocusPoint; /* +0x080 */ // check alignment
    float m_FocusXUpdateRateScale; /* +0x090 */
    float m_FocusXUpdateRateMinimum; /* +0x094 */
    float m_FocusYUpdateRateScale; /* +0x098 */
    float m_FocusYUpdateRateMinimum; /* +0x09C */
    float m_FocusZUpdateRateScale; /* +0x0A0 */
    float m_FocusZUpdateRateMinimum; /* +0x0A4 */
}; // sizeof 0xB0
#endif
