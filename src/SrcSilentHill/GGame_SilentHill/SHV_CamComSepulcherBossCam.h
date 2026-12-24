#ifndef SHV_CAMCOMSEPULCHERBOSSCAM_H
#define SHV_CAMCOMSEPULCHERBOSSCAM_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TSHVCamComSepulcherBossCam : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TSHVCamComSepulcherBossCam> /* +0x8 */ {









	RTTI_DECLARE(TSHVCamComSepulcherBossCam, TCameraControlComponentBase) // FUNCTION: SHH 0x10edf270 // FUNCTION: SHH 0x10edf2a0 // FUNCTION: SHH 0x10edf320 // FUNCTION: SHH 0x10edf350 // shv_camcomsepulcherbosscam.h:20
    CAMERA_COMPONENT_XML_DECLARE("ComponentSHVSepulcherBossCAm_011208") // override, shv_camcomsepulcherbosscam.h:21 // FUNCTION: SHH 0x10edf370
protected:
    void ResetVariables(); // shv_camcomsepulcherbosscam.cpp:8
    TVector m_center; /* +0x010 */ // check alignment
    TVector m_nearOffset; /* +0x020 */ // check alignment
    float m_nearDistance; /* +0x030 */
    TVector m_farOffset; /* +0x040 */ // check alignment
    float m_farDistance; /* +0x050 */
    TVector m_position; /* +0x060 */ // check alignment
public:
    TSHVCamComSepulcherBossCam(); // shv_camcomsepulcherbosscam.cpp:62
    virtual ~TSHVCamComSepulcherBossCam(); // override, shv_camcomsepulcherbosscam.cpp:67
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomsepulcherbosscam.cpp:44
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomsepulcherbosscam.cpp:13
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomsepulcherbosscam.cpp:53









    // Returns 0x26, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x26; } // override, shv_camcomsepulcherbosscam.h:46 // FUNCTION: SHH 0x10edf390
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // override, shv_camcomsepulcherbosscam.cpp:72
}; // sizeof 0x70
#endif
