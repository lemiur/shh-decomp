#ifndef THAVOKRAGDOLLMANAGER_H
#define THAVOKRAGDOLLMANAGER_H

#include "StdDynArray.h"

struct TMatrix4;
namespace physics { struct TMeshCollisionData; }
class hkaSkeleton;
namespace physics { struct TRagdoll; }
namespace physics { struct TRagdollMapper; }
struct TVector;
struct TIDString;
struct TString;
struct THavokRagdollManager {
	THavokRagdollManager(); // thavokragdollmanager.cpp:25
	~THavokRagdollManager(); // thavokragdollmanager.cpp:32
	void Tick(float elapsed, const TMatrix4& modelToWld); // thavokragdollmanager.cpp:41
	void Load(const physics::TMeshCollisionData* pCollisionFileData, hkaSkeleton* pHkSkelChar); // thavokragdollmanager.cpp:49
	physics::TRagdoll* GetRagdoll() const { return m_pRagdoll; } // thavokragdollmanager.h:46
	physics::TRagdollMapper* GetMapper() const { return m_pMapping; } // thavokragdollmanager.h:47
	bool HasRagdoll() const { return m_pRagdoll != 0; } // thavokragdollmanager.h:49
	bool NoRagdollOrAtRest() const; // thavokragdollmanager.cpp:133
	TVector GetRenderOffset(); // thavokragdollmanager.cpp:79
	bool FreezeTranslationOfRagdollBone(const TIDString& boneName); // thavokragdollmanager.cpp:98
	bool UnfreezeTranslationOfRagdollBone(const TIDString& boneName); // thavokragdollmanager.cpp:115
	void SetTranslationOfFrozenRagdollBone(const TIDString& boneName, const TMatrix4& modelToWorld, bool bUpdateAllRigidBodies); // thavokragdollmanager.cpp:107
	void GetRagdollBoneNames(TArray<TIDString>& ragdollBoneNames); // thavokragdollmanager.cpp:124
	physics::TRagdoll* m_pRagdoll; /* +0x000 */
	physics::TRagdollMapper* m_pMapping; /* +0x004 */
private:
	bool LoadRagdoll(const physics::TMeshCollisionData* pCollisionFileData); // thavokragdollmanager.cpp:55
	bool LoadRagdollMapping(hkaSkeleton* pHkSkelChar); // thavokragdollmanager.cpp:69
	TArray<TString> m_dFrozenBoneNames; /* +0x008 */
}; // sizeof 0x28

#endif
