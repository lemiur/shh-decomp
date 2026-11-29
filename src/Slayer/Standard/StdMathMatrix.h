#ifndef STDMATHMATRIX_H
#define STDMATHMATRIX_H

#include "StdMathVector.h"
#include "StdArchive.h"

// Partial: the data members only (X360: standard\xbox360\stdmathmatrix_x360.hpp, stdmathmatrix.h).
struct TMatrix4 {
	TVector rx; /* +0x000 */
	TVector ry; /* +0x010 */
	TVector rz; /* +0x020 */
	TVector rl; /* +0x030 */
	TMatrix4() {}
	TMatrix4(bool bIdentity) { if (bIdentity) Identity(); }
	TMatrix4(const TMatrix4& src);
	bool operator==(const TMatrix4& src) const; // stdmathmatrix_x360.hpp:126
	bool operator!=(const TMatrix4& src) const; // stdmathmatrix_x360.hpp:140
	TVector& GetTranslation() { return rl; }
	const TVector& GetTranslation() const { return rl; }
	static const TMatrix4 IDENTITY;
	void Identity();
	static const TMatrix4 IDENTITY;
}; // sizeof 0x40

void Matrix4Transform(TVector* pDst, const TMatrix4* pMtx, const TVector* pSrc);
void Matrix4Inverse(TMatrix4* pResult, const TMatrix4* pMatrix);

struct TMatrix3
{
	TVector rx;
	TVector ry;
	TVector rz;
};

inline TArchive& operator<<(TArchive& archive, TMatrix3& matrix) // STUB: SHH 0x110201f0 // The event-map serializer has yet to emit this archive overload.
{
	archive.LabelBegin("TMatrix3");
	archive << matrix.rx << matrix.ry << matrix.rz;
	archive.LabelEnd();
	return archive;
}

#endif
