#ifndef STDMATHMATRIX_H
#define STDMATHMATRIX_H

#include "StdMathVector.h"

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
	void Identity();
}; // sizeof 0x40

void Matrix4Transform(TVector* pDst, const TMatrix4* pMtx, const TVector* pSrc);

#endif
