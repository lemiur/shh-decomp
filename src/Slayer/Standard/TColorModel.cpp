#include "TColorModel.h"
#include "StdArchive.h"
#include <exception>
// Starts as plain white.
TColorModel::TColorModel() // FUNCTION: SHH 0x100be030
{
	Clear(TColor::White());
}
// Nothing to release beyond the members.
TColorModel::~TColorModel() // FUNCTION: SHH 0x100be080
{
}
// Starts with a single color, given as red, green and blue from 0 to 1.
TColorModel::TColorModel(float fRed, float fGreen, float fBlue) // FUNCTION: SHH 0x100be090
{
	Set(fRed, fGreen, fBlue);
}
// Starts with a single color; its alpha is ignored.
TColorModel::TColorModel(const TColor& aColor) // FUNCTION: SHH 0x100be0f0
{
	Clear(aColor);
}

// Starts with a single color, given as floating point red, green and blue.
TColorModel::TColorModel(const TRGB& aColor) // FUNCTION: SHH 0x100be140
{
	Set(aColor);
}
// Starts with a single color, given as floating point values; its alpha is ignored.
TColorModel::TColorModel(const TRGBA& aColor) // FUNCTION: SHH 0x100be190
{
	Set(aColor);
}
// Replaces the whole gradient with a single color; its alpha is ignored.
void TColorModel::Set(const TColor& aColor) // FUNCTION: SHH 0x100be1e0
{
	Clear(aColor);
}

// Replaces the whole gradient with a single color, given as red, green and blue from 0 to 1.
void TColorModel::Set(float fRed, float fGreen, float fBlue) // FUNCTION: SHH 0x100be200
{
	Clear(TColor(TRGB(fRed, fGreen, fBlue)));
}
// Replaces the whole gradient with a single color in floating point form.
void TColorModel::Set(const TRGB& aColor) // FUNCTION: SHH 0x100be250
{
	Clear(TColor(aColor));
}
// Replaces the whole gradient with a single color in floating point form, without its alpha.
void TColorModel::Set(const TRGBA& aColor) // FUNCTION: SHH 0x100be280
{
	Clear(TColor(aColor));
}
// Replaces the gradient with one color at position 255 and sets the unused entries to white.
void TColorModel::Clear(const TColor& aColor) // FUNCTION: SHH 0x100be2b0
{
	m_nCount = 1;
	m_aColorList[0] = aColor;
	m_aColorList[0].a = 255;

	for (int i = 1; i < MAX_COLORS; ++i)
		m_aColorList[i] = TColor::White();

}
// Inserts a color at position aPos (0 to 255) if fewer than 6 are there. Always returns false.
bool TColorModel::Add(const TColor& rgbColor, const unsigned char aPos) // FUNCTION: SHH 0x100be310
{
	// The original reports failure even after inserting the color.
	bool bSuccess = false;
	if (m_nCount < MAX_COLORS)
	{
		int nIndex = -1;
		for (int i = 0; i < m_nCount; ++i)
		{
			if (m_aColorList[i].a > aPos)
			{
				nIndex = i;
				break;
			}
		}

		if (nIndex == -1)
			nIndex = m_nCount;
		else
		{
			for (int j = MAX_COLORS - 1; j > nIndex; --j)
				m_aColorList[j] = m_aColorList[j - 1];
		}

		m_aColorList[nIndex] = rgbColor;
		m_aColorList[nIndex].a = aPos;
		++m_nCount;
	}
	return bSuccess;




}
// Removes a color and moves later ones up. The count stays the same, so an unused white entry joins the end.
bool TColorModel::Delete(int nIndex) // FUNCTION: SHH 0x100be3e0
{
	// The original leaves m_nCount unchanged after shifting the colors.
	bool bSuccess = false;
	if (nIndex >= 0 && nIndex < m_nCount)
	{
		for (int i = nIndex; i < MAX_COLORS - 1; ++i)
			m_aColorList[i] = m_aColorList[i + 1];
		m_aColorList[MAX_COLORS - 1] = TColor::White();
		bSuccess = true;
	}
	return bSuccess;

}
// Reads color number nIndex, with its position as alpha. Returns false if there is no such color.
bool TColorModel::Get(int nIndex, TColor& aColor) const // FUNCTION: SHH 0x100be450
{
	bool bSuccess = false;
	if (nIndex >= 0 && nIndex < m_nCount)
	{
		aColor = m_aColorList[nIndex];
		bSuccess = true;
	}
	return bSuccess;
}
// Reads the color that lies exactly at position aPos (0 to 255). Returns false if there is none.
bool TColorModel::GetAt(unsigned char aPos, TColor& aColor) const // FUNCTION: SHH 0x100be490
{
	bool bSuccess = false;
	for (int i = 0; i < m_nCount; ++i)
	{
		if (aPos == m_aColorList[i].a)
		{
			aColor = m_aColorList[i];
			bSuccess = true;
			break;
		}
	}
	return bSuccess;
}
// Returns true if no color lies at this position yet. It does not check whether there is room for another.
bool TColorModel::CanAdd(unsigned char nIndex) // FUNCTION: SHH 0x100be4f0
{
	bool bSuccess = true;
	for (int i = 0; i < m_nCount; ++i)
	{
		if (m_aColorList[i].a == nIndex)
			bSuccess = false;
	}
	return bSuccess;


}

// Mixes the color at a position from 0 to 1. Outside the first and last color, the nearest one is used.
bool TColorModel::GetColorAt(float fPosition, TRGBA& rgbColor) // FUNCTION: SHH 0x100be540
{
	struct TInline
	{
		static void RGBLerp(TRGBA& dst, const TColor& c1, const TColor& c2, float weight) // FUNCTION: SHH 0x100be730
		{
			dst.r = c1.r * (1.0f / 255.0f) * (1.0f - weight) + c2.r * (1.0f / 255.0f) * weight;
			dst.g = c1.g * (1.0f / 255.0f) * (1.0f - weight) + c2.g * (1.0f / 255.0f) * weight;
			dst.b = c1.b * (1.0f / 255.0f) * (1.0f - weight) + c2.b * (1.0f / 255.0f) * weight;
		}
	};

	if (m_nCount == 1)
	{
		rgbColor.Set(m_aColorList[0]);
		rgbColor.a = 1.0f;
		return true;
	}

	int nKnotFirst = 0;
	bool bReturn = false;
	for (int ii = 0; ii < m_nCount; ++ii)
	{
		float fKnotTime = m_aColorList[ii].a * (1.0f / 255.0f);
		if (fKnotTime > fPosition)
		{
			if (ii == 0)
			{
				rgbColor = m_aColorList[ii];
				rgbColor.a = 1.0f;
			}
			else
			{
				float fPrevKnotTime = m_aColorList[ii - 1].a * (1.0f / 255.0f);
				float fRange = fKnotTime - fPrevKnotTime;
				float fDist = fPosition - fPrevKnotTime;
				float fPortion = fDist / fRange;

				TInline::RGBLerp(rgbColor, m_aColorList[ii - 1], m_aColorList[ii], fPortion);
				rgbColor.a = 1.0f;
			}
			bReturn = true;
			break;
		}
		else if (ii == m_nCount - 1)
		{
			rgbColor = m_aColorList[ii];
			rgbColor.a = 1.0f;
			bReturn = true;
			break;
		}
	}
	return bReturn;
}



// Returns true if both gradients have the same colors at the same positions.
bool TColorModel::operator==(const TColorModel& aColorModel) // FUNCTION: SHH 0x100be850
{
	bool bEqual = m_nCount == aColorModel.m_nCount;
	if (bEqual)
	{
		for (int i = 0; i < m_nCount; ++i)
		{
			if (m_aColorList[i] != aColorModel.m_aColorList[i])
			{
				bEqual = false;
				break;
			}
		}
	}
	return bEqual;


}
// Reads or writes the number of colors and then the colors in use.
TArchive& operator<<(TArchive& aArchive, TColorModel& aColorModel) // FUNCTION: SHH 0x100be8d0
{
	aArchive << aColorModel.m_nCount;
	for (int i = 0; i < aColorModel.m_nCount; ++i)
		aArchive << aColorModel.m_aColorList[i];

	return aArchive;



}
