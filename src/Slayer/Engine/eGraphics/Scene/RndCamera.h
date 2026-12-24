#ifndef RNDCAMERA_H
#define RNDCAMERA_H

#include "scene/RndConvexHull.h"
#include "../../../Standard/StdMathMatrix.h"
// A set of 128 bits, mostly one per camera that accepted an object. Bit 127 means any non-light camera.
struct TRndSMData
{
private:
	friend struct TRndAgent;
	friend struct TRndPortalAgent;
	friend struct TRndSector;
	friend struct TRndModel;
	friend struct TRndStaticRenderable;
	unsigned int m_current[4];
	void SetBits(const unsigned int flag)
	{
		m_current[0] = flag;
		m_current[1] = flag;
		m_current[2] = flag;
		m_current[3] = flag;
	}
	friend struct TRndShadowMapAgent;
public:
	TRndSMData();
	TRndSMData(unsigned int flag);
	TRndSMData& operator=(const unsigned int flag) { SetBits(flag); return *this; }
	TRndSMData& operator|=(unsigned int flag);
	TRndSMData& operator|=(const TRndSMData& mask);
	unsigned int operator&(unsigned int flag) const;
	unsigned int operator&(const TRndSMData& mask) const;
	TRndSMData& operator&=(unsigned int flag);
	TRndSMData& operator&=(const TRndSMData& mask);
	bool operator==(unsigned int flag) const;
	bool operator==(const TRndSMData& mask) const { return m_current[0] == mask.m_current[0] && m_current[1] == mask.m_current[1] && m_current[2] == mask.m_current[2] && m_current[3] == mask.m_current[3]; }
	void SetBit(unsigned int bitNum)
	{
		unsigned int index = bitNum / 32;
		unsigned int shift = bitNum - index * 32;
		m_current[index] |= 1U << shift;
	}
};
// Leaves the bits uninitialised.
inline TRndSMData::TRndSMData()
{
}
// Sets all four words to the given flag value.
inline TRndSMData::TRndSMData(unsigned int flag)
{
	SetBits(flag);
}
// Adds all bits of the mask.
inline TRndSMData& TRndSMData::operator|=(const TRndSMData& mask) // FUNCTION: SHH 0x110de330
{
	m_current[0] |= mask.m_current[0];
	m_current[1] |= mask.m_current[1];
	m_current[2] |= mask.m_current[2];
	m_current[3] |= mask.m_current[3];
	return *this;
}
// Returns nonzero if the two sets share at least one bit.
inline unsigned int TRndSMData::operator&(const TRndSMData& mask) const // FUNCTION: SHH 0x1110d9c0
{
	return (m_current[0] & mask.m_current[0]) | (m_current[1] & mask.m_current[1]) |
		(m_current[2] & mask.m_current[2]) | (m_current[3] & mask.m_current[3]);
}
// Removes the bits of the mask, unlike a normal &=, which would keep them.
inline TRndSMData& TRndSMData::operator&=(const TRndSMData& mask) // FUNCTION: SHH 0x1110da20
{
	// This overload clears the mask's bits.
	m_current[0] &= ~mask.m_current[0];
	m_current[1] &= ~mask.m_current[1];
	m_current[2] &= ~mask.m_current[2];
	m_current[3] &= ~mask.m_current[3];
	return *this;
}
// Lens settings: field of view in radians (2D: view height), height over width, clip distances, depth range.
struct TRndProjection
{
	float m_fov;
	float m_aspect;
	float m_near;
	float m_far;
	float m_minz;
	float m_maxz;
	TRndProjection()
	{
		m_fov = 0.0f;
		m_aspect = 1.0f;
		m_near = 1.0f;
		m_far = 65535.0f;
		m_minz = 0.0f;
		m_maxz = 1.0f;
	}
};

struct TRndCameraBase;
struct TRndCameraBase;
struct TRndCamID
{
	int m_val;
	TRndCameraBase* m_pCamera;
	static int s_id;
	TRndCamID() { m_val = s_id++; m_pCamera = 0; }
	static void Init();
	static void Shutdown();
	static TRndCameraBase* GetCameraFromID(int id);
};

// Camera flags inferred from the visibility predicates.
enum
{
	RND_CAMERA_PROJECTOR = 0x1,
	RND_CAMERA_2D = 0x4, RND_CAMERA_UNK8 = 0x8,
	RND_CAMERA_POINT_LIGHT = 0x40,
	RND_CAMERA_REFLECTION = 0x80,
	RND_CAMUSAGE_PROJECTOR = RND_CAMERA_PROJECTOR,
	RND_CAMUSAGE_POINTLIGHT = RND_CAMERA_POINT_LIGHT,
	RND_CAMUSAGE_LIMITED_ACCESS = 0x20,
};

struct TVector;
struct TRndCamID;
struct TPlane;
struct TBoundSphere;
struct TBoundBox;
struct TRndCameraBase
{
private:
	void _SetFOV(const float fov);
	void _SetAspectRatio(const float aspectRatio);
	void _SetNearClip(const float innear);
	void _SetFarClip(const float infar);
	void _SetLookAtMatrix(const TVector& orig, const TVector& target);
protected:
	TMatrix4 m_matrix; // check alignment
	TMatrix4 m_viewMatrix; // check alignment
	TRndProjection m_projection;
	TRndConvexHull m_frustumHull;
	bool m_bIsDirty;
	bool m_bIsSynchronized;
	unsigned char m_dependencyFlags;
	unsigned char m_usageFlags;
	TRndCamID* m_pCamID;
	TRndCameraBase* m_pOwner;
	virtual void Update() = 0; // vtbl slot 0
	void AllocID();
	TRndCameraBase();
	virtual ~TRndCameraBase();
	void BuildClipPlanes(TPlane* pClipPlanes, const float xScale, const float yScale, const float nearScale, const float farScale);
public:
	TMatrix4& GetEditableMatrix() { m_bIsDirty = true; return m_matrix; }
	TRndConvexHull& GetFrustumHull(const bool forceUpdate);
	void ReleaseID();
	virtual void SyncFromRenderer() = 0; // vtbl slot 2
	virtual void SyncToRenderer(TRndCameraBase*) = 0; // vtbl slot 3
	TRndCameraBase* GetCloneRef() { return m_pOwner; }
	void SetMatrix(const TMatrix4& matrix);
	void SetLookAtMatrix(const TVector& look, const TVector& at);
	void SetFOV(const float fov);
	void SetAspectRatio(const float aspectRatio);
	void SetNearClip(const float innear);
	void SetFarClip(const float infar);
	void SetNearAndFarClip(const float innear, const float infar)
	{
		if (infar < m_projection.m_near)
		{
			_SetNearClip(innear);
			_SetFarClip(infar);
		}
		else
		{
			_SetFarClip(infar);
			_SetNearClip(innear);
		}
	}
	const TMatrix4& GetMatrix() const;
	const TMatrix4& GetViewMatrix();
	float GetNearClip() const { return m_projection.m_near; }
	float GetFarClip() const { return m_projection.m_far; }
	void GetNearFarClip(float& nearClip, float& farClip) const { nearClip = m_projection.m_near; farClip = m_projection.m_far; }
	float GetFOV() const { return m_projection.m_fov; }
	unsigned char GetID()
	{
		if (!m_pCamID)
			AllocID();
		return static_cast<unsigned char>(m_pCamID->m_val);
	}
	float GetAspectRatio() const { return m_projection.m_aspect; }
	void GetDepthMinMax(float& zmin, float& zmax) const { zmin = m_projection.m_minz; zmax = m_projection.m_maxz; }
	bool IsOrthogonal() const { return (m_usageFlags & RND_CAMERA_2D) != 0; }
	bool IsProjector() const { return (m_usageFlags & RND_CAMERA_PROJECTOR) != 0; }
	bool IsViewportScissored() const { return (m_usageFlags & 2) != 0; }
	bool Is2D() const { return (m_usageFlags & RND_CAMERA_2D) != 0; }
	bool IsPointLight() const { return (m_usageFlags & RND_CAMERA_POINT_LIGHT) != 0; }
	bool IsLight() const { return (m_usageFlags & (RND_CAMERA_PROJECTOR | RND_CAMERA_POINT_LIGHT)) != 0; }
	bool IsReflection() const { return (m_usageFlags & RND_CAMERA_REFLECTION) != 0; } bool IsUnk8() const { return (m_usageFlags & RND_CAMERA_UNK8) != 0; }
	ePlaneClipTest GetSphereVisibility(const TBoundSphere& sphere);
	ePlaneClipTest GetSphereVisibility(const TBoundSphere&, unsigned char&);
	ePlaneClipTest GetBoxVisibility(const TBoundBox& box);
	ePlaneClipTest GetBoxVisibility(const TBoundBox&, unsigned char&);
	ePlaneClipTest GetLocalBoxVisibility(const TMatrix4&, const TBoundBox&);
	ePlaneClipTest GetLocalBoxVisibility(const TMatrix4&, const TBoundBox&, unsigned char&);
};
// Adds bits to the first word only. It serves the flags of sectors, which are not camera bits.
inline TRndSMData& TRndSMData::operator|=(unsigned int flag)
{
	m_current[0] |= flag;
	return *this;
}
// Tests bits of the first word only.
inline unsigned int TRndSMData::operator&(unsigned int flag) const
{
	return m_current[0] & flag;
}
// Keeps only the given bits of the first word. The overload that takes a mask removes bits instead.
inline TRndSMData& TRndSMData::operator&=(unsigned int flag)
{
	m_current[0] &= flag;
	return *this;
}

#endif
