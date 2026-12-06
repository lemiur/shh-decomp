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
#include "ICameraControl.h"
#include "ICharacterPhysics.h"
#include "GO.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
inline TActiveProfilerGuard::TActiveProfilerGuard(ICharacter* pCharacter, EActiveCharacterProfiler type) { m_pCharacter = pCharacter; m_type = type; m_pCharacter->m_profile->Begin(m_type); }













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
float ICharacter::QueryRenderAlpha(bool applyNearFade) // FUNCTION: SHH 0x10576fc0
{
	m_ambient.a = 1.0f;
	float alpha = IObject::QueryRenderAlpha(applyNearFade);
	for (int i = m_dFadeSequence.Length() - 1; i >= 0; --i)
	{
		const TFadeSequence& sequence = m_dFadeSequence.At(i);
		float elapsedFraction = sequence.elapsed / sequence.total;
		float a = sequence.from + (sequence.to - sequence.from) * elapsedFraction;
		if (a < alpha)
		{
			alpha *= a;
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

static void L_Toward0(float& x, float& delta) // FUNCTION: SHH 0x1057c3b0 static L_Toward0
{
	if (x > 0.0f)
	{
		if (delta > 0.0f)
		{
			if (delta < x)
			{
				x -= delta;
				delta = 0.0f;
			}
			else
			{
				delta -= x;
				x = 0.0f;
			}
		}
	}
	else if (delta < 0.0f)
	{
		if (delta > x)
		{
			x -= delta;
			delta = 0.0f;
		}
		else
		{
			delta -= x;
			x = 0.0f;
		}
	}
}




void ICharacter::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1057c1e0
{
	if (IStandard->base.pIF->pStaticParams && TGO::GetPlayer() == this && Cine_IsPlaying())
	{
		Mtx_SetWorldNoInterp(input, true);
		SetVelocity(TVector(0.0f, 0.0f, 0.0f));
		return;
	}
	TVector oldPos = Mtx_GetPosition();
	IObject::Mtx_SetWorld(input, true);
	if (m_pMesh->IsAHOActive() && m_physicsRep && m_physicsRep->GetCharacterProxy())
	{
		m_physicsRep->GetCharacterProxy()->UpdatePosition(Mtx_GetPosition());
	}
	TVector delta = Mtx_GetPosition() - oldPos;
	if (!m_beingMovedByParent)
	{
		L_Toward0(delta.x, m_animationTranslationLastApplied.x);
		L_Toward0(delta.y, m_animationTranslationLastApplied.y);
		L_Toward0(delta.z, m_animationTranslationLastApplied.z);
		m_renderOffsetPosition -= delta;
	}
	else
	{
		m_parentMovement += delta;
	}
}


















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



void ICharacter::MarkUnloadedStreamingModel() // STUB: SHH 0x1057c5a0
{
	TMatrix4 CylMat;
	CylMat.Identity();
	const TVector& pos = Render_GetPosition();
	CylMat.rl = pos;
	float height = (float)pBaseInformation->m_characterBoundDefaultHeight;
	TVector vHalfHeight(0.0f, height, 0.0f);
	// Original quirk (R36): top/bottom positions computed and unused (kept by /Od).
	TVector vTop = Render_GetPosition() + vHalfHeight;
	TVector vBot = Render_GetPosition() - vHalfHeight;
	TRnd3DPrim::Cylinder(CylMat, (float)pBaseInformation->m_characterBoundDefaultRadius, (float)pBaseInformation->m_characterBoundDefaultHeight, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 4, 8, true, false, TRndScene::GetDefaultWorldListID());
	if (TGO::GetCamera())
	{
		IObject* pCamObj = TGO::GetCamera();
		ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
		const char* pName = pBaseInformation->m_ScriptName;
		if (pCam && pCam->GetRenderCamera() && (CylMat.rl - pCam->Mtx_GetPosition()).LengthSquared() < 15625.0)
		{
			TRndFont::DebugText3D(pCam->GetRenderCamera(), 1, &pName, Render_GetPosition() + vHalfHeight, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
	}
}










// void ICharacter::RenderSetup(const TGTickParams& params) // STUB: SHH 0x1057c8b0 // Body matches 100% (1645/1645) when TActiveProfilerGuard ctor is inline, but calling TRndRenderable::VisualHint_Tint(TRGB) emits TRndVisualHint/TRndVisualHint_Tint vtables whose Duplicate/~TRndVisualHint are public instead of protected in RndVisualHint.h (R13).
/*
void ICharacter::RenderSetup(const TGTickParams& params)
{
	if (!m_pMesh->m_pModel.IsPtrValid())
		return;
	if (m_pMesh->m_pModel.CanBeStreamed() && !m_pMesh->m_pModel.IsLoaded())
		MarkUnloadedStreamingModel();
	m_headtrackmgr.RenderSetup();
	float alpha = QueryRenderAlpha(!m_disallowNearFade);
	ElapseRenderAlpha(params.elapsed);
	if (m_pMesh->m_pModel.IsResourceValid())
	{
		if (IStandard->base.pIF->pDynamicParams->conRenderOptions.wire)
		{
			m_pMesh->m_pModel->VisualHint_Tint(1.0f, TRGB(0.0f, 0.0f, 0.0f), TRGB(1.0f, 1.0f, 0.5f), false);
		}
		else if (m_dFadeSequence.Length() || alpha < 1.0f)
		{
			m_pMesh->m_pModel->VisualHint_Tint(alpha, TRGB(1.0f, 1.0f, 1.0f), TRGB(m_ambient), false);
		}
	}
	TActiveProfilerGuard prof(this, ACTIVEPROF_RENDER);
	if (PlayingCinematic())
		return;
	if (m_pPhysicsControl && m_pPhysicsControl->WantRenderFixup())
	{
		TMatrix4 charTM(Mtx_GetWorld());
		m_pPhysicsControl->DoRenderFixup(charTM);
		m_pMesh->Update_Base(charTM, 0.0f, Mtx_GetScale(), m_vRndBoundOffset);
	}
	else
	{
		TVector offset = Render_GetOffset();
		if (offset.IsZero())
		{
			m_pMesh->Update_Base(Mtx_GetWorld(), params.elapsed, Mtx_GetScale(), m_vRndBoundOffset);
		}
		else
		{
			TMatrix4 charTM(Mtx_GetWorld());
			charTM.rl += offset;
			m_pMesh->Update_Base(charTM, params.elapsed, Mtx_GetScale(), m_vRndBoundOffset);
		}
	}
}
*/























// FUNCTION: SHH 0x1057e760 ?Add@?$TArray@UTFadeSequence@ICharacter@@@@QAEHABUTFadeSequence@ICharacter@@@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057e900 ?Remove@?$TArray@UTFadeSequence@ICharacter@@@@QAE_NH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057e970 ?Erase@?$TArray@UTFadeSequence@ICharacter@@@@QAEXPAUTFadeSequence@ICharacter@@0@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ea90 ?Expand@?$TArray@UTFadeSequence@ICharacter@@@@AAEXH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057eb30 ?MoveToNewBuffer@?$TArray@UTFadeSequence@ICharacter@@@@AAEXXZ // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ec20 ?SetAllocLength@?$TArray@UTFadeSequence@ICharacter@@@@QAEXH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ee80 ?Allocate@?$TArray@UTFadeSequence@ICharacter@@@@CAPAUTFadeSequence@ICharacter@@H@Z // Needs a retail caller with access to the protected TFadeSequence type.

TActiveProfilerGuard::~TActiveProfilerGuard() { m_pCharacter->m_profile->End(m_type); } // FUNCTION: SHH 0x1057e730
