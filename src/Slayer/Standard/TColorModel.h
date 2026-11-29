#ifndef TCOLOR_MODEL_H
#define TCOLOR_MODEL_H

#include "StdColor.h"

struct TColorModel
{
	TColorModel();
	TColorModel(float fRed, float fGreen, float fBlue);
	TColorModel(const TColor& aColor);
	TColorModel(const TRGB& aColor);
	TColorModel(const TRGBA& aColor);
	~TColorModel();

	void Set(float fRed, float fGreen, float fBlue);
	void Set(const TColor& aColor);
	void Set(const TRGB& aColor);
	void Set(const TRGBA& aColor);
	void Clear(const TColor& aColor);
	bool Add(const TColor& rgbColor, const unsigned char aPos);
	bool Delete(int nIndex);
	bool Get(int nIndex, TColor& aColor) const;
	bool GetAt(unsigned char aPos, TColor& aColor) const;
	TColor* GetColorList() { return m_aColorList; }
	void SetCount(int nCount) { m_nCount = nCount; }
	int Count() const { return m_nCount; }
	bool CanAdd(unsigned char nIndex);
	bool GetColorAt(float fPosition, TRGBA& rgbColor);
	bool operator==(const TColorModel& aColorModel);

private:
	friend TArchive& operator<<(TArchive& aArchive, TColorModel& aColorModel);

	enum { MAX_COLORS = 6 };
	TColor m_aColorList[MAX_COLORS];
	int m_nCount;
};

TArchive& operator<<(TArchive& aArchive, TColorModel& aColorModel);

#endif
