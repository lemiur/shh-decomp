#ifndef HAVOKRAGDOLL_H
#define HAVOKRAGDOLL_H

#include "StdRTTI.h"

template <class T> class hkLocalBuffer;
class hkQsTransform;
struct TIDString;
struct TVector;
struct TMatrix4;
class hkpRigidBody;
class hkaRagdollInstance;
struct IObject;
namespace HavokAnimationAPI { struct THavokSkeletonInst; }
struct THavokRagdollManager;

namespace physics
{
struct TRagdoll : public TRTTI /* +0x0 */ {
	struct TGlobalMotorSettings {
		TGlobalMotorSettings(); // havokragdoll.cpp:158
		float m_maxForce; /* +0x000 */
		float m_tau; /* +0x004 */
		float m_proportionalRecoveryVelocity; /* +0x008 */
		float m_constantRecoveryVelocity; /* +0x00C */
	}; // sizeof 0x10
	static physics::TRagdoll::TGlobalMotorSettings m_globalMotorSettings;
	enum RAGDOLLMODE {
		RAGDOLLMODE_Disabled = 0,
		RAGDOLLMODE_DriveRigidBodies = 1,
		RAGDOLLMODE_DriveConstraints = 2,
		RAGDOLLMODE_FullRagdoll = 3,
		RAGDOLLMODE_FullRagdoll_Keyframed = 4,
	}; // sizeof 0x4
	unsigned int GetNumRigidBodies(); // havokragdoll.cpp:86
	void ConvertPoseToMeters(hkLocalBuffer<hkQsTransform>& pose, unsigned int numBones); // havokragdoll.cpp:119
	void ConvertPoseToInches(hkLocalBuffer<hkQsTransform>& pose, unsigned int numBones); // havokragdoll.cpp:130
	int GetNumAnimBones(); // havokragdoll.cpp:141
	int GetNumRagdollBones(); // havokragdoll.cpp:148
	const char* GetRagdollBoneName(int index); // havokragdoll.cpp:507
	int GetRagdollBoneByName(const TIDString& name); // havokragdoll.cpp:495
	TVector GetPositionOfRagdollBone(int bone); // havokragdoll.cpp:518
	bool FreezeTranslationOfRagdollBone(const TIDString& boneName); // havokragdoll.cpp:558
	bool UnfreezeTranslationOfRagdollBone(const TIDString& boneName); // havokragdoll.cpp:548
	void SetTranslationOfFrozenRagdollBone(const TIDString& boneName, const TMatrix4& modelToWorld); // havokragdoll.cpp:524
protected:
	void GetReferencePoseInLocalSpace(hkLocalBuffer<hkQsTransform>& pose); // havokragdoll.cpp:91
	void GetAnimationPoseInLocalSpace(hkLocalBuffer<hkQsTransform>& pose); // havokragdoll.cpp:96
	void GetRagdollPoseInLocalSpace(hkLocalBuffer<hkQsTransform>& pose); // havokragdoll.cpp:153
	void GetReferencePose(hkLocalBuffer<hkQsTransform>& localPose, hkLocalBuffer<hkQsTransform>& modelPose); // havokragdoll.cpp:105
	void GetAnimationPose(hkLocalBuffer<hkQsTransform>& localPose, hkLocalBuffer<hkQsTransform>& modelPose); // havokragdoll.cpp:111
	void SetKeyframedBonesFromAnim(float elapsed, const TMatrix4& modelToWorld); // havokragdoll.cpp:166
	void SetKeyframedBonesFromRagdoll(const TMatrix4& modelToWorld); // havokragdoll.cpp:202
	hkpRigidBody* GetRidigBodyByBoneName(const TIDString& boneName); // havokragdoll.cpp:568
public:
	TRagdoll(hkaRagdollInstance* hvkRagdoll); // havokragdoll.cpp:34
	virtual ~TRagdoll(); // override, havokragdoll.cpp:51
	void SetupRagdoll(); // havokragdoll.cpp:242
	bool IsRagdollSetup() const { return m_RagdollSetup; } // havokragdoll.h:94
	void StartRagdoll(float elapsed); // havokragdoll.cpp:452
	void Tick(float elapsed, const TMatrix4& modelToWorld); // havokragdoll.cpp:404
	void SetRagdollPosition(TMatrix4& worldTM); // havokragdoll.cpp:383
	void SetOwner(IObject* pOwner); // havokragdoll.cpp:477
	IObject* GetOwner() const { return m_Owner; } // havokragdoll.h:100
	const TIDString& GetOwnerInstanceName() const; // havokragdoll.cpp:513
	HavokAnimationAPI::THavokSkeletonInst* m_hvkSkel; /* +0x004 */
	hkaRagdollInstance* m_RagdollInstance; /* +0x008 */
	bool GetActive() { return m_bActive; } // havokragdoll.h:104
private:
	bool m_RagdollSetup; /* +0x00C */
	IObject* m_Owner; /* +0x010 */
	THavokRagdollManager* m_RagdollMgr; /* +0x014 */
	bool m_bActive; /* +0x018 */
	void InitSkel(); // havokragdoll.cpp:487
}; // sizeof 0x1C
}

#endif
