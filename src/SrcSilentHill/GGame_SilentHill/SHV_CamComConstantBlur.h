#ifndef SHV_CAMCOMCONSTANTBLUR_H
#define SHV_CAMCOMCONSTANTBLUR_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdGlobalResource.h"
template <class T> struct TArray;
struct TRndTexture;
struct TCamComConstantBlur : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComConstantBlur> /* +0x8 */ {



	RTTI_DECLARE(TCamComConstantBlur, TCameraControlComponentBase) // FUNCTION: SHH 0x10d22740 // FUNCTION: SHH 0x10d22770 // FUNCTION: SHH 0x10d227f0 // FUNCTION: SHH 0x10d22820 // shv_camcomconstantblur.h:16
    CAMERA_COMPONENT_XML_DECLARE("ComponentBlur") // override, shv_camcomconstantblur.h:17 // FUNCTION: SHH 0x10d22840
    TCamComConstantBlur(); // shv_camcomconstantblur.cpp:13
    virtual ~TCamComConstantBlur(); // override, shv_camcomconstantblur.cpp:20
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcomconstantblur.cpp:28
    virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // override, shv_camcomconstantblur.cpp:36


    // Returns 0x14, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x14; } // override, shv_camcomconstantblur.h:25 // FUNCTION: SHH 0x10d22860
    virtual void Init(ICameraControl* pOwner); // override, shv_camcomconstantblur.cpp:44
    virtual void Trigger(); // override, shv_camcomconstantblur.cpp:58
    virtual void UnTrigger(); // override, shv_camcomconstantblur.cpp:66
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // override, shv_camcomconstantblur.cpp:74
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomconstantblur.cpp:86
    TString m_textureName; /* +0x008 */
    float m_curBlur; /* +0x00C */
    float m_maxBlur; /* +0x010 */
    float m_blurFadeInTime; /* +0x014 */
    float m_elapsed; /* +0x018 */
    TResource<TRndTexture> m_hTexture; /* +0x01C */
}; // sizeof 0x20
#endif
