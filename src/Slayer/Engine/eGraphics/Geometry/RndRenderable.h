#ifndef RNDRENDERABLE_H
#define RNDRENDERABLE_H

#include "Scene/RndScene.h"
#include "System/RndDisplayManager.h"
#include "VisualHints/RndVisualHint.h"
#include "../Scene/RndCamera.h"
#include "scene/RndConvexHull.h"
#include "../../../Standard/StdMathBound.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdIDString.hpp"
#include "../system/rndDeviceManager.h"
#include "Material/RndTextureProcedureManager.h"

template <class T> struct TResource;
struct TRndDynamicRenderable;
struct TRndAgent;
struct TRndStaticRenderable;
struct TRndReflectionPlane;
struct TRndMaterial;
struct TRndBlendShapeMapper;
struct TRndLight;
struct TRndProjectorLightShaderConstants;
struct TRndTexture;
struct TRndVisualHintP_AddLight;
struct TVector;
struct TVector2;
struct TRGB;
struct TRGBA;
struct TMatrix3;
// The passes a renderable can be drawn in, in order. Each one is a single bit in the sort flags.
enum ERndRenderPass
{
	RND_RENDERPASS_DEFAULT = 0,
	RND_RENDERPASS_PARTICLES = 1,
	RND_RENDERPASS_POSTPARTICLES = 2,
	RND_RENDERPASS_POSTBACKBUFFERBLUR = 3,
	RND_NUM_RENDERPASSES = 4,
};
struct TRndRenderable
{
RND_PROTECTED:
	TRndRenderableType m_type;
	unsigned char m_conditionalRenderID;
	unsigned char m_synchronizeListState;
	TRndThreadSafeMergeableFlags<unsigned short> m_sortFlags;
	TRndVisualHintManager m_visualHints[1];
	TRndThreadSafeMergeableFlags<unsigned int> m_stateFlags;
	const TRndDynamicRenderable* m_pTransformParent;
	const TRndStaticRenderable* m_pParent;
	unsigned int* m_pCommandBuffer;
	TRndThreadSafeFlags32 m_renderListFlags;
	TRndThreadSafeFlags32 m_persistentListFlags;
	unsigned int m_boneGroupID;
	TRndReflectionPlane* m_pReflectionPlane;
	TIDString m_replacementReflectionPlaneName;
	virtual void Render();
	TRndRenderable();
	void VisualHintSanityCheck();
	virtual ~TRndRenderable();
	virtual void MapUnloadCleanup();
	void SetRenderableType(TRndRenderableType type);
	void SetTransformParent(const TRndDynamicRenderable* pParent) { m_pTransformParent = pParent; }
	const TRndDynamicRenderable* GetTransformParent() const { return m_pTransformParent; }
	void SetParent(const TRndStaticRenderable* pParent);
	virtual void PrepareRender();
	virtual void AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint);
	virtual void RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType);
	unsigned int GetBoneGroupID() const;
	virtual const TRndBlendShapeMapper* GetBlendShapeMapper() const;
	virtual void SynchronizeForMultiThreading();
	void PatchReflectionPlanePointer();
	virtual void SetReflectionPlane(TRndReflectionPlane* plane);
	void MergeFlags();
	void CopyFlags(const TRndRenderable* pTemplate);
	void CopyAndMergeFlags(const TRndRenderable* pTemplate);
	void SetLightmappedSortFlag() { m_sortFlags += 2; }
	unsigned char GetLightmappedSortFlag() const { return static_cast<unsigned char>(m_sortFlags & 2); }
	void ClearLightmappedSortFlag();
	void SetStaticlyLitSortFlag();
	unsigned char GetStaticlyLitSortFlag() const;
	void ClearStaticlyLitSortFlag();
	virtual void AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex);
	virtual void AddStateFlag(unsigned int flag, const unsigned int threadIndex);
	virtual void RemoveStateFlag(unsigned int flag, const unsigned int threadIndex);
	void SetOpacityStateFlag(const float opacity, const unsigned int threadIndex);
	bool IsInvisible() const;
	void SetCalcRadianceAndLightingFlag();
	void ClearCalcRadianceAndLightingFlag();
	bool IsRequiringRadianceAndLightingCalc() const;
	void SetMovingFlag();
	void ClearMovingFlag();
	bool IsMoving() const;
	void SetDisableRadianceGridFlag();
	void ClearDisableRadianceGridFlag();
	bool IsDisabledRadianceGrid() const;
	void SetDisableBlendShapeFade();
	void ClearDisableBlendShapeFade();
	bool IsDisabledBlendShapeFade() const { return (m_stateFlags & 0x40) != 0; }
	bool IsCullable() const { return (m_stateFlags & 0x80) != 0; }
	void SetGroupedRenderFlag();
	void DisableZPrePass();
	void ClearGroupedRenderFlag();
	bool IsGroupedRender() const;
	void SetAsProp() { AddAndRemoveStateFlag(0x8000, 0x14000, 0); }
	bool IsProp() const;
	void SetAsStatic();
	bool IsStatic() const;
	void ClearStaticPropFlag();
	void SetAsStaticProp() { AddAndRemoveStateFlag(0x10000, 0xc000, 0); }
	bool IsStaticProp() const;
	void SetIsAWeatherBlocker();
	bool IsAWeatherBlocker() const;
	bool IsSectorable() const { return (m_stateFlags & 0x1000000) != 0; }
	void SetAsParticle();
	bool IsParticle() const;
	bool IsProceduralGeometry() const;
	bool IsRequiringShadowMapUpdate() const;
	void ClearSkinningFlags(); bool IsGeometryInWorldSpace() const { return (m_stateFlags & 0x4000000) != 0; } // name from the X360 local bGeometryInWorldSpace in PrepareRender
	virtual void SetVisibilityForNormalCameras(bool bIsVisible);
	virtual void SetVisibilityForReflectionCameras(bool bIsVisible);
	virtual void Record();
	void ClearFlags(const unsigned int sortFlags, const unsigned int stateFlags);
	virtual void ClearTemporaryFlags();
	virtual void VisualHint_Light(const TRndLight* pLight, TRndProjectorLightShaderConstants* pProjectorConstants);
	TRndVisualHintP_AddLight* VisualHintPersist_Light(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, const unsigned int numRadianceLights);
	void VisualHintPersist_WeatherData(const TVector& gridCenter, const TVector2& offset);
	void SetRenderPassHint_Default();
	void SetRenderPassHint_Particles();
	void SetRenderPassHint_PostParticles();
	void SetRenderPassHint_PostBackBufferBlur();
	ERndRenderPass GetRenderPassIndex();
public: TRndRenderableType GetRenderableType() const { return m_type; }
	void SetGhostingStateFlag();
	void ClearGhostingStateFlag();
	bool IsGhosted() const { return (m_stateFlags & 0x4) != 0; }
	void DisableFrustumCulling();
	void EnableFrustumCulling();
	bool IsCharacter() const;
	void DisablePixelLightReceiving();
	void DisableProjectorLightReceiving();
	void EnableMotionBlur() { AddStateFlag(0x2000000, 0); }
	void DisableMotionBlur() { RemoveStateFlag(0x2000000, 0); }
	bool IsMotionBlurred() const;
	virtual void SetAsCharacter();
	void DisableSectorable();
	void MakeSectorable();
	bool IsOpaque();
	bool IsZPrePassable();
	void VisualHint_Tint(const float opacity, const TRGB& tintCol, const TRGB& addCol, const bool bApplyAsAmbient);
	void VisualHint_Tint(const float opacity, const TRGBA& tintCol, const TRGBA& addCol, const bool bApplyAsAmbient);
	void VisualHint_UVMod(const TMatrix3& mtx, unsigned int channel, const TResource<TRndMaterial>& pMaterial);
	void VisualHint_UVMod(const TVector2& bias, unsigned int channel, const TResource<TRndMaterial>& pMaterial);
	void VisualHint_UVMod(const TMatrix3*, const TResource<TRndMaterial>&);
	void VisualHint_UVMod(const TVector2*, const TResource<TRndMaterial>&);
	void VisualHint_Texture(TResource<TRndTexture>& pTexture, const TResource<TRndMaterial>& pMaterial, unsigned int samplerIndex, bool bSetVertexSampler);
	void VisualHint_Lerp(const float percentile, const TResource<TRndMaterial>& pMaterial);
	void VisualHint_GroundFogHole(float x, float y, float size, float rotation, float heightFieldDepthScale, const TResource<TRndMaterial>& pMaterial);
	void VisualHint_MotionBlurNudge(const TVector& nudge, const TResource<TRndMaterial>& pMaterial);
	void VisualHintPersist_Texture(TResource<TRndTexture>&, const TResource<TRndMaterial>&, unsigned int, bool);
	virtual void VisualHint_SetDebugWireFrame(bool w);
	virtual void VisualHint_SetDebugNoTexture(bool t);
	virtual void VisualHint_SetDebugNoLight(bool l);
	void VisualHint_SetDisableRadianceGrid(bool);
	void VisualHint_SetDisableBlendShapeFade(bool disable);
	void VisualHint_RemoveAll() { RemoveVisualHintFromMaterial(TResource<TRndMaterial>::Null, RND_VISUALHINT_NUMTYPES); } // rndrenderable.h:516
	void VisualHint_RemoveLights() { RemoveVisualHintFromMaterial(TResource<TRndMaterial>::Null, (eRndVisualHintType)1); RemoveVisualHintFromMaterial(TResource<TRndMaterial>::Null, (eRndVisualHintType)13); }
	void VisualHint_RemoveTexture(const TResource<TRndMaterial>&);
	virtual bool IsCurrentlyVisibleToCamera() const;
	void SetReplacementReflectionPlaneName(const TIDString& replacementPlaneName) { m_replacementReflectionPlaneName = replacementPlaneName; if (m_replacementReflectionPlaneName.IsEmpty()) m_pReflectionPlane = 0; } // FUNCTION: SHH 0x10e40c60
	virtual bool RemoveFromAllRenderLists();
	virtual void MarkForDeletion();
};

// Helper name inferred from the flag tested by IsZPrePassable.
inline void TRndRenderable::ClearFlags(const unsigned int sortFlags, const unsigned int stateFlags)
{
	m_sortFlags -= static_cast<unsigned short>(sortFlags);
	m_stateFlags -= stateFlags;
}
// Keeps the renderable out of the depth pre-pass, for materials whose depth can't be laid down in advance.
inline void TRndRenderable::DisableZPrePass()
{
	enum { NO_Z_PREPASS = 0x20000000 };
	m_stateFlags += NO_Z_PREPASS;
}
// Returns true if the renderable is faded out below 1% opacity or is ghosted.
inline bool TRndRenderable::IsInvisible() const
{
	enum { INVISIBLE_FLAGS = 0x6 };
	return (m_stateFlags & INVISIBLE_FLAGS) != 0;
}
// Hides the renderable: ghosted ones count as invisible.
inline void TRndRenderable::SetGhostingStateFlag()
{
	enum { GHOSTING = 0x4 };
	m_stateFlags += GHOSTING;
}
// Lets a ghosted renderable be drawn again.
inline void TRndRenderable::ClearGhostingStateFlag()
{
	enum { GHOSTING = 0x4 };
	m_stateFlags -= GHOSTING;
}
// Returns which bone group of the skinned model this belongs to, or 0xffffffff when it has none.
inline unsigned int TRndRenderable::GetBoneGroupID() const { return m_boneGroupID; }
// Returns true if the static flag is set. SetAsStaticProp sets that flag; SetAsStatic clears it.
inline bool TRndRenderable::IsStatic() const
{
	enum { STATIC_RENDERABLE = 0x10000 };
	return (m_stateFlags & STATIC_RENDERABLE) != 0;
}
// One-line flag helpers; X360 rndrenderable.h keeps them at lines 374, 461 and 473. The flag names are not recorded.
inline void TRndRenderable::SetAsStatic() { AddAndRemoveStateFlag(0x8000, 0x14000, 0); }
inline void TRndRenderable::DisableFrustumCulling() { RemoveStateFlag(0x80, 0); }
inline void TRndRenderable::DisableSectorable() { RemoveStateFlag(0x1000000, 0); }
// The bodies below sit on their rndrenderable.h lines from the X360 PDB: the destructor's assert records line 258.
// The constructor's sort flag 0x40 selects RND_RENDERPASS_DEFAULT (see GetRenderPassIndex).
inline TRndRenderable::TRndRenderable() // FUNCTION: SHH 0x10fe9610
{

	m_pTransformParent = 0;
	m_pParent = 0;
	m_pCommandBuffer = 0;
	m_conditionalRenderID = 0xff;
	m_renderListFlags = 0;
	m_persistentListFlags = 0;
	m_boneGroupID = 0xffffffff;
	m_pReflectionPlane = 0;

	m_synchronizeListState = 0;




	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
	{
		m_stateFlags[iThread] = 0x2000;
		m_sortFlags.m_flags[iThread] = 0x40;


		m_visualHints[iThread].m_threadIndex = iThread;
	}
}
// Asserts that no temporary visual hints are left over from the last frame.
inline void TRndRenderable::VisualHintSanityCheck() // FUNCTION: SHH 0x10fe9c50
{
	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
	{
		TRndVisualHintQueue& tmpDestQueue = m_visualHints[iThread].m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY];

		ASSERTMSG(tmpDestQueue.m_pNext == tmpDestQueue.m_pParent, TErrorString("Why were there temporary visual hints left (thread %d)???", iThread));
	}
}
// Drops the texture procedures attached to this renderable. Asserts that deleting is safe at this point.
inline TRndRenderable::~TRndRenderable() // FUNCTION: SHH 0x10fe9b20
{
	ASSERTMSG(TRndDeviceManager::CanSafelyDeleteRenderable()||!TRndDisplayManager::IsRendering(), "Cannot delete during rendering!");

	VisualHintSanityCheck();


	TRndTextureProcedureManager::RemoveTextureProcedureList(this, 0);
}


// Overrides the renderable's type tag, which tells its kinds (such as particle groups) apart.
inline void TRndRenderable::SetRenderableType(TRndRenderableType type) { m_type = type; }
inline bool TRndRenderable::IsGroupedRender() const { return (m_stateFlags & 0x100) != 0; }
// A renderable with bounds, level-of-detail state and scene management flags, so that it can be culled.
struct TRndStaticRenderable : public TRndRenderable
{
	friend struct TRndModel; friend struct TRndSortingAgent;
	friend float CalcLODScale(TRndStaticRenderable* pRenderable, const TMatrix4& camMtx, float yProj);
protected:
	TRndSMData m_smFlags;
	TRndPlaneCache m_clipCache;
	TBoundSphere m_boundSphere[1];
	TBoundBox m_boundBox[1];
	unsigned int m_lodBitField;
	float m_lodScale;
	float m_lodBlendAmount; friend struct TRndGeometry; friend struct TRndMeshDynamic; friend struct TRndRadianceAgent;
	friend struct TRndPortalHull; friend struct TRndPortalAgent; friend struct TRndKDTreeAgent; friend struct TRndSector; friend struct TRndWorld; friend struct TParticleSynthSlayerInterface;
public:
	TRndStaticRenderable();
	virtual void CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale);
	virtual void ClearSceneManagementFlags();
	virtual const TRndSMData* GetLightReceiverExclusionFlags();
	virtual const TRndSMData* GetShadowCasterExclusionFlags();
protected:
	void InitBoundSphereAndBoundBox(const TBoundSphere& sphere, const TBoundBox& box);

public:
	// Name inferred from ClearSceneManagementFlags.
	const TRndSMData& GetSceneManagementFlags() const { return m_smFlags; }
	void GetBoundSphere(TBoundSphere& bound) const { bound = m_boundSphere[0]; }
	const TBoundSphere* GetBoundSphere() const { return &m_boundSphere[0]; }
	void GetBoundBox(TBoundBox& bound) const { bound = m_boundBox[0]; }
	void SetBoundSphere(const TBoundSphere& bound) { const unsigned int threadIdx = 0; m_boundSphere[threadIdx] = bound; m_stateFlags[threadIdx] += 0x400000; AddStateFlag(0x80, threadIdx); } // FUNCTION: SHH 0x10bf9780
	void SetBoundBox(const TBoundBox& bound) { const unsigned int threadIdx = 0; m_boundBox[threadIdx] = bound; m_stateFlags[threadIdx] += 0x400000; AddStateFlag(0x80, threadIdx); }
};
// Forgets which cameras and agents have accepted this renderable, ready for the next visibility pass.
inline void TRndStaticRenderable::ClearSceneManagementFlags() // FUNCTION: SHH 0x10fe9110
{
	m_smFlags.SetBits(0);
}

// State flag 0x80 is set for every static renderable; its name is not recorded.
inline TRndStaticRenderable::TRndStaticRenderable() // FUNCTION: SHH 0x10fe93b0
{
	m_smFlags = 0;
	m_lodBitField = 0xffffffff;
	m_lodScale = 1.0f;
	m_lodBlendAmount = 0.0f;

	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
		m_stateFlags[iThread] += 0x80;
}
// A packed list of up to eight sector indices, one byte each; 0xff marks an empty slot.
struct TRndSectorList
{
	unsigned int m_mask[2];
	TRndSectorList() { m_mask[0] = 0xffffffff; m_mask[1] = 0xffffffff; }
	void operator+=(unsigned int secId);
	void Clear() { m_mask[0] = 0xffffffff; m_mask[1] = 0xffffffff; }
	unsigned int GetIndex(const unsigned int secIdx);
	bool IsValid() { return m_mask[0] != 0xffffffff; }
};
// Returns the sector index stored in slot secIdx (0 to 7), or 0xff if the slot is empty.
inline unsigned int TRndSectorList::GetIndex(const unsigned int secIdx)
{
	unsigned int dwordIdx = secIdx >> 2;
	unsigned int byteIdx = secIdx % 4;
	return (m_mask[dwordIdx] >> (byteIdx << 3)) & 0xFF;
}

struct TRndBoneData;
struct TRndBlendShapeData;
struct TRndBlendShapeData
{
	unsigned int m_numBlendShapes;
	char** m_pBlendShapeNames;
private: friend struct TRndModel; friend struct TRndDynamicRenderable;
	float* m_pBlendShapeWeights[1]; // The PC renderer has one render thread.
public: float* GetBlendShapeWeights() const { return m_pBlendShapeWeights[0]; } };
struct TRndPSDData;
// A renderable that can move: it adds a world transform, bones, blend shapes and the sectors it is in.
struct TRndDynamicRenderable : public TRndStaticRenderable
{
protected:
	TBoundSphere m_templateBoundSphere;
	void SetTemplateBoundSphere(const TBoundSphere& bound) { m_templateBoundSphere = bound; }

public:
	TRndBoneData* m_pBoneData;
	TRndBlendShapeData* m_pBlendShapeData;
	TRndPSDData* m_pPSDData;
	TRndSectorList m_currentSectors;
	TMatrix4 m_worldTransform[1];
	TRndBoneData* GetBoneData() const { return m_pBoneData; }
	TRndDynamicRenderable();
	void SetWorldTransform(const TMatrix4& matrix, const TVector& scale);
	void SetUpMatrix() const;
	TMatrix4& GetWorldTransform() { return m_worldTransform[0]; }
	const TMatrix4& GetWorldTransform() const { return m_worldTransform[0]; } TRndVisualHintP_AddLight* GetRadianceHint(); const TBoundSphere& GetTemplateBoundSphere() const { return m_templateBoundSphere; } TMatrix4* GetBoneMatrices() const; float* GetBlendShapeWeights();
};

// State flags 0x8, 0x10 and 0x1000000 are set for every dynamic renderable; their names are not recorded.
// Starts at the identity transform as its own transform parent, sectorable and flagged for lighting.
inline TRndDynamicRenderable::TRndDynamicRenderable() // FUNCTION: SHH 0x10fe9180
{
	m_pBoneData = 0;
	m_pBlendShapeData = 0;
	m_pPSDData = 0;

	m_pTransformParent = this;

	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
	{
		m_worldTransform[iThread].Identity();
		m_stateFlags.m_flags[iThread] += 0x8;
		m_stateFlags.m_flags[iThread] += 0x10;
		m_stateFlags.m_flags[iThread] += 0x1000000;
	}
}

// The pass is stored as one bit in the renderable's sort flags.
inline ERndRenderPass TRndRenderable::GetRenderPassIndex() // FUNCTION: SHH 0x1113f450
{
	enum { RENDER_PASS_MASK = 0x3c0, RENDER_PASS_SHIFT = 6 };
	unsigned int passFlags = m_sortFlags[0] & RENDER_PASS_MASK;
	passFlags >>= RENDER_PASS_SHIFT;

	unsigned int renderPass = 0;
	if (!(passFlags & 0xf))
	{
		renderPass = 4;
		passFlags >>= 4;
	}
	if (!(passFlags & 3))
	{
		renderPass += 2;
		passFlags >>= 2;
	}
	if (!(passFlags & 1))
	{
		++renderPass;
	}

	return static_cast<ERndRenderPass>(renderPass);
}

// The opaque flag's value is inferred from the overdraw tint, which shows opaque and blended renderables apart.
inline bool TRndRenderable::IsOpaque()
{
	enum { OPAQUE_RENDERABLE = 0x10000000 };
	return (m_stateFlags & OPAQUE_RENDERABLE) != 0;
}
// Returns true unless the renderable has been excluded from the depth pre-pass.
inline bool TRndRenderable::IsZPrePassable()
{
	enum { NO_Z_PREPASS = 0x20000000 };
	return (m_stateFlags & NO_Z_PREPASS) == 0;
}

// The base implementations of the renderable virtuals; X360 rndrenderable.h defines them in the class
// (lines 218-586). Retail emits them with the vtables in rndParticleSynthImplement.obj.
inline void TRndRenderable::Render() {} // FUNCTION: SHH 0x10fe9380
// Deletes the persistent visual hints when the map unloads, except those in the global heap.
inline void TRndRenderable::MapUnloadCleanup() // FUNCTION: SHH 0x10fe8d50
{
	for (int iThread = 0; iThread < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; iThread++)
		m_visualHints[iThread].OnMapUnload();
}
// Does nothing here; renderables that need work before drawing override it.
inline void TRndRenderable::PrepareRender() {} // FUNCTION: SHH 0x10fe9390
// Adds a visual hint to the whole renderable. The base class ignores pMaterial.
inline void TRndRenderable::AddVisualHintToMaterial(const TResource<TRndMaterial>& pMaterial, TRndVisualHint* pHint) // FUNCTION: SHH 0x10fe8da0
{
	enum { HAS_VISUAL_HINTS = 0x200000 };
	m_visualHints[0].Add(pHint);
	m_stateFlags += HAS_VISUAL_HINTS;
}
// Drops all hints of the renderable, not only those of hintType. The base class ignores pMaterial.
inline void TRndRenderable::RemoveVisualHintFromMaterial(const TResource<TRndMaterial>& pMaterial, eRndVisualHintType hintType) // FUNCTION: SHH 0x10fe8df0
{
	m_visualHints[0].Remove(hintType);
}
// Returns null: a plain renderable has no blend shapes.
inline const TRndBlendShapeMapper* TRndRenderable::GetBlendShapeMapper() const { return 0; } // FUNCTION: SHH 0x10fe8f10
// Does nothing here, and the overrides of the derived classes are empty too.
inline void TRndRenderable::SynchronizeForMultiThreading() {} // FUNCTION: SHH 0x10fe93a0
// Sets the reflection plane whose reflection this renderable shows.
inline void TRndRenderable::SetReflectionPlane(TRndReflectionPlane* plane) { m_pReflectionPlane = plane; } // FUNCTION: SHH 0x10fe8f20
// Clears removeFlag first and then sets addFlag, so a bit named in both ends up set.
inline void TRndRenderable::AddAndRemoveStateFlag(unsigned int addFlag, unsigned int removeFlag, const unsigned int threadIndex) // FUNCTION: SHH 0x10fe8f40
{
	m_stateFlags[threadIndex] -= removeFlag;
	m_stateFlags[threadIndex] += addFlag;
}
// Sets the given state bits for one render thread.
inline void TRndRenderable::AddStateFlag(unsigned int flag, const unsigned int threadIndex) { m_stateFlags[threadIndex] += flag; } // FUNCTION: SHH 0x10fe8fa0
inline void TRndRenderable::RemoveStateFlag(unsigned int flag, const unsigned int threadIndex) { m_stateFlags[threadIndex] -= flag; } // FUNCTION: SHH 0x10fe8fe0

// Flag names come from the X360 helper names; the flag values from the PC constructors that call them.
inline void TRndRenderable::ClearCalcRadianceAndLightingFlag() { RemoveStateFlag(0x10, 0); }
inline void TRndRenderable::SetDisableRadianceGridFlag() { AddStateFlag(0x20, 0); }
inline void TRndRenderable::SetAsParticle() { AddAndRemoveStateFlag(0x40000000, 0x83c000, 0); }
inline void TRndRenderable::MakeSectorable() { AddStateFlag(0x1000000, 0); }

// The render pass is one bit of RENDER_PASS_MASK in the sort flags (see GetRenderPassIndex).
inline void TRndRenderable::SetRenderPassHint_Particles()
{
	m_sortFlags -= 0x3c0;
	m_sortFlags += 0x80;
}
// Draws the renderable after the back buffer has been blurred, as refraction effects and raindrops need.
inline void TRndRenderable::SetRenderPassHint_PostBackBufferBlur()
{
	m_sortFlags -= 0x3c0;
	m_sortFlags += 0x200;
}
// Does nothing here; models and meshes override it to hide themselves from the normal cameras.
inline void TRndRenderable::SetVisibilityForNormalCameras(bool bIsVisible) {} // FUNCTION: SHH 0x10fe9020
inline void TRndRenderable::SetVisibilityForReflectionCameras(bool bIsVisible) {} // FUNCTION: SHH 0x10fe9030
inline void TRndRenderable::Record() {} // FUNCTION: SHH 0x10fe9040

// Visibility (0x1) and reflection visibility (0x2) are set again every frame.
inline void TRndRenderable::ClearTemporaryFlags() { ClearFlags(0, 0x3); } // FUNCTION: SHH 0x10fe9050
// Marks the renderable as a character, which clears its prop and static prop marks.
inline void TRndRenderable::SetAsCharacter() { AddAndRemoveStateFlag(0x4000, 0x18000, 0); } // FUNCTION: SHH 0x10fe90b0
inline bool TRndRenderable::IsCurrentlyVisibleToCamera() const { return true; } // FUNCTION: SHH 0x10fe90e0
inline void TRndRenderable::MarkForDeletion() {} // FUNCTION: SHH 0x10fe90f0
// Does nothing here; models override it to choose their level of detail for the camera.
inline void TRndStaticRenderable::CalculateLODAndBlendScale(const TMatrix4& camMtx, float verticalScale) {} // FUNCTION: SHH 0x10fe9100
inline const TRndSMData* TRndStaticRenderable::GetLightReceiverExclusionFlags() { return 0; } // FUNCTION: SHH 0x10fe9160
inline const TRndSMData* TRndStaticRenderable::GetShadowCasterExclusionFlags() { return 0; } // FUNCTION: SHH 0x10fe9170
// Switches the fading of blend shapes off (true) or back on (false) for this renderable.
inline void TRndRenderable::VisualHint_SetDisableBlendShapeFade(bool disable) { if (disable) AddStateFlag(0x40, 0); else RemoveStateFlag(0x40, 0); } // X360 rndrenderable.h:514
// Marks the renderable transparent below full opacity, and invisible as well below 0.01.
inline void TRndRenderable::SetOpacityStateFlag(const float opacity, const unsigned int threadIndex)
{
	unsigned int transparentFlag = (opacity < 1.0) ? 1 : 0;
	unsigned int invisibleFlag = (opacity < 0.01f) ? 2 : 0;
	m_stateFlags[threadIndex] -= 3;
	m_stateFlags[threadIndex] += transparentFlag | invisibleFlag | 0x200000;
}

#include "../VisualHints/RndVisualHint_Tint.h"
inline void TRndRenderable::VisualHint_Tint(const float opacity, const TRGB& tintCol, const TRGB& addCol, const bool bApplyAsAmbient)
{
	const unsigned int threadIndex = 0;
	SetOpacityStateFlag(opacity, threadIndex);
	m_visualHints[threadIndex].Add(new TRndVisualHint_Tint(opacity, tintCol, addCol, bApplyAsAmbient));
}
#include "../VisualHints/RndVisualHint_UVMod.h"
inline void TRndRenderable::VisualHint_Tint(const float opacity, const TRGBA& tintCol, const TRGBA& addCol, const bool bApplyAsAmbient)
{
	const unsigned int threadIndex = 0;
	SetOpacityStateFlag(opacity, threadIndex);
	m_visualHints[threadIndex].Add(new TRndVisualHint_Tint(opacity, tintCol, addCol, bApplyAsAmbient));
}
inline void TRndRenderable::VisualHint_UVMod(const TMatrix3& mtx, unsigned int channel, const TResource<TRndMaterial>& pMaterial)
{
	AddVisualHintToMaterial(pMaterial, new TRndVisualHint_UVMod(mtx, channel));
}
inline void TRndRenderable::VisualHint_UVMod(const TVector2& bias, unsigned int channel, const TResource<TRndMaterial>& pMaterial)
{
	AddVisualHintToMaterial(pMaterial, new TRndVisualHint_UVMod(bias, channel));
}
inline void TRndRenderable::SetParent(const TRndStaticRenderable* pParent)
{
	m_pParent = pParent;
	for (int i = 0; i < TRndVisualHintManager::RND_VISUALHINT_THREAD_BUFFER_COUNT; ++i)
		m_visualHints[i].SetParent(&pParent->m_visualHints[i]);
}
inline void TRndRenderable::ClearSkinningFlags()
{
	unsigned int flags = 0x1000;
	if (!(m_stateFlags & 0x1800))
		flags |= 0x4000000;
	if (!(m_stateFlags & 0xc00))
		flags |= 0x200;
	RemoveStateFlag(flags, 0);
}
inline void TRndRenderable::CopyFlags(const TRndRenderable* pTemplate)
{
	m_stateFlags.m_flags[0] = pTemplate->m_stateFlags & ~0x3;
	m_sortFlags.m_flags[0] = pTemplate->m_sortFlags & 0xffff;
}
inline void TRndRenderable::CopyAndMergeFlags(const TRndRenderable* pTemplate) // FUNCTION: SHH 0x11059530
{
	for (int i = 0; i < 1; ++i)
	{
		m_stateFlags.m_flags[i].m_sumFlags |= (pTemplate->m_stateFlags.m_flags[i].m_sumFlags & ~0x3);
		m_sortFlags.m_flags[i].m_sumFlags |= pTemplate->m_sortFlags.m_flags[i].m_sumFlags;
	}
}
inline void TRndRenderable::SetIsAWeatherBlocker() { AddStateFlag(0x800000, 0); }
inline void TRndRenderable::EnableFrustumCulling() { AddStateFlag(0x80, 0); }
inline void TRndStaticRenderable::InitBoundSphereAndBoundBox(const TBoundSphere& sphere, const TBoundBox& box)
{
	for (int i = 0; i < 1; ++i)
	{
		m_boundSphere[i] = sphere;
		m_boundBox[i] = box;
	}
}
inline void TRndRenderable::SetGroupedRenderFlag() { AddStateFlag(0x100, 0); }
#include "../VisualHints/RndVisualHint_AddLight.h"
inline bool TRndRenderable::IsRequiringRadianceAndLightingCalc() const { return (m_stateFlags & 0x10) != 0; }
inline bool TRndRenderable::IsDisabledRadianceGrid() const { return (m_stateFlags & 0x20) != 0; }
inline TRndVisualHintP_AddLight* TRndRenderable::VisualHintPersist_Light(const TRndLight* pLight, TRndTexture* pRadianceTexture, float beautyStrength, const unsigned int numRadianceLights)
{
	TRndVisualHintP_AddLight* pHint = new TRndVisualHintP_AddLight(pLight, pRadianceTexture, beautyStrength, numRadianceLights);
	m_visualHints[0].Add(pHint);
	return pHint;
}
inline TRndVisualHintP_AddLight* TRndDynamicRenderable::GetRadianceHint()
{
	TRndVisualHintQueue& queue = m_visualHints[0].GetQueue(RND_VISUALHINTLIFE_PERSISTENT);
	TRndVisualHint* pHint = queue.m_pNext;
	const TRndVisualHint* pParent = queue.m_pParent;
	while (pHint && pHint != pParent)
	{
		if (pHint->GetType() == RND_VISUALHINT_ADDLIGHT)
		{
			TRndVisualHintP_AddLight* pAddLight = static_cast<TRndVisualHintP_AddLight*>(pHint);
			if (!pAddLight->GetLight())
				break;
		}
		pHint = pHint->m_pNext;
	}
	return static_cast<TRndVisualHintP_AddLight*>(pHint);
}
#include "../../../Standard/StdAssert.h"
enum TRndEulerRotOrder
{
	RND_EULER_ROT_XYZ = 0,
	RND_EULER_ROT_YZX = 1,
	RND_EULER_ROT_ZXY = 2,
	RND_EULER_ROT_XZY = 3,
	RND_EULER_ROT_YXZ = 4,
	RND_EULER_ROT_ZYX = 5,
	RND_EULER_ROT_NUMCASES = 6
};
// The bones of a skinned model: names, rotation orders, matrices, and the bones each mesh group uses.
struct TRndBoneData
{
	unsigned short m_numBones;
	char** m_pBoneNames;
	TRndEulerRotOrder* m_pBoneEulerRotOrders;
	// The PC archive loader allocates a single matrix buffer.
	TMatrix4* m_pBoneMatrices[1];
	unsigned int m_numBoneGroups;
	unsigned char* m_pBoneGroupIndexCounts;
	unsigned int** m_pBoneGroupIndices;

	void SetMatrix(unsigned int, TMatrix4&);
};









































































































































































































// Moves the renderable. A move of more than about 0.03 units marks it as moved and asks for new lighting. The
// world bounding sphere is rebuilt from the template sphere, shifted by vRenderBoundOffset in model space and
// scaled by the largest axis scale.
inline void TRndDynamicRenderable::SetWorldTransform(const TMatrix4& worldTransform, const TVector& vRenderBoundOffset) // FUNCTION: SHH 0x1023bda0
{
	const unsigned int threadIndex = 0;
	TMatrix4& worldMtx = m_worldTransform[threadIndex];

	if ((worldTransform.rl - worldMtx.rl).LengthSquared() > 0.001f)
	{
		AddStateFlag(0x8, threadIndex);
		AddStateFlag(0x10, threadIndex);
	}




	TVector modelScale;
	worldTransform.Get_Matrix3()->RetrieveScale(&modelScale);
	m_boundSphere[threadIndex].m_center = worldTransform * (m_templateBoundSphere.GetCenter() + vRenderBoundOffset);
	m_boundSphere[threadIndex].m_radius = MathMax(MathMax(modelScale.x, modelScale.y), modelScale.z) * m_templateBoundSphere.GetRadius();

	AddStateFlag(0x400000, threadIndex);


	worldMtx = worldTransform;
	ASSERT(worldTransform.ValidNumbers());
}








// Returns the bone matrices that skin this renderable. It must have bone data.
inline TMatrix4* TRndDynamicRenderable::GetBoneMatrices() const { ASSERT(m_pBoneData); return m_pBoneData->m_pBoneMatrices[0]; }
#include "../VisualHints/RndVisualHint_RainSplash.h"
inline void TRndRenderable::VisualHintPersist_WeatherData(const TVector& gridCenter, const TVector2& offset) // FUNCTION: SHH 0x11184c00
{
	m_visualHints[0].Add(new TRndVisualHintP_WeatherData(gridCenter, offset));
}

// Returns the current blend shape weights, one per shape. The renderable must have blend shape data.
inline float* TRndDynamicRenderable::GetBlendShapeWeights() { ASSERT(m_pBlendShapeData); return m_pBlendShapeData->m_pBlendShapeWeights[0]; }
#endif
