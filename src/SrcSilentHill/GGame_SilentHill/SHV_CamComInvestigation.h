#ifndef SHV_CAMCOMINVESTIGATION_H
#define SHV_CAMCOMINVESTIGATION_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
template <class T> struct TArray;
struct TCamComInvestigation : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComInvestigation> /* +0x8 */ {

















	RTTI_DECLARE(TCamComInvestigation, TCameraControlComponentBase) // FUNCTION: SHH 0x10d2a690 // FUNCTION: SHH 0x10d2a6c0 // FUNCTION: SHH 0x10d2a740 // FUNCTION: SHH 0x10d2a770 // shv_camcominvestigation.h:28
    CAMERA_COMPONENT_XML_DECLARE("ComponentInvestigation") // override, shv_camcominvestigation.h:29 // FUNCTION: SHH 0x10d2a790
    TCamComInvestigation(); // shv_camcominvestigation.cpp:54
    virtual ~TCamComInvestigation(); // override, shv_camcominvestigation.cpp:62
    virtual void Trigger(); // override, shv_camcominvestigation.cpp:67
    virtual void UnTrigger(); // override, shv_camcominvestigation.cpp:85
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcominvestigation.cpp:93
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcominvestigation.cpp:99


    // Returns 0x24, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x24; } // override, shv_camcominvestigation.h:39 // FUNCTION: SHH 0x10d2a7b0
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime); // override, shv_camcominvestigation.cpp:115
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcominvestigation.cpp:154
    virtual const TVector GetAimSource(); // vtbl slot 21, shv_camcominvestigation.cpp:249
    virtual const TVector GetAimFocus(); // vtbl slot 22, shv_camcominvestigation.cpp:255
    virtual void SetFOV(float fov, float filterRatio); // vtbl slot 23, shv_camcominvestigation.cpp:263
    void UpdateStickBasedOnTargetLocation(float&, float&);
    void ForceCharacterToRestore(); // shv_camcominvestigation.cpp:241
private:
    void GetBoneIndices(IObject* pPlayer); // shv_camcominvestigation.cpp:182
    void GetMeshPointers(IObject* pPlayer); // shv_camcominvestigation.cpp:197
    void HideMeshes(); // shv_camcominvestigation.cpp:215
    void RestoreMeshes(); // shv_camcominvestigation.cpp:228
    void GetCharacterThirdEyeLoc(); // shv_camcominvestigation.cpp:165
    void RestoreFlashlight(); // shv_camcominvestigation.cpp:269
protected:
    bool bStateOn; /* +0x008 */
    float m_fSaveFOV; /* +0x00C */
    float m_fFOVTarget; /* +0x010 */
    TMatrix4 m_thirdEye; /* +0x020 */ // check alignment
    TMatrix4 m_InitialTM; /* +0x060 */ // check alignment
    TMatrix4 m_HeadTM; /* +0x0A0 */ // check alignment
    TMatrix4 m_CameraTM; /* +0x0E0 */ // check alignment
    bool m_bBonesAcquired; /* +0x120 */
    TIDString m_eyeLName; /* +0x124 */
    TIDString m_eyeRName; /* +0x130 */
    TIDString m_headboneName; /* +0x13C */
    TIDString m_sightboneName; /* +0x148 */
    int m_eyes[2]; /* +0x154 */
    int m_headbone; /* +0x15C */
    int m_sightbone; /* +0x160 */
    TIDString m_HeadMeshName; /* +0x164 */
    TIDString m_HairMeshName; /* +0x170 */
    TIDString m_EyesMeshName; /* +0x17C */
    TIDString m_EyesDMeshName; /* +0x188 */
    TIDString m_MouthMeshName; /* +0x194 */
    unsigned short m_HeadMeshIndex; /* +0x1A0 */
    unsigned short m_HairMeshIndex; /* +0x1A2 */
    unsigned short m_EyesMeshIndex; /* +0x1A4 */
    unsigned short m_EyesDMeshIndex; /* +0x1A6 */
    unsigned short m_MouthMeshIndex; /* +0x1A8 */
public:
    static bool m_bNoFade;
    static bool m_bTransformDirection;
    static bool m_bHideHead;
    static bool m_bDrawView;
    static bool m_bDrawSpline;
    static bool m_bDrawViewMap;
    static bool m_bTestHair;
    static bool m_bKeepLowerBodyHidden;
}; // sizeof 0x1B0
#endif
