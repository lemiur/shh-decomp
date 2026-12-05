#include "WpnComHighlight.h"
#include "TXMLPropertyFormatter.h"
#include "StdDynArray.hpp"
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"

// GLOBAL: SHH 0x11a984cc
TRGBA Visible;











TWeaponComponentHighlight::TWeaponComponentHighlight() : m_fFadeDistance(370.0f), m_bWithinFadeDist(false), m_highlightMeshName("Glow"), m_meshIDX(0xffff), m_bOn(false), m_bUseGhosting(true), m_bUseTinting(false), m_bFirstTick(false), m_bLastState(false) // FUNCTION: SHH 0x1045ed60
{
}


TWeaponComponentHighlight::~TWeaponComponentHighlight() // FUNCTION: SHH 0x1045ee10
{
}


void TWeaponComponentHighlight::PreCache(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045ee70
{

}


bool TWeaponComponentHighlight::Init(IWeapon* owner) // FUNCTION: SHH 0x1045ee80
{
	m_FadeControl.Init(2.6f, 2.6f);
	m_fFadeDistanceSq = m_fFadeDistance * m_fFadeDistance;
	return TWeaponComponentBase::Init(owner);
}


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


void TWeaponComponentHighlight::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1045ef50
{
	f.XML_Attr("MeshName", m_highlightMeshName);
}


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


void TWeaponComponentHighlight::CreateAssets() // STUB: SHH 0x1045f4b0 // Blocked by TResource::IsResourceValid inline (4-byte reserve; conflicts with IUVScrollControl::Tick)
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



bool TWeaponComponentHighlight::Question(eWeaponQuestions questionAsked, void* questionData) // STUB: SHH 0x1045f580
{
	switch (questionAsked)
	{
	case WEAPON_QUESTION_SUPPORTS_GLOW:
		return true;
	default:
		return false;
	}
}

void TWeaponComponentHighlight::DisplayHighlight(bool bOneTick) // STUB: SHH 0x1045f5b0 // Blocked by TResource::IsResourceValid inline (4-byte reserve)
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


void TWeaponComponentHighlight::RemoveHighlight() // STUB: SHH 0x1045f730 // Blocked by TResource::IsResourceValid inline (4-byte reserve)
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






void TWeaponComponentHighlight::SetTint() // STUB: SHH 0x1045f8b0 // Blocked by TResource::IsResourceValid inline (4-byte reserve)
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
// STUB: SHH 0x104606e0 ?VisualHint_Tint@TRndRenderable@@QAEXMABUTRGBA@@0_N@Z // 224/224: ~TRndVisualHint access (public vs protected) in unwind funclet.
