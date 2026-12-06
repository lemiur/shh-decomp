#include "AIMovementControllerIMSInteract.h"
#include "AIDatabase.h"
#include "GObjects/IInteractiveMesh.h"
#include "StdDynArray.hpp"
#include "AIAttributes.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "GObjects/ICharacter.h"
#include "../GScriptCore/ScriptCharacter.h"



























TAIMovementControllerIMSInteract::TAIMovementControllerIMSInteract() : m_fIMSInteractAngle(60.0f) // FUNCTION: SHH 0x1069f6c0
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}

TAIMovementControllerIMSInteract::~TAIMovementControllerIMSInteract() // FUNCTION: SHH 0x1069f740
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}

bool TAIMovementControllerIMSInteract::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x1069f7a0
{
	if (!Parent::Initialize(pAI, xmlData, pMovement))
		return false;

	NotifyDatabaseRefreshed();
	return true;
}









void TAIMovementControllerIMSInteract::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x1069f7e0
{
	m_fIMSInteractAngle = MACos(m_pAI->GetAttributes()->Get_Nav_IMSInteractDotCompare()) * float(180.0 / 3.14159265358979323846);

}









unsigned int TAIMovementControllerIMSInteract::Evaluate(bool bControllersBypassed) // FUNCTION: SHH 0x1069f830
{
	if (TestForIMSInteract())
	{
		m_pAI->GetBrain()->Set_MovementDir(TVector::ZERO);
		return CONTROLLERFLAG_BypassAll;
	}

	return CONTROLLERFLAG_Pass;
}










bool TAIMovementControllerIMSInteract::TestForIMSInteract() // STUB: SHH 0x1069f890
{

	// Recover mesh selection, approach checks and interaction state.

	return false;











































































































}

void TAIMovementControllerIMSInteract::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x1069ff80
{
	if (pAI->m_pCharacter->m_script->IMS_IsUsingIMS(0))
	{
		text.Add(TString("Using IMS %d", pAI->m_pCharacter->m_pInteractiveMesh->GetID()));
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106a0290 ??_GTAIMovementControllerIMSInteract@@UAEPAXI@Z
// STUB: SHH 0x106a02d0 ??1TInteractiveMeshInfo@@QAE@XZ

// FUNCTION: SHH 0x106a0330 ??0?$TArray@UTInteractiveMeshEntry@@@@QAE@XZ
template TArray<TInteractiveMeshEntry>::TArray();
// FUNCTION: SHH 0x106a03b0 ??1?$TArray@UTInteractiveMeshEntry@@@@UAE@XZ
template TArray<TInteractiveMeshEntry>::~TArray();
// FUNCTION: SHH 0x106a04c0 ?OnHeapSwitch@?$TArray@UTInteractiveMeshEntry@@@@UAEXXZ
template void TArray<TInteractiveMeshEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x106a0500 ?OnHeapReset@?$TArray@UTInteractiveMeshEntry@@@@UAEXXZ
template void TArray<TInteractiveMeshEntry>::OnHeapReset();
// FUNCTION: SHH 0x106a05e0 ??_E?$TArray@UTInteractiveMeshEntry@@@@UAEPAXI@Z
