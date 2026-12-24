#include "AIMovementControllerIMSInteract.h"
#include "AIDatabase.h"
#include "GObjects/IInteractiveMesh.h"
#include "StdDynArray.hpp"
#include "AIAttributes.h"
#include "AI.h"
#include "AIBrain.h"
#include "ICharacter.h"
#include "ScriptCharacter.h"
#include "AIMovement.h"
#include "../GHavokPhysics/HavokPhantom.h"
























// Starts with a 60 degree facing limit and registers for AI database refreshes.
TAIMovementControllerIMSInteract::TAIMovementControllerIMSInteract() : m_fIMSInteractAngle(60.0f) // FUNCTION: SHH 0x1069f6c0
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}
// Stops listening for AI database refreshes.
TAIMovementControllerIMSInteract::~TAIMovementControllerIMSInteract() // FUNCTION: SHH 0x1069f740
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}
// Attaches to the AI and its movement, then reads the facing limit from the AI's attributes.
bool TAIMovementControllerIMSInteract::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x1069f7a0
{
	if (!Parent::Initialize(pAI, xmlData, pMovement))
		return false;

	NotifyDatabaseRefreshed();
	return true;
}








// Converts the AI's facing limit for interactive meshes from a dot product to an angle in degrees.
void TAIMovementControllerIMSInteract::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x1069f7e0
{
	m_fIMSInteractAngle = MACos(m_pAI->GetAttributes()->Get_Nav_IMSInteractDotCompare()) * float(180.0 / 3.14159265358979323846);

}







// Stops the character's movement and returns BypassAll when it has just tried to use an interactive mesh, even
// if the mesh refused; otherwise returns Pass.
unsigned int TAIMovementControllerIMSInteract::Evaluate(bool bControllersBypassed) // FUNCTION: SHH 0x1069f830
{
	if (TestForIMSInteract())
	{
		m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
		return CONTROLLERFLAG_BypassAll;
	}

	return CONTROLLERFLAG_Pass;
}







// Makes a moving character use the interactive mesh (such as a door) whose usable side it faces most directly.
// Returns true if it tried to, even if the mesh refused. After more than 15 frames with almost no progress the
// AI's own facing limit is dropped; the stall counter and last position are shared by all AIs.
bool TAIMovementControllerIMSInteract::TestForIMSInteract() // FUNCTION: SHH 0x1069f890
{
	if (m_pAI->GetCharacter()->m_pInteractiveMesh)
	{
		return false;
	}

	if (!m_pAI->GetMovement()->IsMoving())
	{
		return false;
	}

	float fIMSInteractAngle = m_fIMSInteractAngle;
	const TVector& vCurrentPos = m_pAI->GetPosition();

	static TVector vLastPos(TVector::ZERO);
	static unsigned int numFramesStalled = 0;

	if (!m_pAI->m_pCharacter->m_pInteractiveMesh && vLastPos.IsNonZero())
	{
		float fDiffSq = (vCurrentPos - vLastPos).LengthSquared();
		if (fDiffSq < 2.0)
		{
			numFramesStalled++;
		}
		else
		{
			numFramesStalled = 0;
		}
		if (numFramesStalled > 15)
		{
			fIMSInteractAngle = 180.0f;
		}
	}

	vLastPos = vCurrentPos;

	TInteractiveMeshInfo info;
	TInteractiveMeshManager::GetSingleton()->GetCharacterIMSInfo(m_pAI->m_pCharacter, info);

	TArray<TInteractiveMeshEntry>& dReady = info.m_dReady;
	TArray<TInteractiveMeshEntry>& dUsable = info.m_dUsable;

	if (!dReady.Length() && !dUsable.Length())
	{
		return false;
	}

	IInteractiveMesh* pMesh = 0;
	TInteractiveMeshBound* pBound = 0;
	float nearestAngle = 1e38f;

	if (dUsable.Length())
	{
		pMesh = dUsable[0].m_pInteractiveMesh;
		pBound = dUsable[0].m_pInteractiveBound;
		nearestAngle = dUsable[0].m_angle;

		if (dUsable.Length() > 1)
		{
			for (int i = 1; i < dUsable.Length(); i++)
			{
				if (dUsable[i].m_angle < nearestAngle)
				{
					nearestAngle = dUsable[i].m_angle;
					pMesh = dUsable[i].m_pInteractiveMesh;
					pBound = dUsable[i].m_pInteractiveBound;
				}
			}
		}
	}
	else if (dReady.Length())
	{
		pMesh = dReady[0].m_pInteractiveMesh;
		pBound = dReady[0].m_pInteractiveBound;
		nearestAngle = dReady[0].m_angle;

		if (dReady.Length() > 1)
		{
			for (int i = 1; i < dReady.Length(); i++)
			{
				if (dReady[i].m_angle < nearestAngle)
				{
					nearestAngle = dReady[i].m_angle;
					pMesh = dReady[i].m_pInteractiveMesh;
					pBound = dReady[i].m_pInteractiveBound;
				}
			}
		}
	}

	if (dUsable.Length() && nearestAngle <= fIMSInteractAngle)
	{
		if (pMesh != m_pAI->m_pCharacter->GetLastInteractiveMesh() || pMesh->m_timeSinceLastUsed > 0.0)
		{
			pMesh->StartInteraction(m_pAI->m_pCharacter->GetID(), pBound->m_pPhantom->GetID(), -1, -1, false, false);
			return true;
		}
	}

	return false;
}
// Adds the ID of the interactive mesh in use to the AI debug text.
void TAIMovementControllerIMSInteract::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x1069ff80
{
	if (pAI->m_pCharacter->m_script->IMS_IsUsingIMS(0))
	{
		text.Add(TString("Using IMS %d", pAI->m_pCharacter->m_pInteractiveMesh->GetID()));
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106a0290 ??_GTAIMovementControllerIMSInteract@@UAEPAXI@Z
// FUNCTION: SHH 0x106a02d0 ??1TInteractiveMeshInfo@@QAE@XZ

// FUNCTION: SHH 0x106a0330 ??0?$TArray@UTInteractiveMeshEntry@@@@QAE@XZ

// FUNCTION: SHH 0x106a03b0 ??1?$TArray@UTInteractiveMeshEntry@@@@UAE@XZ

// FUNCTION: SHH 0x106a04c0 ?OnHeapSwitch@?$TArray@UTInteractiveMeshEntry@@@@UAEXXZ

// FUNCTION: SHH 0x106a0500 ?OnHeapReset@?$TArray@UTInteractiveMeshEntry@@@@UAEXXZ

// FUNCTION: SHH 0x106a05e0 ??_E?$TArray@UTInteractiveMeshEntry@@@@UAEPAXI@Z
