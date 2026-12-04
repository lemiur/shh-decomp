#include "WpnComHighlight.h"



















TWeaponComponentHighlight::TWeaponComponentHighlight() : m_fFadeDistance(370.0f), m_bWithinFadeDist(false), m_highlightMeshName("Glow"), m_meshIDX(0xffff), m_bOn(false), m_bUseGhosting(true), m_bUseTinting(false), m_bFirstTick(false), m_bLastState(false) // FUNCTION: SHH 0x1045ed60
{
}


TWeaponComponentHighlight::~TWeaponComponentHighlight() // FUNCTION: SHH 0x1045ee10
{
}


void TWeaponComponentHighlight::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045ee70
{

}


// bool TWeaponComponentHighlight::Init(IWeapon* owner) // STUB: SHH 0x1045ee80 // Needs the owning type declarations and the retail body.
// {



// }


// void TWeaponComponentHighlight::InitInLevel() // STUB: SHH 0x1045eee0 // Needs the owning type declarations and the retail body.
// {











// }


// void TWeaponComponentHighlight::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x1045ef50 // Needs the owning type declarations and the retail body.
// {
// }



// void TWeaponComponentHighlight::Tick(const TGTickParams& params) // STUB: SHH 0x1045ef80 // Needs the owning type declarations and the retail body.
// {



































































// }


// bool TWeaponComponentHighlight::BeginAction(const int actionToFulfill, void* actionData) // STUB: SHH 0x1045f310 // Needs the owning type declarations and the retail body.
// {

































// }


// bool TWeaponComponentHighlight::EndAction(const int actionToFinish) // STUB: SHH 0x1045f3f0 // Needs the owning type declarations and the retail body.
// {
























// }


// void TWeaponComponentHighlight::CreateAssets() // STUB: SHH 0x1045f4b0 // Needs the owning type declarations and the retail body.
// {










// }


bool TWeaponComponentHighlight::Question(eWeaponQuestions questionAsked, void* questionData) // STUB: SHH 0x1045f580 // The dispatch still differs in the switch selector slot and default branch.
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_SUPPORTS_GLOW:
		return true;
	default:
		return false;
	}
}

// void TWeaponComponentHighlight::DisplayHighlight(bool bOneTick) // STUB: SHH 0x1045f5b0 // Needs the owning type declarations and the retail body.
// {





















// }


// void TWeaponComponentHighlight::RemoveHighlight() // STUB: SHH 0x1045f730 // Needs the owning type declarations and the retail body.
// {



























// }


// void TWeaponComponentHighlight::SetTint() // STUB: SHH 0x1045f8b0 // Needs the owning type declarations and the retail body.
// {































// }

void TWeaponComponentHighlight::FadeOn() // FUNCTION: SHH 0x1045fb50
{
	m_FadeControl.SetOn();
	m_fFadeScale = 0.0f;
}

void TWeaponComponentHighlight::FadeOff() // FUNCTION: SHH 0x1045fb80
{
	m_FadeControl.SetOff();
	m_fFadeScale = 1.0f;
}

// void TWeaponComponentHighlight::TickFade(float elapsed) // STUB: SHH 0x1045fbb0 // Needs the owning type declarations and the retail body.
// {

















// }


// Compiler-generated in this object:
// FUNCTION: SHH 0x10460470 ??_GTWeaponComponentHighlight@@UAEPAXI@Z
// STUB: SHH 0x10460270 ??0TOnOffCycle@@QAE@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10460350 ?XML_GetInstName@TWeaponComponentHighlight@@UBEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10460370 ?GetTypeInfo@TWeaponComponentHighlight@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104603a0 ?IsTypeOf@TWeaponComponentHighlight@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10460420 ?GetParentTypeInfo@TWeaponComponentHighlight@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10460450 ?GetTypeName@TWeaponComponentHighlight@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x104604b0 ?Clamp@TRGBA@@QAEXXZ // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10460630 ??XTRGBA@@QAEAAU0@M@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x104606e0 ?VisualHint_Tint@TRndRenderable@@QAEXMABUTRGBA@@0_N@Z // Needs the corresponding declaration, inline body or caller.
