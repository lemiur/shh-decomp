#ifndef RNDCOLOR_H
#define RNDCOLOR_H
#include "../../Standard/StdColor.h"
struct TRGBA;
struct TRGB;
struct TColor;
#include <exception>
struct __declspec(align(16)) TRndColor
{
	float r;
	float g;
	float b;
	float a;
};

struct TRndColorConvert : public TRndColor
{
	TRndColorConvert(const float cr, const float cg, const float cb, const float ca);
	TRndColorConvert(const TRGBA& col);
	TRndColorConvert(const TRGB& col) { r = col.r; g = col.g; b = col.b; a = 1.0f; } // rndcolor.h:24
	TRndColorConvert(const TColor& col);
	TRndColorConvert(const float* pColStream);
	TRndColorConvert(const unsigned char* pColStream);
	TRndColorConvert();
};

inline TRndColorConvert::TRndColorConvert(const float* pColStream)
{
	r = pColStream[0];
	g = pColStream[1];
	b = pColStream[2];
	a = pColStream[3];
}

inline TRndColorConvert::TRndColorConvert(const float cr, const float cg, const float cb, const float ca)
{
	r = cr;
	g = cg;
	b = cb;
	a = ca;
}

inline TRndColorConvert::TRndColorConvert(const TRGBA& col)
{
	r = col.r;
	g = col.g;
	b = col.b;
	a = col.a;
}

#endif
