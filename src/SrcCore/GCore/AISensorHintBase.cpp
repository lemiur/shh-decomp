#include "XMLHeader.h"
#include "AISensorHintBase.h"
#include "StdDynArray.hpp"
#include "StdDynArray.hpp"
#include "IAIHint.h"
#include "AI.h"
#include "AIWorkingMemory.h"
#include "AIDatabase.h"
#include "AITools.h"
#include "HintBoundTypeNames.h"


























// Reserves room for 128 hints.
TAISensorHintBase::TAISensorHintBase() : m_nKnownNodes(0) // FUNCTION: SHH 0x10690760
{
	m_dHints.Reserve(128);
}
// Has nothing to release beyond the members.
TAISensorHintBase::~TAISensorHintBase() // FUNCTION: SHH 0x106907f0
{

}








// Only calls the base class: hints are not loaded but found again by the next update.
void TAISensorHintBase::Load() // FUNCTION: SHH 0x10690850
{
	Parent::Load();
}
// Only calls the base class: the hints that were found are not saved.
void TAISensorHintBase::Save() // FUNCTION: SHH 0x10690870
{
	Parent::Save();
}







// Forgets the hints of this sensor's type and remembers the valid ones that are in range now. Subclasses choose
// the check in SetupValidator() and can call off the search there. Always returns false.
bool TAISensorHintBase::UpdateSensor() // FUNCTION: SHH 0x10690890
{
	if (!Parent::UpdateSensor())
	{
		return false;
	}

	// Forget the hints of this type; the valid ones are remembered again below.

	TAIWMFact hintFact;
	hintFact.SetFactType(FACT_Hint, 1.0f);
	hintFact.SetHintType(m_pSensorRecord->eHintType, 1.0f);
	m_pAI->GetWorkingMemory()->ClearWMFacts(hintFact);

	TAIHintValidatorStruct validator;




	if (!SetupValidator(validator))
	{
		return false;
	}



	m_dHints.Clear();
	TAITools::FindHints(m_pAI, m_pSensorRecord->eHintType, m_dHints, &validator, 0.0f);



	if (m_dHints.Length() == 0)
	{
		return false;
	}





	m_nKnownNodes = m_dHints.Length();
	CreateHintMemories(m_dHints);
	return false;
}
// Selects the check that every hint must pass. An override returns false to skip the search.
bool TAISensorHintBase::SetupValidator(TAIHintValidatorStruct& validator) // FUNCTION: SHH 0x10690a60
{
	validator.pSensor = this;
	validator.pAI = m_pAI;
	validator.validatorCallback = HintValidatorCallback;
	return true;

}
// Accepts hints that an AI may use on its own, without being ordered to.
bool TAISensorHintBase::HintValidatorCallback(TAI* pAI, TAISensorHintBase* pSensor, IAIHint* pHint) // FUNCTION: SHH 0x10690a90
{
	if (!pHint)
	{
		return false;
	}



	if (!pHint->CanUseAutonomously())
	{
		return false;
	}

	return true;
}







// Stores each hint in working memory, with a confidence for its position that falls from 1 nearby to almost 0
// for the farthest one. If there are any, the brain is told to choose a new action.
void TAISensorHintBase::CreateHintMemories(TArray<IInstancePtr<IAIHint> >& dValidNodes) // FUNCTION: SHH 0x10690ac0
{
	IAIHint* pHint = 0;
	float fDistSq = 0.0f;
	float fMaxDistSq = 0.0f;
	float fConfidence = 0.0f;
	TAIWMFact* pFact = 0;
	TVector vToHint;

	// The farthest hint sets the scale for the confidence of the others.


	for (int iNode = 0; iNode < dValidNodes.Length(); ++iNode)
	{
		pHint = dValidNodes.At(iNode).GetPtr();
		if (pHint)
		{

			const TVector& vHintPos = pHint->Mtx_GetPosition();
			vToHint = vHintPos - m_pAI->GetPosition();
			fDistSq = vToHint.LengthSquared();
			if (fDistSq > fMaxDistSq)
			{
				fMaxDistSq = fDistSq;
			}
		}
	}





	fMaxDistSq += 0.1f;

	for (int iNode = 0; iNode < dValidNodes.Length(); ++iNode)
	{
		pHint = dValidNodes.At(iNode).GetPtr();

		if (pHint)
		{
			pFact = m_pAI->GetWorkingMemory()->CreateWMFact(FACT_Hint);
			if (pFact)
			{
				pFact->SetHintType(pHint->GetHintType(), 1.0f);


				pFact->SetTargetObject(pHint->id, 1.0f);



				const TVector& vHintPos = pHint->Mtx_GetPosition();
				vToHint = vHintPos - m_pAI->GetPosition();
				fDistSq = vToHint.LengthSquared();
				fConfidence = (fMaxDistSq - fDistSq) / fMaxDistSq;
				pFact->SetPos(vHintPos, fConfidence);
			}
		}
	}

	if (dValidNodes.Length())
		m_pAI->GetBrain()->Set_SelectAction(true);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10690f70 ??_GTAISensorHintBase@@UAEPAXI@Z
