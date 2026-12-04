#include "ICharacter.h"
#include "StdDynArray.hpp"
#include "IStreamedCinematicManager.h"
#include "ICharacterProfile.h"
// A completed sequence with this flag keeps its final alpha while it is the newest sequence.
static const unsigned int FADE_SEQUENCE_HOLD_FINAL = 0x1;

// The first script interpolation channel scales the render alpha.
static const int SCRIPT_INTERP_ALPHA = 0;
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokCharacterPhysics.h"
























void ICharacter::ElapseRenderAlpha(float elapsed) // FUNCTION: SHH 0x10576ee0
{
	for (int i = m_dFadeSequence.Length() - 1; i >= 0; --i)
	{
		TFadeSequence& sequence = m_dFadeSequence.At(i);
		sequence.elapsed += elapsed;
		if (sequence.elapsed >= sequence.total)
		{
			if (!(sequence.flags & FADE_SEQUENCE_HOLD_FINAL))
			{
				m_dFadeSequence.Remove(i);
				continue;
			}
			if (i != m_dFadeSequence.Length() - 1)
			{
				m_dFadeSequence.Remove(i);
				continue;
			}
			sequence.elapsed = sequence.total;
		}
	}


}
float ICharacter::QueryRenderAlpha(bool applyNearFade) // STUB: SHH 0x10576fc0 // The fade interpolation locals still occupy different stack slots.
{
	m_ambient.a = 1.0f;
	float alpha = IObject::QueryRenderAlpha(applyNearFade);
	for (int i = m_dFadeSequence.Length() - 1; i >= 0; --i)
	{
		const TFadeSequence& sequence = m_dFadeSequence.At(i);
		float elapsedFraction = sequence.elapsed / sequence.total;
		float fadeAlpha = sequence.from + (sequence.to - sequence.from) * elapsedFraction;
		if (fadeAlpha < alpha)
		{
			alpha *= fadeAlpha;
		}
	}
	return alpha * m_scriptInterpCurrent[SCRIPT_INTERP_ALPHA];







}

float ICharacter::Render_ComputeAlphaFadeDistance(const TMatrix4& cameraMatrix) // FUNCTION: SHH 0x105770c0
{
	const float fadeOpacity = m_fadeOpacity;
	return fadeOpacity;
}
void ICharacter::Render_InitiateFadeSequence(float from, float to, float duration, unsigned int flags) // FUNCTION: SHH 0x105770e0
{
	TFadeSequence sequence;
	sequence.elapsed = 0.0f;
	sequence.total = duration;
	sequence.from = from;
	sequence.to = to;
	sequence.flags = flags;
	m_dFadeSequence.Add(sequence);
}

TVector ICharacter::Render_GetOffset() // FUNCTION: SHH 0x10577140
{
	if (IStreamedCinematicManager::IsStreamingCinePlaying())
	{
		return TVector(0.0f, 0.0f, 0.0f);
	}




	TVector unk1 = m_renderOffsetPosition + m_idleOffsetPositionCurrent + m_PhysicsOffset;
	return unk1;
}
TVector ICharacter::Render_GetPosition() // FUNCTION: SHH 0x10577200
{
	return Mtx_GetPosition() + Render_GetOffset();
}




// void ICharacter::Render_Debug(const TDebugDrawOptions& options) // STUB: SHH 0x10577240 // Needs the retail control flow and member operations.
// {









































































































































































































































































































































































































































































































































































































// }

static void L_Toward0(float& x, float& delta) // static: not in the PC map
{
	// statement

	// statement

	// statement













	// statement

	// statement

	// statement
	// statement



	// statement
	// statement



}

// void ICharacter::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // STUB: SHH 0x1057c1e0 // Needs the retail control flow and member operations.
// {








































// }


void ICharacter::Mtx_SetWorldNoInterp(const TMatrix4& input, bool UpdateProxy) // FUNCTION: SHH 0x1057c4e0
{
	IObject::Mtx_SetWorld(input, true);

	if (UpdateProxy && m_physicsRep && m_physicsRep->GetCharacterProxy())
	{
		m_physicsRep->GetCharacterProxy()->UpdatePosition(Mtx_GetPosition());
	}
}


void ICharacter::Mtx_SnapInterpolation() // FUNCTION: SHH 0x1057c550
{
	m_renderOffsetPosition.Set(0.0f, 0.0f, 0.0f);



}



// void ICharacter::MarkUnloadedStreamingModel() // STUB: SHH 0x1057c5a0 // Needs the retail control flow and member operations.
// {




























// }

// void ICharacter::RenderSetup(const TGTickParams& params) // STUB: SHH 0x1057c8b0 // Needs the retail control flow and member operations.
// {
































































// }
// FUNCTION: SHH 0x1057e760 ?Add@?$TArray@UTFadeSequence@ICharacter@@@@QAEHABUTFadeSequence@ICharacter@@@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057e900 ?Remove@?$TArray@UTFadeSequence@ICharacter@@@@QAE_NH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057e970 ?Erase@?$TArray@UTFadeSequence@ICharacter@@@@QAEXPAUTFadeSequence@ICharacter@@0@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ea90 ?Expand@?$TArray@UTFadeSequence@ICharacter@@@@AAEXH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057eb30 ?MoveToNewBuffer@?$TArray@UTFadeSequence@ICharacter@@@@AAEXXZ // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ec20 ?SetAllocLength@?$TArray@UTFadeSequence@ICharacter@@@@QAEXH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ee80 ?Allocate@?$TArray@UTFadeSequence@ICharacter@@@@CAPAUTFadeSequence@ICharacter@@H@Z // Needs a retail caller with access to the protected TFadeSequence type.

TActiveProfilerGuard::~TActiveProfilerGuard() { m_pCharacter->m_profile->End(m_type); } // FUNCTION: SHH 0x1057e730
