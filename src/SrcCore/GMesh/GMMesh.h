#ifndef GMMESH_H
#define GMMESH_H

#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../Slayer/Standard/StdRTTI.h"
#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Standard/StdMathMatrix.h"
#include "../../Slayer/Standard/StdString.h"
#include "../../Slayer/Standard/StdMathTrig.h"
#include "../../Slayer/StdGlobal/StdGlobalMeshProperties.h"

namespace HavokAnimationAPI { struct THavokAnimData; }
struct TRndModel;
struct TGMAttachment;
struct TVector;
struct THavokRagdollManager;
struct TBoundBox;
struct TGMMeshSpec;
struct TQuat;
namespace physics { struct TMeshCollisionData; }
struct TIDString;
struct TMeshAttachmentInfo;

struct TAnimPlayStateEntry {
	int AdvanceTime(float elapsed, bool looping); // gmmesh.cpp:82
	float Length() { return MAbs(m_endTime - m_startTime); }
	bool IsPlayingBackwards() { return m_endTime < m_startTime; }
	float m_time; /* +0x000 */
	float m_speed; /* +0x004 */
	float m_startTime; /* +0x008 */
	float m_endTime; /* +0x00C */
	bool m_additive; /* +0x010 */
	bool m_syncToDriver; /* +0x011 */
	float m_weight; /* +0x014 */
	TResource<HavokAnimationAPI::THavokAnimData> m_animation; /* +0x018 */
}; // sizeof 0x1C

struct TGMMesh : public TRTTI /* +0x0 */ {
	// FUNCTION: SHH 0x10c09e90
	// FUNCTION: SHH 0x10c09ec0
	// FUNCTION: SHH 0x10c09ef0
	RTTI_DECLARE_NO_ID(TGMMesh, TRTTI)
	TResource<TRndModel> m_pModel; /* +0x004 */
	TArray<TGMAttachment *> m_dAttachment; /* +0x008 */
	unsigned short m_baseMesh; /* +0x028 */
	bool m_StopCulling; /* +0x02A */
	bool m_validBoneanimState; /* +0x02B */
	TGMMesh(); // gmmesh.cpp:169
	virtual ~TGMMesh(); // override, gmmesh.cpp:180
	virtual void Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale, const TVector& vRndBoundOffset); // vtbl slot 5, gmmesh.cpp:481
	virtual void Render_Debug(); // vtbl slot 6, gmmesh.cpp:759
	const TArray<TMeshCapsuleInfo::TCapsule const *>& GetMeshCapsules() const { return m_meshCapsules; }
	virtual THavokRagdollManager* GetRagdollMgr() { return 0; } // FUNCTION: SHH 0x10c09f10
	virtual void* GetSkelInst() const { return 0; } // FUNCTION: SHH 0x10c09f20
	virtual void GetLocalBounds(unsigned short mesh, TBoundBox& bbLocal); // vtbl slot 9, gmmesh.cpp:562
	virtual bool Load(const TGMMeshSpec& spec); // vtbl slot 10, gmmesh.cpp:186
	void SlayEd_Load(const TGMMeshSpec& spec); // gmmesh.cpp:321
	bool LoadPhysics(const TGMMeshSpec& spec); // gmmesh.cpp:327
	void InitPhysics(); // gmmesh.cpp:392
	virtual void FreeLevelData(); // vtbl slot 11, gmmesh.cpp:63
	virtual void HandleStreamingUnload(); // vtbl slot 12, gmmesh.cpp:76
	static void LoadOnCallback(TResource_Base*, void*);
	static void UnloadOnCallback(TResource_Base*, void*);
	static void OnMapUnload(); // gmmesh.cpp:56
	virtual void TweenToAnimation(int slot, TResource<HavokAnimationAPI::THavokAnimData>, float, float, float, float, bool, float); // vtbl slot 13, gmmesh.cpp:589
	static void SetupPlayStateEntry(TAnimPlayStateEntry& entry, TResource<HavokAnimationAPI::THavokAnimData>, float, float, float, float, float); // gmmesh.cpp:596
	void UpdatePlayStateEntry(TAnimPlayStateEntry& entry, float elapsed, bool looping, float matrixDeltaWeight); // gmmesh.cpp:619
	virtual void ComputeAccumulatedMatrixDelta(TQuat& dstRot, TVector& dstTrans, const TMatrix4& charMtx, float dt); // vtbl slot 14, gmmesh.cpp:534
	virtual void UpdateSlotAnimTime(int slot, float ticks, bool isTweening, float tweenWeight, float elapsed); // vtbl slot 15, gmmesh.cpp:693
	virtual TVector GetMeshOrigin(); // vtbl slot 16, gmmesh.cpp:431
	virtual int GetNumAnimations() const; // vtbl slot 17, gmmesh.cpp:722
	virtual TResource<HavokAnimationAPI::THavokAnimData> GetAnimation(int index) const; // vtbl slot 18, gmmesh.cpp:730
	virtual float GetAnimationTime(int index) const; // vtbl slot 19, gmmesh.cpp:738
	static void MatrixDelta(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to); // gmmesh.cpp:746
	static void AnimMatrixDelta(TMatrix4& dst, float time1, float time2, TResource<HavokAnimationAPI::THavokAnimData>, bool); // gmmesh.cpp:780
	TArray<TString> m_capsuleInfoFiles; /* +0x02C */
	TResource<physics::TMeshCollisionData const > m_pCollisionFileData; /* +0x04C */
	const TIDString& GetNameID() const; // gmmesh.cpp:568
	const char* GetName() const; // gmmesh.cpp:573
	bool AddToDefaultWorldRenderList(unsigned int addPerFrame); // gmmesh.cpp:578
	bool RemoveFromDefaultWorldRenderList(); // gmmesh.cpp:583
	void ClearAccumulatedMatrixDelta() { m_dAccumulatedMatrixDelta.Clear(); } // gmmesh.h:132
protected:
	virtual bool Unload(); // vtbl slot 20, gmmesh.cpp:436
	bool LoadProperties(const char* fileName); // gmmesh.cpp:353
	void InitProperties(); // gmmesh.cpp:396
	struct TSimpleAnimPlayState {
		TAnimPlayStateEntry m_entry; /* +0x000 */
		bool m_bLooping; /* +0x01C */
	}; // sizeof 0x20
	TGMMesh::TSimpleAnimPlayState m_simplePlayState; /* +0x050 */
public:
	struct TAccumulatedMatrixData {
		TMatrix4 m_delta; /* +0x000 */
		float m_weight; /* +0x040 */
	}; // sizeof 0x50
protected:
	TArray<TGMMesh::TAccumulatedMatrixData> m_dAccumulatedMatrixDelta; /* +0x070 */
	bool m_initialized; /* +0x090 */
private:
	float m_scaleCache; /* +0x094 */
	TResource<TMeshAttachmentInfo> m_pAttachmentInfo; /* +0x098 */
	TArray<TResource<TMeshCapsuleInfo> > m_meshCapsuleInfoList; /* +0x09C */
	TArray<TMeshCapsuleInfo::TCapsule const *> m_meshCapsules; /* +0x0BC */
	TArray<TMeshConstraintInfo::TBaseConstraint const *> m_meshConstraints; /* +0x0DC */
}; // sizeof 0xFC

#include "StdHashString.h"

template <class T, unsigned int ResourceType, int Flags>
struct TResourceCache
{
	typedef void* unsafe_resource;
	typedef TResource<T> resource;
	typedef const T* const_resource;
	typedef THashString<resource, 37> TCache;

	TCache m_cache;

	resource Lock(const char* fileName);
	void OnMapUnload();
};

#endif
