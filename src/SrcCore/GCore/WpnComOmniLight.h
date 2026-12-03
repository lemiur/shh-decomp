#ifndef WPNCOMOMNILIGHT_H
#define WPNCOMOMNILIGHT_H

#include "GObjects/IWeapon.h"
#include "../../Slayer/Standard/StdColor.h"
#include "StdMathVector.h"

struct TRndPixelLight;
struct TGTickParams;
struct TXMLPropertyFormatter;

struct TWeaponComponentOmniLight : public TWeaponComponentBase {
	static const char* XML_GetName() { return "OmniLight"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // STUB: SHH 0x10442660
	RTTI_DECLARE(TWeaponComponentOmniLight, TWeaponComponentBase) // STUB: SHH 0x10442680 // STUB: SHH 0x104426b0 // STUB: SHH 0x10442730 // STUB: SHH 0x10442760
private:
	bool m_bOn; /* +0x010 */
	bool m_bFlicker; /* +0x011 */
	TRndPixelLight* m_omniLight; /* +0x014 */
	TRGB m_color; /* +0x018 */
	float m_brightness; /* +0x024 */
	float m_range; /* +0x028 */
	float m_innerDegrees; /* +0x02C */
	float m_outerDegrees; /* +0x030 */
	TVector m_offset; /* +0x040 */
public:
	TWeaponComponentOmniLight();
	virtual ~TWeaponComponentOmniLight();
	virtual bool Init(IWeapon* owner);
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
}; // sizeof 0x50

#endif
