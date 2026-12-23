#ifndef RNDSHADOWMAPAGENTINTERNAL_H
#define RNDSHADOWMAPAGENTINTERNAL_H

#include "../../../Standard/StdSimple.h"
#include "System/RndShadowMapResource.h"
#include "../../../Standard/StdMathMatrix.h"

struct TVector2;
struct TGridData
{
	float m_xOffset;
	float m_yOffset;
	float m_xFOV;
	float m_yFOV;
	TRectangle m_staticAtlasArea;
	TRectangle m_dynamicAtlasArea;
	TGridData();
	void SetWorldArea(const TRectangle& atlasViewport, const float worldWidth, const float worldHeight, const float worldUnits) // FUNCTION: SHH 0x11136620
	{
		float centrex = atlasViewport.x + atlasViewport.width * 0.5f;
		float centrey = atlasViewport.y + atlasViewport.height * 0.5f;
		m_xOffset = (centrex - worldWidth * 0.5f) * worldUnits;
		m_yOffset = (worldHeight * 0.5f - centrey) * worldUnits;
		m_xFOV = static_cast<double>(atlasViewport.width) * worldUnits;
		m_yFOV = static_cast<double>(atlasViewport.height) * worldUnits;
	}
	void SetAtlasAreas(const TVector2& staticOffset, const TRectangle& dynamicOffsetAndDimension, const float gridTexels) // FUNCTION: SHH 0x11136740
	{
		m_dynamicAtlasArea.x = static_cast<double>(dynamicOffsetAndDimension.x) * gridTexels;
		m_dynamicAtlasArea.y = static_cast<double>(dynamicOffsetAndDimension.y) * gridTexels;
		m_dynamicAtlasArea.width = static_cast<double>(dynamicOffsetAndDimension.width) * gridTexels;
		m_dynamicAtlasArea.height = static_cast<double>(dynamicOffsetAndDimension.height) * gridTexels;
		m_staticAtlasArea.x = static_cast<double>(staticOffset.x) * gridTexels; m_staticAtlasArea.y = static_cast<double>(staticOffset.y) * gridTexels;
		m_staticAtlasArea.width = m_dynamicAtlasArea.width; m_staticAtlasArea.height = m_dynamicAtlasArea.height;
	}
};

struct TRndProjectorLight;
struct TRndShadowMapResource;
struct TGridData;
struct TRndGridProj
{
	TMatrix4 m_matrix;
	TRndProjectorLight* m_pSunSamplerProjector[2];
	TRndShadowMapResource* m_pResources;
	TRndGridProj() // FUNCTION: SHH 0x11136f30
	{
		m_pResources = 0;
		m_matrix.Identity();
		m_pSunSamplerProjector[0] = 0;
		m_pSunSamplerProjector[1] = 0;
	}
	~TRndGridProj() // FUNCTION: SHH 0x11136f80
	{
		delete m_pResources;
		m_pResources = 0;
	}
	void Allocate(TGridData& gridData);
};

struct TRndGridProj;
struct TRndCamera;
struct TRndProjectorLight;
struct TRndSunlightGrid
{
	unsigned int m_numSegments;
	TRndGridProj* m_pSegment;
	TRndSunlightGrid() : m_numSegments(0), m_pSegment(0) {}
	void Allocate(const unsigned int numSegments);
	void Update(TRndCamera* pCamera, TRndProjectorLight* pMasterLight, unsigned int& numLights, TRndProjectorLight** ppLight);
	void Free();
};

struct TRectangle;
struct TRndAtlasMap : public TVector4
{
	TRndAtlasMap();
	TRndAtlasMap(const TRectangle& atlasWorldMap, const TRectangle& atlasTextureMap);
};

struct TRectangle;
struct TRndAtlasClamp : public TVector4
{
	static float s_gridResTotalWidth;
	static float s_gridResTotalHeight;
	TRndAtlasClamp();
	TRndAtlasClamp(const TRectangle& area);
};
// Tracks which blocks of a texture atlas are taken, with one bit per block and at most 32 by 32 blocks.
struct TRndAtlasOverlay
{
	unsigned int m_allocFlag[32];
	unsigned int m_numTexUnitsX;
	unsigned int m_numTexUnitsY;
	unsigned int m_texUnitsShift;
	unsigned int m_minTexUnits;
	unsigned int m_xOffset;
	unsigned int m_yOffset;
	void Clear();
	void Reset(unsigned int maxWidth, unsigned int maxHeight, unsigned int unitSize, unsigned int xoffset, unsigned int yoffset);
	TRndAtlasOverlay(unsigned int maxWidth, unsigned int maxHeight, unsigned int unitSize, unsigned int xoffset, unsigned int yoffset);
	void Reserve(const TRndAtlasOverlay& initAtlas);
	bool Reserve(const unsigned int x, const unsigned int y, const unsigned int width, const unsigned int height);
	bool Alloc(const unsigned int width, const unsigned int height, unsigned int& allocX, unsigned int& allocY, bool bTopToBottom);
	void Free(const unsigned int, const unsigned int, const unsigned int, const unsigned int);
};

struct TRndProjectorLight;
struct TRndProjListGroup
{
	struct TRndProjListLOD
	{
		struct TRndProjList
		{
			TRndProjectorLight** m_ppProjList;
			unsigned int m_projListCnt;
			TRndProjList()
			{
				m_ppProjList = 0;
				m_projListCnt = 0;
			}
			void Add(TRndProjectorLight* pProjector);
		};
		TRndProjListGroup::TRndProjListLOD::TRndProjList m_projList[4];
		unsigned int m_budget;
		unsigned int m_max;
		TRndProjListLOD() // FUNCTION: SHH 0x11137c60
		{
			m_budget = 0;
			m_max = 0;
		}
		~TRndProjListLOD() // FUNCTION: SHH 0x11137b80
		{
			TRndStackPool::Pop();
			TRndStackPool::Pop();
			TRndStackPool::Pop();
			TRndStackPool::Pop();
		}
		void SetInitialBudget(unsigned int budget) // FUNCTION: SHH 0x11137cd0
		{
			m_budget = budget;
			m_max = budget;
			m_projList[0].m_ppProjList = static_cast<TRndProjectorLight**>(TRndStackPool::Push(budget * sizeof(TRndProjectorLight*), RND_MEM_ALIGN_16));
			m_projList[1].m_ppProjList = static_cast<TRndProjectorLight**>(TRndStackPool::Push(budget * sizeof(TRndProjectorLight*), RND_MEM_ALIGN_16));
			m_projList[2].m_ppProjList = static_cast<TRndProjectorLight**>(TRndStackPool::Push(budget * sizeof(TRndProjectorLight*), RND_MEM_ALIGN_16));
			m_projList[3].m_ppProjList = static_cast<TRndProjectorLight**>(TRndStackPool::Push(budget * sizeof(TRndProjectorLight*), RND_MEM_ALIGN_16));
		}
		bool Add(TRndProjectorLight* pProjector, unsigned int originalIndex);
	};
	TRndProjListGroup::TRndProjListLOD m_projList[4];
	TRndProjListGroup() // FUNCTION: SHH 0x11137bb0
	{
		m_projList[0].SetInitialBudget(3);
		m_projList[1].SetInitialBudget(12);
		m_projList[2].SetInitialBudget(48);
		m_projList[3].SetInitialBudget(192);
	}
	bool Demote(unsigned int index);
	bool Add(TRndProjectorLight* pProjector, unsigned int originalIndex, unsigned int desiredIndex);
};
// Marks every block of the atlas as free.
inline void TRndAtlasOverlay::Clear()
{
	for (int i = 0; i < 32; ++i)
	{
		m_allocFlag[i] = 0;
	}
}





// Divides the atlas into square blocks of unitSize pixels and marks them all as free. unitSize must be a power
// of two, and the atlas may hold at most 32 blocks in each direction.
inline void TRndAtlasOverlay::Reset(unsigned int maxWidth, unsigned int maxHeight, unsigned int unitSize, unsigned int xoffset, unsigned int yoffset) // FUNCTION: SHH 0x11136b70
{
	m_minTexUnits = unitSize;
	m_numTexUnitsX = maxWidth / unitSize;
	m_numTexUnitsY = maxHeight / unitSize;
	ASSERTMSG(m_numTexUnitsX <= 32, "Atlas too big!");
	ASSERTMSG(m_numTexUnitsY <= 32, "Atlas too big!");
	m_texUnitsShift = 0;
	m_xOffset = xoffset;
	m_yOffset = yoffset;
	while (!(unitSize & 1))
	{
		++m_texUnitsShift;
		unitSize >>= 1;
	}
	Clear();
}

struct TRndCamera;
struct TRndModel;
struct TRndProjectorLight;
struct TRndPersonalizedProjectorGroup
{
	struct TCandidateLink
	{
		float m_heightRatio;
		TRndCamera* m_pCamera;
		TRndModel* m_pModel;
		TRndPersonalizedProjectorGroup::TCandidateLink* m_pNext;
	};
	TRndProjectorLight* m_pSourceProjector;
	TRndPersonalizedProjectorGroup::TCandidateLink* m_pCandidate;
	TRndPersonalizedProjectorGroup* m_pNext;
	void Init(TRndProjectorLight* pSourceProjector)
	{
		m_pSourceProjector = pSourceProjector;
		m_pCandidate = 0;
	}
	void AddCandidate(TRndCamera* pCamera, TRndModel* pModel, float heightRatio);
};
// Appends a projector; the caller must make sure that the list has room.
inline void TRndProjListGroup::TRndProjListLOD::TRndProjList::Add(TRndProjectorLight* pProjector)
{
	m_ppProjList[m_projListCnt] = pProjector;
	++m_projListCnt;
}
// Takes the projector if this detail level has budget left; originalIndex is the level it first asked for.
inline bool TRndProjListGroup::TRndProjListLOD::Add(TRndProjectorLight* pProjector, unsigned int originalIndex)
{
	if (m_budget)
	{
		m_projList[originalIndex].Add(pProjector);
		--m_budget;
		return true;
	}
	return false;
}
// Leaves the members uninitialized until the world and atlas areas are set.
inline TGridData::TGridData()
{
}
// Leaves the scale and offset uninitialized.
inline TRndAtlasMap::TRndAtlasMap()
{
}
// Maps an area of the 9x9 world grid to its place in the 6x6 atlas, as an offset (xy) and a scale (zw).
inline TRndAtlasMap::TRndAtlasMap(const TRectangle& atlasWorldMap, const TRectangle& atlasTextureMap) // FUNCTION: SHH 0x11136850
{
#define ATLAS_WORLD_SIZE 9.0 // the names of the two sizes are not recorded
#define ATLAS_SIZE 6.0
	float yoffsetworld = atlasWorldMap.y;
	float yoffsetatlas = atlasTextureMap.y;
	x = -atlasWorldMap.x / ATLAS_WORLD_SIZE;
	y = -yoffsetworld / ATLAS_WORLD_SIZE;
	z = atlasTextureMap.width * ATLAS_WORLD_SIZE / (atlasWorldMap.width * ATLAS_SIZE);
	w = atlasTextureMap.height * ATLAS_WORLD_SIZE / (atlasWorldMap.height * ATLAS_SIZE);
	x = static_cast<double>(x) * z;
	y = static_cast<double>(y) * w;
	x += atlasTextureMap.x / ATLAS_SIZE;
	y += yoffsetatlas / ATLAS_SIZE;
}
// Leaves the clamp limits uninitialized.
inline TRndAtlasClamp::TRndAtlasClamp()
{
}
// Stores the area's edges in texture coordinates, moved in by half a texel so sampling stays inside it.
inline TRndAtlasClamp::TRndAtlasClamp(const TRectangle& area) // FUNCTION: SHH 0x11136a10
{

	float offsety = area.y;
	x = area.x / ATLAS_SIZE + 0.5 / s_gridResTotalWidth;
	y = offsety / ATLAS_SIZE + 0.5 / s_gridResTotalHeight;
	z = static_cast<float>(area.x + static_cast<double>(area.width)) / ATLAS_SIZE - 0.5 / s_gridResTotalWidth;
	w = static_cast<float>(offsety + static_cast<double>(area.height)) / ATLAS_SIZE - 0.5 / s_gridResTotalHeight;
}
// Starts as an empty atlas of the given size; the arguments are those of Reset().
inline TRndAtlasOverlay::TRndAtlasOverlay(unsigned int maxWidth, unsigned int maxHeight, unsigned int unitSize, unsigned int xoffset, unsigned int yoffset)
{
	Reset(maxWidth, maxHeight, unitSize, xoffset, yoffset);
}
// Marks a pixel area as taken; false if it is outside the atlas or overlaps an area already taken.
inline bool TRndAtlasOverlay::Reserve(const unsigned int x, const unsigned int y, const unsigned int width, const unsigned int height)
{
	unsigned int xOffset = (x - m_xOffset) >> m_texUnitsShift;
	unsigned int yOffset = (y - m_yOffset) >> m_texUnitsShift;

	unsigned int widthBits = width >> m_texUnitsShift;
	unsigned int heightBits = height >> m_texUnitsShift;

	if (!widthBits)
	{
		widthBits = 1;
	}
	if (!heightBits)
	{
		heightBits = 1;
	}

	unsigned int allocMask = ((1 << widthBits) - 1) << xOffset;
	if (xOffset + widthBits > m_numTexUnitsX)
	{
		return false;
	}
	if (yOffset + heightBits > m_numTexUnitsY)
	{
		return false;
	}

	// An occupied row leaves any earlier rows reserved.
	for (unsigned int yoffset = yOffset; yoffset < yOffset + heightBits; ++yoffset)
	{
		if (m_allocFlag[yoffset] & allocMask)
		{
			return false;
		}
		m_allocFlag[yoffset] |= allocMask;
	}
	return true;
}

#endif
