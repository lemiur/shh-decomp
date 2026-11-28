#ifndef STDMATHVECTOR_H
#define STDMATHVECTOR_H

// Partial: the data members only. The X360 PDB records the class in standard\xbox360\stdmathvector_x360.hpp;
// the PC file's name is not known. The PC layout aligns it to 16 bytes (IObject::m_matrix and m_velocity).
__declspec(align(16)) struct TVector {
	float x; /* +0x000 */
	float y; /* +0x004 */
	float z; /* +0x008 */
	float pad; /* +0x00C */
	void Set(float _x, float _y, float _z) { x = _x; y = _y; z = _z; } // emitted out of line at 0x1007b9a0
	TVector operator+(const TVector& pSrc) const; // stdmathvector_x360.hpp:109
	TVector operator-(const TVector& pSrc) const; // stdmathvector_x360.hpp:115
	TVector operator%(const TVector& p2) const; // stdmathvector_x360.hpp:178
	void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } // stdmathvector_x360.hpp:196, emitted out of line at 0x1007b9d0
	float Normalize(); // stdmathvector_x360.hpp:228
}; // sizeof 0x10

#endif
