#ifndef SHV_CAMCOMANIM_H
#define SHV_CAMCOMANIM_H
#include "IEntity.h"
#include "CameraControlComponents.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdMathMatrix.h"
struct TCineCameraNode {
    TVector4P rotation; /* +0x000 */ // check alignment
    TVectorP translation; /* +0x010 */
    float fov; /* +0x01C */
}; // sizeof 0x20
namespace HavokAnimationAPI { struct THavokAnimData; }
struct TCamComAnim : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComAnim> /* +0x8 */ {












	RTTI_DECLARE(TCamComAnim, TCameraControlComponentBase) // FUNCTION: SHH 0x10cfe370 // FUNCTION: SHH 0x10cfe3a0 // FUNCTION: SHH 0x10cfe420 // FUNCTION: SHH 0x10cfe450 // shv_camcomanim.h:26
    CAMERA_COMPONENT_XML_DECLARE("ComponentAnim") // override, shv_camcomanim.h:27 // FUNCTION: SHH 0x10cfe470
    struct TCameraAnim {
        TString m_AnimationName; /* +0x000 */
        float m_TimeScale; /* +0x004 */
        TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x008 */
        IInstancePtr<IObject> m_pTriggerWhenAnimationIsDone; /* +0x00C */
        static TArray<TString> s_dAnimationNames;
        TCameraAnim(); // shv_camcomanim.cpp:347
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomanim.cpp:355
        void Prop_Serialize(TScriptDef* pScriptDef); // shv_camcomanim.cpp:365
    }; // sizeof 0x10
protected:
    int m_CurrentAnimation; /* +0x008 */
    TArray<TCamComAnim::TCameraAnim> m_dAnimations; /* +0x00C */
    float m_Fov; /* +0x02C */
    float m_LastFov; /* +0x030 */
    float m_ElapsedTime; /* +0x034 */
    float m_AnimationTweenTime; /* +0x038 */
    float m_AnimationTotalTweenTime; /* +0x03C */
    float m_CameraTweenTime; /* +0x040 */
    float m_CameraTotalTweenTime; /* +0x044 */
    TCineCameraNode m_AnimationData; /* +0x048 */ // check alignment (holds TVector4P)
    TVector m_FocusSmoothing; /* +0x070 */ // check alignment
    TMatrix4 m_AnimationMatrix; /* +0x080 */ // check alignment
    TMatrix4 m_LastAnimationMatrix; /* +0x0C0 */ // check alignment
    bool m_bTweenFov; /* +0x100 */
    void ResetVariables(); // shv_camcomanim.cpp:243
public:
    TCamComAnim(); // shv_camcomanim.cpp:50
    virtual ~TCamComAnim(); // override, shv_camcomanim.cpp:58
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomanim.cpp:66
    virtual void Init(ICameraControl* pOwner); // override, shv_camcomanim.cpp:77
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomanim.cpp:131
    virtual void PreCache(ICameraControl* pOwner); // override, shv_camcomanim.cpp:111
    virtual void Prop_Serialize(TScriptDef* pScriptDef); // override, shv_camcomanim.cpp:328
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomanim.cpp:256

































    virtual int GetComponentId() const { return 0x1c; } // override, shv_camcomanim.h:96 // FUNCTION: SHH 0x10cfe490
    virtual void Trigger(); // override, shv_camcomanim.cpp:220
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // override, shv_camcomanim.cpp:275
    virtual void Reset(TCamData& camData, float resetTime); // override, shv_camcomanim.cpp:234
    const TArray<TCamComAnim::TCameraAnim>& GetAnimations() const { return m_dAnimations; }
    void PlayAnimation(const TString& AnimationName); // shv_camcomanim.cpp:285
    void PlayAnimation(int Index); // shv_camcomanim.cpp:301
}; // sizeof 0x110
struct ITriggerCamComAnim : public IEntity
{














	INSTANCE_DECLARE(ITriggerCamComAnim, IEntity, true) // FUNCTION: SHH 0x10cfe4f0 // FUNCTION: SHH 0x10cfe520 // FUNCTION: SHH 0x10cfe5b0 // FUNCTION: SHH 0x10cfe5e0 // FUNCTION: SHH 0x10cfe600
	IInstancePtr<IObject> m_pCamera;
	TString m_AnimationName;
	TArray<TString> m_dAnimationNames; // PC editor list. Name inferred from its use.
	ITriggerCamComAnim();
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
};
#endif
