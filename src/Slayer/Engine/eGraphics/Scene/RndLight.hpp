#ifndef RNDLIGHT_HPP
#define RNDLIGHT_HPP

#include "RndLight.h"
#include "../../../Standard/StdMathTrig.h"
#include "RndCamera.hpp"
#include "../system/RndShadowMapResource.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TArchive;
struct TVector;
struct TRndVertexLight : public TRndLight, public TRndCameraBase
{
protected:
	TPlane m_farPlane;
	virtual void Update();
	void Constructor(TRndLightType ltype);
public:
	float m_innerAngle;
	float m_cosInnerAngle;
	float m_cosOuterAngle;
	void LoadFromArchive(TArchive& archive);
	virtual void SyncFromRenderer() {} // FUNCTION: SHH 0x110ed270
	virtual void SyncToRenderer(TRndCameraBase*) {} // FUNCTION: SHH 0x110ed280
	virtual ~TRndVertexLight() {} // FUNCTION: SHH 0x110ed2e0
public:
	TRndVertexLight();
	TRndVertexLight(TRndLightType ltype);
	void SetLightType(TRndLightType);
	void SetPosition(const TVector& p);
	void SetDirection(const TVector& p);
	void SetRange(float r);
	void SetOuter(float r);
	void SetInner(float r);
	const TVector& GetPosition() { return m_matrix.rl; }
	const TVector& GetDirection() { return m_matrix.rz; }
	float GetRange() { return GetFarClip(); }
	float GetOuter() { return GetFOV(); }
	float GetInner() { return m_innerAngle; }
	virtual TRndLightTechnique GetTechnique() { return RND_LIGHT_TECHNIQUE_PERVERTEX; } // FUNCTION: SHH 0x110ed290
};







































inline bool TRndLight::AddToRenderList(unsigned int groupBitVector) // FUNCTION: SHH 0x102977c0
{
	ASSERTMSG((m_flags & RND_LIGHT_FLAG_LIMITED_ACCESS)==0, "Can not add a static sector light to the render list!");
	return _AddToRenderList(groupBitVector, false);
}

struct TRndTexture;
struct TRndProjectorLightShaderConstants;
struct TRndImmGeometry;
struct TRndMaterial;
struct TArchive;
struct TRectangle;
struct TColor;
struct TRndVFX;
struct TVector;
struct TRndConvexHull;
struct TRndImmStreamAPI;
struct TRndCameraBase;
struct TRndProjectorLight : public TRndLight, public TRndCamera
{
private:
	friend struct TRndLight;
	friend struct TRndShadowMapAgent;
	friend struct TRndPortalAgent;
	friend struct TRndGridProj;
	friend struct TRndSunlightGrid; friend struct TRndRainSplashAgent;
	TResource<TRndTexture> m_pTexture;
	void DefaultConstructor();
	void DefaultDestructor();
	void _SetTexture(TResource<TRndTexture>& pTexture);
	void SetShaderConstants(TRndProjectorLightShaderConstants* pShaderConstants, unsigned int bIsStatic, bool bRefresh);
	TRndLightColorSourceType m_colorSourceType;
	ePlaneClipTest m_visibilityThreshold;
	unsigned char m_updateStaticTick;
	unsigned char m_updateDynamicTick;
	unsigned short m_occlusionQueryId;
	TRndImmGeometry* m_pFrustumGeometry;
	TResource<TRndMaterial> m_pMaterial;
	TRndProjectorLight* m_pSubLight[6];
	TRndShadowMapCache m_shadowMap;
	float m_biasScale;
	TRndAtlas m_atlas;
	unsigned int m_registryThread;
	TRndProjectorRegisteryLink m_registryLink[2];
public:
	static unsigned int s_shaderConstantKey;
	static void ClearShaderConstantsList();
private:
	TRndProjectorLightShaderConstants* m_pShaderConstants[2];
public:
	void InitializeShaderConstants();
	void RefreshShaderConstants();
	TRndProjectorLightShaderConstants* GetShaderConstants(bool bIsStatic, float sunStrength);
	void LoadFromArchive(TArchive& archive, bool bSkipTextureLoading);
	TRndProjectorLight(bool bRequiresColorAtlas = true);
public:
	TRndProjectorLight(TRndLightType lightType, TRndLightAttenuationType attnType, bool bShadowmapContainsStatic, bool bShadowmapContainsDynamic, bool bAllowPersonalizeProjector);
private:
	void SetDepthBias(const float bias) { TRndCamera::SetDepthBias(bias); }
	void SetSlopeBias(const float bias) { TRndCamera::SetSlopeBias(bias); }
	void SetCamUsage(unsigned short);
	void SetViewport(const TRectangle& dimensions) { TRndCamera::SetViewport(dimensions); }
	void SetViewport(const int vx, const int vy, const int vwidth, const int vheight);
	void SetTextureViewport(const TRectangle& dimensions);
	void SetClearFunction(const unsigned char flags, const TColor, const float, const unsigned int);
	void AddVisualFX(TRndVFX*, const eFXPassType);
	void RemoveVisualFX(const TRndVFX*);
	void SetRenderTarget(TRndTexture* pSurface);
	void BuildFrustumBox(const float nearPlane, const float farPlane, TVector* box);
	void BuildFrustumBox(TVector*);
public:
	virtual unsigned int GetLightID() { return GetID(); }
	void LockForEdit();
	void UnlockForEdit() { if (m_flags & 0x2000000) { m_usageFlags &= ~RND_CAMUSAGE_LIMITED_ACCESS; m_flags &= ~RND_LIGHT_FLAG_LIMITED_ACCESS; } }
	bool GenerateVisibleFrustumGeometry(TRndConvexHull& cameraHull, TRndCamera* pEyeCamera, TRndImmStreamAPI* pVtxStream);
	virtual void SyncFromRenderer();
	virtual void SyncToRenderer(TRndCameraBase* pOriginalBase);
	void SynchronizeForMultiThreading();
	virtual TRndLight* CloneAndSynchronize();
	virtual ~TRndProjectorLight() { ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!"); DefaultDestructor(); } // retail rndlight.h:578-582, the assert on line 581
public:
	virtual void MarkForDeletion();
	void SetLightType(TRndLightType lightType);
	TRndLightType GetLightType();
	void SetShadowmapContainsStatic(bool enable);
	void SetShadowmapContainsDynamic(bool enable);
	void SetAttenuationType(TRndLightAttenuationType attenuationType, float power);
	void SetBiasScale(const float);
	void SetTexture(TResource<TRndTexture>);
	TResource<TRndTexture>& GetTexture() { return m_pTexture; }
	static void ResetProjectors();
	virtual TRndLightTechnique GetTechnique() { return RND_LIGHT_TECHNIQUE_PROJECTOR; }
};

// Retail asserts on rndlight.hpp line 17, where this file still declares TRndVertexLight.
inline void TRndProjectorLight::SetLightType(TRndLightType lightType) // STUB: SHH 0x10e50780 // the assert's __LINE__ is 17
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_type = lightType;
	if (lightType == RND_LIGHT_PARALLEL)
		m_usageFlags |= RND_CAMERA_2D;
	else
		m_usageFlags &= ~RND_CAMERA_2D;
}

// Retail asserts on rndlight.hpp line 30.
inline void TRndProjectorLight::SetShadowmapContainsStatic(bool enable) // STUB: SHH 0x10e508a0 // the assert's __LINE__ is 30
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	if (enable)
		m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC;
}

// Retail asserts on rndlight.hpp line 41.
inline void TRndProjectorLight::SetShadowmapContainsDynamic(bool enable) // STUB: SHH 0x10e509a0 // the assert's __LINE__ is 41
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	if (enable)
		m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
}

// Retail asserts on rndlight.hpp line 52.
inline void TRndProjectorLight::SetAttenuationType(TRndLightAttenuationType attenuationType, float power) // STUB: SHH 0x10e50aa0 // the assert's __LINE__ is 52
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_attenuationType = attenuationType;
	if (m_attenuationType == RND_LIGHT_ATTENUATION_LINEAR)
		m_attenuationPower = 1.0f;
	else
		m_attenuationPower = power;
}

// rndlight.h:218
inline void TRndLight::SetName(const char* pName) // FUNCTION: SHH 0x10e50670
{
	m_name = TIDString(pName);
	StrCpy(m_pName, pName);
}

inline void TRndVertexLight::SetPosition(const TVector& p) // FUNCTION: SHH 0x110ed390
{
	SetLookAtMatrix(p, p + TVector(m_matrix.rz));
}

inline void TRndVertexLight::SetDirection(const TVector& p) // FUNCTION: SHH 0x110ed420
{
	TVector position(m_matrix.rl);
	SetLookAtMatrix(position, position + p);
}

inline void TRndVertexLight::SetRange(float r)
{
	SetFarClip(r);
}

inline void TRndVertexLight::SetOuter(float r) // FUNCTION: SHH 0x110ed0e0
{
	SetFOV(r);
	if (r == m_innerAngle)
	{
		m_cosInnerAngle = MCos(m_innerAngle * 0.5 - 0.001745329238474369);
	}
	m_cosOuterAngle = MCos(r * 0.5);
}

inline void TRndVertexLight::SetInner(float r) // FUNCTION: SHH 0x110ed1b0
{
	m_innerAngle = r;
	if (r == GetFOV())
	{
		m_cosInnerAngle = MCos(r * 0.5 - 0.001745329238474369);
	}
	else
	{
		m_cosInnerAngle = MCos(r * 0.5);
	}
}

inline void TRndProjectorLight::SetRenderTarget(TRndTexture* pSurface)
{
	TRndCamera::SetRenderTarget(pSurface);
}

inline void TRndProjectorLight::SetClearFunction(const unsigned char flags, const TColor colour, const float depth, const unsigned int stencil)
{
	TRndCamera::SetClearFunction(flags, colour, depth, stencil);
}

inline void TRndProjectorLight::SetTextureViewport(const TRectangle& dimensions)
{
	TRndCamera::SetTextureViewport(dimensions);
}

struct TArchive;
struct TVector;
struct TRndPixelLight : public TRndLight, public TRndCameraBase
{
protected:
	TPlane m_clipPlanes[6];
	virtual void Update();
	void Constructor(TRndLightType ltype);
public:
	float m_innerAngle;
	float m_cosInnerAngle;
	float m_cosOuterAngle;
	void LoadFromArchive(TArchive& archive);
	virtual void SyncFromRenderer();
	virtual void SyncToRenderer(TRndCameraBase* pOriginalBase);
	void SynchronizeForMultiThreading();
	virtual TRndLight* CloneAndSynchronize();
	virtual ~TRndPixelLight();
	unsigned int m_shaderLightKey;
	TVector4 m_shaderLightInfo1Constants;
	TVector4 m_shaderLightInfo2Constants;
public:
	void InitializeShaderConstants();
	unsigned int GetShaderLightKey();
public:
	TRndPixelLight();
	TRndPixelLight(TRndLightType ltype);
	void SetLightType(TRndLightType);
	virtual unsigned int GetLightID() { return GetID(); } // FUNCTION: SHH 0x110ed4b0
	void SetPosition(const TVector& p);
	void SetDirection(const TVector& p);
	void SetRange(float r);
	void SetOuter(float r);
	void SetInner(float r);
	void SetAttenuationType(TRndLightAttenuationType attenuationType, float power);
	const TVector& GetPosition() { return m_matrix.rl; }
	const TVector& GetDirection() { return m_matrix.rz; }
	float GetRange() { return GetFarClip(); }
	float GetOuter() { return GetFOV(); }
	float GetInner() { return m_innerAngle; }
	virtual void MarkForDeletion();
	virtual TRndLightTechnique GetTechnique() { return RND_LIGHT_TECHNIQUE_PERPIXEL; } // FUNCTION: SHH 0x110ed500
};

inline void TRndPixelLight::SetRange(float r)
{
	SetFarClip(r);
}

inline void TRndPixelLight::SetOuter(float r) // FUNCTION: SHH 0x10466790
{
	SetFOV(r);
	if (r == m_innerAngle)
	{
		m_cosInnerAngle = MCos(m_innerAngle * 0.5 - 0.001745329238474369);
	}
	m_cosOuterAngle = MCos(r * 0.5);
}

inline void TRndPixelLight::SetInner(float r) // FUNCTION: SHH 0x10466860
{
	m_innerAngle = r;
	if (r == GetFOV())
	{
		m_cosInnerAngle = MCos(r * 0.5 - 0.001745329238474369);
	}
	else
	{
		m_cosInnerAngle = MCos(r * 0.5);
	}
}

// Retail asserts on rndlight.hpp line 112.
inline void TRndPixelLight::SetAttenuationType(TRndLightAttenuationType attenuationType, float power) // STUB: SHH 0x10466680 // the assert's __LINE__ is 112
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	m_attenuationType = attenuationType;
	if (m_attenuationType == RND_LIGHT_ATTENUATION_LINEAR)
		m_attenuationPower = 1.0f;
	else
		m_attenuationPower = power;
}

// rndcolor.h:24; TRGB is complete here, through RndCamera.hpp.
inline TRndColorConvert::TRndColorConvert(const TRGB& col)
{
	r = col.r;
	g = col.g;
	b = col.b;
	a = 1.0f;
}

inline void TRndPixelLight::SetPosition(const TVector& p) // FUNCTION: SHH 0x10805750
{
	SetLookAtMatrix(p, p + TVector(m_matrix.rz));
}

inline void TRndPixelLight::SetDirection(const TVector& p) // FUNCTION: SHH 0x10e50bb0
{
	TVector position(m_matrix.rl);
	SetLookAtMatrix(position, position + p);
}

#endif
