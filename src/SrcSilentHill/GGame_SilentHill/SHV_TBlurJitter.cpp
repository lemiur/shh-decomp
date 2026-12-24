#include "RenderAPI.h"
#include "SHV_TBlurJitter.h"
#include "IObject.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "Geometry/rndModel.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/WpnComHighlight.h"
#include "StdMathTrig.h"
#include <math.h>
// flags: /D RND_EXTERNAL


















// A highlight that makes an object pulse in a golden tint, such as the objects at a point of an investigation.
// It also asks for motion blur, but the renderer does not draw any. Starts without an object.
TBlurJitter::TBlurJitter() // FUNCTION: SHH 0x10df0cf0
	: m_pIMesh(0), m_pTGMMesh(0), m_OrientationMtx(true), m_bOrientToCamera(true),
	  m_AxisDepth(2.0f, 2.0f, 2.0f), m_bDoNotTint(false), m_bUseWeaponGlow(false), m_bUseWeaponGlowTint(false)
{
}
void TBlurJitter::Reset() // FUNCTION: SHH 0x10df0da0
{
	m_pIMesh = 0;
	m_pTGMMesh = 0;
}
// Starts the pulse on the current mesh: 2.6 seconds on, 2.6 seconds off. Can switch on a weapon's own glow.
void TBlurJitter::Start() // FUNCTION: SHH 0x10df0dc0
{
	TGMMesh* pTGMMesh = GetTGMMesh();

	if (pTGMMesh && pTGMMesh->m_pModel.IsPtrValid())
	{
		pTGMMesh->m_pModel->EnableMotionBlur();

		m_BlurOnOff.Init(2.6f, 2.6f);
	}


	if (m_pIMesh)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pIMesh);
		if ((m_bUseWeaponGlow || m_bUseWeaponGlowTint) && pWeapon && !pWeapon->GlowDisabled() && pWeapon->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_SUPPORTS_GLOW, 0))
		{
			if (m_bUseWeaponGlow)
				pWeapon->BeginAction(WEAPON_ACTION_GLOW_TOGGLE, 0);

			if (m_bUseWeaponGlowTint)
			{
				TWpnComMsgSetHighlightScale glowscalemsg;
				glowscalemsg.fScale = 0.0f;
				pWeapon->BeginAction(WEAPON_ACTION_GLOW_SET_SCALE, &glowscalemsg);
			}
			m_bDoNotTint = true;
		}
	}
}
// Ends the highlight on one object, then goes back to the object or mesh that was set before.
void TBlurJitter::Stop(IObject* pIMesh) // FUNCTION: SHH 0x10df0f30
{
	IObject* pOldIMesh = m_pIMesh;
	TGMMesh* pOldTGMMesh = m_pTGMMesh;
	m_pIMesh = pIMesh;
	m_pTGMMesh = 0;
	Stop();
	m_pIMesh = pOldIMesh; m_pTGMMesh = pOldTGMMesh;
}
// Ends the highlight on one mesh, then goes back to the object or mesh that was set before.
void TBlurJitter::Stop(TGMMesh* pTGMMesh) // FUNCTION: SHH 0x10df0f80
{
	IObject* pOldIMesh = m_pIMesh;
	TGMMesh* pOldTGMMesh = m_pTGMMesh;
	m_pTGMMesh = pTGMMesh;
	m_pIMesh = 0;
	Stop();
	m_pIMesh = pOldIMesh; m_pTGMMesh = pOldTGMMesh;
}
// Ends the highlight on the current mesh, along with any weapon glow it switched on, and lets the mesh go.
void TBlurJitter::Stop() // FUNCTION: SHH 0x10df0fd0
{
	if (m_pIMesh)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pIMesh);
		if ((m_bUseWeaponGlow || m_bUseWeaponGlowTint) && pWeapon && !pWeapon->GlowDisabled() && pWeapon->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_SUPPORTS_GLOW, 0))
		{
			if (m_bUseWeaponGlow)
				pWeapon->EndAction(WEAPON_ACTION_GLOW_TOGGLE);
			if (m_bUseWeaponGlowTint)
				pWeapon->EndAction(WEAPON_ACTION_GLOW_SET_SCALE);
			m_bDoNotTint = false;
		}
	}



	TGMMesh* pTGMMesh = GetTGMMesh();

	if (pTGMMesh && pTGMMesh->m_pModel.IsPtrValid())
	{
		pTGMMesh->m_pModel->DisableMotionBlur();
	}
	m_pIMesh = 0;
	m_pTGMMesh = 0;
}
// Returns true if the highlight was given this object.
bool TBlurJitter::IsManagingMesh(IObject* pIMesh) // FUNCTION: SHH 0x10df1110
{
	return m_pIMesh == pIMesh;
}
// Returns true if the highlight was given this mesh, or an object that uses it.
bool TBlurJitter::IsManagingMesh(TGMMesh* pTGMMesh) // FUNCTION: SHH 0x10df1130
{
	return m_pTGMMesh == pTGMMesh || (m_pIMesh && m_pIMesh->Mesh() == pTGMMesh);
}
// Returns true if there is a mesh to highlight.
bool TBlurJitter::IsRunning() // FUNCTION: SHH 0x10df1180
{
	return GetTGMMesh() != 0;
}
// Moves the pulse on and applies the golden tint: faint in the off time, brighter and back in the on time.
void TBlurJitter::Tick(float fElapsed) // FUNCTION: SHH 0x10df11a0
{
	TGMMesh* pTGMMesh = GetTGMMesh();

	if (!pTGMMesh || !pTGMMesh->m_pModel.IsResourceValid())
		return;

	bool bBlurOn = (m_BlurOnOff.Tick(fElapsed) == TOnOffCycle::STATE_ON);

	float fPulseScale = 0.42f;
	float fNormalizedPulse = 0.0f;
	if (bBlurOn)
	{
		float fBlurTimeRatio = m_BlurOnOff.CurrentRatio();
		float fRemainder = 1.0 - fPulseScale;
		fNormalizedPulse = sinf(fBlurTimeRatio * 3.1415927f);
		fPulseScale += fRemainder * fNormalizedPulse;
		fPulseScale = MClamp(fPulseScale, 0.0f, 1.0f);
	}

	if (m_bDoNotTint && (m_bUseWeaponGlow || m_bUseWeaponGlowTint))
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pIMesh);
		if (pWeapon && !pWeapon->GlowDisabled() && m_bUseWeaponGlowTint)
		{
			TWpnComMsgSetHighlightScale glowscalemsg;
			glowscalemsg.fScale = 1.0 - m_BlurOnOff.RampRatio();
			pWeapon->BeginAction(WEAPON_ACTION_GLOW_SET_SCALE, &glowscalemsg);
		}
	}

	TRGBA colorGold(1.0f, 1.0f, 1.0f, 1.0f);
	colorGold.r += fPulseScale * 0.95f;
	colorGold.g += fPulseScale * 0.75f;
	if (!m_bDoNotTint)
	{
		pTGMMesh->m_pModel->VisualHint_Tint(1.0f, colorGold, TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
	}



































}


// Returns the mesh of the object, or the mesh that was given directly if there is no object.
TGMMesh* TBlurJitter::GetTGMMesh() // FUNCTION: SHH 0x10df1490
{
	TGMMesh* pTGMMesh = 0;

	if (m_pIMesh)
		pTGMMesh = m_pIMesh->Mesh();
	else
		pTGMMesh = m_pTGMMesh;
	return pTGMMesh;
}
