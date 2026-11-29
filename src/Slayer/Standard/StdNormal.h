#ifndef STDNORMAL_H
#define STDNORMAL_H

struct TVector;

struct TRFNormal
{
	unsigned char x;
	unsigned char y;
	unsigned char z;
	unsigned char w;

	TRFNormal() {}
	TRFNormal(const TVector& src);
	unsigned char F2I(float f);
	operator TVector() const;
	void Set(float x, float y, float z);
	void Set(const TVector& src);
};

#endif
