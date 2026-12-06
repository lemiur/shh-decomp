#include "AIMovementControllerAvoidCharacters.h"
#include "AIDatabase.h"
#include "StdDynArray.hpp"
#include "AIAttributes.h"
#include "GObjects/AI.h"





























TAIMovementControllerAvoidCharacters::TAIMovementControllerAvoidCharacters() : m_fAvoidanceDot(0.0f), m_bControllerActive(false), m_bQueueing(false) // FUNCTION: SHH 0x1069b8c0
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
	m_dCharacters.Reserve(5);
	m_dIgnoreList.SetLength(1, 0);
}

TAIMovementControllerAvoidCharacters::~TAIMovementControllerAvoidCharacters() // FUNCTION: SHH 0x1069b9b0
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}


bool TAIMovementControllerAvoidCharacters::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x1069ba30
{
	if (!Parent::Initialize(pAI, xmlData, pMovement))
		return false;

	NotifyDatabaseRefreshed();
	return true;
}









void TAIMovementControllerAvoidCharacters::NotifyDatabaseRefreshed() // FUNCTION: SHH 0x1069ba70
{

	m_fAvoidanceDot = m_pAI->GetAttributes()->Get_Nav_CharAvoidanceDotCompare();
}










unsigned int TAIMovementControllerAvoidCharacters::Evaluate(bool bControllersBypassed) // FUNCTION: SHH 0x1069bab0
{
	return TestForCharacterAvoidance(bControllersBypassed);
}

















































































































































































































































































void TAIMovementControllerAvoidCharacters::DebugText(TArray<TString>& text, TAI* pAI) const // FUNCTION: SHH 0x1069dcb0
{
	if (m_bControllerActive)
	{
		text.Add(TString("Avoiding character..."));
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1069e650 ??_GTAIMovementControllerAvoidCharacters@@UAEPAXI@Z
// FUNCTION: SHH 0x1069e640 ?NotifyBypassed@TAIMovementControllerBase@@UAEXXZ

// FUNCTION: SHH 0x1069e690 ?Clear@?$TArray@PAUICharacter@@@@QAEXXZ
// FUNCTION: SHH 0x1069e710 ?Contains@?$TArray@PAUICharacter@@@@QBE_NABQAUICharacter@@@Z

template void TArray<ICharacter*>::Clear();
template bool TArray<ICharacter*>::Contains(ICharacter* const&)const ;
