#ifndef NM_FACE_H
#define NM_FACE_H

#include "nm_faceblocker.h"
#include "../../../Standard/StdMathBound.h"

struct TArchive;

struct TNMFace
{
	enum TNMFace_EdgeWallDir
	{
		EdgeCoplanar,
		EdgeWallConcave,
		EdgeWallConvex
	};
	enum { EDGE_COUNT = 3 };

private:
	unsigned short m_edgeindex[EDGE_COUNT];
	TNMFace_EdgeWallDir m_walledges[EDGE_COUNT];
	unsigned short m_nFaceAtrIdx;
	TVector m_center;
	TBoundBox m_bound;
	TNMFaceBlockerList m_BlockerList;
	unsigned int m_faceFlags;
	float m_fBlockerStatusChangeTime;

public:
	TNMFace();
	TNMFace(unsigned short ei1, unsigned short ei2, unsigned short ei3, unsigned short atrIdx);
	~TNMFace() {}
	void SetEnabled(bool bEnabled) { if (bEnabled) m_faceFlags &= ~4; else m_faceFlags |= 4; }
	bool IsEnabled() { return (m_faceFlags & 4) == 0; }
	unsigned int GetFaceFlags() { return m_faceFlags; }
	void SetFaceFlags(unsigned int flags) { m_faceFlags = flags; }
	void SetCenter(TVector& center);
	const TVector& GetCenter();
	void CalcBoundBox(unsigned char& areaidx);
	void SetBound(TBoundBox& box);
	TBoundBox& GetBound();
	float GetBlockerStatusChangeTime() const { return m_fBlockerStatusChangeTime; }
	void SetBlockerStatusChangeTime(float fTime) { m_fBlockerStatusChangeTime = fTime; }
	TNMFaceBlockerList* GetBlockerList();
	void SetEdgeDirections(TNMFace_EdgeWallDir edge1, TNMFace_EdgeWallDir edge2, TNMFace_EdgeWallDir edge3);
	void SetAtrIdx(unsigned short atrIdx);
	void SetEdgeIdxs(unsigned short ei1, unsigned short ei2, unsigned short ei3);
	unsigned short GetEdgeIdx(unsigned char faceedge) const;
	unsigned short GetAtrIdx();
	void Binary_Serialize(TArchive& archive);
};

inline unsigned short TNMFace::GetEdgeIdx(unsigned char faceedge) const
{
	faceedge = MClamp(faceedge, static_cast<unsigned char>(0), static_cast<unsigned char>(EDGE_COUNT - 1));
	return m_edgeindex[faceedge];
}

inline TBoundBox& TNMFace::GetBound()
{
	return m_bound;
}

inline const TVector& TNMFace::GetCenter()
{
	return m_center;
}

inline void TNMFace::SetCenter(TVector& center)
{
	m_center = center;
}

inline void TNMFace::SetAtrIdx(unsigned short atrIdx)
{
	m_nFaceAtrIdx = atrIdx;
}

inline void TNMFace::SetEdgeIdxs(unsigned short ei1, unsigned short ei2, unsigned short ei3)
{
	m_edgeindex[0] = ei1;
	m_edgeindex[1] = ei2;
	m_edgeindex[2] = ei3;
}

inline TNMFaceBlockerList* TNMFace::GetBlockerList()
{
	return &m_BlockerList;
}

inline unsigned short TNMFace::GetAtrIdx()
{
	return m_nFaceAtrIdx;
}

inline void TNMFace::Binary_Serialize(TArchive& archive)
{
	archive << m_edgeindex[0];
	archive << m_edgeindex[1];
	archive << m_edgeindex[2];
	unsigned int wallDir = m_walledges[0];
	archive << wallDir;
	wallDir = m_walledges[1];
	archive << wallDir;
	wallDir = m_walledges[2];
	archive << wallDir;
	// The retail archive leaves the runtime wall directions untouched when reading.
	archive << m_nFaceAtrIdx;
}

inline TArchive& operator<<(TArchive& archive, TNMFace& value)
{
	value.Binary_Serialize(archive);
	return archive;
}

#endif
