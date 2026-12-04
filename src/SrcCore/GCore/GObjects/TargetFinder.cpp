#include "TargetFinder.h"
#include "ICharacter.h"
#include "AI.h"
#include "StdAssert.h"
#include "CharScriptImplement.h"
#include "GCharGrappling.h"



















TTargetFinder::TTargetFinder(ICharacter* pCharacter) // STUB: SHH 0x106e9e70 // Needs the character/proximity query, prospect filters or grapple state.
{











}


void TTargetFinder::UpdateCharacters() // STUB: SHH 0x106ea0b0 // Needs the character prospect update and validity filters.
{
	// Needs the character prospect update and validity filters.














































































}

int TTargetFinder::GetClosestTarget(const TVector& direction, float cosAngle, int excludeTarget) // STUB: SHH 0x106ea600 // Needs the angle and distance filtering of character prospects.
{
	// Needs the angle and distance filtering of character prospects.
	return 0;




























}

void TTargetFinder::FindProspects(unsigned int mode, unsigned int type) // FUNCTION: SHH 0x106ea780
{
	if (mode == 1)
		m_Search = 0;
	FindProspects(mode, m_dProspects[mode], type);
}


void TTargetFinder::FindCharacters() // FUNCTION: SHH 0x106ea7c0
{
	FindProspects(0, m_dCharacters, GTARGETTYPE_CHARACTER);
}


bool TTargetFinder::AddCharacterProspect(IObject* pObject, TGTargeterTransform& transform, TArray<TGTargetProspect>& prospectList) // FUNCTION: SHH 0x106ea7e0
{
	if (pObject)
	{


		TGTargetProspect prospect;
		prospect.type = GTARGETTYPE_NONE;
		pObject->GetAsTarget(prospect, m_pMe, transform);
		ASSERTMSG(prospect.type & GTARGETTYPE_CHARACTER, "Adding a object to the character prospect list which is not a character!");



		if (prospect.type & GTARGETTYPE_CHARACTER)
		{
			prospectList.Add(prospect);
			return true;
		}
	}
	return false;
}


bool TTargetFinder::AddBreakableProspect(IObject* pObject, TGTargeterTransform& transform, TArray<TGTargetProspect>& prospectList) // STUB: SHH 0x106ea8d0 // Needs the breakable object prospect filters.
{
	// Needs the breakable object prospect filters.
	return false;





























}

bool TTargetFinder::AddPickupProspect(IObject* pObject, TGTargetProspect& prospect, TArray<TGTargetProspect>& prospectList) // STUB: SHH 0x106eaa20 // Needs the pickup object prospect filters.
{
	// Needs the pickup object prospect filters.
	return false;





















































}

void TTargetFinder::FindProspects(unsigned int mode, TArray<TGTargetProspect>& dProspects, unsigned int type) // STUB: SHH 0x106eaf30 // Needs the proximity query and prospect selection.
{
	// Needs the proximity query and prospect selection.



























































































}

ICharacter* TTargetFinder::GetCharacterTarget() const // FUNCTION: SHH 0x106eb570
{
	return rtti_cast<ICharacter>(TGO::GetObject(m_idTarget, false));
}

int TTargetFinder::GetTarget() const // FUNCTION: SHH 0x106eb5a0
{
	if (m_pMe->pScriptData->m_grappleManager->IsGrappling())
		if (ICharacter* pPartner = m_pMe->pScriptData->m_grappleManager->GetPartner(0))
			return pPartner->GetID();
	return m_idTarget;
}

void TTargetFinder::Tick(float elapsed) // FUNCTION: SHH 0x106eb610
{
	if (m_pMe->AI() && m_pMe->GetAI()->GetBrain()->Get_TargetObject() != 0)
	{

		m_idTarget = m_pMe->GetAI()->GetBrain()->Get_TargetObject();
	}

}

// FUNCTION: SHH 0x106ebca0 ??0?$TArray@UTGTargetProspect@@@@QAE@XZ
template TArray<TGTargetProspect>::TArray();
// FUNCTION: SHH 0x106ebd20 ?Clear@?$TArray@UTGTargetProspect@@@@QAEXXZ
template void TArray<TGTargetProspect>::Clear();
// FUNCTION: SHH 0x106ebdc0 ?Add@?$TArray@UTGTargetProspect@@@@QAEHABUTGTargetProspect@@@Z
template int TArray<TGTargetProspect>::Add(TGTargetProspect const&);
// FUNCTION: SHH 0x106ebf70 ?Remove@?$TArray@UTGTargetProspect@@@@QAE_NH@Z
template bool TArray<TGTargetProspect>::Remove(int);
// FUNCTION: SHH 0x106ebfe0 ?Erase@?$TArray@UTGTargetProspect@@@@QAEXPAUTGTargetProspect@@0@Z
template void TArray<TGTargetProspect>::Erase(TGTargetProspect*, TGTargetProspect*);
// FUNCTION: SHH 0x106ec100 ?Expand@?$TArray@UTGTargetProspect@@@@AAEXH@Z
template void TArray<TGTargetProspect>::Expand(int);
// FUNCTION: SHH 0x106ec1a0 ?MoveToNewBuffer@?$TArray@UTGTargetProspect@@@@AAEXXZ
template void TArray<TGTargetProspect>::MoveToNewBuffer();
// FUNCTION: SHH 0x106ec2a0 ?SetAllocLength@?$TArray@UTGTargetProspect@@@@QAEXH@Z
template void TArray<TGTargetProspect>::SetAllocLength(int);
// FUNCTION: SHH 0x106ec510 ?Allocate@?$TArray@UTGTargetProspect@@@@CAPAUTGTargetProspect@@H@Z
template TGTargetProspect* TArray<TGTargetProspect>::Allocate(int);
