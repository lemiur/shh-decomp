#include "tmap2d.h"
#include "StdArchive.h"
#include "StdMem_Track.h"
#include <string.h>

// flags: /O2 /Ob2



TMap2DBit::TMap2DBit() // FUNCTION: SHH 0x10c9b780
{
	m_nWidth = 0;
	m_nHeight = 0;
	m_nCells = 0;
	m_pData = 0;
}

TMap2DBit::TMap2DBit(int nWidth, int nHeight) // FUNCTION: SHH 0x10c9ba80
{
	m_nCells = 0;
	m_pData = 0;

	Init(nWidth, nHeight, false);
}

TMap2DBit::~TMap2DBit() // FUNCTION: SHH 0x10c9b7a0
{
	if (m_pData)
	{
		Mem_Free(m_pData);
	}
}

void TMap2DBit::Set(int nX, int nY, bool bSet) // FUNCTION: SHH 0x10c9b7c0
{
	int nIndex = Index(nX, nY);
	int nByte = nIndex / 8;
	int nMask = 1 << (nIndex % 8);

	if (bSet)
	{
		m_pData[nByte] |= nMask;
	}
	else
	{
		m_pData[nByte] &= ~nMask;
	}
}
bool TMap2DBit::Get(int nX, int nY) // FUNCTION: SHH 0x10c9b860
{
	int nIndex = Index(nX, nY);
	int nByte = nIndex / 8;
	int nMask = 1 << (nIndex % 8);
	unsigned char nValue = m_pData[nByte];
	bool bSet = (nMask & nValue) ? true : false;
	return bSet;
}
bool TMap2DBit::Init(int nWidth, int nHeight, bool bClear) // FUNCTION: SHH 0x10c9b8f0
{

	ASSERT(nWidth >= 0);
	ASSERT(nHeight >= 0);

	int nOldCells = m_nCells;
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_nCells = (nWidth * nHeight + 7) / 8;

	if (m_nCells)
	{
		if (bClear || m_nCells > nOldCells)
		{
			Free();
			m_pData = new unsigned char[m_nCells];
			if (m_pData)
				return true;
			return false;
		}
	}
	else
	{
		Free();
	}

	return m_pData ? true : false;
}

inline void TMap2DBit::Free()
{
	if (m_pData)
	{
		Mem_Free(m_pData);
		m_pData = 0;
	}
}

void TMap2DBit::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10c9ba10
{
	aArchive << m_nWidth;
	aArchive << m_nHeight;

	if (aArchive.IsReading())
	{
		Init(m_nWidth, m_nHeight, true);
	}

	aArchive.Serialize(GetData(), GetBytes());
}

void TMap2DBit::Zero()
{
	memset(m_pData, 0, m_nCells);
}
