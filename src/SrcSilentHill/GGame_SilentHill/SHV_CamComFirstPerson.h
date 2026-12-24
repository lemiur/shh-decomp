#ifndef SHV_CAMCOMFIRSTPERSON_H
#define SHV_CAMCOMFIRSTPERSON_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct IPickup;
struct TSHVCamComFirstPerson : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TSHVCamComFirstPerson> /* +0x8 */ {
















	RTTI_DECLARE(TSHVCamComFirstPerson, TCameraControlComponentBase) // FUNCTION: SHH 0x10ede730 // FUNCTION: SHH 0x10ede760 // FUNCTION: SHH 0x10ede7e0 // FUNCTION: SHH 0x10ede810 // shv_camcomfirstperson.h:27
    CAMERA_COMPONENT_XML_DECLARE("ComponentSHVFirstPerson_112607") // override, shv_camcomfirstperson.h:28 // FUNCTION: SHH 0x10ede830
protected:
    IPickup* m_pFadedPickup; // PC-only state preceding the yaw and pitch.
    float m_localYaw; /* +0x008 */
    float m_localPitch; /* +0x00C */
    float m_fadeInDistanceSquared; /* +0x010 */
    float m_fadeOutDistanceSquared; /* +0x014 */
    bool m_bFadingIn; /* +0x018 */
    bool m_bFadingOut; /* +0x019 */
    bool m_bFadedOut; /* +0x01A */
    void ResetVariables(); // shv_camcomfirstperson.cpp:32
public:
    TSHVCamComFirstPerson(); // shv_camcomfirstperson.cpp:83
    virtual ~TSHVCamComFirstPerson(); // override, shv_camcomfirstperson.cpp:88
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomfirstperson.cpp:93
    virtual void Init(ICameraControl* pOwner); // override, shv_camcomfirstperson.cpp:100
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomfirstperson.cpp:107
    virtual void PreCache(ICameraControl* pOwner); // override, shv_camcomfirstperson.cpp:224
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcomfirstperson.cpp:229
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomfirstperson.cpp:234


    // Returns 0x25, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x25; } // override, shv_camcomfirstperson.h:51 // FUNCTION: SHH 0x10ede850
    virtual void Trigger(); // override, shv_camcomfirstperson.cpp:240
    virtual void UnTrigger(); // override, shv_camcomfirstperson.cpp:246
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // override, shv_camcomfirstperson.cpp:252
    virtual void Reset(TCamData& camData, float resetTime); // override, shv_camcomfirstperson.cpp:257
    virtual void BlendFinal(bool BlendingIn); // override, shv_camcomfirstperson.cpp:264
    void FadePlayer(bool bFadeOut); // shv_camcomfirstperson.cpp:272
}; // sizeof 0x1C
#endif
