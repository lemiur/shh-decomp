#include "RenderAPI.h"
#include "WpnComOmniLight.h"
#include <RndLight.hpp>
#include "TXMLPropertyFormatter.hpp"
#include "Scene/RndScene.h"
#include "GObjects/GO.h"
// include: c:\slayer\pc\slayer\engine\egraphics\scene
#include "VariableOperationNames.h"

// Makes the weapon shine in all directions. The light is off, white and has a range of 90 unless set otherwise.
// It is created in Init().
TWeaponComponentOmniLight::TWeaponComponentOmniLight() // FUNCTION: SHH 0x10465d80
	: m_bOn(false), m_bFlicker(false), m_omniLight(0), m_color(1.0f, 1.0f, 1.0f),
	  m_brightness(1.0f), m_range(90.0f), m_innerDegrees(100.0f), m_outerDegrees(180.0f)
{}

// Has the light deleted by the renderer.
TWeaponComponentOmniLight::~TWeaponComponentOmniLight() // FUNCTION: SHH 0x10465e40
{
	if (m_omniLight)
	{
		m_omniLight->MarkForDeletion();
		m_omniLight = 0;
	}
}
// Creates the light from the settings. Always returns true.
bool TWeaponComponentOmniLight::Init(IWeapon* owner) // FUNCTION: SHH 0x10465eb0
{
	TWeaponComponentBase::Init(owner);

	m_omniLight = new TRndPixelLight(RND_LIGHT_OMNI);
	m_omniLight->SetAttenuationType(RND_LIGHT_ATTENUATION_LINEAR, 1.0f);
	m_omniLight->SetColor(m_color * m_brightness);
	m_omniLight->SetRange(m_range);
	m_omniLight->SetInner(m_innerDegrees * 0.017453292f);
	m_omniLight->SetOuter(m_outerDegrees * 0.017453292f);

	return true;
}
// Does nothing, since the light is already complete after Init().
void TWeaponComponentOmniLight::InitInLevel() // FUNCTION: SHH 0x104660e0
{
}
// Moves the light with the weapon and draws it while it is on. A flickering light ignores the brightness.
void TWeaponComponentOmniLight::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104660f0
{


	TMatrix4 tmLight = GetOwner()->Mtx_GetWorld();


	tmLight.rl += m_offset;
	m_omniLight->SetMatrix(tmLight);

	if (m_bFlicker)
		m_omniLight->SetColor(m_color * (TGO::Rand(1.0f) * (1.0f - 0.8f) + 0.8f));

	float fColorSum = m_color.r + m_color.g + m_color.b;
	if (fColorSum != 0.0f && m_bOn)
		m_omniLight->AddToRenderList(TRndScene::GetDefaultWorldListID());
}
// Reads or writes the light's switch, flicker, color, brightness, range, cone angles and offset.
void TWeaponComponentOmniLight::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10466290
{
	f.XML_Attr("On", m_bOn);
	f.XML_Attr("Flicker", m_bFlicker);
	f.XML_Attr("ColorR", m_color.r);
	f.XML_Attr("ColorG", m_color.g);
	f.XML_Attr("ColorB", m_color.b);
	f.XML_Attr("Brightness", m_brightness);
	f.XML_Attr("Range", m_range);
	f.XML_Attr("InnerDeg", m_innerDegrees);
	f.XML_Attr("OuterDeg", m_outerDegrees);
	f.XML_Attr("OffsetX", m_offset.x);
	f.XML_Attr("OffsetY", m_offset.y);
	f.XML_Attr("OffsetZ", m_offset.z);
}
