#include "RndRadiance.h"
#include "../../../Standard/StdMem_Track.h"











































TRndRadianceNode::TRndRadianceNode() // FUNCTION: SHH 0x110f00e0
{
}










void TRndRadiance::Init(float step, float width, float height, float length, TVector& offset) // STUB: SHH 0x110f0120 // The retail radiance grid dimensions and allocation setup use different staging.
{
	m_dimx = static_cast<unsigned int>(width / step);
	m_dimy = static_cast<unsigned int>(height / step);
	m_dimz = static_cast<unsigned int>(length / step);
	m_step = step;
	unsigned int num = m_dimx * m_dimy * m_dimz;
	m_pData = new TRndRadianceNode[num];
	m_offset = offset;
}



























































































































unsigned int TRndRadiance::GetNodeOffset(const TRndNodeCoord& pos) // FUNCTION: SHH 0x110f2cc0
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

bool TRndRadiance::GetNode(const TVector& inpos, TRndRadianceNodeHiRes& radianceNode, float& sunlightIntensity, const unsigned int beautylit) // STUB: SHH 0x110f0290 // Grid sampling, trilinear interpolation and the beauty-light mode need reconstruction.
{
	return false;
}






















































































































































TRndRadiance::TRndRadiance() // STUB: SHH 0x110f1510 // Cube-face basis and quaternion setup need reconstruction.
{
	m_pData = 0;
	m_dimx = m_dimy = m_dimz = 0;
	m_nodeDimx = m_nodeDimy = 0;
	m_step = 0.0f;
}

































TRndRadiance::~TRndRadiance() // FUNCTION: SHH 0x110f1900
{
	delete[] m_pData;
}


void TRndRadiance::LoadFromArchive(TArchive& archive) // STUB: SHH 0x110f1930 // Radiance grid archive layout and pool allocation need reconstruction.
{
}





































































































// STUB: SHH 0x110f2ef0 ??$array_pool_new@G@@YAPAGI@Z // The allocation template belongs to the engine-tools lane's StdTrivialMemoryPool.h.
// STUB: SHH 0x110f2f50 ??$array_pool_new@UTRndRadianceNode@@@@YAPAUTRndRadianceNode@@I@Z // The allocation template belongs to the engine-tools lane's StdTrivialMemoryPool.h.
