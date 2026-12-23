#ifndef FXMODATTRIBUTE_H
#define FXMODATTRIBUTE_H

#include "TMinMax.h"
#include "TProperty.h"

struct TArchive;
struct TVector;
struct TVector2;
struct TRGB;
struct TRGBA;
// Timing of one modulator, packed in 16 bits: duration in the low 13 bits, loop mode in the top 3.
struct TFXModBehavior
{
private:
	unsigned short m_aBehavior;
public:
	TFXModBehavior() { m_aBehavior = 0; }
	unsigned short SetTime(int nMilliseconds) { m_aBehavior = static_cast<unsigned short>(nMilliseconds & 0x1FFF); return m_aBehavior; }
	unsigned short SetTime(float);
	unsigned short GetTimeMS() const { return m_aBehavior & 0x1FFF; }
	float GetTimeFloat() const;
	void Enable(unsigned short);
	unsigned short GetEnabled() const { return m_aBehavior & 0xE000; }
	unsigned short& GetBehavior() { return m_aBehavior; }
	void FixLeftover() { if (m_aBehavior == 0xFFFF) m_aBehavior = 0; }
};
// Links an attribute to one modulator, with its blend mode and timing. The effect's age is shared and static.
struct TFXModMapper : public TRefLinkBase
{
private:
	static float sm_fAge;
	static float sm_fNormalizedAge;
public:
	unsigned char m_bModIndex;
	unsigned char m_bBlendMode;
	TFXModBehavior m_aBehavior;
	TFXModMapper() : m_bModIndex(0), m_bBlendMode(0) {}

	virtual void Serialize(TArchive& aArchive);
	static void SetModAge(float fAge) { sm_fAge = fAge; }
	static float GetModAge() { return sm_fAge; }
	static void SetModNormalizedAge(float fNormalizedAge);
	static float GetModNormalizedAge() { return sm_fNormalizedAge; }

};
// A value range driven by up to three modulators. Without modulators the result is the maximum.
struct TFXModAttribute : public TMinMax
{
private:
	enum
	{
		MAX_MOD_MAPPERS = 3,
		MOD_MAP_COUNT_SHIFT = 4,
		MOD_MAP_COUNT_MASK = 0xF0,
		MOD_MAP_BLEND_MASK = 0x07
	};
	friend TArchive& operator<<(TArchive& aArchive, TFXModAttribute& V);
	TFXModMapper m_ModMapper[MAX_MOD_MAPPERS];
public:
	TFXModAttribute() {} // FUNCTION: SHH 0x10feae30
	TFXModAttribute(float max) { m_fMaximum = max; }
	TFXModAttribute(float, float);

	~TFXModAttribute() {}
	void operator=(float fValue) { SetAttribute(fValue, fValue); }

	void Serialize(TArchive& aArchive);
	void SetAttribute(float aMax, float aMin) { m_fMaximum = aMax; m_fMinimum = aMin; }
	bool AlwaysZero() const { return m_fMaximum == 0.0f && ModMapCount() == 0; }
	void SetMaximum(float val) { m_fMaximum = val; }
	void SetMinimum(float val) { m_fMinimum = val; }
	float GetMaximum() const { return m_fMaximum; }
	float GetMinimum() const { return m_fMinimum; }
	float& GetMaxField() { return m_fMaximum; }
	float& GetMinField() { return m_fMinimum; }
	int ModMapCount() const { return (m_ModMapper[0].m_bBlendMode & MOD_MAP_COUNT_MASK) >> MOD_MAP_COUNT_SHIFT; }
	int AddModMapper(unsigned char nModIndex, unsigned char nBlendMode, float fScaler);
	TFXModMapper* GetModMapper(int index);
	bool DeleteModMapper(int index);
	inline float Result() const { int nCount = ModMapCount(); if (nCount == 0) return m_fMaximum; return ComputeResult(nCount); }
protected:
	float ComputeResult(int nCount) const;

};
// Three modulated values for a vector such as an offset, rotation or scale.
struct TFXModVectorAttribute
{
	TFXModAttribute x;
	TFXModAttribute y;
	TFXModAttribute z;
	TFXModVectorAttribute() {} // FUNCTION: SHH 0x11013b80
	TFXModVectorAttribute(float, float, float);
	// Nothing to release beyond the three components.
	~TFXModVectorAttribute() {} // FUNCTION: SHH 0x11013c00
	void Set(float, float, float);
	void Set(const TVector&);
	void Result(TVector& vVector);
	void Serialize(TArchive& aArchive);
	void operator=(const TVector&);


};
// Three modulated values for a colour without alpha.
struct TFXModRGBAttribute
{
	TFXModAttribute r;
	TFXModAttribute g;
	TFXModAttribute b;
	TFXModRGBAttribute() {} // FUNCTION: SHH 0x11013c10
	TFXModRGBAttribute(float, float, float);
	// Nothing to release beyond the three colour channels.
	~TFXModRGBAttribute() {} // FUNCTION: SHH 0x11013c90
	void Result(TRGB& aColor);
	void Result(TRGBA& aColor);
	void Serialize(TArchive& aArchive);


};
// Two modulated values for texture coordinates, used for texture scrolling.
struct TFXModTexUVAttribute
{
	TFXModAttribute u;
	TFXModAttribute v;
	TFXModTexUVAttribute() {} // FUNCTION: SHH 0x11013ca0
	TFXModTexUVAttribute(float fU, float fV);

	~TFXModTexUVAttribute() {}
	void Set(float, float);
	void Result(TVector2& vVector);
	void Serialize(TArchive& aArchive);


};

TArchive& operator<<(TArchive& aArchive, TFXModAttribute& aAttribute);
TArchive& operator<<(TArchive& aArchive, TFXModVectorAttribute& aAttribute);
TArchive& operator<<(TArchive& aArchive, TFXModRGBAttribute& aAttribute);
TArchive& operator<<(TArchive& aArchive, TFXModTexUVAttribute& aAttribute);
// Four modulated values for a colour with alpha.
struct TFXModRGBAAttribute
{
	TFXModAttribute a;
	TFXModAttribute r;
	TFXModAttribute g;
	TFXModAttribute b;
	TFXModRGBAAttribute();
	TFXModRGBAAttribute(float, float, float, float);

	~TFXModRGBAAttribute();
	void Set(float, float, float, float);
	void Set(const TRGBA&);
	void AddModulator(unsigned char nModIndex, unsigned char nBlendMode);
	void Result(TRGBA& aColor);
	void Serialize(TArchive& aArchive);


};

TArchive& operator<<(TArchive& aArchive, TFXModRGBAAttribute& V);
// Sets the shared age, as a fraction of the lifetime, that the next attribute evaluations use.
inline void TFXModMapper::SetModNormalizedAge(float fNormalizedAge)
{
	sm_fNormalizedAge = fNormalizedAge;
}
// Starts with fixed U and V maximums and no modulators.
inline TFXModTexUVAttribute::TFXModTexUVAttribute(float fU, float fV)
	: u(fU), v(fV)
{
}

#endif
