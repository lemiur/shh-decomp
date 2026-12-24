#ifndef SHV_CAMCOMCOMBATSHV_H
#define SHV_CAMCOMCOMBATSHV_H
#include "CameraControlComponents.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdCollision.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GScriptCore/Scripting.h"
struct ICharacter;
struct TCamComCombatSHV : public TCameraControlComponentBase /* +0x0 */, public TControllerItemInterface<TCamComCombatSHV> /* +0x8 */ {
















	RTTI_DECLARE(TCamComCombatSHV, TCameraControlComponentBase) // FUNCTION: SHH 0x10d17bf0 // FUNCTION: SHH 0x10d17c20 // FUNCTION: SHH 0x10d17ca0 // FUNCTION: SHH 0x10d17cd0 // shv_camcomcombatshv.h:28
    CAMERA_COMPONENT_XML_DECLARE("ComponentCombatSHV_012908") // override, shv_camcomcombatshv.h:29 // FUNCTION: SHH 0x10d17cf0
    struct TSHVCamComCombatWaypoint {
        TIDString m_name; /* +0x000 */
        TVector m_offset; /* +0x010 */ // check alignment
        TVector m_targetOffset; /* +0x020 */ // check alignment
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatshv.cpp:47
        void SetTargetOffsetDistance(); // shv_camcomcombatshv.cpp:60
        TSHVCamComCombatWaypoint(); // shv_camcomcombatshv.cpp:55
    }; // sizeof 0x30
    struct TSHVCamComCombatPathPoint {
        TIDString m_waypointName; /* +0x000 */
        float m_locationInRange; /* +0x00C */
        int m_waypointIndex; /* +0x010 */
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatshv.cpp:69
        bool CheckPathPoint(TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoints); // shv_camcomcombatshv.cpp:75
        TSHVCamComCombatPathPoint(); // shv_camcomcombatshv.cpp:89
        static int ComparePathPoints(const TCamComCombatSHV::TSHVCamComCombatPathPoint* p1, const TCamComCombatSHV::TSHVCamComCombatPathPoint* p2); // shv_camcomcombatshv.cpp:94
    }; // sizeof 0x14
    struct TSHVCamComCombatPath {
        TIDString m_name; /* +0x000 */
        TArray<TCamComCombatSHV::TSHVCamComCombatPathPoint> m_dPath; /* +0x00C */
        float m_rangeMin; /* +0x02C */
        float m_rangeMax; /* +0x030 */
        bool m_bPathValid; /* +0x034 */
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatshv.cpp:107
        bool CheckPath(TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoints); // shv_camcomcombatshv.cpp:117
        float GetPathLength() { return m_rangeMax - m_rangeMin; } // shv_camcomcombatshv.h:72
        TVector GetPositionByTValue(float t, TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoint); // shv_camcomcombatshv.cpp:174
        TVector GetTargetPositionByTValue(float t, TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoint); // shv_camcomcombatshv.cpp:155
        int GetNumberOfPathPoints(); // shv_camcomcombatshv.cpp:193
        TVector GetPositionByPathPointIndex(int index, TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoint); // shv_camcomcombatshv.cpp:198
        TVector GetTargetPositionByPathPointIndex(int index, TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoint); // shv_camcomcombatshv.cpp:203
        float GetLocationInRangeByPathPointIndex(int index); // shv_camcomcombatshv.cpp:208
        int GetStartPointIndexByTValue(float t); // shv_camcomcombatshv.cpp:213
        TSHVCamComCombatPath(); // shv_camcomcombatshv.cpp:150
    }; // sizeof 0x38
    struct TSHVCamComPathSetEntry {
        float m_startDistanceToTarget; /* +0x000 */
        TIDString m_pathName; /* +0x004 */
        int m_pathIndex; /* +0x010 */
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatshv.cpp:232
        bool CheckPath(TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:244
        TSHVCamComPathSetEntry(); // shv_camcomcombatshv.cpp:239
        static int ComparePaths(const TCamComCombatSHV::TSHVCamComPathSetEntry* p1, const TCamComCombatSHV::TSHVCamComPathSetEntry* p2); // shv_camcomcombatshv.cpp:257
    }; // sizeof 0x14
    struct TSHVCamComCombatPathSet {
        TIDString m_name; /* +0x000 */
        TArray<TCamComCombatSHV::TSHVCamComPathSetEntry> m_dPaths; /* +0x00C */
        int m_nearPathIndex; /* +0x02C */
        int m_farPathIndex; /* +0x030 */
        float m_t; /* +0x034 */
        void UpdateSetTAndIndices(TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:410
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatshv.cpp:270
        TVector GetPositionByTValue(float t, TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoint, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:280
        TVector GetTargetPositionByTValue(float t, TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoint, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:288
        TVector GetPositionByPathPointIndex(int index, TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoint, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:296
        TVector GetTargetPositionByPathPointIndex(int index, TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoint, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:304
        int GetNearPathIndexByDistance(float distance, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:312
        int GetFarPathIndexByDistance(float distance, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:333
        bool CheckPathSet(TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint>& dWaypoints, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:365
        float GetPathLength(TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:386
        int GetNumberOfPathPoints(TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:441
        float GetLocationInRangeByPathPointIndex(int index, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:394
        int GetStartPointIndexByTValue(float t, TArray<TCamComCombatSHV::TSHVCamComCombatPath>& dPaths); // shv_camcomcombatshv.cpp:402
        TSHVCamComCombatPathSet(); // shv_camcomcombatshv.cpp:360
        bool m_bPathSetValid; /* +0x038 */
    }; // sizeof 0x3C
    enum SEQUENCE_CATEGORY_PRIORITY {
        NO_MATCH = 0,
        MATCHED_NONE = 1,
        MATCHED_TARGET_CATEGORY = 2,
        MATCHED_PLAYER_CATEGORY = 3,
        MATCHED_BOTH = 4,
    }; // sizeof 0x4
    struct TCombatTargetSequenceCategory {
        TBitField<96> m_playerCategory; /* +0x000 */
        TBitField<96> m_targetCategory; /* +0x00C */
        TIDString m_pathSetName; /* +0x018 */
        int m_pathSetIndex; /* +0x024 */
        float m_collisionTraceRadius; /* +0x028 */
        TString PlayerCategories; /* +0x02C */
        TString TargetCategories; /* +0x030 */
        TCombatTargetSequenceCategory(); // shv_camcomcombatshv.cpp:449
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatshv.cpp:455
        bool CheckCombatTargetSeqCat(const TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>& dPaths); // shv_camcomcombatshv.cpp:507
        TCamComCombatSHV::SEQUENCE_CATEGORY_PRIORITY CheckCategories(const TBitField<96>& playerCategory, const TBitField<96>& targetCategory); // shv_camcomcombatshv.cpp:520
    }; // sizeof 0x34
    struct TCombatTarget {
        TIDString m_name; /* +0x000 */
        TArray<TCamComCombatSHV::TCombatTargetSequenceCategory> m_dCategoryOffsets; /* +0x00C */
        TIDString m_defaultPathSetName; /* +0x02C */
        float m_defaultCollisionTraceRadius; /* +0x038 */
        int m_currentCategoryIndex; /* +0x03C */
        TCombatTarget(); // shv_camcomcombatshv.cpp:548
        void XML_Serialize(TXMLPropertyFormatter& f); // shv_camcomcombatshv.cpp:553
        bool CheckCombatTarget(const TArray<TCamComCombatSHV::TSHVCamComCombatPathSet>& dPaths); // shv_camcomcombatshv.cpp:561
        TVector GetCurrentTargetOffset(); // shv_camcomcombatshv.cpp:623
        float GetCollisionTraceRadius(); // shv_camcomcombatshv.cpp:628
        bool GetCurrentPath(const TBitField<96>& playerCategory, const TBitField<96>& targetCategory, TIDString& pathName); // shv_camcomcombatshv.cpp:590
    }; // sizeof 0x40
protected:
    TArray<TCamComCombatSHV::TSHVCamComCombatWaypoint> m_dWaypoints; /* +0x008 */
    TArray<TCamComCombatSHV::TSHVCamComCombatPathSet> m_dPathSets; /* +0x028 */
    TArray<TCamComCombatSHV::TSHVCamComCombatPath> m_dPaths; /* +0x048 */
    TArray<TCamComCombatSHV::TCombatTarget> m_dTargets; /* +0x068 */
    float m_pathInterpolationTime; /* +0x088 */
    TVector m_oldPathLocation; /* +0x090 */ // check alignment
    TVector m_oldPathTarget; /* +0x0A0 */ // check alignment
    float m_pathInterpolationTimer; /* +0x0B0 */
    int m_currentTargetIndex; /* +0x0B4 */
    int m_currentPathIndex; /* +0x0B8 */
    bool m_bColliding; /* +0x0BC */
    TVector m_position; /* +0x0C0 */ // check alignment
    TVector m_targetPosition; /* +0x0D0 */ // check alignment
    float m_t; /* +0x0E0 */
    float m_offsetSmoothingTime; /* +0x0E4 */
    float m_targetOffsetSmoothingTime; /* +0x0E8 */
    TVector m_positionSmoothingVelocity; /* +0x0F0 */ // check alignment
    TVector m_targetPositionSmoothingVelocity; /* +0x100 */ // check alignment
    TIDString m_defualtPath; /* +0x110 */
    float m_collisionCoolDownTime; /* +0x11C */
    float m_collisionCoolDownTimer; /* +0x120 */
    float m_playerZSmoothing; /* +0x124 */
    TVector m_smoothedPlayerZ; /* +0x130 */ // check alignment
    TVector m_playerZSmoothingVelocity; /* +0x140 */ // check alignment
    bool m_bCalculatePlayerZ; /* +0x150 */
    bool m_bInterpolateOverTime; /* +0x151 */
    bool m_bDoFollowBone; /* +0x152 */
    TVector m_followBoneOffset; /* +0x160 */ // check alignment
    TVector m_followBoneDeltaSmoothed; /* +0x170 */ // check alignment
    TVector m_followBoneDeltaVelocity; /* +0x180 */ // check alignment
    float m_boneFollowSmoothing; /* +0x190 */
    TIDString m_boneName; /* +0x194 */
    int m_boneIndex; /* +0x1A0 */
public:
    TCamComCombatSHV(); // shv_camcomcombatshv.cpp:642
    virtual ~TCamComCombatSHV(); // override, shv_camcomcombatshv.cpp:647
    virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_camcomcombatshv.cpp:667
    virtual void ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime); // override, shv_camcomcombatshv.cpp:706
    virtual void GetDebugStrings(TArray<TColorString>& dStrings); // override, shv_camcomcombatshv.cpp:904














































    // Returns 0x1a, the id by which the camera code recognises this type of component.
    virtual int GetComponentId() const { return 0x1a; } // override, shv_camcomcombatshv.h:216 // FUNCTION: SHH 0x10d17d10
    virtual void Trigger(); // override, shv_camcomcombatshv.cpp:898
    virtual void ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage); // override, shv_camcomcombatshv.cpp:652
protected:
    void ResetVariables(); // shv_camcomcombatshv.cpp:1036
    void UpdateTargetAndPathInfo(); // shv_camcomcombatshv.cpp:975
    TVector GetCurrentPosition(); // shv_camcomcombatshv.cpp:998
    TVector GetCurrentTargetPosition(); // shv_camcomcombatshv.cpp:1009
    void UpdatePathLocation(float pathDelta); // shv_camcomcombatshv.cpp:1030
    bool SetUsePath(const TIDString& pathName); // shv_camcomcombatshv.cpp:1066
    void SetTarget(ICharacter* pPlayer, ICharacter* pTarget); // shv_camcomcombatshv.cpp:1089
    TVector GetPathBasePosition(); // shv_camcomcombatshv.cpp:1129
    TVector GetPathBaseTargetPosition(); // shv_camcomcombatshv.cpp:1144
    void FindClosestPointOnPathAndSetT(const TVector& position); // shv_camcomcombatshv.cpp:1159
    float GetCollisionTraceRadius(); // shv_camcomcombatshv.cpp:1197
    TVector GetCurrentStartPathPointPosition(); // shv_camcomcombatshv.cpp:1208
    TVector GetCurrentEndPathPointPosition(); // shv_camcomcombatshv.cpp:1222
    void GoToNextPathPosition(); // shv_camcomcombatshv.cpp:1236
    void GoToPreviousPathPosition(); // shv_camcomcombatshv.cpp:1260
    TVector GetPathPointPositionByIndex(int index); // shv_camcomcombatshv.cpp:1287
    int GetCurrentStartPointIndex(); // shv_camcomcombatshv.cpp:1302
    void AddToT(float t); // shv_camcomcombatshv.cpp:1311
    int GetNumberOfPathPoints(); // shv_camcomcombatshv.cpp:1317
}; // sizeof 0x1B0
#endif
