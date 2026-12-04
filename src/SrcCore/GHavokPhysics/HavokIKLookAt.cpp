#include "HavokIKLookAt.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
using namespace HavokAnimationAPI;




















THavokIKLookAt::THavokIKLookAt(void* skelInst) : TAnimationCallback(skelInst) // FUNCTION: SHH 0x10f90150

{
}





THavokIKLookAt::~THavokIKLookAt() // FUNCTION: SHH 0x10f90190
{
}




void THavokIKLookAt::SolveLookAtIK() // STUB: SHH 0x10f901d0
{
	// The skeleton pose and Havok solver setup declarations are unresolved.
}



























void THavokIKLookAt::Update(float Elapsed) // FUNCTION: SHH 0x10f904a0
{
	SolveLookAtIK();
}

// FUNCTION: SHH 0x10f90590 // Compiler-generated deleting destructor.

void hkVector4::setAdd4(const hkVector4& a, const hkVector4& b) // FUNCTION: SHH 0x10f90720
{
	m_quad.m128_f32[0] = a.m_quad.m128_f32[0] + b.m_quad.m128_f32[0];
	m_quad.m128_f32[1] = a.m_quad.m128_f32[1] + b.m_quad.m128_f32[1];
	m_quad.m128_f32[2] = a.m_quad.m128_f32[2] + b.m_quad.m128_f32[2];
	m_quad.m128_f32[3] = a.m_quad.m128_f32[3] + b.m_quad.m128_f32[3];
}

void hkVector4::setMul4(const hkVector4& a, const hkVector4& b) // FUNCTION: SHH 0x10f907d0
{
	m_quad.m128_f32[0] = a.m_quad.m128_f32[0] * b.m_quad.m128_f32[0];
	m_quad.m128_f32[1] = a.m_quad.m128_f32[1] * b.m_quad.m128_f32[1];
	m_quad.m128_f32[2] = a.m_quad.m128_f32[2] * b.m_quad.m128_f32[2];
	m_quad.m128_f32[3] = a.m_quad.m128_f32[3] * b.m_quad.m128_f32[3];
}

void hkVector4::addMul4(float r, const hkVector4& a) // FUNCTION: SHH 0x10f90880
{
	const float s = r;
	m_quad.m128_f32[0] += s * a.m_quad.m128_f32[0];
	m_quad.m128_f32[1] += s * a.m_quad.m128_f32[1];
	m_quad.m128_f32[2] += s * a.m_quad.m128_f32[2];
	m_quad.m128_f32[3] += s * a.m_quad.m128_f32[3];
}

void hkVector4::addMul4(const hkVector4& a, const hkVector4& b) // FUNCTION: SHH 0x10f90970
{
	m_quad.m128_f32[0] += a.m_quad.m128_f32[0] * b.m_quad.m128_f32[0];
	m_quad.m128_f32[1] += a.m_quad.m128_f32[1] * b.m_quad.m128_f32[1];
	m_quad.m128_f32[2] += a.m_quad.m128_f32[2] * b.m_quad.m128_f32[2];
	m_quad.m128_f32[3] += a.m_quad.m128_f32[3] * b.m_quad.m128_f32[3];
}

float hkVector4::dot3(const hkVector4& a) const // FUNCTION: SHH 0x10f90ce0
{
	return m_quad.m128_f32[0] * a.m_quad.m128_f32[0]
		+ m_quad.m128_f32[1] * a.m_quad.m128_f32[1]
		+ m_quad.m128_f32[2] * a.m_quad.m128_f32[2];
}
