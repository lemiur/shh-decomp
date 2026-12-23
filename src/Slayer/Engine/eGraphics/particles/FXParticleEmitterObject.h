#ifndef FXPARTICLEEMITTEROBJECT_H
#define FXPARTICLEEMITTEROBJECT_H

#include "FXParticleEmitter.h"

template <class T> struct TArray;
struct TString;
// Shapes of the volume that particles start in; eoRectangle is the box.
enum TFXParticleEmitterObjectType
{
	eoSphere = 0,
	eoPlane = 1,
	eoRectangle = 2,
	eoCylinder = 3,
	eoCone = 4
};
// Emits particles from a sphere, plane, box, cylinder or cone.
class TFXParticleEmitterObject : public TFXParticleEmitter
{
	unsigned int m_iObjectType;
	TFXModAttribute m_Width;
	TFXModAttribute m_Height;
	TFXModAttribute m_Depth;
	TVector m_Dims;
	float m_fTempVelocity;
	void CylinderShellEmission(TVector& vPoint, TVector& vDirection, float fRandom);
	void DiskEmission(TVector& vPoint, TVector& vDirection);
	void GenerateBox();
	void GeneratePlane();
	void GenerateSphere();
	void GenerateCylinder();
	static TArray<TString> m_strEmitterTypes;
	static TArray<TString> m_strLiveUntilUntriggerTypes;
public:
	TFXParticleEmitterObject();

	virtual ~TFXParticleEmitterObject();
	void SetGeometry(TFXParticleEmitterObjectType);
	void SetDimensions(TFXModAttribute, TFXModAttribute, TFXModAttribute);
	TFXParticleEmitterObjectType GetGeometry();
	void GetDimensions(TFXModAttribute& Width, TFXModAttribute& Height, TFXModAttribute& Depth);
	TFXModAttribute& GetWidth();
	TFXModAttribute& GetHeight();
	TFXModAttribute& GetDepth();
	virtual bool GetVector(TVector& aPosition, TVector& aVector);
	virtual void UpdateEmitter();
	virtual TVector* GetDims() { return &m_Dims; } // FUNCTION: SHH 0x10fee250
	virtual void Copy(TFXParticleEmitter* pSrcEmitter);
	virtual void Serialize(TArchive& aArchive);
	unsigned int GetObjectType();
	virtual void GetOptionsList(TOptionsList& aOptionsList);
	void GetEmitterOptionsList(TOptionsList& aOptionsList);
	void GetFlagOptionsList(TOptionsList& aOptionsList);
	void GetVelocityOptionsList(TOptionsList& aOptionsList);



};
// Sets the size of the emitting volume; it takes effect at the next UpdateEmitter.
inline void TFXParticleEmitterObject::SetDimensions(TFXModAttribute Width, TFXModAttribute Height, TFXModAttribute Depth) // FUNCTION: SHH 0x10ff70c0
{
	m_Width = Width;
	m_Height = Height;
	m_Depth = Depth;
}
// Copies out the size settings of the emitting volume, with their modulators.
inline void TFXParticleEmitterObject::GetDimensions(TFXModAttribute& Width, TFXModAttribute& Height, TFXModAttribute& Depth) // FUNCTION: SHH 0x10ff7280
{
	Width = m_Width;
	Height = m_Height;
	Depth = m_Depth;
}

#endif
