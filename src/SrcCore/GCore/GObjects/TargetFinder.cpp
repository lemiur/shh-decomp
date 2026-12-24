#include "XMLHeader.h"
#include "TargetFinder.h"
#include "ICharacter.h"
#include "AI.h"
#include "StdAssert.h"
#include "CharScriptImplement.h"
#include "GCharGrappling.h"
#include "TargetProspect.h"
#include "IPickup.h"
#include "GPhysicsData.h"
#include "ITriggerActivate.h"
#include "../AIAttributes.h"
#include "../AIWorkingMemory.h"
#include "ScriptCharacter.h"
#include "../../../Slayer/Standard/StdMathTrig.h"
#ifdef GetObject
#undef GetObject
#endif




// Starts without a target. Objects to break are searched for within 300 units of the character, and pickups and
// usable triggers within 128 units.
TTargetFinder::TTargetFinder(ICharacter* pCharacter) // FUNCTION: SHH 0x106e9e70
{
	m_defaultProspect.type = GTARGETTYPE_NONE;
	m_defaultProspect.id = 0;
	m_defaultProspect.angle = 0;
	m_defaultProspect.xzDistSq = 0.0f;
	m_defaultProspect.y = 0.0f;
	m_pMe = pCharacter;
	m_idTarget = 0;

	m_proximity[0] = TProximity(m_pMe->Mtx_GetPosition(), 300.0f);
	m_proximity[1] = TProximity(m_pMe->Mtx_GetPosition(), 128.0f);
}

// Updates the character list without rebuilding it. Removes characters that are gone, dead, beyond the AI's
// outer wait radius or not to be attacked, and adds known enemies within 50 units of height, at any distance.
// The player skips enemies whose AI is off. Sorts the list again, best first, if it changed.
void TTargetFinder::UpdateCharacters() // FUNCTION: SHH 0x106ea0b0
{
	bool bChanged = false;
	for (int i = m_dCharacters.Length() - 1; i >= 0; i--)
	{
		IObject* pObj = TGO::GetObject(m_dCharacters[i].id, false);
		if (!pObj || pObj->m_health.current <= 0.0 ||
			(pObj->Mtx_GetPosition() - m_pMe->Mtx_GetPosition()).LengthSquared() > m_pMe->GetAI()->GetAttributes()->Get_OuterWaitRadius() * m_pMe->GetAI()->GetAttributes()->Get_OuterWaitRadius())
		{
			m_dCharacters.Remove(i);
			bChanged = true;
		}
		else if (!m_pMe->m_script->AI_ShouldAttack(m_dCharacters[i].id, false))
		{
			m_dCharacters.Remove(i);
			bChanged = true;
		}
	}

	const TArray<unsigned int>& dEnemies = m_pMe->GetAI()->GetWorkingMemory()->GetCachedEnemies(m_pMe->GetAI());
	TGTargeterTransform aTransform;
	aTransform.pos = m_pMe->Mtx_GetWorld().rl;
	Matrix3Inverse(&aTransform.invRotation, m_pMe->Mtx_GetWorld().Get_Matrix3());
	for (int i = 0, n = dEnemies.Length(); i < n; i++)
	{
		ICharacter* pChar = static_cast<ICharacter*>(TGO::GetObject(dEnemies[i], false));
		if (pChar)
		{
			if (pChar->m_health.current <= 0.0)
				continue;
			if (m_pMe == TGO::GetPlayer() && !pChar->GetAI()->Enabled())
				continue;

			float maxY = 50.0f;
			if (MAbs(pChar->Mtx_GetPosition().y - m_pMe->Mtx_GetPosition().y) < maxY)
			{
				TGTargetProspect aProspect;
				aProspect.type = GTARGETTYPE_NONE;
				pChar->GetAsTarget(aProspect, m_pMe, aTransform);
				bool bFound = false;
				for (int j = m_dCharacters.Length() - 1; j >= 0; j--)
				{
					if (m_dCharacters[j].id == aProspect.id)
					{
						bFound = true;
						break;
					}
				}
				if (bFound)
					continue;

				if (aProspect.type != GTARGETTYPE_NONE)
				{
					m_dCharacters.Add(aProspect);
					bChanged = true;
				}
			}
		}
	}

	if (bChanged)
	{
		TSortProspectsDefault sorter(m_pMe);
		SortProspects(m_dCharacters, sorter);
	}















}
// Returns the ID of the listed character closest to straight ahead, within cosAngle and toward direction, or 0.
int TTargetFinder::GetClosestTarget(const TVector& direction, float cosAngle, int excludeTarget) // FUNCTION: SHH 0x106ea600
{
	float bestDot = -1.0f;
	int bestTarget = 0;
	for (int i = 0; i < m_dCharacters.Length(); i++)
	{
		if (m_dCharacters[i].id != excludeTarget)
		{
			IObject* pObj = TGO::GetObject(m_dCharacters[i].id, false);
			if (pObj)
			{
				TVector vDir = (pObj->Mtx_GetPosition() - m_pMe->Mtx_GetPosition()).Normal();
				float dot = m_pMe->Mtx_GetWorld().rz ^ vDir;
				if (dot > cosAngle && (vDir ^ direction) > 0.0f && dot > bestDot)
				{
					bestDot = dot;
					bestTarget = m_dCharacters.At(i).id;
				}
			}
		}
	}
	return bestTarget;











}
// Rebuilds the target list of a mode: 0 for combat, 1 for pickups and usable triggers.
void TTargetFinder::FindProspects(unsigned int mode, unsigned int type) // FUNCTION: SHH 0x106ea780
{
	if (mode == 1)
		m_Search = 0;
	FindProspects(mode, m_dProspects[mode], type);
}

// Rebuilds the character list, unsorted: a player's known enemies, or only the brain's target for an AI.
void TTargetFinder::FindCharacters() // FUNCTION: SHH 0x106ea7c0
{
	FindProspects(0, m_dCharacters, GTARGETTYPE_CHARACTER);
}

// Adds the object to the list if it presents itself as a character. Returns true if it was added.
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

// Adds a breakable object if no scenery blocks a level line to it. Returns true if it was added.
bool TTargetFinder::AddBreakableProspect(IObject* pObject, TGTargeterTransform& transform, TArray<TGTargetProspect>& prospectList) // FUNCTION: SHH 0x106ea8d0
{
	if (pObject)
	{
		TGTargetProspect prospect;
		prospect.type = GTARGETTYPE_NONE;
		pObject->GetAsTarget(prospect, m_pMe, transform);
		if (prospect.type & GTARGETTYPE_BREAKABLE)
		{
			TCollision coll;
			TVector target = pObject->Mtx_GetPosition();
			TVector source = m_pMe->Mtx_GetPosition();
			source.y += 24.0;
			target.y = source.y;
			if (!TGO::TestCollision_LineTrace(coll, source, target, 0.0f, 4, 0, 0))
			{
				prospectList.Add(prospect);
				return true;
			}
		}
	}
	return false;










}
// Adds a pickup within 45 units across and 74 up, or in clear sight. An AI only gets those it may pick up.
bool TTargetFinder::AddPickupProspect(IObject* pObject, TGTargetProspect& prospect, TArray<TGTargetProspect>& prospectList) // FUNCTION: SHH 0x106eaa20
{
	IPickup* pPickup = rtti_cast<IPickup>(pObject);
	if (pPickup && (!m_pMe->AI() || pPickup->CanAIPickup()))
	{
		TVector targetPos = pPickup->Mtx_GetPosition();
		TVector match = m_pMe->Mtx_GetPosition();
		targetPos.y = 0.0f;
		match.y = 0.0f;
		TVector diff(targetPos.x - match.x, targetPos.y - match.y, targetPos.z - match.z);
		float xzDistSq = diff.LengthSquared();
		targetPos.y = pPickup->Mtx_GetPosition().y;
		match.y = m_pMe->Mtx_GetPosition().y;

		if (xzDistSq < 2025.0)
		{
			float yDiff = targetPos.y - match.y;
			if (yDiff > -1.0 && yDiff < 74.0)
			{
				prospectList.Add(prospect);
				return true;
			}
		}

		targetPos.y += 3.0;











		ASSERTMSG((targetPos).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", targetPos.x, targetPos.y, targetPos.z, __LINE__, __FILE__));





		match.y += 40.0;
		ASSERTMSG((match).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", match.x, match.y, match.z, __LINE__, __FILE__));

		physics::tests::TWorldTraceOutput info;
		if (!TGO::TestCollision_LineTrace(info, match, targetPos, 0.0f, 0x14, 0, 0) || info.m_hitObject == pPickup)
		{
			prospectList.Add(prospect);
			return true;
		}
	}
	return false;
}

// Clears the list and fills it with possible targets, unsorted. Mode 0 finds the character's known enemies and,
// for the player only, breakable objects within 300 units; an AI gets only the character its brain targets.
// Mode 1 finds pickups and usable triggers within 128 units and ignores the type parameter. Any other mode
// leaves the list empty.
void TTargetFinder::FindProspects(unsigned int mode, TArray<TGTargetProspect>& dProspects, unsigned int type) // FUNCTION: SHH 0x106eaf30
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "FindProspects");
	dProspects.Clear();

	TGTargeterTransform aTransform;
	aTransform.pos = m_pMe->Mtx_GetWorld().rl;
	Matrix3Inverse(&aTransform.invRotation, m_pMe->Mtx_GetWorld().Get_Matrix3());

	switch (mode)
	{
	case 0:
		m_proximity[0].location = m_pMe->Mtx_GetPosition();
		if ((type & GTARGETTYPE_CHARACTER) && m_pMe->GetAI())
		{
			if (m_pMe->AI())
			{
				if (m_pMe->GetAI()->GetBrain()->Get_TargetType() == TARGET_Character)
				{
					AddCharacterProspect(TGO::GetObject(m_pMe->GetAI()->GetBrain()->Get_TargetObject(), false), aTransform, dProspects);
				}
			}
			else
			{
				const TArray<unsigned int>& dEnemies = m_pMe->GetAI()->GetWorkingMemory()->GetCachedEnemies(m_pMe->GetAI());
				for (int i = 0; i < dEnemies.Length(); i++)
				{
					AddCharacterProspect(TGO::GetObject(dEnemies[i], false), aTransform, dProspects);
				}
			}
		}

		if ((type & GTARGETTYPE_BREAKABLE) && TGO::GetPlayer() == m_pMe)
		{
			m_dObjectList.Clear();
			TGO::List_GetNearObject(m_dObjectList, m_proximity[0], 0x200);
			for (int i = 0; i < m_dObjectList.Length(); i++)
			{
				AddBreakableProspect(m_dObjectList[i], aTransform, dProspects);
			}
		}
		break;

	case 1:
		m_dObjectList.Clear();
		m_proximity[1].location = m_pMe->Mtx_GetPosition() + TVector(0.0f, 50.0f, 0.0f);
		TGO::List_GetNearObject(m_dObjectList, m_proximity[1], 0x4000);
		for (int i = 0; i < m_dObjectList.Length(); i++)
		{
			IObject* pObj = m_dObjectList.At(i);
			TGTargetProspect aProspect;
			aProspect.type = GTARGETTYPE_NONE;
			pObj->GetAsTarget(aProspect, m_pMe, aTransform);
			if (aProspect.type & GTARGETTYPE_PICKUP)
			{
				AddPickupProspect(pObj, aProspect, dProspects);
			}
			else if (aProspect.type & GTARGETTYPE_TRIGGERACTIVATE)
			{
				ITriggerActivate* trigger = rtti_cast<ITriggerActivate>(pObj);























				ASSERTMSG(trigger != NULL, "Attempting to target TRIGGERACTIVATE interaction which is not an ITriggerActivate!");
				dProspects.Add(aProspect);
			}
		}
		break;
	}




	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Returns the current target if it is a character, else null. Unlike GetTarget(), ignores grapple partners.
ICharacter* TTargetFinder::GetCharacterTarget() const // FUNCTION: SHH 0x106eb570
{
	return rtti_cast<ICharacter>(TGO::GetObject(m_idTarget, false));
}
// Returns the ID of the partner while grappling, otherwise of the chosen target, or 0 if there is none.
int TTargetFinder::GetTarget() const // FUNCTION: SHH 0x106eb5a0
{
	if (m_pMe->pScriptData->m_grappleManager->IsGrappling())
		if (ICharacter* pPartner = m_pMe->pScriptData->m_grappleManager->GetPartner(0))
			return pPartner->GetID();
	return m_idTarget;
}
// Takes over the target object of the AI's brain, if it has one. Without AI control the target stays.
void TTargetFinder::Tick(float elapsed) // FUNCTION: SHH 0x106eb610
{
	if (m_pMe->AI() && m_pMe->GetAI()->GetBrain()->Get_TargetObject() != 0)
	{

		m_idTarget = m_pMe->GetAI()->GetBrain()->Get_TargetObject();
	}

}

// FUNCTION: SHH 0x106ebca0 ??0?$TArray@UTGTargetProspect@@@@QAE@XZ

// FUNCTION: SHH 0x106ebd20 ?Clear@?$TArray@UTGTargetProspect@@@@QAEXXZ

// FUNCTION: SHH 0x106ebdc0 ?Add@?$TArray@UTGTargetProspect@@@@QAEHABUTGTargetProspect@@@Z

// FUNCTION: SHH 0x106ebf70 ?Remove@?$TArray@UTGTargetProspect@@@@QAE_NH@Z

// FUNCTION: SHH 0x106ebfe0 ?Erase@?$TArray@UTGTargetProspect@@@@QAEXPAUTGTargetProspect@@0@Z

// FUNCTION: SHH 0x106ec100 ?Expand@?$TArray@UTGTargetProspect@@@@AAEXH@Z

// FUNCTION: SHH 0x106ec1a0 ?MoveToNewBuffer@?$TArray@UTGTargetProspect@@@@AAEXXZ

// FUNCTION: SHH 0x106ec2a0 ?SetAllocLength@?$TArray@UTGTargetProspect@@@@QAEXH@Z

// FUNCTION: SHH 0x106ec510 ?Allocate@?$TArray@UTGTargetProspect@@@@CAPAUTGTargetProspect@@H@Z

