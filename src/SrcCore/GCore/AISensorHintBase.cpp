#include "AISensorHintBase.h"
#include "StdDynArray.hpp"
#include "StdDynArray.hpp"


































TAISensorHintBase::TAISensorHintBase() : m_nKnownNodes(0) // STUB: SHH 0x10690760 // Recover the template member construction and constructor frame.
{
	m_dHints.SetAllocLength(128);
}

TAISensorHintBase::~TAISensorHintBase() // FUNCTION: SHH 0x106907f0
{

}









void TAISensorHintBase::Load() // FUNCTION: SHH 0x10690850
{
	Parent::Load();
}

void TAISensorHintBase::Save() // FUNCTION: SHH 0x10690870
{
	Parent::Save();
}









bool TAISensorHintBase::UpdateSensor() // STUB: SHH 0x10690890
{
	// Recover the update calls and state transitions.

	return false;






































}

bool TAISensorHintBase::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x10690a60
{
	validator.pSensor = this;
	validator.pAI = m_pAI;
	validator.validatorCallback = HintValidatorCallback;
	return true;

}

bool TAISensorHintBase::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // STUB: SHH 0x10690a90
{
	// Recover the retail control flow and call sites.

	return false;










}









void TAISensorHintBase::CreateHintMemories(TArray<IInstancePtr<IAIHint> >& dValidNodes) // STUB: SHH 0x10690ac0
{










	// Recover the retail control flow and call sites.
















































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10690f70 ??_GTAISensorHintBase@@UAEPAXI@Z
