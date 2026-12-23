#include "GCharGrappling.h"
#include "CharScriptImplement.h"
#include "GameCharState.h"
#include "ICharacter.h"
#include "GO.h"
#include "StdMem_Track.h"
#include "TargetFinder.h"
#include "TargetHoming.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "SceneBoneAnimAPI.h"
#include "StdTime.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#undef GetObject
#include "ICharacterCapsules.h"
#include "ScriptCharacter.h"









// Creates the physics controller that holds this character in place whenever someone grabs it.
TGrappleManager::TGrappleManager(ICharacter* self) // FUNCTION: SHH 0x106e5780
	: m_enabled(false), m_driver(false), m_timeUngrappled(0.0f), m_self(self), m_bFirstTick(true), m_bKeepAtSameHeights(true), m_bDontAllowAttakerMovement(false), m_bShouldHeadAnimateOnRelease(true), m_bSetMinimumY(false), m_minimumY(0.0f)
{
	m_physics = new TCommit_GrappleFollow(self);
}
// Ends any grapple and deletes the grapple physics.
TGrappleManager::~TGrappleManager() // FUNCTION: SHH 0x106e5880
{
	ReleaseAll();
	delete m_physics;
}
// Marks the character as not grappling, without telling its partners or restoring collisions.
void TGrappleManager::Reset() // FUNCTION: SHH 0x106e5900
{


	m_enabled = false; m_driver = false;
	m_timeUngrappled = 0.0f; m_bFirstTick = true;
}
// Breaks the grapple when either side dies or leaves its grab animation; drops partners that are gone.
void TGrappleManager::Tick() // FUNCTION: SHH 0x106e5930 // Check the health-test local and restored partner lookup against retail.
{
	if (!IsGrappling())
		return;




	if (IsFollower())
	{


		m_timeUngrappled = 0.0f;

		if (!m_self->m_pPhysicsControl || m_self->m_pPhysicsControl->GetType() != GCOMMIT_GRAPPLEDEFEND)
		{
			m_self->Phys_RemoveController();
			m_self->m_pPhysicsControl = m_physics;
		}
	}
	else
		m_timeUngrappled += TTickTime::m_tickTime;

	if (InGrappleSequence())
	{


		if (!TGO::Cine_IsCutsceneRunning())
		{
			for (int i = m_partners.Length() - 1; i >= 0; --i)
			{
				ICharacter* pPartner = GetPartner(i);
				if (pPartner)
				{
					if (!pPartner->pScriptData->m_grappleManager->InGrappleSequence() || !pPartner->pScriptData->m_grappleManager->IsPartner(m_self->GetID()))
					{
						Break();
						break;
					}
				}
				else
					ReleasePartner(m_partners[i]);
			}
		}


		bool bDead = false;
		if (m_self->Health_Get() <= 0.0f)
			bDead = true;
		if (!bDead)
		{
			for (int i = m_partners.Length() - 1; i >= 0; --i)
			{
				ICharacter* pPartner = GetPartner(i);
				if (pPartner->Health_Get() <= 0.0f)
				{
					bDead = true;
					break;
				}
			}
		}

		if (bDead)
			Break();
	}
	else if (!m_bFirstTick)
		Break();


	m_bFirstTick = false;


}
// Grabs the target finder's current target, with the same fallbacks as Grab.
void TGrappleManager::GrabTarget(bool bKeepAtSameHeights, bool bDontAllowAttakerMovement, bool bSetMinimumY, bool bSetMaximumXZ) // FUNCTION: SHH 0x106e5ba0
{
	if (!m_self || !m_self->pScriptData || !m_self->pScriptData->m_pTargetFinder)
		return;
	int targetId = m_self->pScriptData->m_pTargetFinder->GetTarget();
	Grab(targetId, bKeepAtSameHeights, bDontAllowAttakerMovement, bSetMinimumY, bSetMaximumXZ);
}
// Lets the grabbed character take over as attacker, with this character as its victim. For one partner only.
void TGrappleManager::FlipAttackerAndDefender() // FUNCTION: SHH 0x106e5c20 // Check the assertion and script-category relocations with match.exe.
{
	ASSERT(m_partners.Length() == 1);
	ASSERT(IsDriver());

	if (m_partners.Length() != 1)
		return;


	ICharacter* pDriver = GetPartner(0);


	if (IsFollower())
		m_self->Phys_RemoveController();

	if (m_self->pState)
	{
		m_self->pState->RemoveCatOverrideFromCur(0x10);
		m_self->pState->RemoveCatOverrideFromCur(0x0f);
	}

	while (m_partners.Length())
	{
		m_partners.RemoveItem(m_partners.Front());
		if (m_partners.IsEmpty() && m_self->pState)
		{
			m_self->pState->RemoveCatOverrideFromCur(0x10);
			m_self->pState->RemoveCatOverrideFromCur(0x0f);
		}
	}




	m_enabled = false;
	m_driver = false;




	pDriver->pState->AddCatOverrideToCur(0x0f);
	m_self->pState->AddCatOverrideToCur(0x10);

	pDriver->pScriptData->m_grappleManager->Grab(m_self->GetID(), m_bKeepAtSameHeights, m_bDontAllowAttakerMovement, m_bSetMinimumY, false);

	TCommit_GrappleFollow* pGrappleFollow = rtti_cast<TCommit_GrappleFollow>(m_self->m_pPhysicsControl);

	ASSERT(pGrappleFollow);
}
// Grabs the target, else the last attacker or victim. The victim's two-handed item fades out or is dropped.
void TGrappleManager::Grab(int targetId, bool bKeepAtSameHeights, bool bDontAllowAttakerMovement, bool bSetMinimumY, bool bSetMaximumXZ) // FUNCTION: SHH 0x106e5f10
{
	if (!m_self || !m_self->pScriptData || !m_self->pScriptData->m_pTargetFinder)
		return;

	ICharacter* target = rtti_cast<ICharacter>(TGO::GetObject(targetId, false));
	if (!target && m_self->DLG.m_lastHitBy != 0 && m_self->GetID() != m_self->DLG.m_lastHitBy)
		target = rtti_cast<ICharacter>(TGO::GetObject(m_self->DLG.m_lastHitBy, false));
	if (!target && m_self->m_lastGuyIHit != 0)
		target = rtti_cast<ICharacter>(TGO::GetObject(m_self->m_lastGuyIHit, false));
	if (!target)
		return;

	m_bKeepAtSameHeights = bKeepAtSameHeights;
	m_bDontAllowAttakerMovement = bDontAllowAttakerMovement;
	m_bSetMinimumY = bSetMinimumY;
	m_minimumY = target->Mtx_GetPosition().y;

	if (TGO::Cine_IsCutsceneRunning() && !target)
	{
		TArray<ICharacter*> dChar;
		TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChar), TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
		float bestDist = 1e38f;
		for (int i = 0; i < dChar.Length(); ++i)
		{
			if (m_self != dChar[i])
			{
				float dist = (m_self->Mtx_GetWorld().rl - dChar[i]->Mtx_GetWorld().rl).Length();
				if (dist < bestDist)
				{
					target = dChar[i];
					bestDist = dist;
				}
			}
		}
	}

	if (!target || !target->pScriptData || !target->pScriptData->m_grappleManager)
		return;

	if (IsDriver() && IsPartner(target->GetID()))
		return;

	if (IsFollower() && IsPartner(target->GetID()))
		Release();

	TGO::SetRelativeObjectTickOrder(m_self, target);

	m_enabled = true;
	m_self->Phys_SetCharacterCollisions(false);
	m_driver = true;
	if (!m_partners.Contains(target->GetID()))
		m_partners.Add(target->GetID());

	m_self->m_lastGuyIHit = target->GetID();

	m_self->ExecuteScript(TIDStringLiteral("GrappleStart"), 0.0f, 0);

	target->pScriptData->m_grappleManager->Grabbed(m_self, bDontAllowAttakerMovement, bSetMinimumY, bSetMaximumXZ);

	IPickup* pItem = NULL;
	if (target->Inventory())
		pItem = target->Inventory()->HeldItem();
	if (pItem && pItem->GetHand() == 2)
	{
		if (pItem->CanPack(target) && TGO::GetPlayer() == target)
		{
			pItem->FadeDown(2.5f);
		}
		else
		{
			target->Inventory()->Drop(pItem);
		}
	}

	m_bFirstTick = true;







}
// Makes this character a victim: it follows the attacker and no longer collides with other characters.
void TGrappleManager::Grabbed(ICharacter* attacker, bool bDontAllowAttakerMovement, bool bSetMinimumY, bool bSetMaximumXZ) // FUNCTION: SHH 0x106e6650
{
	int attackerId = attacker->GetID();
	if (!m_partners.Contains(attackerId))
		m_partners.Add(attackerId);

	m_enabled = true;
	m_self->Phys_SetCharacterCollisions(false);
	m_driver = false;
	m_self->m_lastHitBy = attackerId;

	if (m_timeUngrappled > 0.5)
		m_self->Rumble("grabbed", 0.0f, 0.0f, 0.0f, false, 0, 0.0f);

	m_physics->SetDriver(attacker);
	m_self->m_pPhysicsControl = m_physics;
	m_physics->FindGrappleBone();
	m_physics->DisablePositioningForThisFrameOnly();
	m_physics->SetKeepAtSameHeights(attacker->pScriptData->m_grappleManager->m_bKeepAtSameHeights);
	m_physics->m_bDontAllowAttakerMovement = bDontAllowAttakerMovement;
	m_physics->m_bSetMinimumY = bSetMinimumY;
	m_physics->m_minimumY = m_self->Mtx_GetPosition().y;

	m_self->ExecuteScript(TIDStringLiteral("GrappleStart"), 0.0f, 0);










}
// Ends the grapple for this character and, if it is the attacker, for all of its victims.
void TGrappleManager::Release() // FUNCTION: SHH 0x106e6800
{


	if (IsDriver())
	{
		for (int i = 0; i < m_partners.Length(); ++i)
		{
			ICharacter* pPartner = rtti_cast<ICharacter>(TGO::GetObject(m_partners[i], false));
			if (pPartner)
				pPartner->pScriptData->m_grappleManager->ReleaseAll();
		}
		ReleaseAll();
	}
	else if (IsFollower())
	{
		ICharacter* pDriver = rtti_cast<ICharacter>(TGO::GetObject(m_partners[0], false));
		if (pDriver)
			pDriver->pScriptData->m_grappleManager->ReleasePartner(m_self->GetID());
		ReleaseAll();
	}
}
// Ends the grapple by force: both sides run their "GrappleLost" script and return to a normal state.
void TGrappleManager::Break() // FUNCTION: SHH 0x106e6960
{
	if (IsDriver())
	{
		for (int i = 0; i < m_partners.Length(); ++i)
		{
			ICharacter* pPartner = rtti_cast<ICharacter>(TGO::GetObject(m_partners[i], false));
			if (pPartner)
				pPartner->pScriptData->m_grappleManager->OnGrappleBroken();
		}
		Release();
		OnGrappleBroken();
	}
	else
	{
		ICharacter* pPartner = GetPartner(0);
		if (pPartner)
			pPartner->pScriptData->m_grappleManager->Break();
		OnGrappleBroken();
	}
}
// Drops all partners on this side only. Character collisions come back unless it is dead or dying.
void TGrappleManager::ReleaseAll() // FUNCTION: SHH 0x106e6a50
{
	if (!IsGrappling())
		return;
	if (IsFollower())
	{
		m_self->m_pMesh->StopPositioningUsingAHO();
		m_self->Phys_RemoveController();
	}
	if (m_self->pState)
	{
		m_self->pState->RemoveCatOverrideFromCur(0x10);
		m_self->pState->RemoveCatOverrideFromCur(0x0f);
	}
	while (m_partners.Length())
	{
		ReleasePartner(m_partners.Front());
	}
	m_enabled = false;
	if (m_self->Health_Get() > 0.0f && m_self->m_deathCountdown <= 0.0)
	{
		m_self->Phys_SetCharacterCollisions(true);
	}



}
// Drops one partner. If it was the last, the grapple ends, but a victim's follow physics stays in place.
void TGrappleManager::ReleasePartner(int partnerId) // FUNCTION: SHH 0x106e6b90
{
	if (!IsGrappling())
		return;
	m_partners.RemoveItem(partnerId);
	if (m_partners.IsEmpty())
	{
		if (m_self->pState)
		{
			m_self->pState->RemoveCatOverrideFromCur(0x10);
			m_self->pState->RemoveCatOverrideFromCur(0x0f);
		}
		m_enabled = false;
		if (m_self->Health_Get() > 0.0f && m_self->m_deathCountdown <= 0.0)
		{
			m_self->Phys_SetCharacterCollisions(true);
		}
		m_driver = false;
	}






}
// Breaks the grapple when the character reacts to a hit.
void TGrappleManager::OnReaction(const TReactionExt& reaction) // FUNCTION: SHH 0x106e6c90
{
	if (IsGrappling())
		Break();
}

// Runs the scripts that react to a lost grapple and bring the character back to a normal state.
void TGrappleManager::OnGrappleBroken() // FUNCTION: SHH 0x106e6cc0
{
	m_self->ExecuteScript(TIDStringLiteral("GrappleLost"), 0.0f, 0);
	m_self->ExecuteScript(TIDStringLiteral("CallReturnFromCommittedState"), 0.0f, 0);
}
// Returns a grapple partner by index, or null if there is no grapple or the partner no longer exists.
ICharacter* TGrappleManager::GetPartner(int index) // FUNCTION: SHH 0x106e6d80
{
	if (!IsGrappling()) { return 0; }


	return rtti_cast<ICharacter>(TGO::GetObject(m_partners[index], false));
}
// Returns the attacker among the partners. Asserts if there is none, so it is only valid for a victim.
ICharacter* TGrappleManager::GetDriver() // FUNCTION: SHH 0x106e6dd0
{
	for (int i = 0; i < m_partners.Length(); ++i)
	{
		ICharacter* pThisGuy = rtti_cast<ICharacter>(TGO::GetObject(m_partners[i], false));


		ASSERT(pThisGuy);
		if (pThisGuy->pScriptData->m_grappleManager->IsDriver())
			return pThisGuy;
	}

	ASSERT(FALSE);
	return 0;
}
// Returns true if the current or the next animation is a grab or a reaction to a grab.
bool TGrappleManager::InGrappleSequence() const // FUNCTION: SHH 0x106e6ee0
{
	if (m_self->pState->IsCurCategory(0x0f, 0x10))
		return true;
	scripting::TSequence* nextSeq = m_self->pState->NextSequence();
	if (nextSeq && m_self->pState->IsCategory(nextSeq, 0x0f, 0x10))
		return true;
	return false;
}











// Starts without an attacker, and stops the character from homing in on a target.
TCommit_GrappleFollow::TCommit_GrappleFollow(ICharacter* owner) : TCommitCharacterPhysics(owner), m_bKeepAtSameHeights(true), m_bDontAllowAttakerMovement(false), m_bSetMinimumY(false), m_minimumY(0.0f), m_bDisableForThisFrameOnly(false), m_driver(0), m_grappleBone(-1), m_bShouldHeadAnimateOnRelease(true) // FUNCTION: SHH 0x106e6fe0
{
	if (pCharacter->pScriptData)
	{
		pCharacter->pScriptData->m_pTargetHomer->UnlockTarget();



	}
}
// Nothing to release beyond the base class.
TCommit_GrappleFollow::~TCommit_GrappleFollow() // FUNCTION: SHH 0x106e70b0
{


}
// Holds the character still; Event_PostPhysics moves it along with the attacker. Always returns true.
bool TCommit_GrappleFollow::Tick(float elapsed) // FUNCTION: SHH 0x106e70e0
{
	pCharacter->SetVelocityZero();
	return true;




}








































// Finds the attacker's "Attachment_Grapple" bone, the point at which the victim is held. Asserts if the
// skeleton has no such bone.
void TCommit_GrappleFollow::FindGrappleBone() // FUNCTION: SHH 0x106e7140
{
	m_grappleBone = TAnimationAPI::Skel_GetBoneIndex(GetDriver()->m_pMesh->GetSkelInst(), TIDStringLiteral("Attachment_Grapple"));









	ASSERTMSG(m_grappleBone != -1, TErrorString("Couldn't find Attachment_Grapple bone in skeleton of character %s", GetDriver()->GetName()));
}
// Returns the height change to apply to the victim: none while both must stay at the same height.
float TCommit_GrappleFollow::CalcDefenderDeltaY(float origDelta) const // FUNCTION: SHH 0x106e7250
{
	if (m_bKeepAtSameHeights)
	{
		return 0.0f;
	}
	return origDelta;
}
// Sets the attacker that the character follows.
void TCommit_GrappleFollow::SetDriver(ICharacter* driver) // FUNCTION: SHH 0x106e7270
{
	m_driver = driver->GetID();
}
// Moves the victim toward the attacker's grapple bone. If the way is blocked, the attacker also backs off.
void TCommit_GrappleFollow::Event_PostPhysics(TEventParams_PostPhysics& params) // FUNCTION: SHH 0x106e72a0
{
	if (m_bDisableForThisFrameOnly)
	{
		m_bDisableForThisFrameOnly = false;
		return;
	}

	ICharacter* pReactor = pCharacter;
	ICharacter* pDriver = GetDriver();
	if (!pReactor || !pDriver)
		return;

	if (pReactor->pState->IsCurCategory(0x10) && m_grappleBone != -1)
	{
		TMatrix4 reactorOriginTM;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pReactor->m_pMesh->GetSkelInst(), 0, reactorOriginTM);
		ASSERT(reactorOriginTM.ValidNumbers());

		TMatrix4 driverGrappleTM;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pDriver->m_pMesh->GetSkelInst(), m_grappleBone, driverGrappleTM);
		ASSERT(driverGrappleTM.ValidNumbers());

		TMatrix4 driverOriginTM;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pDriver->m_pMesh->GetSkelInst(), 0, driverOriginTM);
		ASSERT(driverOriginTM.ValidNumbers());





		driverGrappleTM.rz.y = 0.0f;
		driverGrappleTM.rz.Normalize();
		driverGrappleTM.ry = TVector::UNITY;
		driverGrappleTM.rx = driverGrappleTM.ry % driverGrappleTM.rz;

		TVector reactorDelta;
		reactorDelta = driverGrappleTM.rl - reactorOriginTM.rl;
		reactorDelta.y = CalcDefenderDeltaY(reactorDelta.y);

		TMatrix4 reactorWorldTM = driverGrappleTM;
		reactorWorldTM.rl = pReactor->Mtx_GetPosition();

		ASSERT(reactorWorldTM.ValidNumbers());
		unsigned int TestPhysicsClass = 0x2e007c;
		TestPhysicsClass &= ~((1 << PHYSICS_CLASS_PLAYER) | (1 << PHYSICS_CLASS_AI) | (1 << PHYSICS_CLASS_PLAYER_ONLY) | (1 << PHYSICS_CLASS_AI_ONLY));

		float reactorBoundHeight = pReactor->GetPrimaryBoundHeight();
		float reactorCylHeight = reactorBoundHeight * 0.4f;
		float reactorCylRadius = pReactor->GetPrimaryBoundRadius();
		if (pReactor->IsGrowingBoundActive())
			reactorCylRadius = pReactor->GetGrowingBoundRadius();
		float reactorCylVertOffset = reactorBoundHeight * 0.5f;
		TVector reactorStartPoint = reactorWorldTM.rl;
		reactorStartPoint.y += reactorCylVertOffset;
		TVector reactorEndPoint = reactorStartPoint + reactorDelta;



		m_debugReactorStart = reactorStartPoint;
		m_debugReactorEnd = reactorEndPoint;



		TArray<IObject*> collIgnoreList;
		collIgnoreList.Add(pReactor);
		collIgnoreList.Add(pReactor->pCapsules);
		collIgnoreList.Add(pDriver);
		collIgnoreList.Add(pDriver->pCapsules);

		TCollision output;

		m_bDebugReactorCollided = false;



		output.detected = false;
		bool test = TGO::TestCollision_CylinderTrace(output, reactorStartPoint, reactorEndPoint, reactorCylRadius, reactorCylHeight, TestPhysicsClass, NULL, &collIgnoreList);
		if (pDriver->GetInteractiveMesh() || !output.detected)
		{
			reactorWorldTM.rl += reactorDelta;
			if (m_bSetMinimumY)
			{
				if (reactorWorldTM.rl.y < m_minimumY)
					reactorWorldTM.rl.y = m_minimumY;
			}
			if (pReactor->id == 8080 && StrICmp(pReactor->m_script->GetScriptName(), "BloodBoss") == 0) reactorWorldTM.rl.y = -538.381f;
			pReactor->Mtx_SetWorldNoInterp(reactorWorldTM, true);

		}
		else
		{

			m_bDebugReactorCollided = true;
			m_debugReactorContactPoint = output.contactPoint;



			output.t = MClamp(output.t, 0.0f, 1.0f);
			TVector reacatorMost = reactorDelta * output.t * 0.99f;
			reactorWorldTM.rl += reacatorMost;

			if (m_bSetMinimumY)
			{
				if (reactorWorldTM.rl.y < m_minimumY)
					reactorWorldTM.rl.y = m_minimumY;
			}
			if (pReactor->id == 8080 && StrICmp(pReactor->m_script->GetScriptName(), "BloodBoss") == 0) reactorWorldTM.rl.y = -538.381f;
			pReactor->Mtx_SetWorldNoInterp(reactorWorldTM, true);

			if (!m_bDontAllowAttakerMovement)
			{
				TVector driverDelta;
				driverDelta = driverGrappleTM.rl - reactorWorldTM.rl;
				if (driverDelta.y > 0.0f)
					driverDelta.y = 0.0f;

				float driverBoundHeight = pDriver->GetPrimaryBoundHeight();
				float driverCylHeight = driverBoundHeight * 0.4f;
				float driverCylRadius = pDriver->GetPrimaryBoundRadius();
				if (pDriver->IsGrowingBoundActive())
					driverCylRadius = pDriver->GetGrowingBoundRadius();
				float cylVertOffset = driverBoundHeight * 0.5f;

				TVector newreactorDelta = -driverDelta;
				TVector driverStartPoint = driverOriginTM.rl;
				driverStartPoint.y += cylVertOffset;
				TVector driverEndPoint = driverStartPoint + newreactorDelta;

				// The driver branches below test the driver's id against the reactor's script name and set reactorWorldTM,
				// which nothing reads after the reactor has been placed (R36).
				m_bDebugAttackerCollided = false;
				m_debugAttackerStart = driverStartPoint;
				m_debugAttackerEnd = driverEndPoint;



				output.detected = false;
				bool test2 = TGO::TestCollision_CylinderTrace(output, driverStartPoint, driverEndPoint, driverCylRadius, driverCylHeight, TestPhysicsClass, NULL, &collIgnoreList);
				if (!output.detected)
				{
					driverOriginTM.rl += newreactorDelta;
					if (pDriver->id == 8080 && StrICmp(pReactor->m_script->GetScriptName(), "BloodBoss") == 0) reactorWorldTM.rl.y = -538.381f;
					pDriver->Mtx_SetWorldNoInterp(driverOriginTM, true);
				}
				else
				{

					m_bDebugAttackerCollided = true;
					m_debugAttackerContactPoint = output.contactPoint;



					TVector PlaneNormal = driverEndPoint - driverStartPoint;
					PlaneNormal.Normalize();
					float dot = PlaneNormal ^ output.normal;
					TPlane plane(PlaneNormal, driverStartPoint);
					float dist = plane.DistanceToPlane(output.contactPoint);
					if (dist < 0.0f && dot > 0.0f)
					{
						driverOriginTM.rl += newreactorDelta;
						if (pDriver->id == 8080 && StrICmp(pReactor->m_script->GetScriptName(), "BloodBoss") == 0) reactorWorldTM.rl.y = -538.381f;
						pDriver->Mtx_SetWorldNoInterp(driverOriginTM, true);
					}
					else
					{
						output.t = MClamp(output.t, 0.0f, 1.0f);
						TVector driverMost = newreactorDelta * output.t * 0.99f;
						driverOriginTM.rl += driverMost;
						if (pDriver->id == 8080 && StrICmp(pReactor->m_script->GetScriptName(), "BloodBoss") == 0) reactorWorldTM.rl.y = -538.381f;
						pDriver->Mtx_SetWorldNoInterp(driverOriginTM, true);
					}
				}
				pDriver->m_pMesh->Update_Base(pDriver->Mtx_GetWorld(), 0.0f, pDriver->Render_GetScale(), TVector::ZERO);
			}
		}
		pReactor->m_pMesh->Update_Base(pReactor->Mtx_GetWorld(), 0.0f, pReactor->Render_GetScale(), TVector::ZERO);
	}
}
// Returns the attacker, or null if it no longer exists.
ICharacter* TCommit_GrappleFollow::GetDriver() const // FUNCTION: SHH 0x106e8740
{
	return rtti_cast<ICharacter>(TGO::GetObject(m_driver, false));
}

// Draws the grapple bone, both root bones and the last collision traces: red if blocked, green if free.
void TCommit_GrappleFollow::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x106e8770
{
	ICharacter* pDriver = GetDriver();
	if (pDriver && pCharacter->pState->IsCurCategory(0x10))
	{
		TMatrix4 attackerOriginTM;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pDriver->m_pMesh->GetSkelInst(), 0, attackerOriginTM);
		TRnd3DPrim::Sphere(attackerOriginTM, 5.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 5, 5, false, false, -1);

		TMatrix4 attackerGrappleTM;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pDriver->m_pMesh->GetSkelInst(), m_grappleBone, attackerGrappleTM);
		TRnd3DPrim::Matrix(attackerGrappleTM, 10.0f, 1.0f);

		TMatrix4 reactorOriginTM;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pCharacter->m_pMesh->GetSkelInst(), 0, reactorOriginTM);
		TRnd3DPrim::Matrix(reactorOriginTM, 6.0f, 1.5f);

		if (m_bDebugReactorCollided)
		{
			TMatrix4 mat(true);
			mat.rl = m_debugReactorContactPoint;
			TRnd3DPrim::Matrix(mat, 20.0f, 0.2f);
			TRnd3DPrim::Line(m_debugReactorStart, m_debugReactorEnd, 0.5f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false, -1);
		}
		else
		{
			TRnd3DPrim::Line(m_debugReactorStart, m_debugReactorEnd, 0.5f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
		}

		if (m_bDebugAttackerCollided)
		{
			TMatrix4 mat(true);
			mat.rl = m_debugAttackerContactPoint;
			TRnd3DPrim::Matrix(mat, 20.0f, 0.2f);
			TRnd3DPrim::Line(m_debugAttackerStart, m_debugAttackerEnd, 0.5f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false, -1);
		}
		else
		{
			TRnd3DPrim::Line(m_debugAttackerStart, m_debugAttackerEnd, 0.5f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106e9ba0 ??_GTCommitCharacterPhysics@@UAEPAXI@Z
// FUNCTION: SHH 0x106e9d60 ??_ETCommit_GrappleFollow@@MAEPAXI@Z

// FUNCTION: SHH 0x106e9da0 ??$rtti_cast@UTCommit_GrappleFollow@@@@YAPAUTCommit_GrappleFollow@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x106e9e10 ?Idx@?$TArray@H@@QBEHABH@Z

