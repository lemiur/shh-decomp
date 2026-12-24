#include "AIFaceValidators.h"
#include "AI.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "GObjects/IInteractiveMesh.h"
#include "GObjects/TNavMeshOccupier.h"
#include "AIAttributes.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_area.h"
#undef GetObject
#include "GObjects/GO.h"
#include "StdMathLineSeg.h"
#include "GObjects/ICharacterCapsules.h"
#include "ICharacter.h"
























// Returns true if the AI is standing on this nav mesh face.
bool TAIFaceValidator_MustBeOnPoly::Validate(TAI* pAI, TNMFaceLocater faceLocator) // FUNCTION: SHH 0x105e3ad0
{
	if (!faceLocator.IsValid())
		return false;

	if (pAI->GetBrain()->Get_NavMeshFace() != faceLocator)
		return false;

	return true;


}







// Returns true if the face is enabled and nothing blocks it. Characters, blockers lighter than fMinMass and
// interactive objects that this AI can use do not count. The AI's own face can be accepted without a test.
bool TAIFaceValidator_NotBlocked::ValidateSimple(TAI* pAI, const TNMFaceLocater& sharedFace, float fMinMass, bool bAllowIfCurrentFace) // FUNCTION: SHH 0x105e3b50
{
	unsigned int iBlocker = 0;
	bool bFoundBlocker = false;

	TNavMesh* pNavMesh = TNavMesh::GetInstance();



	if (bAllowIfCurrentFace && pAI->GetBrain()->Get_NavMeshFace() == sharedFace)
	{
		return true;
	}



	if (!TAIFaceValidator_NotDisabled::Validate(pAI, sharedFace, false))
	{
		return false;
	}



	TNMFace* pFace = pNavMesh->GetFace(sharedFace);


	enum { FACE_BLOCKER_MASK = 3, INTERACTIVE_MESH_FLAG = 0x4000 };

	if (pFace && ((pFace->GetFaceFlags() & FACE_BLOCKER_MASK) > 0))
	{
		TNMFaceLocater face = sharedFace;
		while (IObject* pBlocker = pNavMesh->GetBlocker(face, static_cast<unsigned char>(iBlocker++)))
		{

			if (!(pBlocker->managerFlags & MANAGERFLAG_UNK100))
			{

				if (pBlocker->managerFlags & INTERACTIVE_MESH_FLAG)
				{
					IInteractiveMesh* pMesh = rtti_cast<IInteractiveMesh>(pBlocker);
					if (pMesh && pMesh->CanNPCCurrentlyUseIMS(pAI))
					{

						continue;
					}
				}



				if (fMinMass == 0.0 || TNavMeshOccupier::GetObjectMass(pBlocker) >= fMinMass)
				{
					bFoundBlocker = true;
					break;
				}
			}
		}
	}



	if (bFoundBlocker)
	{
		return false;
	}

	return true;
}

// Like ValidateSimple(), but a blocked face still passes if a trace of radius fRadius from vFrom to vTo,
// slightly above the ground, hits nothing but the AI itself. Interactive objects it can use are ignored.
bool TAIFaceValidator_NotBlocked::ValidateWithCollision(TAI* pAI, const TVector& vFrom, const TVector& vTo, const TNMFaceLocater& sharedFace, float fRadius, float fMinMass, bool bAllowIfCurrentFace) // FUNCTION: SHH 0x105e3cb0
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	if (bAllowIfCurrentFace && pAI->GetBrain()->Get_NavMeshFace() == sharedFace)
	{
		return true;
	}

	if (!TAIFaceValidator_NotDisabled::Validate(pAI, sharedFace, false))
	{
		return false;
	}

	if (TAIFaceValidator_NotBlocked::ValidateSimple(pAI, sharedFace, fMinMass, false))
	{
		return true;
	}

	float fHeight = pAI->m_pCharacter->GetPrimaryBoundHeight();
	TVector vTestFrom = vFrom;
	vTestFrom += TVector(pAI->GetOrientationPlane().n * (fHeight * 0.2f));
	TVector vTestTo = vTo;
	vTestTo += TVector(pAI->GetOrientationPlane().n * (fHeight * 0.2f));

	TCollision coll;
	IObject* pHitObject = NULL;
	TArray<IObject*> dIgnoreList;
	dIgnoreList.Reserve(8);

	TNMFace* pFace = pNavMesh->GetFace(sharedFace);
	enum { FACE_BLOCKER_MASK = 3, INTERACTIVE_MESH_FLAG = 0x4000 };
	if (pFace && ((pFace->GetFaceFlags() & FACE_BLOCKER_MASK) > 0))
	{
		unsigned char iBlocker = 0;
		TNMFaceLocater face = sharedFace;
		while (IObject* pBlocker = pNavMesh->GetBlocker(face, iBlocker++))
		{
			if (pBlocker->managerFlags & INTERACTIVE_MESH_FLAG)
			{
				IInteractiveMesh* pMesh = rtti_cast<IInteractiveMesh>(pBlocker);
				if (pMesh && pMesh->CanNPCCurrentlyUseIMS(pAI))
				{
					dIgnoreList.Add(pBlocker);
				}
			}
		}
	}

	if (TGO::TestCollision_LineTrace(coll, vTestFrom, vTestTo, fRadius, 0x18, &pHitObject, &dIgnoreList))
	{
		if (pHitObject != pAI->m_pCharacter && pHitObject != pAI->m_pCharacter->pCapsules)
			return false;
	}
	return true;
}

// Returns true if the face exists and is not disabled, or if it is the AI's own face and that is allowed.
bool TAIFaceValidator_NotDisabled::Validate(TAI* pAI, const TNMFaceLocater& face, bool bAllowIfCurrentFace) // FUNCTION: SHH 0x105e4360
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();



	if (bAllowIfCurrentFace && pAI->GetBrain()->Get_NavMeshFace() == face)

		return true;



	TNMFace* pFace = pNavMesh->GetFace(face);
	if (!pFace)
		return false;



	enum { FACE_DISABLED = 4 };
	if (pFace->GetFaceFlags() & FACE_DISABLED)
		return false;

	return true;


}





// Returns false, with a cost multiplier of 100, if the path from vFrom to vTo passes within 120 units of the
// enemy. For a path that leads away from the enemy it returns true and sets the multiplier to 2, but the
// callers only use the multiplier when the result is false. With the enemy already within 120 units, everything
// is safe.
bool TAIFaceValidator_Safe::Validate(TAI* pAI, const TVector& vFrom, const TVector& vTo, float& fPenaltyCostMultiplier) // FUNCTION: SHH 0x105e43e0
{




	if (pAI->GetBrain()->Get_DistanceToEnemy() * pAI->GetBrain()->Get_DistanceToEnemy() < 14400.0)
	{
		return true;
	}







	unsigned int hTarget = pAI->GetBrain()->Get_TargetObject();

	if (pAI->GetBrain()->Get_TargetType() == 1 && hTarget)
	{
		IObject* pTarget = TGO::GetObject(hTarget, false);
		if (pTarget)
		{



			const TVector& vTargetPos = pTarget->Mtx_GetPosition();
			TLineSegment lineSeg(vFrom, vTo);
			float fRatio;
			if (lineSeg.DistanceSquared(vTargetPos, fRatio) < 14400.0)
			{
				fPenaltyCostMultiplier = 100.0f;
				return false;
			}





			TVector vTravel = (vTo - vFrom).Normal();
			TVector vToTarget = (vTargetPos - pAI->GetPosition()).Normal();
			if ((vTravel ^ vToTarget) < 0.0f)
			{
				fPenaltyCostMultiplier = 2.0f;
				return true;
			}
		}
	}


	return true;
}







// Returns false if the face may not be crossed in a straight line: no navigation, no straight paths, character
// class not allowed, disabled, or too far above or below. If the AI already stands on such a face, that
// restriction is waived. The class test of its own face is off by one compared with that of the target face.
bool TAIFaceValidator_ValidForStraightPathing::Validate(TAI* pAI, const TNMFaceLocater& face, const TVector& vStart, const TVector& vEnd) // FUNCTION: SHH 0x105e45c0
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	TNMFaceAtr* pCurrentFaceAttr = pNavMesh->GetFaceAttribute(pAI->GetBrain()->Get_NavMeshFace());
	TNMFaceAtr* pFaceAttr = pNavMesh->GetFaceAttribute(face);
	TNMFace* pFace = pNavMesh->GetFace(face);
	if (pFaceAttr)
	{
		enum { FACEFLAG_NoNavigation = 2, FACEFLAG_NoStraightPath = 3 };
		bool bIsOnNoNavPoly = pCurrentFaceAttr ? pCurrentFaceAttr->m_Flags.IsSet(FACEFLAG_NoNavigation) : 0;
		bool bIsOnNoStraightPathPoly = pCurrentFaceAttr ? pCurrentFaceAttr->m_Flags.IsSet(FACEFLAG_NoStraightPath) : 0;
		bool bIsOnDisallowedPoly = pCurrentFaceAttr ? pCurrentFaceAttr->m_DisallowCharFlags.IsSet(pAI->GetAttributes()->Get_CharClass()) : 0;
		bool bIsOnDisabledFace = !TAIFaceValidator_NotDisabled::Validate(pAI, pAI->GetBrain()->Get_NavMeshFace(), false);
		int iCharClass = static_cast<int>(pAI->GetAttributes()->Get_CharClass()) - 1;

		if (!bIsOnNoNavPoly && pFaceAttr->m_Flags.IsSet(FACEFLAG_NoNavigation))
		{
			return false;
		}
		else if (!bIsOnNoStraightPathPoly && pFaceAttr->m_Flags.IsSet(FACEFLAG_NoStraightPath))
		{
			return false;
		}
		else if (!bIsOnDisallowedPoly && iCharClass >= 0 && pFaceAttr->m_DisallowCharFlags.IsSet(iCharClass))
		{
			return false;
		}
		else if (!bIsOnDisabledFace && !TAIFaceValidator_NotDisabled::Validate(pAI, face, false))
		{
			return false;
		}

		if (pFace)
		{
			float fMaxVert = pAI->GetAttributes()->Get_VerticalDisregardDistance();
			fMaxVert *= fMaxVert;
			TVector vDiff = pFace->GetCenter() - pAI->GetPosition();
			TVector vCross = vDiff * TVector(pAI->GetOrientationPlane().n);
			if (vCross.LengthSquared() > fMaxVert)
			{
				return false;
			}
		}
	}

	return true;
}






// Returns false if the face is disabled, closed to navigation or closed to the AI's character class. The last
// two are waived if the AI already stands on such a face, and the first only for the very face it stands on.
// bIgnoreDisabled is not used.
bool TAIFaceValidator_ValidForPathing::Validate(TAI* pAI, const TNMFaceLocater& face, bool bIgnoreDisabled) // FUNCTION: SHH 0x105e48e0
{
	TNavMesh* pNavMesh = TNavMesh::GetInstance();



	if (!TAIFaceValidator_NotDisabled::Validate(pAI, face, true))
	{
		return false;
	}


	enum { FACEFLAG_NoNavigation = 2 };
	TNMFaceAtr* pCurrentFaceAttr = pNavMesh->GetFaceAttribute(pAI->GetBrain()->Get_NavMeshFace());
	TNMFaceAtr* pFaceAttr = pNavMesh->GetFaceAttribute(face);
	if (pFaceAttr)
	{
		int charClass = static_cast<int>(pAI->GetAttributes()->Get_CharClass()) - 1;
		bool bNoNav = pCurrentFaceAttr ? pCurrentFaceAttr->m_Flags.IsSet(FACEFLAG_NoNavigation) : 0;
		bool isOnDisallowed = (pCurrentFaceAttr && charClass >= 0) ? pCurrentFaceAttr->m_DisallowCharFlags.IsSet(charClass) : 0;
		bool isOnDisabled = !TAIFaceValidator_NotDisabled::Validate(pAI, pAI->GetBrain()->Get_NavMeshFace(), false);


		if (!bNoNav && pFaceAttr->m_Flags.IsSet(FACEFLAG_NoNavigation))
		{
			return false;
		}



		else if (!isOnDisallowed && charClass >= 0 && pFaceAttr->m_DisallowCharFlags.IsSet(charClass))
		{
			return false;
		}



		else if (!isOnDisabled && !TAIFaceValidator_NotDisabled::Validate(pAI, face, false))
		{
			return false;
		}
	}

	return true;
}
