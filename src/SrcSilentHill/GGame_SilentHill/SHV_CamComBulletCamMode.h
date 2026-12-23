#ifndef SHV_CAMCOMBULLETCAMMODE_H
#define SHV_CAMCOMBULLETCAMMODE_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
struct TCamComBulletCamMode : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComBulletCamMode> /* +0x8 */ {



	RTTI_DECLARE(TCamComBulletCamMode, TCameraControlComponentBase) // FUNCTION: SHH 0x10d02a10 // FUNCTION: SHH 0x10d02a40 // FUNCTION: SHH 0x10d02ac0 // FUNCTION: SHH 0x10d02af0 // shv_camcombulletcammode.h:13 // Retail body needs reconstruction.
    CAMERA_COMPONENT_XML_DECLARE("ComponentBulletCam") // override, shv_camcombulletcammode.h:14 // FUNCTION: SHH 0x10d02b10 // Retail body needs reconstruction.
    TCamComBulletCamMode(); // shv_camcombulletcammode.cpp:22
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcombulletcammode.cpp:57
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcombulletcammode.cpp:226
    virtual void RenderCameraDebug(); // override, shv_camcombulletcammode.cpp:329
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcombulletcammode.cpp:335
    virtual void Trigger(); // override, shv_camcombulletcammode.cpp:67
    virtual void UnTrigger(); // override, shv_camcombulletcammode.cpp:72
    virtual int GetComponentId() const { return 0x13; } // override, shv_camcombulletcammode.h:22 // FUNCTION: SHH 0x10d02b30 // Retail body needs reconstruction.
    void Setup(const char* pGoBackToCamera, int dyingCharacterObjID, const TVector& attackerPos, const TVector& bulletImpactPos, bool bForceWatch); // shv_camcombulletcammode.cpp:190
    TCameraInterpPFF m_camInterp; /* +0x010 */ // check alignment (holds TCameraPFF)
    float m_interpTime; /* +0x080 */
    enum BulletCamModeState {
        BCS_UNINITIALIZED = 0,
        BCS_TRACINGPATHOFBULLET = 1,
        BCS_WATCHINGCHARACTERDIE = 2,
        BCS_DONE = 3,
    }; // sizeof 0x4
    struct TDeathCamPos {
        TVector m_pos; /* +0x010 */ // check alignment
        float m_lingerSecs; /* +0x020 */
        float m_timeScale; /* +0x024 */
        TDeathCamPos(); // shv_camcombulletcammode.cpp:27
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcombulletcammode.cpp:31






        CAMERA_COMPONENT_XML_DECLARE("DeathCamPosition") // FUNCTION: SHH 0x10d02c00
    }; // sizeof 0x30
    bool ShouldTickProjectiles();
    TArray<TCamComBulletCamMode::TDeathCamPos *> m_deathCamPositions; /* +0x084 */
    void Abort(); // shv_camcombulletcammode.cpp:175
    TCamComBulletCamMode::BulletCamModeState m_state; /* +0x0A4 */
    TVector m_attackerPos; /* +0x0B0 */ // check alignment
    TVector m_bulletImpactPos; /* +0x0C0 */ // check alignment
    float m_minDistForBulletCamSq; /* +0x0D0 */
    float m_deathLingerTime; /* +0x0D4 */
    float m_lingerCountdown; /* +0x0D8 */
    int m_dyingCharacterObjID; /* +0x0DC */
    const char* m_pGoBackToCamera; /* +0x0E0 */
    TCamData m_OriginalModified; /* +0x0F0 */ // check alignment
    TVector m_vantagePoint; /* +0x140 */ // check alignment
    static bool s_bIsActive;
    TMatrix4 m_playerMatrix; /* +0x150 */ // check alignment
    void GotoState(TCamComBulletCamMode::BulletCamModeState newState); // shv_camcombulletcammode.cpp:76
}; // sizeof 0x190
struct TDeathCamPositionController
{
	explicit TDeathCamPositionController(TCamComBulletCamMode* pOwner) : m_pOwner(pOwner) {}
	TCamComBulletCamMode::TDeathCamPos* operator()(TXMLPropertyFormatter& f, const char* name) const;
	TCamComBulletCamMode* m_pOwner;
};
#include "CameraPriorityNames.h"
#endif
