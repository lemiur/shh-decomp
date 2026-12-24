#ifndef SHV_CAMCOMGRAPPLE_H
#define SHV_CAMCOMGRAPPLE_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
struct TCamComBlending;
struct TCamComGrapple : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComGrapple> /* +0x8 */ {
	RTTI_DECLARE(TCamComGrapple, TCameraControlComponentBase) // FUNCTION: SHH 0x10d270b0 // FUNCTION: SHH 0x10d270e0 // FUNCTION: SHH 0x10d27160 // FUNCTION: SHH 0x10d27190 // shv_camcomgrapple.h:11
    CAMERA_COMPONENT_XML_DECLARE("ComponentGrapple") // override, shv_camcomgrapple.h:12 // FUNCTION: SHH 0x10d271b0
    TCamComGrapple(); // shv_camcomgrapple.cpp:15
    virtual ~TCamComGrapple(); // override, shv_camcomgrapple.cpp:22
    virtual void Reset(TCamData& camData, float resetTime); // override, shv_camcomgrapple.cpp:36
    virtual void Prop_Serialize(TScriptDef* scriptDef); // override, shv_camcomgrapple.cpp:26
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomgrapple.cpp:31
    virtual void Trigger(); // override, shv_camcomgrapple.cpp:217
    virtual void UnTrigger(); // override, shv_camcomgrapple.cpp:225
    enum {
        NUM_BEHAVIORS = 2,
    };
    enum {
        SLOTFLAG_NoCollision = 0x10000,
    };
    enum TBehaviorType {
        BEHAVIOR_Undefined = 0,
        BEHAVIOR_Translate = 1,
        BEHAVIOR_TranslateTo = 2,
        BEHAVIOR_Rotate = 3,
        BEHAVIOR_FocusTo = 4,
        BEHAVIOR_TranslateRelative = 5,
    }; // sizeof 0x4
    struct TBehaviorData {







        TBehaviorData() : m_type(BEHAVIOR_Undefined), m_objectId(0), m_boneIndex(-1), m_vector(0.0f, 0.0f, 0.0f) {} // shv_camcomgrapple.h:42
        TBehaviorData(TCamComGrapple::TBehaviorType type, int objectId, const TIDString& boneName, const TVector& v); // shv_camcomgrapple.cpp:80
        TBehaviorData(TCamComGrapple::TBehaviorType type, int objectId, const TIDString& boneName, const TVector& v, float roll); // shv_camcomgrapple.cpp:85
        TCamComGrapple::TBehaviorType m_type; /* +0x000 */
        int m_objectId; /* +0x004 */
        short m_boneIndex; /* +0x008 */
        TVector m_vector; /* +0x010 */ // check alignment
        float m_roll; /* +0x020 */
    }; // sizeof 0x30
    void AddBehavior(float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags, const TCamComGrapple::TBehaviorData& data1); // shv_camcomgrapple.cpp:91
    void AddBehavior(float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags, const TCamComGrapple::TBehaviorData& data1, const TCamComGrapple::TBehaviorData& data2); // shv_camcomgrapple.cpp:98
    void AddTranslateBehavior(const TVector& delta, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags); // shv_camcomgrapple.cpp:118
    void AddTranslateToBehavior(int objectId, const TIDString& boneName, const TVector& boneOffset, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags); // shv_camcomgrapple.cpp:123
    void AddRotateBehavior(const TVector& rotation, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags); // shv_camcomgrapple.cpp:128
    void AddFocusToBehavior(int objectId, const TIDString& boneName, const TVector& boneOffset, float roll, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags); // shv_camcomgrapple.cpp:133
    void AddTranslateToFocusToBehavior(int posObjectId, const TIDString& posBoneName, const TVector& posBoneOffset, int focObjectId, const TIDString& focBoneName, const TVector& focBoneOffset, float roll, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags); // shv_camcomgrapple.cpp:138
    bool ExecuteBestBehavior(bool sortByDistance); // shv_camcomgrapple.cpp:143
    void ClearBehaviors(); // shv_camcomgrapple.cpp:211
private:
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomgrapple.cpp:235
    virtual void GetDebugStrings(TArray<TColorString>& strings); // override, shv_camcomgrapple.cpp:40
    friend struct TConsoleDebugDisplayGrappleCam;


    // Returns 0x20, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x20; } // override, shv_camcomgrapple.h:67 // FUNCTION: SHH 0x10d271d0
    struct TBehavior {









        // Starts as an empty move. The tween time, interpolation and slots are not set.
        TBehavior() { Reset(); } // FUNCTION: SHH 0x10d271f0 // shv_camcomgrapple.h:79
        TBehavior(const TCamComGrapple::TBehaviorData&, float, TINTERPTYPE, unsigned int);
        TBehavior(const TCamComGrapple::TBehaviorData& data, const TCamComGrapple::TBehaviorData& secondary, float tweenTime, TINTERPTYPE interpolation, unsigned int slotFlags) : m_tweenTime(tweenTime), m_interpolation(interpolation), m_slotFlags(slotFlags) { Reset(); m_data[0] = data; m_data[1] = secondary; } // FUNCTION: SHH 0x10d27350 // shv_camcomgrapple.h:81
        // Empties both parts and clears the flags that record how the choice went. The other fields stay.
        void Reset() { for (int i = 0; i < NUM_BEHAVIORS; ++i) { m_data[i].m_type = BEHAVIOR_Undefined; } active = false; failedCollision = false; allowed = false; } // FUNCTION: SHH 0x10d272b0 // shv_camcomgrapple.h:83
        static int SortDistance(TCamComGrapple::TBehavior** pObject1, TCamComGrapple::TBehavior** pObject2); // shv_camcomgrapple.cpp:394
        TCamComGrapple::TBehaviorData m_data[2]; /* +0x000 */ // check alignment (holds TVector)
        float m_tweenTime; /* +0x060 */
        TINTERPTYPE m_interpolation; /* +0x064 */
        unsigned int m_slotFlags; /* +0x068 */
        bool active; /* +0x06C */
        bool failedCollision; /* +0x06D */
        bool allowed; /* +0x06E */
    }; // sizeof 0x70
    bool TestCollision(const TCamComGrapple::TBehavior& behavior) const; // shv_camcomgrapple.cpp:348
    void TickBehaviorTranslate(TCamData& modified, const TCamComGrapple::TBehaviorData& data); // shv_camcomgrapple.cpp:281
    void TickBehaviorTranslateTo(TCamData& modified, const TCamComGrapple::TBehaviorData& data); // shv_camcomgrapple.cpp:290
    void TickBehaviorRotate(TCamData& modified, const TCamComGrapple::TBehaviorData& data); // shv_camcomgrapple.cpp:310
    void TickBehaviorFocusTo(TCamData& modified, const TCamComGrapple::TBehaviorData& data); // shv_camcomgrapple.cpp:332
    void TickBehaviorTranslateRelative(TCamData& modified, const TCamComGrapple::TBehaviorData& data); // shv_camcomgrapple.cpp:300
    enum {
        MaxPriority = 10,
    };
    TArray<TCamComGrapple::TBehavior> m_behaviors[10]; /* +0x008 */
    TCamComGrapple::TBehavior m_activeBehavior; /* +0x150 */ // check alignment (holds TVector)
    TCamComBlending* m_blender; /* +0x1C0 */
    TVector m_translateTarget; /* +0x1D0 */ // check alignment
    TMatrix4 m_camStartMtx; /* +0x1E0 */ // check alignment
    TInterpTime m_time; /* +0x220 */
    float m_elapsedTime; /* +0x228 */
    float m_lastModifiedTime; /* +0x22C */
    float m_modifiedTime; /* +0x230 */
    bool m_executed; /* +0x234 */
    bool m_firstTick; /* +0x235 */
    TVector m_prevPos; /* +0x240 */ // check alignment
    TVector m_prevFoc; /* +0x250 */ // check alignment
}; // sizeof 0x260
#endif
