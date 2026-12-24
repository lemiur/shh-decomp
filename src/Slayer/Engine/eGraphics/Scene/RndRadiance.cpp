#include "RenderAPI.h"
#include "RndRadiance.h"
#include "../../../Standard/StdArchive.h"
#include "../../../Standard/StdMathMatrix.h"
#include "../../../Standard/StdMathQuat.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdString.h"
#include "../../../Standard/StdTrivialMemoryPool.h"
TVector4 TRndRadianceNode::s_normals[6] =
{
	TVector4(0.0f, 1.0f, 0.0f, 0.0f),
	TVector4(0.0f, -1.0f, 0.0f, 0.0f),
	TVector4(-1.0f, 0.0f, 0.0f, 0.0f),
	TVector4(1.0f, 0.0f, 0.0f, 0.0f),
	TVector4(0.0f, 0.0f, 1.0f, 0.0f),
	TVector4(0.0f, 0.0f, -1.0f, 0.0f)
};
static TRndRadianceNode s_blackNode(TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f));
static TQuat s_quaternion[6];

































// Leaves the six light colours unset; the loader fills them in.
TRndRadianceNode::TRndRadianceNode() // FUNCTION: SHH 0x110f00e0
{
}







// Creates an empty grid of light samples for a box of the given size, with one sample per step in each
// direction. The offset is the world position of the grid's first sample. The row sizes that lookups use are
// not set here, only when a grid is loaded.
void TRndRadiance::Init(float step, float width, float height, float length, TVector& offset) // FUNCTION: SHH 0x110f0120
{
	m_dimx = static_cast<unsigned int>(width / step);
	m_dimy = static_cast<unsigned int>(height / step);
	m_dimz = static_cast<unsigned int>(length / step);
	m_step = step;
	m_pData = new TRndRadianceNode[m_dimx * m_dimy * m_dimz];
	m_offset = offset;
}


























































































































// Returns the array index of a grid sample. Coordinates outside the grid are moved to its edge.
inline unsigned int TRndRadiance::GetNodeOffset(const TRndNodeCoord& pos) // FUNCTION: SHH 0x110f2cc0
{
	int x = pos.m_x;
	int y = pos.m_y;
	int z = pos.m_z;
	if (x < 0)
		x = 0;
	else if (static_cast<unsigned int>(x) > m_dimx)
		x = m_dimx;
	if (y < 0)
		y = 0;
	else if (static_cast<unsigned int>(y) > m_dimy)
		y = m_dimy;
	if (z < 0)
		z = 0;
	else if (static_cast<unsigned int>(z) > m_dimz)
		z = m_dimz;
	return z * m_nodeDimy + y * m_nodeDimx + x;
}
// Blends the 8 samples around a position. Positions outside use the grid's edge. False if there is no grid.
bool TRndRadiance::GetNode(const TVector& inpos, TRndRadianceNodeHiRes& radianceNode, float& sunlightIntensity, const unsigned int beautylit) // FUNCTION: SHH 0x110f0290
{
	if (m_pData)
	{
		TVector pos = inpos - m_offset;
		if (pos.x < 0.0)
			pos.x = 0.0f;
		else if (pos.x > (m_dimx - 1) * m_step)
			pos.x = (m_dimx - 1) * m_step;
		if (pos.y < 0.0)
			pos.y = 0.0f;
		else if (pos.y > (m_dimy - 1) * m_step)
			pos.y = (m_dimy - 1) * m_step;
		if (pos.z < 0.0)
			pos.z = 0.0f;
		else if (pos.z > (m_dimz - 1) * m_step)
			pos.z = (m_dimz - 1) * m_step;

		int pos_x = static_cast<int>(static_cast<double>(pos.x) / static_cast<double>(m_step));
		int pos_y = static_cast<int>(static_cast<double>(pos.y) / static_cast<double>(m_step));
		int pos_z = static_cast<int>(static_cast<double>(pos.z) / static_cast<double>(m_step));

		float frac_x = (pos.x - pos_x * m_step) / m_step;
		float frac_y = (pos.y - pos_y * m_step) / m_step;
		float frac_z = (pos.z - pos_z * m_step) / m_step;

		TVector worldPos = pos + m_offset;
		TRndRadianceNode* pNode = &m_pData[GetNodeOffset(TRndNodeCoord(pos_x, pos_y, pos_z))];
		unsigned char valid = pNode->m_light[0].m_bit;
		unsigned int invalidMask = 0;

		TRndRadianceNodeHiRes nodes[8];
		TRndNodeCoord coords[8] = {
			TRndNodeCoord(pos_x,     pos_y,     pos_z),
			TRndNodeCoord(pos_x + 1, pos_y,     pos_z),
			TRndNodeCoord(pos_x,     pos_y + 1, pos_z),
			TRndNodeCoord(pos_x + 1, pos_y + 1, pos_z),
			TRndNodeCoord(pos_x,     pos_y,     pos_z + 1),
			TRndNodeCoord(pos_x + 1, pos_y,     pos_z + 1),
			TRndNodeCoord(pos_x,     pos_y + 1, pos_z + 1),
			TRndNodeCoord(pos_x + 1, pos_y + 1, pos_z + 1)
		};

		TVector cornerPos[8] = {
			TVector(m_offset + TVector(static_cast<float>(static_cast<float>(pos_x) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_y) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_z) * static_cast<double>(m_step)))),
			TVector(m_offset + TVector(static_cast<float>(static_cast<float>(pos_x + 1) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_y) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_z) * static_cast<double>(m_step)))),
			TVector(m_offset + TVector(static_cast<float>(static_cast<float>(pos_x) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_y + 1) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_z) * static_cast<double>(m_step)))),
			TVector(m_offset + TVector(static_cast<float>(static_cast<float>(pos_x + 1) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_y + 1) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_z) * static_cast<double>(m_step)))),
			TVector(m_offset + TVector(static_cast<float>(static_cast<float>(pos_x) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_y) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_z + 1) * static_cast<double>(m_step)))),
			TVector(m_offset + TVector(static_cast<float>(static_cast<float>(pos_x + 1) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_y) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_z + 1) * static_cast<double>(m_step)))),
			TVector(m_offset + TVector(static_cast<float>(static_cast<float>(pos_x) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_y + 1) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_z + 1) * static_cast<double>(m_step)))),
			TVector(m_offset + TVector(static_cast<float>(static_cast<float>(pos_x + 1) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_y + 1) * static_cast<double>(m_step)), static_cast<float>(static_cast<float>(pos_z + 1) * static_cast<double>(m_step))))
		};

		if (invalidMask != 0)
		{
			TRndRadianceNodeHiRes avg(TRndColorConvert(0.0f, 0.0f, 0.0f, 0.0f));
			float count = 0.0f;
			for (unsigned int i = 0; i < 8; ++i)
			{
				if (!(invalidMask & (1 << i)))
				{
					nodes[i] = m_pData[GetNodeOffset(coords[i])];
					avg += nodes[i];
					count += 1.0;
				}
			}
			if (count != 0.0)
			{
				avg /= count;
				for (unsigned int i = 0; i < 8; ++i)
				{
					if (invalidMask & (1 << i))
						nodes[i] = avg;
				}
			}
			else
			{
				for (unsigned int i = 0; i < 8; ++i)
					nodes[i] = m_pData[GetNodeOffset(coords[i])];
			}
		}
		else
		{
			for (unsigned int i = 0; i < 8; ++i)
				nodes[i] = m_pData[GetNodeOffset(coords[i])];
		}

		TRndRadianceNodeHiRes radiance1(nodes[0], nodes[1], frac_x);
		TRndRadianceNodeHiRes radiance2(nodes[4], nodes[5], frac_x);
		TRndRadianceNodeHiRes radiance_Bottom(radiance1, radiance2, frac_z);
		TRndRadianceNodeHiRes radiance3(nodes[2], nodes[3], frac_x);
		TRndRadianceNodeHiRes radiance4(nodes[6], nodes[7], frac_x);
		TRndRadianceNodeHiRes radiance_Top(radiance3, radiance4, frac_z);
		radianceNode = TRndRadianceNodeHiRes(radiance_Bottom, radiance_Top, frac_y);
		sunlightIntensity = radianceNode.m_sunLightAmount;
		return true;
	}
	return false;
}




















































































































































// Starts without a grid and computes view rotations for the six sample directions (up, down, left, right,
// forward, back), but nothing reads them.
TRndRadiance::TRndRadiance() // FUNCTION: SHH 0x110f1510
{
	m_pData = 0;
	m_dimx = 0;
	m_dimy = 0;
	m_dimz = 0;
	m_nodeDimx = 0;
	m_nodeDimy = 0;
	m_step = 0.0f;

	static TVector s_radianceAngles[6] = {
		TVector(0.0f, 90.0f, 0.0f),
		TVector(0.0f, -90.0f, 0.0f),
		TVector(0.0f, 0.0f, -90.0f),
		TVector(0.0f, 0.0f, 90.0f),
		TVector(0.0f, 0.0f, 0.0f),
		TVector(0.0f, 0.0f, 180.0f)
	};

	for (int i = 0; i < 6; ++i)
	{
		static TVector upVec(0.0f, 1.0f, 0.0f);
		static TVector brokenUpVec(0.0f, 0.0f, 1.0f);
		const TVector4& n = TRndRadianceNode::GetVectors()[i];
		TVector dir(n.x, n.y, n.z);
		TMatrix4 matrix;
		Matrix4LookAt(matrix, TVector(0.0f, 0.0f, 0.0f), dir, ((dir.y < 0.0 ? -dir.y : dir.y) >= 0.99999f) ? brokenUpVec : upVec);
		s_quaternion[i] = MQuatFromMatrix(matrix);
	}
}
































// Frees the light samples.
TRndRadiance::~TRndRadiance() // FUNCTION: SHH 0x110f1900
{
	delete[] m_pData;
}

// Reads a sector's light grid from a level file; older files store 8 bits per colour channel, newer ones 5.
void TRndRadiance::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110f1930
{
	archive << m_dimx;
	if (m_dimx == 0)
		return;
	archive << m_dimy;
	archive << m_dimz;
	archive << m_offset.x;
	archive << m_offset.y;
	archive << m_offset.z;
	archive << m_step;
	if (archive.version <= 0xb0019)
	{
		unsigned int numGrids;
		archive << numGrids;
		unsigned char* pDummy = new unsigned char[numGrids];
		archive.Serialize(pDummy, numGrids);
		delete[] pDummy;
	}
	unsigned int numSamples;
	archive << numSamples;
	if (numSamples > 500000)
	{
		Warning(WARNING_LevelDesign, TString("There are more than 500,000 radiance grid nodes in this map (%d total).  The map bounding box is too large!  Please pull it in.  You may run out of memory launching this map.", numSamples));
	}
	if (archive.version <= 0xb0019)
	{
		unsigned char* pRawData = new unsigned char[numSamples * 14 * 3];
		unsigned char* pCur = pRawData;
		archive.Serialize(pRawData, numSamples * 14 * 3);
		m_pData = new TRndRadianceNode[numSamples];
		for (unsigned int i = 0; i < numSamples; ++i)
		{
			for (unsigned int j = 0; j < 6; ++j)
			{
				unsigned char red = *pCur++;
				unsigned char green = *pCur++;
				unsigned char blue = *pCur++;
				if (j < 6)
				{
					m_pData[i].m_light[j].SetColor(static_cast<float>(red) / 255.0, static_cast<float>(green) / 255.0, static_cast<float>(blue) / 255.0);
				}
			}
		}
		delete[] pRawData;
	}
	else
	{
		unsigned short* pRawData = array_pool_new<unsigned short>(numSamples * 6);
		unsigned short* pCur = pRawData;
		archive.Serialize(pRawData, numSamples * 6 * sizeof(unsigned short));
		m_pData = array_pool_new<TRndRadianceNode>(numSamples);
		for (unsigned int i = 0; i < numSamples; ++i)
		{
			for (unsigned int j = 0; j < 6; ++j)
			{
				unsigned short col = *pCur++;
				m_pData[i].m_light[j].SetColor(col);
			}
		}
		delete[] pRawData;
	}
	m_nodeDimx = m_dimx + 1;
	m_nodeDimy = (m_dimx + 1) * (m_dimy + 1);
}





































































































// FUNCTION: SHH 0x110f2ef0 ??$array_pool_new@G@@YAPAGI@Z
// FUNCTION: SHH 0x110f2f50 ??$array_pool_new@UTRndRadianceNode@@@@YAPAUTRndRadianceNode@@I@Z
