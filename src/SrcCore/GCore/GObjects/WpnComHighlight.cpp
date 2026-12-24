#include "RenderAPI.h"
#include "XMLHeader.h"
#include "WpnComHighlight.h"
#include "TXMLPropertyFormatter.h"
#include "StdDynArray.hpp"
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "RndModel.hpp"
// flags: /D RND_EXTERNAL
// GLOBAL: SHH 0x11a984cc
TRGBA Visible(1.0f, 1.0f, 1.0f, 1.0f);
TRGBA Invisible(1.0f, 0.0f, 0.0f, 0.0f);






// Starts with the glow off. The glowing sub-mesh is called "Glow" unless the XML names another, and lights up
// when the player is within 370 units.
TWeaponComponentHighlight::TWeaponComponentHighlight() : m_fFadeDistance(370.0f), m_bWithinFadeDist(false), m_highlightMeshName("Glow"), m_meshIDX(0xffff), m_bOn(false), m_bUseGhosting(true), m_bUseTinting(false), m_bFirstTick(false), m_bLastState(false) // FUNCTION: SHH 0x1045ed60
{
}

// Nothing to release; the glow mesh belongs to the weapon's model.
TWeaponComponentHighlight::~TWeaponComponentHighlight() // FUNCTION: SHH 0x1045ee10
{
}

// Does nothing; the glow mesh is loaded with the weapon's model.
void TWeaponComponentHighlight::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045ee70
{

}

// Sets the fade times to 2.6 seconds and prepares the distance check. Always returns true.
bool TWeaponComponentHighlight::Init(IWeapon* owner) // FUNCTION: SHH 0x1045ee80
{
	m_FadeControl.Init(2.6f, 2.6f);
	m_fFadeDistanceSq = m_fFadeDistance * m_fFadeDistance;
	return TWeaponComponentBase::Init(owner);
}

// Finds the glow mesh in the model and hides it, unless the glow is already on.
void TWeaponComponentHighlight::InitInLevel() // FUNCTION: SHH 0x1045eee0
{
	m_fScale = 0.0f;
	if (!m_bOn)
	{
		m_bFirstTick = true;
	}
	if (m_bOn)
	{
		m_fScale = 1.0f;
	}
	CreateAssets();
	if (!m_bOn) { RemoveHighlight(); }
}

// Reads or writes the name of the sub-mesh that glows.
void TWeaponComponentHighlight::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045ef50
{
	f.XML_Attr("MeshName", m_highlightMeshName);
}

// Turns the glow on near the player and off farther away. Skipped while held, worn or invisible.
void TWeaponComponentHighlight::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1045ef80
{
	if (m_bFirstTick || (m_bUseTinting && !m_bOn))
	{
		RemoveHighlight();
		m_bLastState = m_bOn;
		m_bFirstTick = false;
	}

	if (GetOwner()->IsHeld() || GetOwner()->IsWearingAcessory() || !GetOwner()->IsVisible())
	{
		return;
	}

	if (!GetOwner()->GlowDisabled() && m_fFadeDistance > 0.0)
	{
		IObject* pPlayer = TGO::GetPlayer();
		if (pPlayer)
		{
			TVector vPlayerPos = pPlayer->Mtx_GetPosition();
			TVector vWeaponPos = GetOwner()->Mtx_GetPosition();
			TVector vDiff = vPlayerPos - vWeaponPos;
			double distSq = vDiff.LengthSquared();
			if (distSq < m_fFadeDistanceSq && !m_bWithinFadeDist)
			{
				m_bOn = true;
				m_bWithinFadeDist = true;
			}
			else if (distSq > m_fFadeDistanceSq && m_bWithinFadeDist)
			{
				m_bOn = false;
				m_bWithinFadeDist = false;
			}
		}
	}

	if (!m_bOn && m_bOn != m_bLastState && !m_bWithinFadeDist)
	{
		m_bAlreadyRemoved = false;
		FadeOff();
	}
	else if (!m_bOn && !m_FadeControl.IsRunning())
	{
		if (!m_bAlreadyRemoved)
		{
			RemoveHighlight();
			m_bAlreadyRemoved = true;
		}
		m_fFadeScale = 0.0f;
	}
	else if (m_bOn && (m_bOn != m_bLastState || m_bAlreadyRemoved))
	{
		m_bAlreadyRemoved = false;
		DisplayHighlight(false);
		FadeOn();
	}
	else
	{
		TickFade(params.elapsed);
	}

	if (m_FadeControl.IsRunning())
	{
		SetTint();
	}

	m_bLastState = m_bOn;
}



// Hides the glow at once when the weapon is equipped, packed, picked up or inspected, or for the glow-off
// action. The glow-on action shows it at once. The toggle action always means on and leaves the fade to Tick(),
// and the set-scale action sets its brightness from the float in actionData.
bool TWeaponComponentHighlight::BeginAction(const int actionToFulfill, void* actionData) // FUNCTION: SHH 0x1045f310
{
	switch (actionToFulfill)
	{
	case WEAPON_ACTION_EQUIP:
	case WEAPON_ACTION_PACK:
	case WEAPON_ACTION_PICKUP:
	case WEAPON_ACTION_GLOW_OFF:
	case WEAPON_ACTION_INSPECT:
		m_bOn = false;
		m_bLastState = m_bOn;
		RemoveHighlight();
		break;
	case WEAPON_ACTION_GLOW_ON:
		m_bOn = true;
		m_bLastState = m_bOn;
		DisplayHighlight(false);
		break;
	case WEAPON_ACTION_GLOW_TOGGLE:
		m_bOn = true;
		return true;
	case WEAPON_ACTION_GLOW_SET_SCALE:
		{
			float* pScale = static_cast<float*>(actionData);
			if (pScale)
			{
				m_fScale = *pScale;
			}
			return true;
		}
	}
	return TWeaponComponentBase::BeginAction(actionToFulfill, actionData);
}



// Ending the glow-on or inspect action shows the glow, while ending the glow-off action hides it again instead
// of bringing it back. Ending the toggle action lets Tick() turn the glow off, and ending the set-scale action
// restores full brightness.
bool TWeaponComponentHighlight::EndAction(const int actionToFinish) // FUNCTION: SHH 0x1045f3f0
{
	switch (actionToFinish)
	{
	case WEAPON_ACTION_GLOW_OFF:
		m_bOn = false;
		m_bLastState = m_bOn;
		RemoveHighlight();
		break;
	case WEAPON_ACTION_GLOW_ON:
	case WEAPON_ACTION_INSPECT:
		m_bOn = true;
		m_bLastState = m_bOn;
		DisplayHighlight(false);
		break;
	case WEAPON_ACTION_GLOW_TOGGLE:
		m_bOn = false;
		return true;
	case WEAPON_ACTION_GLOW_SET_SCALE:
		m_fScale = 1.0f;
		return true;
	}
	return TWeaponComponentBase::EndAction(actionToFinish);



}

// Looks up the glow mesh in the weapon's model. If it isn't there, the glow has no effect.
void TWeaponComponentHighlight::CreateAssets() // FUNCTION: SHH 0x1045f4b0
{
	m_meshIDX = 0xffff;
	if (!GetOwner()->m_meshLinks.Length())
	{
		if (!GetOwner()->Mesh() || !GetOwner()->Mesh()->m_pModel.IsResourceValid())
		{
			return;
		}
	}
	GetOwner()->Mesh()->m_pModel->GetMesh(m_highlightMeshName, m_meshIDX);
}


// Returns true only when asked if the weapon supports a glow, even if its model has no glow mesh.
bool TWeaponComponentHighlight::Question(eWeaponQuestions questionAsked, void* questionData) // FUNCTION: SHH 0x1045f580
{
	eWeaponQuestions shvQ = questionAsked;
	if (shvQ == WEAPON_QUESTION_SUPPORTS_GLOW)
	{
		return true;
	}

	return false;
}
// Shows the glow mesh at full brightness. bOneTick is not used.
void TWeaponComponentHighlight::DisplayHighlight(bool bOneTick) // FUNCTION: SHH 0x1045f5b0
{
	if (m_meshIDX != 0xffff)
	{
		if (!GetOwner()->m_meshLinks.Length())
		{
			if (!GetOwner()->Mesh() || !GetOwner()->Mesh()->m_pModel.IsResourceValid())
				return;
		}
		TRndRenderable* pRenderable = 0;
		if (!GetOwner()->m_meshLinks.Length())
		{
			pRenderable = GetOwner()->Mesh()->m_pModel->GetMesh(m_meshIDX);
		}
		else
		{
			pRenderable = GetOwner()->m_meshLinks[m_meshIDX].m_ref;
		}
		if (pRenderable && m_bUseGhosting)
		{
			pRenderable->ClearGhostingStateFlag();
		}
		m_fScale = 1.0f;
	}
}

// Hides the glow mesh and sets its brightness to 0.
void TWeaponComponentHighlight::RemoveHighlight() // FUNCTION: SHH 0x1045f730
{
	if (m_meshIDX != 0xffff)
	{
		if (!GetOwner()->m_meshLinks.Length())
		{
			if (!GetOwner()->Mesh() || !GetOwner()->Mesh()->m_pModel.IsResourceValid())
				return;
		}
		TRndRenderable* pRenderable = 0;
		if (!GetOwner()->m_meshLinks.Length())
		{
			pRenderable = GetOwner()->Mesh()->m_pModel->GetMesh(m_meshIDX);
		}
		else
		{
			pRenderable = GetOwner()->m_meshLinks[m_meshIDX].m_ref;
		}
		if (pRenderable && m_bUseGhosting)
		{
			pRenderable->SetGhostingStateFlag();
		}
		m_fScale = 0.0f;
	}
}



// Dims the glow mesh by the brightness set for the glow and by the running fade. Does nothing once the glow is
// off, so a fade-out is not visible: the mesh stays at full brightness until it is hidden. A brightness of
// exactly 0 isn't applied either.
void TWeaponComponentHighlight::SetTint() // FUNCTION: SHH 0x1045f8b0
{
	if (m_meshIDX != 0xffff)
	{
		if (!GetOwner()->m_meshLinks.Length())
		{
			if (!GetOwner()->Mesh() || !GetOwner()->Mesh()->m_pModel.IsResourceValid())
				return;
		}
		TRndRenderable* pMesh = 0;
		if (!GetOwner()->m_meshLinks.Length())
		{
			pMesh = GetOwner()->Mesh()->m_pModel->GetMesh(m_meshIDX);
		}
		else
		{
			pMesh = GetOwner()->m_meshLinks[m_meshIDX].m_ref;
		}
		TRGBA tint = Visible;
		float scale = m_fScale * m_fFadeScale;
		if (scale == 0.0 || !m_bOn)
			return;
		tint *= scale;
		tint.a = 1.0f;
		tint.Clamp();
		if (scale < 1.0)
		{
			pMesh->VisualHint_Tint(1.0f, tint, TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
		}
	}
}





// Starts fading the glow in, from zero to full brightness.
void TWeaponComponentHighlight::FadeOn() // FUNCTION: SHH 0x1045fb50
{
	m_FadeControl.SetOn();
	m_fFadeScale = 0.0f;
}
// Starts fading the glow out. SetTint() skips a glow that is off, so the fade itself can't be seen.
void TWeaponComponentHighlight::FadeOff() // FUNCTION: SHH 0x1045fb80
{
	m_FadeControl.SetOff();
	m_fFadeScale = 1.0f;
}
// Advances the running fade. Without one, the fade scale is 1 if the glow is on and 0 if it is off.
void TWeaponComponentHighlight::TickFade(float elapsed) // FUNCTION: SHH 0x1045fbb0
{
	if (m_bOn && m_FadeControl.IsOn() && m_FadeControl.IsRunning())
	{
		m_FadeControl.Tick(elapsed);
		m_fFadeScale = m_FadeControl.RampRatio();
	}
	else if (!m_bOn && m_FadeControl.IsOff() && m_FadeControl.IsRunning())
	{
		m_FadeControl.Tick(elapsed);
		m_fFadeScale = m_FadeControl.RampRatio();
		if (m_FadeControl.IsOn())
		{
			m_fFadeScale = 0.0f;
		}
	}
	else
	{
		m_fFadeScale = m_bOn ? 1.0f : 0.0f;
	}
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x10460470 ??_GTWeaponComponentHighlight@@UAEPAXI@Z
// FUNCTION: SHH 0x10460270 ??0TOnOffCycle@@QAE@XZ
// FUNCTION: SHH 0x10460350 ?XML_GetInstName@TWeaponComponentHighlight@@UBEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10460370 ?GetTypeInfo@TWeaponComponentHighlight@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104603a0 ?IsTypeOf@TWeaponComponentHighlight@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10460420 ?GetParentTypeInfo@TWeaponComponentHighlight@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10460450 ?GetTypeName@TWeaponComponentHighlight@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104604b0 ?Clamp@TRGBA@@QAEXXZ
// FUNCTION: SHH 0x10460630 ??XTRGBA@@QAEAAU0@M@Z
// FUNCTION: SHH 0x104606e0 ?VisualHint_Tint@TRndRenderable@@QAEXMABUTRGBA@@0_N@Z
