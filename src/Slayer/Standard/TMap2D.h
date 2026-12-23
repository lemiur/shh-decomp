#ifndef TMAP2D_H
#define TMAP2D_H

#include "StdAssert.h"
#include "StdMem_Track.h"
#include <string.h>

struct TArchive;















































































































































































































































struct TMap2DBit
{
	unsigned char* m_pData;
	int m_nWidth;
	int m_nHeight;
	int m_nCells;

	TMap2DBit();
	TMap2DBit(int nWidth, int nHeight);
	~TMap2DBit();
	void Set(int nX, int nY, bool bSet);
	bool Get(int nX, int nY);
	bool Init(int nWidth, int nHeight, bool bClear);
	void Free() { if (m_pData) { Mem_Free(m_pData); m_pData = 0; } }
	void Serialize(TArchive& aArchive);
	int GetWidth() { return m_nWidth; }
	int GetDepth() { return m_nHeight; }
	void Zero() { memset(m_pData, 0, m_nCells); }
	bool Contains(int nX, int nY);
	int Index(int nX, int nY);
	unsigned char* GetData();
	int GetBytes();
};





inline bool TMap2DBit::Contains(int nX, int nY) // FUNCTION: SHH 0x10c9b6d0
{
	return (unsigned int)nX < (unsigned int)m_nWidth && (unsigned int)nY < (unsigned int)m_nHeight;
}



inline int TMap2DBit::Index(int nX, int nY) // FUNCTION: SHH 0x10c9b700
{
	ASSERT(Contains( nX, nY ));
	return nX * m_nHeight + nY;
}





inline unsigned char* TMap2DBit::GetData() // FUNCTION: SHH 0x10c9b760
{
	return m_pData;
}













inline int TMap2DBit::GetBytes() // FUNCTION: SHH 0x10c9b770
{
	return m_nCells;
}
#endif
