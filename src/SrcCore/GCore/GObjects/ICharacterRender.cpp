#include "RenderAPI.h"
#include "ICharacter.h"
#include "StdDynArray.hpp"
#include "IStreamedCinematicManager.h"
#include "ICharacterProfile.h"
// A completed sequence with this flag keeps its final alpha while it is the newest sequence.
static const unsigned int FADE_SEQUENCE_HOLD_FINAL = 0x1;
// flags: /D RND_EXTERNAL
// The first script interpolation channel scales the render alpha.
static const int SCRIPT_INTERP_ALPHA = 0;
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "HavokCharacterPhysics.h"
#include "ICameraControl.h"
#include "ICharacterPhysics.h"
#include "GO.h"
#include "Geometry/rndModel.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "Scene/RndScene.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
inline TActiveProfilerGuard::TActiveProfilerGuard(ICharacter* pCharacter, EActiveCharacterProfiler type) { m_pCharacter = pCharacter; m_type = type; m_pCharacter->m_profile->Begin(m_type); }
#include "AI.h"
#include "CharScriptImplement.h"
#include "TargetFinder.h"
#include "../AIAttributes.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"




// Advances the character's fades and removes those that have finished. A fade flagged to hold its end value
// stays for as long as it is the newest one, like the fade-out of a dead character.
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
// Returns the character's own fade opacity. Unlike other objects, it ignores the distance to the camera.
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
// Returns how far the mesh is drawn from the real position. Zero while a streamed cinematic plays.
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


// Draws the debug aids that are switched on in the console, such as the character's facing, sight range, bones,
// head tracking and hit heights. For the player also the surfaces ahead and the current target.
void ICharacter::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x10577240 // MATCH-PENDING: R17, two code-free statements (lines 555-556) at X360 _d lines 537-556 (no code there; owner ruling 2026-12-11)
{
	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG);


	IObject::Render_Debug(options);


	if (IStandard->base.pIF->pDynamicParams->drawScriptInputDebug)
	{

		static TVector center(0.0f, 20.0f, 0.0f);
		static TVector upRight(25.0f, 20.0f, 25.0f);
		static TVector upLeft(-25.0f, 20.0f, 25.0f);
		static TVector lowRight(25.0f, 20.0f, -25.0f);
		static TVector lowLeft(-25.0f, 20.0f, -25.0f);
		static TRGBA front(1.0f, 1.0f, 0.0f, 0.0f);
		static TRGBA back(1.0f, 0.0f, 1.0f, 0.0f);
		static TRGBA direction(1.0f, 0.0f, 0.0f, 1.0f);
		static TRGBA directionRaw(1.0f, 1.0f, 1.0f, 1.0f);

		// Original quirk (R36): the 0 matrix argument converts through TMatrix4(bool) to an uninitialised matrix.
		TVector centerTemp = Mtx_GetWorld() * center;
		TRnd3DPrim::Line(0, centerTemp, Mtx_GetWorld() * upRight, 1.0f, front, false, -1);
		TRnd3DPrim::Line(0, centerTemp, Mtx_GetWorld() * upLeft, 1.0f, front, false, -1);
		TRnd3DPrim::Line(0, centerTemp, Mtx_GetWorld() * lowRight, 1.0f, back, false, -1);
		TRnd3DPrim::Line(0, centerTemp, Mtx_GetWorld() * lowLeft, 1.0f, back, false, -1);


		TVector faceingDir = m_intendedFacingDir * 40.0f;
		faceingDir.y = 20.0f;
		TMatrix4 mat;
		mat.Identity();
		mat.rl = Mtx_GetWorld().rl;
		TRnd3DPrim::Line(0, centerTemp, mat * faceingDir, 5.0f, direction, false, -1);
	}


	if (IStandard->base.pIF->pDynamicParams->aiDrawFOV && GetAI() && TGO::GetPlayer() != this)
	{
		TMatrix4 m;

		GetHeadBoneWorldMatrix(m);

		float radius = GetAI()->GetSightRange();
		float angle = GetAI()->GetAttributes()->Get_SightFOV() * 0.5;

		TMatrix4 sightMatrix = GetSightMatrix();

		TVector x = sightMatrix.rx;
		TVector y = sightMatrix.ry;
		TVector z = sightMatrix.rz;

		TVector p = sightMatrix.rl;




		float shift = angle / 4.0;
		while (angle > 0.0)
		{
			float cosAngle = radius * cos(angle * 0.017453292f);
			float sinAngle = radius * sin(angle * 0.017453292f);

			TVector v1 = p + x * sinAngle + z * cosAngle;
			TVector v2 = p - x * sinAngle + z * cosAngle;

			TRnd3DPrim::Line(TMatrix4(true), p, v1, 0.1f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
			TRnd3DPrim::Line(TMatrix4(true), p, v2, 0.1f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);

			angle -= shift;
		}

		TRnd3DPrim::Line(TMatrix4(true), p, p + z * radius, 0.1f, TRGBA(1.0f, 1.0f, 1.0f, 0.0f), false, -1);



		angle = GetAI()->GetAttributes()->Get_SightFOVVertical() * 0.5;
		while (angle > 0.0)
		{
			float cosAngle = radius * cos(angle * 0.017453292f);
			float sinAngle = radius * sin(angle * 0.017453292f);

			TVector v1 = p + y * sinAngle + z * cosAngle;
			TVector v2 = p - y * sinAngle + z * cosAngle;

			TRnd3DPrim::Line(TMatrix4(true), p, v1, 0.1f, TRGBA(1.0f, 0.0f, 1.0f, 1.0f), false, -1);
			TRnd3DPrim::Line(TMatrix4(true), p, v2, 0.1f, TRGBA(1.0f, 0.0f, 1.0f, 1.0f), false, -1);

			angle -= shift;
		}
	}


	if (IStandard->base.pIF->pDynamicParams->conRenderOptions.bones)
	{
		TArray<TVector> dLink;

		const TMatrix4* dBoneMatrices = TAnimationAPI::Skel_GetWorldMatrices(m_pMesh->GetSkelInst());
		int nBones = TAnimationAPI::Skel_GetBoneCount(m_pMesh->GetSkelInst());

		for (int i = 0; i < nBones; ++i)
		{
			if (i != 0)
			{
				int iParent = TAnimationAPI::Skel_GetBoneParent(m_pMesh->GetSkelInst(), i);
				const TMatrix4& ParentBoneMatrix = dBoneMatrices[iParent];
				const TMatrix4& BoneMatrix = dBoneMatrices[i];


				TVector v1 = ParentBoneMatrix.rl;
				dLink.Add(v1);
				TVector v2 = BoneMatrix.rl - v1;
				float len = v2.Length();
				v2 *= 1.0 / len * MathMax(0.5f, len - 0.5f);
				dLink.Add(v1 + v2);
			}

		}
		TRnd3DPrim::List(m4Identity, dLink, CONTEXTPRIM_LINELIST, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 1.0f, false, -1);


		TRnd3DPrim::CoordinateSystem(*dBoneMatrices, TVector(0.0f, 0.0f, 0.0f), TVector(40.0f, 40.0f, 40.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);

		m_ambient.a = 0.3f;
	}



	if (IStandard->base.pIF->pDynamicParams->drawDebug.drawAimBones)
	{
		short blendPivotIndex;
		static TIDString idBlendPivot = TIDStringLiteral("Attachment_BlendPivot");
		if (GetBoneIndex(idBlendPivot, blendPivotIndex))
		{
			TMatrix4 aimBone;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), blendPivotIndex, aimBone);

			TVector start(0.0f, 0.0f, 0.0f);
			TVector end1(10.0f, 10.0f, 10.0f);
			TVector end2(10.0f, -10.0f, 10.0f);
			TVector end3(-10.0f, -10.0f, 10.0f);
			TVector end4(-10.0f, 10.0f, 10.0f);

			TRnd3DPrim::Line(aimBone, start, end1, 0.5f, TRGBA(1.0f, 0.0f, 1.0f, 1.0f), false, -1);
			TRnd3DPrim::Line(aimBone, start, end2, 0.5f, TRGBA(1.0f, 0.0f, 1.0f, 1.0f), false, -1);
			TRnd3DPrim::Line(aimBone, start, end3, 0.5f, TRGBA(1.0f, 0.0f, 1.0f, 1.0f), false, -1);
			TRnd3DPrim::Line(aimBone, start, end4, 0.5f, TRGBA(1.0f, 0.0f, 1.0f, 1.0f), false, -1);
		}
	}



	if (IStandard->base.pIF->pDynamicParams->renderSurfaces && TGO::GetPlayer() == this)
	{
		bool bDownCast = false;


		const TVector& vx = Mtx_GetWorld().rx;
		const TVector& vy = Mtx_GetWorld().ry;
		const TVector& vz = Mtx_GetWorld().rz;
		TVector p = Mtx_GetPosition();

		if (bDownCast)
			p.y += GetPrimaryBoundHeight();
		else
		{
			p.y += GetPrimaryBoundHeight() * 0.5;
			p -= vz * 36.0f;
		}

		for (int x = -10; x <= 10; ++x)
			for (int y = -10; y <= 10; ++y)
			{
				TCollision coll;
				TVector v1, v2;

				if (bDownCast)
					v1 = p + vx * (x * 10.0f) + vz * (y * 10.0f);
				else
					v1 = p + vx * (x * 10.0f) + vy * (y * 10.0f);

				if (bDownCast)
					v2 = v1 - vy * (GetPrimaryBoundHeight() * 2.0f);
				else
					v2 = v1 + vz * 120.0f;

				if (TGO::TestCollision_LineTrace(coll, v1, v2, 0.0f, 4, 0, 0))
				{
					if (IStandard->base.pIF->pDynamicParams->renderSurfaces)
						TRnd3DPrim::Line(TMatrix4(true), coll.contactPoint, coll.contactPoint + coll.normal * 3.0, 1.0f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
					else
						TRnd3DPrim::Line(TMatrix4(true), coll.contactPoint, coll.contactPoint + coll.normal * 3.0, 1.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false, -1);
				}
			}
	}



	if (options.drawGrid > 0.0)
	{
		TVector p = Mtx_GetPosition();
		p.x = (int)(p.x / options.drawGrid) * options.drawGrid;
		p.z = (int)(p.z / options.drawGrid) * options.drawGrid;



		for (int x = -10; x <= 10; ++x)
		{
			TVector v1(p.x + options.drawGrid * x, p.y, p.z - options.drawGrid * 10.0);
			TVector v2(p.x + options.drawGrid * x, p.y, p.z + options.drawGrid * 10.0);
			TRnd3DPrim::Line(TMatrix4(true), v1, v2, 0.5f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
		}
		for (int z = -10; z <= 10; ++z)
		{
			TVector v1(p.x - options.drawGrid * 10.0, p.y, p.z + options.drawGrid * z);
			TVector v2(p.x + options.drawGrid * 10.0, p.y, p.z + options.drawGrid * z);
			TRnd3DPrim::Line(TMatrix4(true), v1, v2, 0.5f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
		}
	}



	if (m_pPhysicsControl)
		m_pPhysicsControl->Render_Debug(options);


	if (IStandard->base.pIF->pDynamicParams->conRenderOptions.bones &&
		GetFA().GetHeadTrackEnabled() && GetFA().GetHeadTrackOn())
	{
		TMatrix4 m;

		short headBoneIdx = m_headtrackmgr.HeadBoneIndex();
		if (GetBoneWorldMatrixByIndex(headBoneIdx - 1, m))
		{





			m.rl.Set(m_headtrackmgr.HeadPosition());
			TRnd3DPrim::Sphere(m, 3.0f, TRGBA(0.5f, 0.0f, 0.0f, 1.0f), 10, 10, false, false, -1);
			TRnd3DPrim::CoordinateSystem(m, TVector(0.0f, 0.0f, 0.0f), TVector(40.0f, 40.0f, 40.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
		}

		if (m_headtrackmgr.GetTargetSelector().GetTarget())
		{
			TVector look;
			IObject* pHeadTarget = m_headtrackmgr.GetTargetSelector().GetTarget();
			if (pHeadTarget)
			{
				ICharacter* pCharTarget = rtti_cast<ICharacter>(pHeadTarget);
				TVector headPos = m_headtrackmgr.HeadPosition();
				if (pCharTarget)
					look = pCharTarget->m_headtrackmgr.HeadPosition() - headPos;
				else
					look = pHeadTarget->Mtx_GetPosition() - headPos;
				look *= 0.8f;
				TRnd3DPrim::Line(TMatrix4(true), headPos, headPos + look, 0.5f, TRGBA(1.0f, 1.0f, 1.0f, 0.0f), false, -1);
			}
		}
	}

	m_headtrackmgr.RenderDebug();


	if (IStandard->base.pIF->pDynamicParams->drawDynamicHeights)
	{
		float r = GetPrimaryBoundRadius();
		float h = GetPrimaryBoundHeight();

		TMatrix4 b1, b2, b3, b4;
		b1 = b2 = b3 = b4 = Mtx_GetWorld();
		b2.rl.y += h * m_dynamicHeightData.p1;
		b3.rl.y += h * m_dynamicHeightData.p2;
		b4.rl.y += h;

		if (m_dynamicHeightData.debugHitCount[0] > 0)
			TRnd3DPrim::Cylinder(b1, r * 1.1f, b2.rl.y - b1.rl.y, TRGBA(0.75f, 0.0f, 0.0f, 1.0f), 2, 4, false, false, -1);
		else
			TRnd3DPrim::Cylinder(b1, r, b2.rl.y - b1.rl.y, TRGBA(0.1f, 0.0f, 0.0f, 1.0f), 2, 4, false, false, -1);

		if (m_dynamicHeightData.debugHitCount[1] > 0)
			TRnd3DPrim::Cylinder(b2, r * 1.1f, b3.rl.y - b2.rl.y, TRGBA(0.75f, 0.0f, 1.0f, 0.0f), 2, 4, false, false, -1);
		else
			TRnd3DPrim::Cylinder(b2, r, b3.rl.y - b2.rl.y, TRGBA(0.1f, 0.0f, 1.0f, 0.0f), 2, 4, false, false, -1);

		if (m_dynamicHeightData.debugHitCount[2] > 0)
			TRnd3DPrim::Cylinder(b3, r * 1.1f, b4.rl.y - b3.rl.y, TRGBA(0.75f, 0.0f, 0.0f, 1.0f), 2, 4, false, false, -1);
		else
			TRnd3DPrim::Cylinder(b3, r, b4.rl.y - b3.rl.y, TRGBA(0.1f, 0.0f, 0.0f, 1.0f), 2, 4, false, false, -1);

		if (m_dynamicHeightData.debugHitCount[0]) m_dynamicHeightData.debugHitCount[0]--;
		if (m_dynamicHeightData.debugHitCount[1]) m_dynamicHeightData.debugHitCount[1]--;
		if (m_dynamicHeightData.debugHitCount[2]) m_dynamicHeightData.debugHitCount[2]--;
	}


	if (this == TGO::GetPlayer() && options.drawFacing)
	{
		for (unsigned int mode = 0; mode < 2; ++mode)
		{
			TColor color;
			switch (mode)
			{
			case 0: color.Set(255, 0, 0); break;
			case 1: color.Set(255, 255, 0); break;
			default: color.Set(255, 255, 255); break;
			}

			int nProsp = pScriptData->m_pTargetFinder->NumProspects(mode);
			for (int i = 0; i < nProsp; ++i)
			{
				const TGTargetProspect* pProsp = pScriptData->m_pTargetFinder->GetProspect(mode, i);
				if (IObject* pObj = TGO::GetObject(pProsp->id))
				{
					TString strScore("%d", i);
					// Original quirk (R36): strScore is never used; the first prospect found ends the loop.
					break;
				}
			}
		}
	}

	if (options.drawFacing)
	{
		TMatrix4 m = Mtx_GetWorld();
		TRnd3DPrim::SetIgnoreZBuffer(true);
		TRnd3DPrim::CoordinateSystem(m, TVector(100.0f, 100.0f, 100.0f), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
		TRnd3DPrim::SetIgnoreZBuffer(false);
	}





































	TTimerManager::SetTimer("Debug");


	if (IStandard->base.pIF->pDynamicParams->drawMeshOrigin)

		TRnd3DPrim::CoordinateSystem(Mtx_GetWorld(), TVector(30.0f, 30.0f, 30.0f), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);



	TTimerManager::PopGroup(TIMERCAT_DEBUG);

	if (options.drawTarget && this == TGO::GetPlayer())
	{

		TTargetFinder* pTargeter = pScriptData->m_pTargetFinder;





		if (pTargeter->NumProspects(0) > 0)
		{
			const TGTargetProspect* pProspect = pTargeter->GetProspect(0, 0);

			IObject* pTarget = TGO::GetObject(pProspect->id);
			ICharacter* pCharTarget = rtti_cast<ICharacter>(pTarget);
			if (pTarget)
			{

				TArray<TVector> dLink;
				dLink.Add(Mtx_GetPosition() + TVector(0.0f, GetPrimaryBoundHeight(), 0.0f));
				dLink.Add(pTarget->Mtx_GetPosition() + TVector(0.0f, pCharTarget ? pCharTarget->GetPrimaryBoundHeight() : 0.0f, 0.0f) + GetVelocity());
				TRnd3DPrim::List(m4Identity, dLink, CONTEXTPRIM_LINELIST, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 1.0f, false, -1);
			}
		}
	}

	if (options.drawTweening &&

		m_script->IsTweening(0))
	{
		static TIDString idHead = TIDStringLiteral("Skull");
		TMatrix4 manaShield;
		short headBone = TAnimationAPI::Skel_GetBoneIndex(m_pMesh->GetSkelInst(), idHead);
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), headBone, manaShield);
		manaShield.rl.y += 16.0;

		TRnd3DPrim::Sphere(manaShield, 5.0f, TRGBA(0.5f, 1.0f, 1.0f, 0.0f), 10, 10, false, false, -1);
	}

















	if (0) {}
	if (0) {}
	TMatrix4 charTM(Mtx_GetWorld());
	charTM.rl += Render_GetOffset();





















































































































































}
// Takes delta away from x without crossing zero, and leaves the unused rest in delta.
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

// Moves the character. The part of the move that did not come from its animation or its parent goes into the
// render offset, so the mesh catches up smoothly instead of jumping. A player in a cinematic is moved without
// smoothing and loses its velocity.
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
















// Moves the character without smoothing, so the mesh jumps with it. UpdateProxy also moves the physics proxy to
// the new position.
void ICharacter::Mtx_SetWorldNoInterp(const TMatrix4& input, bool UpdateProxy) // FUNCTION: SHH 0x1057c4e0
{
	IObject::Mtx_SetWorld(input, true);

	if (UpdateProxy && m_physicsRep && m_physicsRep->GetCharacterProxy())
	{
		m_physicsRep->GetCharacterProxy()->UpdatePosition(Mtx_GetPosition());
	}
}

// Drops the render offset, so the mesh jumps to the character's real position.
void ICharacter::Mtx_SnapInterpolation() // FUNCTION: SHH 0x1057c550
{
	m_renderOffsetPosition.Set(0.0f, 0.0f, 0.0f);



}

// Draws a green cylinder in place of a character whose model has not streamed in yet. The character's script
// name appears above it when the camera is closer than 125 units.
void ICharacter::MarkUnloadedStreamingModel() // FUNCTION: SHH 0x1057c5a0
{
	TMatrix4 CylMat;
	// Original quirk (R36): CharTop and CharBottom are computed and never used.
	CylMat.Identity();
	CylMat.SetTranslation(Render_GetPosition());
	TVector CharHeight(0.0f, (float)pBaseInformation->m_characterBoundDefaultHeight, 0.0f);
	TVector CharTop = Render_GetPosition() + CharHeight;
	TVector CharBottom = Render_GetPosition() - CharHeight;


	TRnd3DPrim::Cylinder(CylMat, (float)pBaseInformation->m_characterBoundDefaultRadius, (float)pBaseInformation->m_characterBoundDefaultHeight, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), 4, 8, true, false, TRndScene::GetDefaultWorldListID());



	if (TGO::GetCamera())
	{
		IObject* camera = TGO::GetCamera();
		ICameraControlManager* pCam = rtti_cast<ICameraControlManager>(TGO::GetCamera());
		const char* CharacterName = pBaseInformation->m_ScriptName;


		if (pCam && pCam->GetRenderCamera() && (CylMat.rl - pCam->Mtx_GetPosition()).LengthSquared() < 15625.0)
		{

			TRndFont::DebugText3D(pCam->GetRenderCamera(), CharacterName, Render_GetPosition() + CharHeight, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
		}
	}

}


// Prepares the mesh for drawing: applies the fade, and places the mesh at the character's position plus the
// render offset, or where the physics controller wants it. Draws a placeholder while the model is still
// streaming in. During a cinematic the placement is left alone.
void ICharacter::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x1057c8b0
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
		m_pMesh->Update_Base(charTM, 0.0f, Render_GetScale(), m_vRndBoundOffset);
	}
	else
	{
		TVector offset = Render_GetOffset();
		if (offset.IsZero())
		{
			m_pMesh->Update_Base(Mtx_GetWorld(), params.elapsed, Render_GetScale(), m_vRndBoundOffset);
		}
		else
		{
			TMatrix4 charTM(Mtx_GetWorld());
			charTM.rl += offset;
			m_pMesh->Update_Base(charTM, params.elapsed, Render_GetScale(), m_vRndBoundOffset);
		}
	}
}
























// FUNCTION: SHH 0x1057e760 ?Add@?$TArray@UTFadeSequence@ICharacter@@@@QAEHABUTFadeSequence@ICharacter@@@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057e900 ?Remove@?$TArray@UTFadeSequence@ICharacter@@@@QAE_NH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057e970 ?Erase@?$TArray@UTFadeSequence@ICharacter@@@@QAEXPAUTFadeSequence@ICharacter@@0@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ea90 ?Expand@?$TArray@UTFadeSequence@ICharacter@@@@AAEXH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057eb30 ?MoveToNewBuffer@?$TArray@UTFadeSequence@ICharacter@@@@AAEXXZ // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ec20 ?SetAllocLength@?$TArray@UTFadeSequence@ICharacter@@@@QAEXH@Z // Needs a retail caller with access to the protected TFadeSequence type.

// FUNCTION: SHH 0x1057ee80 ?Allocate@?$TArray@UTFadeSequence@ICharacter@@@@CAPAUTFadeSequence@ICharacter@@H@Z // Needs a retail caller with access to the protected TFadeSequence type.
// Stops the timer that the constructor started.
inline TActiveProfilerGuard::~TActiveProfilerGuard() { m_pCharacter->m_profile->End(m_type); } // FUNCTION: SHH 0x1057e730
