#ifndef STDMATHVECTOR_H
#define STDMATHVECTOR_H

// Partial: the data members only. The X360 PDB records the class in standard\xbox360\stdmathvector_x360.hpp;
// the PC file's name is not known. The PC layout aligns it to 16 bytes (IObject::m_matrix and m_velocity).
__declspec(align(16)) struct TVector {
	float x; /* +0x000 */
	float y; /* +0x004 */
	float z; /* +0x008 */
	float pad; /* +0x00C */
}; // sizeof 0x10

#endif
