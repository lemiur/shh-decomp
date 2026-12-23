#ifndef RNDCAMERA_HPP
#define RNDCAMERA_HPP
#include "RndCamera.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdColor.h"
#include "../../../Standard/StdMathPlane.h"
inline void TRndCameraBase::SetMatrix(const TMatrix4& matrix)
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");

	m_bIsDirty = true;
	m_matrix = matrix;
}
#include "../../../Standard/StdMathHomogeneousMatrix.h"
#include "../ViewportFX/RndVFXManager.h"
inline void TRndCameraBase::SetFOV(const float fov)
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	_SetFOV(fov);
}

enum eFXPassType { RND_CAMFXPASS_PRE = 0, RND_CAMFXPASS_POST = 1, RND_CAMFXPASS_NUMPASSES = 2, };
// Sets the aspect ratio as height divided by width. Asserts for sector lights, which must not be edited.
inline void TRndCameraBase::SetAspectRatio(const float aspectRatio)
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	_SetAspectRatio(aspectRatio);
}

struct TRndVFXLink;
struct TRndVFX;
inline void TRndCameraBase::SetNearClip(const float innear) // FUNCTION: SHH 0x10297cd0
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	_SetNearClip(innear);
}


// Sets the distance to the far clip plane. Asserts for sector lights, which must not be edited.
inline void TRndCameraBase::SetFarClip(const float infar) // FUNCTION: SHH 0x10297a80
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	_SetFarClip(infar);
}
// The full-screen effects of one camera pass, linked in drawing order.
struct TRndCameraVFX
{
	TRndVFXLink* m_pVFX;
	TRndVFXLink** m_ppVFX;
	void Reset()
	{
		m_pVFX = 0;
		m_ppVFX = &m_pVFX;
	}
	void SynchronizeForMultithreading(TRndCameraVFX& original);
	void AddVisualFX(TRndVFX* pFX);
};
// Returns the view frustum for culling, rebuilding it first if the camera has changed or forceUpdate is set.
inline TRndConvexHull& TRndCameraBase::GetFrustumHull(const bool forceUpdate)
{
	if (m_bIsDirty || forceUpdate)
		Update();
	return m_frustumHull;
}
inline void TRndCameraBase::SetLookAtMatrix(const TVector& look, const TVector& at) // FUNCTION: SHH 0x104af960
{
	ASSERTMSG((m_usageFlags & RND_CAMUSAGE_LIMITED_ACCESS)==0, "Can not edit a sector light!");
	_SetLookAtMatrix(look, at);
}

struct TRndTexture;
struct TRndVFX;
template <class T> struct TArray;
struct TVector2;
struct TRndCamera : public TRndCameraBase
{
protected: friend struct TGame; // TGame::GetCameraWorldTransform sets s_pCurrentCamera directly.
	TRectangle m_viewport;
	TRectangle m_textureViewport;
	float m_vpDepthScale;
	float m_vpDepthOffset;
	TMatrix4x4 m_projMatrix; // check alignment
	TMatrix4x4 m_viewProjMatrix; // check alignment
	TMatrix4x4 m_transViewProjMatrix; // check alignment
	TMatrix4x4 m_shaderTextureMatrix; // check alignment
	TMatrix4x4 m_shaderTextureProjMatrix; // check alignment
	TRndCameraVFX m_vfx[2];
	TRndTexture* m_pRenderBuffer;
	TPlane m_clipPlanes[6]; // check alignment
	unsigned char m_gpuClipPlaneMask;
	TPlane m_gpuClipPlanes[6]; // check alignment
	TVector m_frustumPoints[8]; // check alignment
	float m_depthBias;
	float m_slopeBias;
	static TRndCamera* s_pCurrentCamera;
	virtual void Update();
	void BuildClipPlanesAndFrustumBox(const float xScale, const float yScale);
	void BuildProjectionMatrix(float& xScale, float& yScale);
public:
	float m_clearDepth;
	unsigned int m_clearFlags;
	unsigned char m_clearStencil;
	unsigned short m_clearFrame;
	TColor m_clearColour;
	void ActivateVisualFX(const eFXPassType);
	void Activate();
	void ClearProjMatrix() { m_usageFlags &= ~0x10; m_bIsDirty = true; }
	void SetProjMatrix(const TMatrix4x4& projMatrix) { m_projMatrix = projMatrix; m_usageFlags |= 0x10; }
	virtual void SyncFromRenderer();
	virtual void SyncToRenderer(TRndCameraBase* pOriginalBase);
	TRndCamera* CloneAndSynchronize();
	static void DeleteDeferredCameras();
	void EnableGPUClipPlane(unsigned char clipPlaneID, const TPlane& plane);
	void DisableGPUClipPlane(unsigned char clipPlaneID);
	bool GetGPUClipPlane(unsigned char clipPlaneID, TPlane& plane);
	virtual ~TRndCamera();
	TRndCamera(unsigned short camUsageFlags = 0);
	void MarkForDeletion();
	void DebugControl();
	void SetCamUsage(unsigned short camUsageFlags);
	void SetDepthBias(const float bias) { m_depthBias = bias; }
	void SetSlopeBias(const float bias) { m_slopeBias = bias; }
	void SetViewport(const TRectangle& dimensions);
	void SetViewport(const int vx, const int vy, const int vwidth, const int vheight) { SetViewport(TRectangle((float)vx, (float)vy, (float)vwidth, (float)vheight)); }
	void SetDepthRange(const float minz, const float maxz);
	void SetTextureViewport(const TRectangle& dimensions);
	void SetClearFunction(const unsigned char flags, const TColor, const float, const unsigned int);
	void SetClearColor(const TColor);
	void AddVisualFX(TRndVFX* pFX, const eFXPassType);
	TRndVFX* GetVisualFX(TRndVFXType vfxType, const eFXPassType);
	void RemoveVisualFX(const TRndVFX* pFX);
	void SetRenderTarget(TRndTexture* pSurface) { m_pRenderBuffer = pSurface; }
	void BuildFrustumBox(const float nearPlane, const float farPlane, TVector* pBox);
	void BuildFrustumBox(TVector*);
	TVector* GetFrustumBox() { if (m_bIsDirty) Update(); return m_frustumPoints; }
	const TMatrix4x4& GetProjMatrix();
	const TMatrix4x4& GetViewProjMatrix();
	const TMatrix4x4& GetTransViewProjMatrix();
	const TMatrix4x4& GetShaderTextureMatrix();
	bool GetViewport(TRectangle& vp) { if (!(m_dependencyFlags & 2)) return false; vp = m_viewport; return true; }
	TRndTexture* GetRenderTarget() { return m_pRenderBuffer; }
	float GetDepthBias() const { return m_depthBias; }
	float GetSlopeBias() const { return m_slopeBias; }
	void GetViewportDepthScaleAndOffset(float&, float&);
	const TColor& GetClearColor() { return m_clearColour; }
	bool ProjectAndClip(float&, TRectangle&, const TArray<TVector>&, TRectangle&, const bool);
	bool ProjectWorld2Screen(TVector2& screenPoint, const TVector& worldPoint, const bool ignoreFrustrum);
	void ProjectScreen2World(TVector& worldPoint, const TVector2& screenPoint, const bool clipNearDepth, const float depth);
	void AddToRenderList(unsigned int group) const;
	static void SetCurrent(TRndCamera* pCamera);
	static TRndCamera* GetCurrent() { return s_pCurrentCamera; }
};

// Returns whether a world-space sphere is fully, partly or not at all inside the view.
inline ePlaneClipTest TRndCameraBase::GetSphereVisibility(const TBoundSphere& sphere) // FUNCTION: SHH 0x1021be10
{
	unsigned char coherency = RND_PLANECACHE_UNKNOWN_PLANE;

	return GetFrustumHull(false).TestSphere(sphere, coherency);
}







// Returns whether a world-space box is fully, partly or not at all inside the view.
inline ePlaneClipTest TRndCameraBase::GetBoxVisibility(const TBoundBox& box) // FUNCTION: SHH 0x1021be70
{
	unsigned char coherencyTest = RND_PLANECACHE_UNKNOWN_PLANE;

	return GetFrustumHull(false).TestBox(box, coherencyTest);
}
// Returns the camera's position and orientation in the world.
inline const TMatrix4& TRndCameraBase::GetMatrix() const
{
	return m_matrix;
}
// Returns the matrix from world space to camera space, up to date with the latest changes.
inline const TMatrix4& TRndCameraBase::GetViewMatrix()
{
	if (m_bIsDirty)
	{
		Update();
	}
	return m_viewMatrix;
}
// Returns the matrix from camera space to clip space, up to date with the latest changes.
inline const TMatrix4x4& TRndCamera::GetProjMatrix()
{
	if (m_bIsDirty)
	{
		Update();
	}
	return m_projMatrix;
}
// Returns the transposed matrix that shaders use to project a texture from this camera.
inline const TMatrix4x4& TRndCamera::GetShaderTextureMatrix()
{
	if (m_bIsDirty)
		Update();
	return m_shaderTextureMatrix;
}
inline void TRndCamera::AddVisualFX(TRndVFX* pFX, const eFXPassType fxPass)
{
	ASSERT(pFX);
	if (!pFX)
		return;

	m_vfx[fxPass].AddVisualFX(pFX);
}
// Returns the matrix from world space to clip space, up to date with the latest changes.
inline const TMatrix4x4& TRndCamera::GetViewProjMatrix()
{
	if (m_bIsDirty)
		Update();
	return m_viewProjMatrix;
}

#endif
