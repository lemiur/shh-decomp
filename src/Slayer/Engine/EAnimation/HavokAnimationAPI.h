#ifndef HAVOKANIMATIONAPI_H
#define HAVOKANIMATIONAPI_H

#include "SceneBoneAnimAPI.h"
#include "StdAssert.h"
#include "../../Standard/StdMathMatrix.h"
#include "../../Tools/HavokTools/HavokReflection.h"
#include "../../../SrcCore/GHavokPhysics/HavokRigidBodyApi.h"
struct TAnimCameraInfo
{
	TString m_name;
	int m_dataIndex;
};

class hkaSkeleton;
class hkaSkeletalAnimation;
class hkaAnimationBinding;
class hkaAnimationContainer;
struct TMatrix4;
struct TIDString;
struct TCBoneAnimTarget;
struct TRndBoneData;
template <class T> struct TResource;
struct TRndModel;
struct TVector;
struct TQuat;
class hkPackfileData;
struct TRndPSDData;
class hkQsTransform;
class hkaPose;
class hkaAnimatedSkeleton;
class hkaDefaultAnimationControl;

namespace TAnimationAPI { struct TSkeletonState; }

namespace HavokAnimationAPI
{
void OnMapUnload();
void SlayerTM2MayaTM(TMatrix4& transform);
struct THavokTrackMask
{
	THavokTrackMask(int numTracks, unsigned char weight);
	~THavokTrackMask();

	int m_NumTracks;
	TArray<int> m_BoneIndices;
	TArray<unsigned char> m_TrackWeights;
};
// A skeleton as loaded from its file, shared by all characters that use it.
struct THavokSkeletonData
{
	THavokSkeletonData();
	THavokSkeletonData(const TString&, hkaSkeleton*, char*, int);
	~THavokSkeletonData();
	bool IsMapped() const { return m_mapped; }
	int GetNumBones() const { return m_numBones; }
	unsigned short GetMappedId(int boneIndex) const { return m_mapIndices.At(boneIndex); }
	const TString& GetModelName() const { return m_skeletonName; }
	const hkaSkeleton* GetHKSkeleton() const { return m_pHKSkeleton; }
	const TMatrix4& GetBindPoseInverseTM(int boneIndex) const { return m_bindPoseInverseTMs.At(boneIndex); }
	const char* GetBoneName(int) const;
	int GetBoneParentIndex(int) const;
	int* GetParentIndices() const;
	int GetNumFacialWeightBones() const { return m_facialWeightBoneIndices.Length(); }
	unsigned short GetFacialWeightBoneId(int i) const { return m_facialWeightBoneIndices.At(i); }
	int GetNumEyeBones() const { return m_eyeBoneIndices.Length(); }
	unsigned short GetEyeBoneId(int eyeIndex) const { return m_eyeBoneIndices[eyeIndex]; }
	int GetNumBlendShapes() const { return m_blendShapeIndices.Length(); }
	unsigned short GetBlendShapeId(int i) const { return m_blendShapeIndices.At(i); }
	unsigned short GetMappedPSDDriverId(int i) const { return m_PSDDriverBoneIndices.At(i); }
	int GetNumMappedPSDDrivers() const { return m_PSDDriverBoneIndices.Length(); }
	int GetBoneIndex(const char*);
	int GetBoneIndex(const TIDString&);
	void AttachBoneGroup(const char*, const char*);
	void AttachBoneGroup(const TString&, const TString&);
	void AttachBoneGroup(const TIDString&, const TString&);
	bool GetBoneGroupTCBAnimTarget(const char*, TCBoneAnimTarget&);
	bool GetBoneGroupTCBAnimTarget(const TString&, TCBoneAnimTarget&);
	bool GetBoneGroupTCBAnimTarget(const TIDString&, TCBoneAnimTarget&);
	void RegisterSkeletonWithBoneGroupManager(const char*);
	void RegisterSkeletonWithBoneGroupManager(const TString&);
	void MapHavokBones(int, const char**, int, const char**, const char*);
	void MapPSDDriverBones(const TRndBoneData*, TResource<TRndModel>&);
	void GetBoneRefPoseS(int, TVector&);
	void GetBoneRefPoseR(int, TQuat&);
	void GetBoneRefPoseT(int, TVector&);
	void GetBoneRefPoseM(int, TMatrix4&);
	hkPackfileData* m_pPackfileData;
	char* m_pSkeletonData;
private:
	void InitBindPoseInverseTMs();
	bool m_mapped;
	int m_numBones;
	TString m_skeletonName;
	const hkaSkeleton* m_pHKSkeleton;
	char* m_pContainerBuffer;
	int m_ContainerBufferSize;
	TArray<unsigned short> m_mapIndices;
	int m_numFacialWeightBones;
	TArray<unsigned short> m_facialWeightBoneIndices;
	TArray<unsigned short> m_eyeBoneIndices;
	TArray<unsigned short> m_blendShapeIndices;
	TArray<unsigned short> m_PSDDriverBoneIndices;
	TArray<TMatrix4> m_bindPoseInverseTMs;
	TArray<int> m_dBoneGroups;
	TArray<TIDString> m_didsBoneName;
};
// One character's own copy of a skeleton: its current pose, place in the world and playing animations.
struct THavokSkeletonInst
{
	THavokSkeletonInst();
	THavokSkeletonInst(TResource<HavokAnimationAPI::THavokSkeletonData>&);
	~THavokSkeletonInst();
	const TString& GetModelName() const { return m_pSkeletonData->GetModelName(); }
	bool IsSkeletonMapped() const { return m_pSkeletonData->IsMapped(); }
	int GetNumBones() const { return m_pSkeletonData->GetNumBones(); }
	void SetModelToWorldTM(const TMatrix4& transform) { m_modelToWorldTM = transform; }
	const TMatrix4& GetModelToWorldTM() { return m_modelToWorldTM; }
	const char* GetBoneName(int);
	int GetBoneIndex(const char* name) { return m_pSkeletonData->GetBoneIndex(name); }
	int GetBoneIndex(const TIDString& name) { return m_pSkeletonData->GetBoneIndex(name); }
	int GetBoneParentIndex(int);
	int* GetParentIndices() const;
	TResource<HavokAnimationAPI::THavokSkeletonData> GetSkeletonData() const;
	void MapHavokBones(int, const char**, int, const char**, const char*, bool);
	void MapPSDDriverBones(const TRndBoneData*, TResource<TRndModel>&);
	void Update(const TAnimationAPI::TSkeletonState&);
	void PostAnimUpdate(const TAnimationAPI::TSkeletonState&);
	void UpdateAnimControls(const TAnimationAPI::TSkeletonState&);
	void CreateAnimControl(const TAnimationAPI::TAnimationRep&);
	void UpdateTrackMask(hkaDefaultAnimationControl*, void*);
	void UpdateTrackMask(void*, const float*);
	void UpdateTrackMask(void*, int, const int*, float);
	void UpdateAnimation();
	void UpdateLocalPose();
	void UpdateModelPose();
	void SetBoneRenderMatrix(int, const TMatrix4&, TMatrix4*);
	void UpdateWorldMatrices();
	void UpdateRenderMatrices(TMatrix4*);
	const TMatrix4* GetGameplayMatrices() const { return m_dGameplayTransforms.Begin(); }
	void GetOriginDeltaTRInModelSpace(float, TVector&, TQuat&);
	void GetOriginDeltaTMInModelSpace(float, TMatrix4&);
	void GetBoneModelTM(int, TMatrix4&);
	void GetBoneLocalTM(int, TMatrix4&);
	void GetBoneLocalTranslation(int, TVector&);
	void GetBoneLocalRotation(int, TQuat&);
	void GetBoneLocalScale(int, TVector&);
	void GetBoneModelSpaceTranslation(int, TVector&);
	void GetBoneModelSpaceRotation(int, TQuat&);
	void GetBoneModelSpaceScale(int, TVector&);
	void ProcessCallbacks(float);
	void RegisterCallback(TAnimationAPI::TAnimationCallback*);
	void UnregisterCallback(TAnimationAPI::TAnimationCallback*);
	void GetFacialBlendWeights(int, float*);
	void GetPSDDriverBoneEulerAngles(const TRndBoneData*, TRndPSDData*);
	void SetBoneTRSLocalSpace(int, const TVector&, const TQuat&, const TVector&);
	void SetBoneTRSModelSpace(int, const TVector&, const TQuat&, const TVector&);
	HavokAnimationAPI::THavokTrackMask* CreateTrackMask(const TArray<TIDString>&, float);
	HavokAnimationAPI::THavokTrackMask* CreateTrackMask(const TArray<TIDString>&, const TArray<float>&);
	HavokAnimationAPI::THavokTrackMask* CreateTrackMask(int, const int*, const float*);
	HavokAnimationAPI::THavokTrackMask* CreateTrackMask(const int*, const float*);
	const hkQsTransform& GetBonePoseLocalSpace(int) const;
	const hkQsTransform& GetBonePoseModelSpace(int) const;
	hkQsTransform& AccessBonePoseLocalSpace(int);
	hkQsTransform& AccessBonePoseModelSpace(int, int);
	hkaPose* GetCurrentPose() { return m_pHKPose; }
	hkaAnimatedSkeleton* GetAnimatedSkeleton();
	void SetBonePoseLocalSpace(int, const hkQsTransform&);
	void SetBonePoseModelSpace(int, const hkQsTransform&, int);
	void GetBoneRefPoseS(int boneIndex, TVector& transform) { m_pSkeletonData->GetBoneRefPoseS(boneIndex, transform); }
	void GetBoneRefPoseR(int boneIndex, TQuat& transform) { m_pSkeletonData->GetBoneRefPoseR(boneIndex, transform); }
	void GetBoneRefPoseT(int boneIndex, TVector& transform) { m_pSkeletonData->GetBoneRefPoseT(boneIndex, transform); }
	void GetBoneRefPoseM(int boneIndex, TMatrix4& transform) { m_pSkeletonData->GetBoneRefPoseM(boneIndex, transform); }
	TAnimationAPI::TSkeletonState* m_pSkeletonState; 
private:
	void BubbleUpSortTrackMask(HavokAnimationAPI::THavokTrackMask*);
	TResource<HavokAnimationAPI::THavokSkeletonData> m_pSkeletonData; 
	hkaAnimatedSkeleton* m_pHKAnimatedSkeleton; 
	hkaPose* m_pHKPose; 
	TMatrix4 m_modelToWorldTM;
	TArray<TMatrix4> m_dGameplayTransforms; 
	TAnimationAPI::TAnimationCallback* m_pAnimationCallbackHead; 
	static TArray<float> s_TempWeights;
};









// Returns the name of a bone as stored in the skeleton file.
inline const char* THavokSkeletonData::GetBoneName(int boneId) const { ASSERT(boneId < m_numBones); return m_pHKSkeleton->m_bones[boneId]->m_name; }
inline int THavokSkeletonData::GetBoneParentIndex(int boneId) const { ASSERT(boneId < m_numBones); return m_pHKSkeleton->m_parentIndices[boneId]; }
// An animation file: the main animation, a facial one if present, and any game cameras.
struct THavokAnimData
{
	THavokAnimData(TArchive&, int);
	~THavokAnimData();
	const char* GetAnimationName() const { return m_AnimationName.GetBufPtr(); }
	const hkaSkeletalAnimation* GetHKAnimation(unsigned char) const;
	const hkaAnimationBinding* GetHKAnimationBinding(unsigned char) const;
	int GetNumAnimations() const;
	const hkaSkeletalAnimation* GetHKAnimationFacial() const;
	const hkaAnimationBinding* GetHKAnimationBindingFacial() const;
	const char* GetBoneName(int, const hkaSkeletalAnimation*) const;
	const char* GetBoneName(int) const;
	const char* GetFacialBoneName(int) const;
	bool HasAHOData() const { return m_ahoSkelIndex != -1; }
	bool HasFacialAnimData() const { return m_facialAnimIndex != -1; }
	int GetNumCameraData() const { return m_dCameraInfoList.Length(); }
	const TAnimCameraInfo* GetAnimCameraInfoNodes() const { return m_dCameraInfoList.Begin(); }
	hkaAnimationBinding* BindToSkeletonForPlay(TResource<HavokAnimationAPI::THavokSkeletonData const >&);
	hkaAnimationBinding* BindToSkeletonForPlayFacial(TResource<HavokAnimationAPI::THavokSkeletonData const >&);
	float GetAnimationLength() const;
	int GetAnimationTrackCount() const;
	const char* GetAnimCameraName(int) const;
	int GetAnimCameraDataIndex(const char*) const;
	void GetAHOTransformTM(TMatrix4&);
	void CleanupBindings();
private:
	void Init();
	void GetNativeAnimation(TArchive&, int);
	void GetNonNativeAnimation(TArchive&, int);
	TString m_AnimationName; 
	const hkaAnimationContainer* m_pHKAnimContainer; 
	int m_ahoSkelIndex; 
	int m_facialAnimIndex; 
	TArray<TResource<HavokAnimationAPI::THavokSkeletonData const > > m_dMatchesSkeleton; 
	TArray<TResource<HavokAnimationAPI::THavokSkeletonData const > > m_dSkeletonToBind; 
	TArray<hkaAnimationBinding *> m_dSkeletonBindingData; 
	TArray<TResource<HavokAnimationAPI::THavokSkeletonData const > > m_dSkeletonToBindFacial; 
	TArray<hkaAnimationBinding *> m_dSkeletonBindingDataFacial; 
	TArray<TAnimCameraInfo> m_dCameraInfoList; 
	hkPackfileData* m_pPackfileData; 
	char* m_pAnimationData; 
	char* m_pContainerBuffer; 
	int m_ContainerBufferSize; 
};
// Returns the shared skeleton that this instance was created from.
inline TResource<THavokSkeletonData> THavokSkeletonInst::GetSkeletonData() const
{
	return m_pSkeletonData;
}
// Returns the name of a bone as stored in the skeleton file.
inline const char* THavokSkeletonInst::GetBoneName(int boneId) // FUNCTION: SHH 0x10fca3a0
{
	return m_pSkeletonData->GetBoneName(boneId);
}
// Returns the index of a bone's parent, or -1 for a root bone.
inline int THavokSkeletonInst::GetBoneParentIndex(int boneId)
{
	return m_pSkeletonData->GetBoneParentIndex(boneId);
}

void Init();
void Shutdown();
}

enum TEulerRotationOrder
{
	kEulerRotationOrder_XYZ = 0,
	kEulerRotationOrder_YZX = 1,
	kEulerRotationOrder_ZXY = 2,
	kEulerRotationOrder_XZY = 3,
	kEulerRotationOrder_YXZ = 4,
	kEulerRotationOrder_ZYX = 5,
	kEulerRotationOrder_TOTAL = 6
};

namespace HavokAnimationAPI
{
void ExtractEulerFunc(TEulerRotationOrder eRotOrder, const TMatrix4& iM, TVector& E);
void ExtractEulerFunc(TEulerRotationOrder eRotOrder, const hkQuaternion& q, TVector& E);
}

class hkaBoneAttachment;
class hkaMeshBinding;
struct hkInternalClassMember;
// The contents of a Havok animation file: skeletons, animations, bindings, attachments and skins.
class hkaAnimationContainer
{
public:
	static void* operator new(unsigned int);
	static void* operator new(unsigned int, void*);
	static void operator delete(void*);
	static void operator delete(void*, void*);
	static void* operator new[](unsigned int);
	static void* operator new[](unsigned int, void*);
	static void operator delete[](void*);
	static void operator delete[](void*, void*);

	static const hkInternalClassMember Members[];

	hkaSkeleton** m_skeletons;
	int m_numSkeletons;
	hkaSkeletalAnimation** m_animations;
	int m_numAnimations;
	hkaAnimationBinding** m_bindings;
	int m_numBindings;
	hkaBoneAttachment** m_attachments;
	int m_numAttachments;
	hkaMeshBinding** m_skins;
	int m_numSkins;

	hkaSkeleton* findSkeletonByName(const char* name) const;
	hkaBoneAttachment* findBoneAttachmentByName(const char* name) const;
};
// Returns the number of animations in the file: the main one, the facial one and any camera paths.
inline int HavokAnimationAPI::THavokAnimData::GetNumAnimations() const
{
	return m_pHKAnimContainer->m_numAnimations;
}
// Returns an animation of the file, or NULL if the index is out of range. The main one has index 0.
inline const hkaSkeletalAnimation* HavokAnimationAPI::THavokAnimData::GetHKAnimation(unsigned char index) const // FUNCTION: SHH 0x10fca570
{
	// The original checks both bounds even though the index is unsigned.
	if (index >= 0 && index < m_pHKAnimContainer->m_numAnimations)
		return m_pHKAnimContainer->m_animations[index];
	else
		return 0;
}
// Returns the file's own link between tracks and bones for an animation, or NULL if out of range.
inline const hkaAnimationBinding* HavokAnimationAPI::THavokAnimData::GetHKAnimationBinding(unsigned char index) const
{
	// Original quirk: checks m_numAnimations instead of m_numBindings.
	if (index >= 0 && index < m_pHKAnimContainer->m_numAnimations)
		return m_pHKAnimContainer->m_bindings[index];
	else
		return 0;
}
// Returns the facial animation, or NULL if the file has none.
inline const hkaSkeletalAnimation* HavokAnimationAPI::THavokAnimData::GetHKAnimationFacial() const
{
	if (m_facialAnimIndex == -1)
		return 0;
	else
		return m_pHKAnimContainer->m_animations[m_facialAnimIndex];
}

template<class Enum, class Storage>
class hkEnum
{
public:
	hkEnum() {}
	hkEnum(Enum value) : m_storage(static_cast<Storage>(value)) {}
	operator Enum() const { return static_cast<Enum>(m_storage); }
	hkBool operator==(Enum value) const { return m_storage == static_cast<Storage>(value); }
	hkBool operator!=(Enum value) const;
	void operator=(Enum e) { m_storage = static_cast<Storage>(e); }
private:
	Storage m_storage;
};

class hkFinishLoadedObjectFlag;
class hkaChunkCache;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack
{
public:
	struct Annotation
	{
		float m_time;
		const char* m_text;
	};
	char* m_name;
	Annotation* m_annotations;
	int m_numAnnotations;
};
// Base class of Havok's animations, which differ in how the tracks are compressed.
class hkaSkeletalAnimation : public hkReferencedObject
{
public:
	enum AnimationType
	{
		HK_UNKNOWN_ANIMATION = 0,
		HK_INTERLEAVED_ANIMATION = 1,
		HK_DELTA_COMPRESSED_ANIMATION = 2,
		HK_WAVELET_COMPRESSED_ANIMATION = 3,
		HK_MIRRORED_ANIMATION = 4
	};

	struct DataChunk
	{
		const void* m_data;
		unsigned int m_size;
		unsigned char m_offset;

		DataChunk();
		void setDataChunkWith16ByteAlignmentCorrection(void* data, int size);
	};

	hkaSkeletalAnimation();
	hkaSkeletalAnimation(hkFinishLoadedObjectFlag flag);
	static const hkInternalClassMember Members[];
	AnimationType getType() const;
	virtual void sampleTracks(float time, hkQsTransform* tracksOut, hkaChunkCache* cache) const = 0;
	virtual void samplePartialTracks(float time, unsigned int maxNumTracks, hkQsTransform* tracksOut, hkaChunkCache* cache) const;
	virtual int getNumOriginalFrames() const = 0;
	virtual int getNumDataChunks(float time) const;
	virtual void getDataChunks(float time, DataChunk* dataChunks, int numDataChunks) const;
	virtual int getMaxSizeOfCombinedDataChunks() const;
	virtual void getExtractedMotionReferenceFrame(float time, hkQsTransform& motionOut) const;
	virtual void getExtractedMotionDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransform& deltaMotionOut) const;
	hkBool hasExtractedMotion() const { return m_extractedMotion != 0; }
	void setExtractedMotion(const hkaAnimatedReferenceFrame* motion);
	void getFrameAndDelta(float time, unsigned int& frameOut, float& deltaOut) const;

protected:
	hkEnum<AnimationType, int> m_type;

public:
	float m_duration;
	int m_numberOfTracks;

protected:
	const hkaAnimatedReferenceFrame* m_extractedMotion;

public:
	hkaAnnotationTrack** m_annotationTracks;
	int m_numAnnotationTracks;
};

#include "../../Tools/HavokTools/HavokSystemApi.h"

struct hkaChunkPoolCinfo
{
	unsigned int m_buckets;
	unsigned int m_slots;
	unsigned int m_chunkSize;
};

struct hkaDefaultChunkCacheCinfo
{
	unsigned int m_numberOfCachePools;
	hkArray<hkaChunkPoolCinfo> m_cachePools;
};
// Base class of the caches that keep unpacked pieces of animation data for reuse.
class hkaChunkCache : public hkReferencedObject
{
public:
	static void* operator new(unsigned int nbytes) { hkThreadMemory& mem = hkThreadMemory::getInstance(); hkReferencedObject* b = static_cast<hkReferencedObject*>(mem.allocateChunk(static_cast<int>(nbytes), static_cast<HK_MEMORY_CLASS>(0x3d))); b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes); return b; }
	static void operator delete(void* p) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunk(p, b->m_memSizeAndFlags, static_cast<HK_MEMORY_CLASS>(0x3d)); }
};

class hkaDefaultChunkCache : public hkaChunkCache
{
public:
	struct slotUnit;
	hkaDefaultChunkCache(hkaDefaultChunkCacheCinfo& cinfo);
	virtual ~hkaDefaultChunkCache();
	unsigned int m_numberOfCachePools;
	hkArray<unsigned char*> m_cacheData;
	hkArray<slotUnit*> m_cachePoolTables;
	hkArray<hkaChunkPoolCinfo> m_cachePools;
};
// Links the tracks of an animation to the bones of a skeleton.
class hkaAnimationBinding
{
public:
	static void* operator new(unsigned int nbytes) { hkThreadMemory& mem = hkThreadMemory::getInstance(); return mem.allocateChunkConstSize(static_cast<int>(nbytes), HK_MEMORY_CLASS_ANIM_RUNTIME); }
	static void operator delete(void* p) { if (p) { hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunkConstSize(p, sizeof(hkaAnimationBinding), HK_MEMORY_CLASS_ANIM_RUNTIME); } }
	hkaAnimationBinding() : m_animation(0), m_animationTrackToBoneIndices(0), m_numAnimationTrackToBoneIndices(0), m_blendHint(0) {}
	hkaSkeletalAnimation* m_animation;
	short* m_animationTrackToBoneIndices;
	int m_numAnimationTrackToBoneIndices;
	hkEnum<int, signed char> m_blendHint;
};
// One playing animation: its time, its weight and a weight for each track.
class hkaAnimationControl : public hkReferencedObject
{
public:
	static void* operator new(unsigned int nbytes) { hkThreadMemory& mem = hkThreadMemory::getInstance(); hkReferencedObject* b = static_cast<hkReferencedObject*>(mem.allocateChunk(static_cast<int>(nbytes), static_cast<HK_MEMORY_CLASS>(0x3b))); b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes); return b; }
	static void operator delete(void* p) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunk(p, b->m_memSizeAndFlags, static_cast<HK_MEMORY_CLASS>(0x3b)); }
	const hkaAnimationBinding* getAnimationBinding() const { return m_binding; }
	void setLocalTime(float t) { m_localTime = t; }
	float getLocalTime() const { return m_localTime; }
	float getWeight() const { return m_weight; }
	unsigned char getTrackWeight(int track) const { return m_trackWeights[track]; }
	void setTrackWeight(int track, unsigned char weight) { m_trackWeights[track] = weight; }
	float m_localTime;
	float m_weight;
	hkArray<unsigned char> m_trackWeights;
	const hkaAnimationBinding* m_binding;
	hkArray<void*> m_listeners;
	float m_motionTrackWeight;
};
// The usual animation control, with a playback speed and a gradual start and end.
class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
	hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEaseIn = true, int maxCycles = -1);
	void setMasterWeight(float weight) { m_masterWeight = weight; }
	void setPlaybackSpeed(float speed) { m_playbackSpeed = speed; }
protected:
	float m_masterWeight;
	float m_playbackSpeed;
	unsigned int m_overflowCount;
	unsigned int m_underflowCount;
	int m_maxCycles;
	int m_pad44[3];
	hkVector4 m_easeInCurve;
	hkVector4 m_easeOutCurve;
	float m_easeInvDuration;
	float m_easeT;
	int m_easeStatus;
	float m_cropStartAmountLocalTime;
	float m_cropEndAmountLocalTime;
	hkArray<void*> m_defaultListeners;
};
// A Havok skeleton together with the animations that are playing on it.
class hkaAnimatedSkeleton : public hkReferencedObject
{
public:
	static void* operator new(unsigned int nbytes) { hkThreadMemory& mem = hkThreadMemory::getInstance(); hkReferencedObject* b = static_cast<hkReferencedObject*>(mem.allocateChunk(static_cast<int>(nbytes), HK_MEMORY_CLASS_ANIM_RIG)); b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes); return b; }
	static void operator delete(void* p) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkThreadMemory& mem = hkThreadMemory::getInstance(); mem.deallocateChunk(p, b->m_memSizeAndFlags, HK_MEMORY_CLASS_ANIM_RIG); }
	hkaAnimatedSkeleton(const hkaSkeleton* skeleton);
	virtual void stepDeltaTime(float deltaTime);
	void addAnimationControl(hkaAnimationControl* control);
	void removeAnimationControl(hkaAnimationControl* control);
	int getNumAnimationControls() const { return m_animationControls.getSize(); }
	hkaAnimationControl* getAnimationControl(int i) const { return m_animationControls[i]; }
	const hkaSkeleton* getSkeleton() const { return m_skeleton; }
	void setReferencePoseWeightThreshold(float val) { m_referencePoseWeightThreshold = val; }
	float getReferencePoseWeightThreshold() const { return m_referencePoseWeightThreshold; }
	void getDeltaReferenceFrame(float deltaTime, hkQsTransform& deltaMotionOut) const;
protected:
	void* m_listenerVptr;
	int m_listenerPad;
	hkArray<hkaAnimationControl*> m_animationControls;
	const hkaSkeleton* m_skeleton;
	float m_referencePoseWeightThreshold;
	int m_pad24[3];
};
// Adds the engine's own blending of the playing animations to Havok's class. It has no data of its own.
class CustomAnimatedSkeleton : public hkaAnimatedSkeleton
{
public:
	void customSampleAndCombineAnimations(hkQsTransform* poseLocalOut, hkaChunkCache* cache) const;
};





class hkPackfileReader : public hkReferencedObject
{
public:
	virtual void* getContents(const char* className);
};
// Reads Havok's binary file format.
class hkBinaryPackfileReader : public hkPackfileReader
{
public:
	hkBinaryPackfileReader();
	virtual ~hkBinaryPackfileReader();
	virtual hkResult loadEntireFileInplace(void* buf, int bufSize);
	virtual hkPackfileData* getPackfileData();
	unsigned char m_pad[0x80];
};

namespace hkVersionUtil
{
	hkResult updateToCurrentVersion(hkPackfileReader& reader, const hkVersionRegistry& versionReg);
}

struct hkVariant
{
	void* m_object;
	const hkClass* m_class;
};
// The top object of a Havok file: a list of named objects that can be found by type or by name.
class hkRootLevelContainer
{
public:
	class NamedVariant
	{
	public:
		NamedVariant();
		const char* getName() const { return m_name; }
		const hkVariant& getVariant() const { return m_variant; }
		void set(const char* name, void* object, const hkClass& klass)
		{
			m_name = name;
			m_variant.m_object = object;
			m_variant.m_class = &klass;
			m_className = m_variant.m_class ? m_variant.m_class->getName() : 0;
		}
		const char* m_name;
		const char* m_className;
		hkVariant m_variant;
	};
	void* findObjectByType(const char* typeName, const void* prevObject = 0) const;
	void* findObjectByName(const char* objectName, const void* prevObject = 0) const;
	NamedVariant* m_namedVariants;
	int m_numNamedVariants;
};


namespace HavokAnimationAPI { bool PostProcessHKRootLevelContainer(const char* filename, unsigned char bVerbose); }

#endif
