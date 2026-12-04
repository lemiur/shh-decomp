#include "AIFaceValidators.h"
#include "GObjects/AI.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "GObjects/IInteractiveMesh.h"
#include "GObjects/TNavMeshOccupier.h"
#include "AIAttributes.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_area.h"






























bool TAIFaceValidator_MustBeOnPoly::Validate(TAI* pAI, TNMFaceLocater faceLocator) // FUNCTION: SHH 0x105e3ad0
{
	if (!faceLocator.IsValid())
		return false;

	if (pAI->GetBrain()->Get_NavMeshFace() != faceLocator)
		return false;

	return true;


}









bool TAIFaceValidator_NotBlocked::ValidateSimple(TAI* pAI, const TNMFaceLocater& sharedFace, float fMinMass, bool bAllowIfCurrentFace) // STUB: SHH 0x105e3b50 // Resolve the compiled control flow around the face blocker list and collision mass checks.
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
		IObject* pBlocker;
		while (pBlocker = pNavMesh->GetBlocker(face, static_cast<unsigned char>(iBlocker++)))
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



bool TAIFaceValidator_NotBlocked::ValidateWithCollision(TAI* pAI, const TVector& vFrom, const TVector& vTo, const TNMFaceLocater& sharedFace, float fRadius, float fMinMass, bool bAllowIfCurrentFace) // STUB: SHH 0x105e3cb0
{




	// Requires the collision sweep and nav-mesh blocker checks.
	return false;








































}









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









bool TAIFaceValidator_Safe::Validate(TAI* pAI, const TVector& vFrom, const TVector& vTo, float& fPenaltyCostMultiplier) // STUB: SHH 0x105e43e0
{




	// Requires the path danger and penalty calculations.
	return false;








































}










bool TAIFaceValidator_ValidForStraightPathing::Validate(TAI* pAI, const TNMFaceLocater& face, const TVector& vStart, const TVector& vEnd) // STUB: SHH 0x105e45c0
{




	// Requires the straight-path face attribute checks.
	return false;

























































}









bool TAIFaceValidator_ValidForPathing::Validate(TAI* pAI, const TNMFaceLocater& face, bool bIgnoreDisabled) // STUB: SHH 0x105e48e0 // The face-attribute guards are recovered. Compare the flag result temporaries and character-class index.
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
		int iCharClass = static_cast<int>(pAI->GetAttributes()->Get_CharClass()) - 1;
		bool bIsOnNoNavPoly = pCurrentFaceAttr ? pCurrentFaceAttr->m_Flags.IsSet(FACEFLAG_NoNavigation) : 0;
		bool bIsOnDisallowedPoly = (pCurrentFaceAttr && iCharClass >= 0) ? pCurrentFaceAttr->m_DisallowCharFlags.IsSet(iCharClass) : 0;
		bool bIsOnDisabledFace = !TAIFaceValidator_NotDisabled::Validate(pAI, pAI->GetBrain()->Get_NavMeshFace(), false);


		if (!bIsOnNoNavPoly && pFaceAttr->m_Flags.IsSet(FACEFLAG_NoNavigation))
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
	}

	return true;
}
