#ifndef STDMATHMATRIX_H
#define STDMATHMATRIX_H

#include "StdMathVector.h"

// Partial: the data members only (X360: standard\xbox360\stdmathmatrix_x360.hpp, stdmathmatrix.h).
struct TMatrix4 {
	TVector rx; /* +0x000 */
	TVector ry; /* +0x010 */
	TVector rz; /* +0x020 */
	TVector rl; /* +0x030 */
}; // sizeof 0x40

#endif
