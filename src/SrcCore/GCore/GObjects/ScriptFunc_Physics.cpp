#include "RenderAPI.h"
#include "XMLHeader.h"
#include "ScriptCharacter.h"
#include "ICharacter.h"
#include "CharScriptImplement.h"
#include "ICharacterCapsules.h"
#include "StdAssert.h"
#include "GO.h"
#include "StdTime.h"
#include "GameCharState.h"
#include "ICharacterPhysics.h"
#include "IProjectileManager.h"
#include "TWeaponProjectile.h"
#include "HavokCharacterPhysics.h"
static const double DEGREES_TO_RADIANS = 0.017453292f;
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "TargetFinder.h"
#include "IInteractiveMesh.h"
#include "ICollisionPrimitive.h"
#include "StdMathTrig.h"
#undef GetObject





























// Returns the world position of the character with the given ID, or of this character for -1 or an unknown ID.
const TVector& scripting::TScriptCharacter::GetCharacterPosition(int iOptionalID) // FUNCTION: SHH 0x105c9f00 // Pending comparison with the retail body.
{


	ICharacter* pCharacter = m_owner;
	if (iOptionalID != -1)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(iOptionalID, false));
		if (pTarget)
		{
			pCharacter = pTarget;
		}
	}
	return pCharacter->Mtx_GetPosition();
}
TMatrix4 scripting::TScriptCharacter::GetCharacterMatrix(int iOptionalID) // FUNCTION: SHH 0x105c9f50
{


	ICharacter* pCharacter = m_owner;
	if (iOptionalID != -1)
	{
		pCharacter = rtti_cast<ICharacter>(TGO::GetObject(iOptionalID, false));
	}
	return pCharacter->Mtx_GetWorld();
}
// FUNCTION: SHH 0x105c9fa0 // Verify the aligned matrix locals and degree conversion.
void scripting::TScriptCharacter::GetOffsetLocalPos(TVector& vDestination, const TMatrix4& matOrigin, float rOffsetAngle, const TVector& vOffsetPos)
{



	TMatrix4 matRotated;

	Matrix4Construct(matRotated, 0.0f, rOffsetAngle * DEGREES_TO_RADIANS, 0.0f, TVector(0.0f, 0.0f, 0.0f));

	TMatrix4 matRotatedOrigin;
	Matrix4Mul(&matRotatedOrigin, &matRotated, &matOrigin);



	Matrix4Transform(&vDestination, &matRotatedOrigin, &vOffsetPos);
}
void scripting::TScriptCharacter::ConvertStickInputToCamRel(float& rNavX, float& rNavZ) // FUNCTION: SHH 0x105ca050
{
	TVector vCharVec = grCharFacingDir(NULL);

	TVector vCamVec = TGO::GetCamera()->Mtx_GetWorld().rz;
	vCamVec.y = 0.0f;
	vCamVec.Normalize();

	TVector vStickVec(rNavX, 0.0f, rNavZ);
	vStickVec.Normalize();

	TMatrix3 mCameraOmniMat;
	mCameraOmniMat.ry.Set(0.0f, 1.0f, 0.0f);
	mCameraOmniMat.rz = vCamVec;
	mCameraOmniMat.rz.y = 0.0f;
	mCameraOmniMat.rx = Cross(mCameraOmniMat.ry, mCameraOmniMat.rz);

	TVector vCamSpaceStick = TVector(mCameraOmniMat.rx * vStickVec.x + mCameraOmniMat.rz * vStickVec.z); // an explicit temporary: X360 _d also copies the sum into vCamSpaceStick

	const TMatrix3* pmCharMat = GetCharacterMatrix(-1).Get_Matrix3();
	TMatrix3 mInvCharMat;
	Matrix3Inverse(&mInvCharMat, pmCharMat);

	TVector vCharRelStick;
	Matrix3Transform(&vCharRelStick, &mInvCharMat, &vCamSpaceStick);

	rNavX = vCharRelStick.x;
	rNavZ = vCharRelStick.z;
}












// Turns collision with other characters on or off. It also records the opposite of bState in a flag of the
// character, but nothing reads that flag.
void scripting::TScriptCharacter::Phys_SetCharacterCollision(bool bState) // FUNCTION: SHH 0x105ca360 // Pending comparison with the retail body.
{
	m_owner->Phys_SetCharacterCollisions(bState);
	m_owner->m_bIgnoreCharacterCollisions = !bState;
}
// Turns the character's collision with its surroundings on or off. bPositionInValidSpace is ignored.
void scripting::TScriptCharacter::Phys_SetWorldCollision(bool bState, bool bPositionInValidSpace) // FUNCTION: SHH 0x105ca3a0
{
	m_owner->Phys_SetEnvironCollisions(bState);
}






// Passing true takes the character and its combat bounds out of collision with others, as for a dead body.
// Passing false puts both back.
void scripting::TScriptCharacter::Phys_EnableDeathCollision(bool enabled) // FUNCTION: SHH 0x105ca3c0
{
	m_owner->Phys_SetDeathCollision(enabled);
}



// Remove the selected controller, or any controller when the ID is -1.
void scripting::TScriptCharacter::Phys_RemoveController(int PhysicsControllerID) // FUNCTION: SHH 0x105ca3e0
{


	if (m_owner->m_pPhysicsControl)
	{
		if (PhysicsControllerID == -1 || PhysicsControllerID == m_owner->m_pPhysicsControl->GetType())
		{
			m_owner->Phys_RemoveController();
		}
	}
}

// Phys_IsControllerActive
bool scripting::TScriptCharacter::Phys_IsControllerActive(int PhysicsControllerID) // FUNCTION: SHH 0x105ca440
{
	if (!m_owner->m_pPhysicsControl)
		return false;
	return PhysicsControllerID == m_owner->m_pPhysicsControl->GetType();
}

// Phys_GetControllerType
int scripting::TScriptCharacter::Phys_GetControllerType() // FUNCTION: SHH 0x105ca490
{
	if (!m_owner->m_pPhysicsControl)
		return GCOMMIT_None;
	return m_owner->m_pPhysicsControl->GetType();
}
// Starts a slide from the last hit's momentum, or a launch if it points up and vert is set. Ignores horiz.
void scripting::TScriptCharacter::Phys_EnableMomentumDistance(bool horiz, bool vert, int ticks, float power, float scale) // FUNCTION: SHH 0x105ca4d0 // Pending comparison with the retail body.
{
	m_owner->ApplyMomentumDistance(horiz, vert, TTickTime::TicksToTime(ticks), power, scale);


}
// Discards the momentum still queued from earlier hits. The current velocity does not change.
void scripting::TScriptCharacter::Phys_DisableMomentum() // FUNCTION: SHH 0x105ca530
{
	m_owner->Momentum_Clear();
}
// Sets the gravity factor and returns the old one. 0 also stops all movement. Can be blocked by a controller.
float scripting::TScriptCharacter::Phys_ScaleMyGravity(float scale) // FUNCTION: SHH 0x105ca550 // Requires the inline IObject::SetVelocityZero body.
{


	float oldScale = m_owner->m_scaleGravity;

	if (m_owner->BlockVelocityChanges())
		return oldScale;

	m_owner->m_scaleGravity = scale;
	m_owner->m_cineSaveInfo.fScaleGravity = m_owner->m_scaleGravity;

	if (scale == 0.0)
		m_owner->SetVelocityZero();

	return oldScale;
}
// Returns the factor that is applied to the character's gravity.
float scripting::TScriptCharacter::Phys_GetGravityScale() // FUNCTION: SHH 0x105ca630 // Pending comparison with the retail body.
{
	return m_owner->m_scaleGravity;
}
// Turns collision with the surroundings on or off. Returns false if the character has no collision proxy.
bool scripting::TScriptCharacter::Phys_EnableEnvironCollisions(bool enabled) // FUNCTION: SHH 0x105ca650 // Pending comparison with the retail body.
{
	return m_owner->Phys_SetEnvironCollisions(enabled);

}

// Takes the character out of all collision. Returns false if it has no collision proxy.
bool scripting::TScriptCharacter::Phys_TurnOffAllCollisions() // FUNCTION: SHH 0x105ca670
{
	return m_owner->Phys_TurnOffAllCollisions();
}


// Turns the character's movement and combat bounds back on. Returns false if it has no collision proxy.
bool scripting::TScriptCharacter::Phys_RestoreCollisions() // FUNCTION: SHH 0x105ca690
{
	return m_owner->Phys_RestoreCollisions();
}


// Returns the character's current velocity in world space.
const TVector& scripting::TScriptCharacter::Phys_GetVelocity() // FUNCTION: SHH 0x105ca6b0
{
	return m_owner->GetVelocity();
}
// Sets the velocity, given along the character's own axes. Ignored in stream mode or while changes are blocked.
void scripting::TScriptCharacter::Phys_SetVeloc(float x, float y, float z) // FUNCTION: SHH 0x105ca6d0
{
	if (ScriptFunc_GetStreamMode())
		return;



	if (m_owner->BlockVelocityChanges())
		return;

	TVector charSpace(x, y, z);
	TVector globSpace;

	m_scriptData->ConvertCharToGlob(charSpace, globSpace);

	m_owner->SetVelocity(globSpace);
	ASSERTMSG((m_owner->GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", m_owner->GetVelocity().x, m_owner->GetVelocity().y, m_owner->GetVelocity().z, __LINE__, __FILE__));
}
// Adds a velocity given along the character's own axes. Ignored in stream mode or while changes are blocked.
void scripting::TScriptCharacter::Phys_AddVeloc(float x, float y, float z) // FUNCTION: SHH 0x105ca880
{
	if (ScriptFunc_GetStreamMode())
		return;



	if (m_owner->BlockVelocityChanges())
		return;

	TVector charSpace(x, y, z);
	TVector globSpace;

	m_scriptData->ConvertCharToGlob(charSpace, globSpace);

	m_owner->AddVelocity(globSpace);
	ASSERTMSG((m_owner->GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", m_owner->GetVelocity().x, m_owner->GetVelocity().y, m_owner->GetVelocity().z, __LINE__, __FILE__));
}
// Multiplies the velocity along each of the character's own axes. Ignored in stream mode or while blocked.
void scripting::TScriptCharacter::Phys_ScaleVeloc(float x, float y, float z) // FUNCTION: SHH 0x105caa30
{
	if (ScriptFunc_GetStreamMode())
		return;



	if (m_owner->BlockVelocityChanges())
		return;

	TVector velocity = m_owner->GetVelocity();
	TVector charSpace;
	m_scriptData->ConvertGlobToChar(velocity, charSpace);

	charSpace.x *= x;
	charSpace.y *= y;
	charSpace.z *= z;

	m_scriptData->ConvertCharToGlob(charSpace, velocity);
	m_owner->SetVelocity(velocity);
	ASSERTMSG((velocity).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", velocity.x, velocity.y, velocity.z, __LINE__, __FILE__));
}

// Queues a one-time move by an offset along the character's own axes. Ignored in stream mode.
void scripting::TScriptCharacter::Phys_Nudge(float x, float y, float z) // FUNCTION: SHH 0x105cac10
{
	if (ScriptFunc_GetStreamMode())
		return;



	ASSERTMSG(MAbs(x) < 1000000 && MAbs(y) < 1000000 && MAbs(z) < 1000000, "Huge velocity passed to Phys_Nudge()");

	TVector globSpace;
	m_scriptData->ConvertCharToGlob(TVector(x, y, z), globSpace);
	m_scriptData->physical.queuedDeltas += globSpace;
}
// Sets the factors on one capsule's radius and length. Does nothing for index -1 or without capsules.
void scripting::TScriptCharacter::Coll_CapsuleScale(int capIndex, float relativeRadius, float relativeLength) // FUNCTION: SHH 0x105cae50
{


	if (!m_scriptData->pCapsules || capIndex == -1)
		return;

	m_owner->pCapsules->m_dList[capIndex].radiusScale = relativeRadius;
	m_owner->pCapsules->m_dList[capIndex].lengthScale = relativeLength;

}
float scripting::TScriptCharacter::Coll_GetCapsuleRadius(int capIndex) // FUNCTION: SHH 0x105caed0
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return -1.0f;

	return m_owner->pCapsules->m_dList[capIndex].radiusScale;

}
float scripting::TScriptCharacter::Coll_GetCapsuleLength(int capIndex) // FUNCTION: SHH 0x105caf20
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return -1.0f;

	return m_owner->pCapsules->m_dList[capIndex].lengthScale;

}
void scripting::TScriptCharacter::Coll_CapsuleScaleReset(int capIndex) // FUNCTION: SHH 0x105caf70
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return;

	m_owner->pCapsules->m_dList[capIndex].radiusScale = 0.0f;
	m_owner->pCapsules->m_dList[capIndex].lengthScale = 0.0f;

}
void scripting::TScriptCharacter::Coll_CapsuleScaleResetAll() // FUNCTION: SHH 0x105caff0
{
	if (!m_scriptData->pCapsules)
		return;
	ICharacterCapsules* pCapsules = m_owner->pCapsules;
	for (int i = 0; i < pCapsules->m_dList.Length(); i++)
	{
		pCapsules->m_dList.At(i).lengthScale = 1.0f;
		pCapsules->m_dList.At(i).radiusScale = 1.0f;
	}
}
// Turns one capsule's ability to hit others on or off. Does nothing for index -1.
void scripting::TScriptCharacter::Coll_EnableOffensive(int capIndex, bool enabled) // FUNCTION: SHH 0x105cb080
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return;
	m_scriptData->pCapsules->Cap_OffenseStatus(capIndex, enabled);
}



// Sets whether one capsule of the character can be hit. Does nothing for index -1.
void scripting::TScriptCharacter::Coll_EnableDefensive(int capIndex, bool enabled) // FUNCTION: SHH 0x105cb0c0
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return;
	m_scriptData->pCapsules->Cap_DefenseStatus(capIndex, enabled);
}


// Marks one capsule as a homing target, or removes the mark. The mark has no effect on homing, because the list
// that is searched for a target is never filled.
void scripting::TScriptCharacter::Coll_HomingTarget(int capIndex, bool enabled) // FUNCTION: SHH 0x105cb100
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return;
	m_scriptData->pCapsules->Cap_HomingState(capIndex, enabled);
}




// Turns all of the character's offensive capsules on or off, which decides whether its attacks can hit.
void scripting::TScriptCharacter::Coll_EnableAllOffensive(bool enabled) // FUNCTION: SHH 0x105cb140
{
	if (m_scriptData->pCapsules)
		m_scriptData->pCapsules->Cap_OffenseStatusAll(enabled);
}


// Turns all of the character's defensive capsules on or off, which decides whether it can be hit. Before the
// capsules exist, the setting is stored but has no effect, because new capsules always start turned on.
void scripting::TScriptCharacter::Coll_EnableAllDefensive(bool enabled) // FUNCTION: SHH 0x105cb170
{


	if (m_scriptData->pCapsules)
		m_scriptData->pCapsules->Cap_DefenseStatusAll(enabled);
	else
		m_owner->m_bInitialCapsuleDefensiveEnabled = enabled;
}

// Forgets who was hit so far in this sequence, so that the attack can hit the same objects again.
void scripting::TScriptCharacter::Coll_ReEnableOffensive() // FUNCTION: SHH 0x105cb1b0 // Pending comparison with the retail body.
{
	m_scriptData->pState->SeqCollision_ClearDisable();


}
// Returns the hits landed in the current sequence by this character, or by another one if the ID is above 0.
int scripting::TScriptCharacter::Coll_GetCollisionsThisSequence(int characterID) // FUNCTION: SHH 0x105cb1e0 // Pending comparison with the retail body.
{
	if (characterID <= 0)
		return m_owner->m_hitsGivenThisSequence;
	else
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(characterID, false));
		if (pCharacter)
			return pCharacter->m_hitsGivenThisSequence;
	}
	return 0;





}

// Sets the friction that slows horizontal movement, and ends the full stop set by SnapFriction().
void scripting::TScriptCharacter::SetFriction(float friction) // FUNCTION: SHH 0x105cb240 // Pending comparison with the retail body.
{
	m_owner->SetFriction(friction);

}

// Makes friction total: the horizontal velocity is set to zero on each update until SetFriction() is called.
void scripting::TScriptCharacter::SnapFriction() // FUNCTION: SHH 0x105cb270 // Pending comparison with the retail body.
{
	m_owner->SnapFriction();

}

// Sets the rate at which the velocity decays; 0 is off. Entering a new sequence sets it back to 0.
void scripting::TScriptCharacter::SetLinearDamping(float damping) // FUNCTION: SHH 0x105cb2a0 // Pending comparison with the retail body.
{
	m_owner->SetLinearDamping(damping);
}
// Returns the rate at which the character's velocity decays, or 0 if damping is off.
float scripting::TScriptCharacter::GetLinearDamping() const // FUNCTION: SHH 0x105cb2d0 // Awaiting comparison of the virtual dispatch.
{
	return m_owner->GetLinearDamping();
}

// Projectile_PreCache
void scripting::TScriptCharacter::Projectile_PreCache(int templateId) // FUNCTION: SHH 0x105cb300
{
	TProjectileTemplate* pTemplate = TProjectileManager::GetInstance()->GetTemplate(templateId);
	if (pTemplate)
	{
		pTemplate->PreCache();
	}
}
// Projectile_Delete
void scripting::TScriptCharacter::Projectile_Delete(int ProjectileId) // FUNCTION: SHH 0x105cb340
{
	TWeaponProjectile* projectile = TProjectileManager::GetInstance()->FindProjectileById(ProjectileId, false);
	if (projectile)
		projectile->m_bDeleteMe = true;
}
// Fires a projectile with the current target. Returns its ID, or 0 in stream mode or if none was spawned.
int scripting::TScriptCharacter::Projectile(unsigned int ulTemplate, const TProjectileInfo& origin, const TProjectileInfo& target, int lFXType) // FUNCTION: SHH 0x105cb380
{
	if (ScriptFunc_GetStreamMode())
		return 0;

	IObject* pTarget = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);

	if (origin.bAngledShot)
	{
		Warning(WARNING_Scripting, TString("ANGLE is only relevent as a source - the projectile will spawn at the origin which may not be what you intended."));
	}

	TWeaponProjectile* pProjectile = reinterpret_cast<TWeaponProjectile*>(TProjectileManager::GetInstance()->Spawn(ulTemplate, m_owner, origin, pTarget, target, lFXType, NULL, NULL));

	if (pProjectile)
		m_owner->Event_ScriptSpawnedProjectile(pProjectile);

	if (pProjectile)
		return pProjectile->GetID();
	return 0;
}







// Overrides the radius that is reported for the movement bound, without changing its shape. The next time a
// bound is added or removed, the radius becomes 10 instead of being read from the movement bound.
void scripting::TScriptCharacter::OverrideCharacterBoundRadius(float radius) // FUNCTION: SHH 0x105cb4f0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->OverridePrimaryBoundRadius(radius);
}
// Creates a sphere bound that follows a mesh attachment. Returns its handle, or -1 without a collision proxy.
int scripting::TScriptCharacter::CreateBoundToAttachmentCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x105cb580 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToAttachmentCharacterProxyBoundSphere(bCharacterBound, radius, idsAttachmentName, offset);
}
// Creates a sphere bound that follows a bone. It takes part in collision only after AddBoundToWorld().
int scripting::TScriptCharacter::CreateBoundToBoneCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x105cb610 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToBoneCharacterProxyBoundSphere(bCharacterBound, radius, idsBoneName, offset);
}
// Creates a sphere bound at a fixed offset from the character, for movement or, if the flag is false, combat.
int scripting::TScriptCharacter::CreateBoundToOffsetCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TVector& offset) // FUNCTION: SHH 0x105cb6a0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToOffsetCharacterProxyBoundSphere(bCharacterBound, radius, offset);
}
// Creates a cylinder bound between two points that moves with a mesh attachment. Returns its handle or -1.
int scripting::TScriptCharacter::CreateBoundToAttachmentCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x105cb730 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToAttachmentCharacterProxyBoundCylinder(bCharacterBound, radius, endPoint1, endPoint2, idsAttachmentName, offset);
}
// Creates a cylinder bound between two points that moves with a bone. Returns its handle or -1.
int scripting::TScriptCharacter::CreateBoundToBoneCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x105cb7d0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToBoneCharacterProxyBoundCylinder(bCharacterBound, radius, endPoint1, endPoint2, idsBoneName, offset);
}
// Creates a cylinder bound between two points at a fixed offset from the character. Returns its handle or -1.
int scripting::TScriptCharacter::CreateBoundToOffsetCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset) // FUNCTION: SHH 0x105cb870 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToOffsetCharacterProxyBoundCylinder(bCharacterBound, radius, endPoint1, endPoint2, offset);
}
// Creates a cylinder bound that spans two mesh attachments. Returns its handle or -1.
int scripting::TScriptCharacter::CreateCharacterProxyBoundCylinderByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset) // FUNCTION: SHH 0x105cb910 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateCharacterProxyBoundCylinderByAttachment(bCharacterBound, radius, idsAttachment1Name, idsAttachment2Name, offset);
}
// Creates a cylinder bound that spans two bones. Returns its handle or -1.
int scripting::TScriptCharacter::CreateCharacterProxyBoundCylinderByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset) // FUNCTION: SHH 0x105cb9b0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateCharacterProxyBoundCylinderByBone(bCharacterBound, radius, idsBone1Name, idsBone2Name, offset);
}
// Creates a capsule bound between two points that moves with a mesh attachment. Returns its handle or -1.
int scripting::TScriptCharacter::CreateBoundToAttachmentCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x105cba50 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToAttachmentCharacterProxyBoundCapsule(bCharacterBound, radius, endPoint1, endPoint2, idsAttachmentName, offset);
}
// Creates a capsule bound between two points that moves with a bone. Returns its handle or -1.
int scripting::TScriptCharacter::CreateBoundToBoneCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x105cbaf0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToBoneCharacterProxyBoundCapsule(bCharacterBound, radius, endPoint1, endPoint2, idsBoneName, offset);
}
// Creates a capsule bound between two points at a fixed offset from the character. Returns its handle or -1.
int scripting::TScriptCharacter::CreateBoundToOffsetCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset) // FUNCTION: SHH 0x105cbb90 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToOffsetCharacterProxyBoundCapsule(bCharacterBound, radius, endPoint1, endPoint2, offset);
}
// Creates a capsule bound that spans two mesh attachments. Returns its handle or -1.
int scripting::TScriptCharacter::CreateCharacterProxyBoundCapsuleByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset) // FUNCTION: SHH 0x105cbc30 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateCharacterProxyBoundCapsuleByAttachment(bCharacterBound, radius, idsAttachment1Name, idsAttachment2Name, offset);
}
// Creates a capsule bound that spans two bones. Returns its handle or -1.
int scripting::TScriptCharacter::CreateCharacterProxyBoundCapsuleByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset) // FUNCTION: SHH 0x105cbcd0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateCharacterProxyBoundCapsuleByBone(bCharacterBound, radius, idsBone1Name, idsBone2Name, offset);
}
// Puts a created bound into collision, unless it is there already.
void scripting::TScriptCharacter::AddBoundToWorld(int boundHandle) // FUNCTION: SHH 0x105cbd70 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	if (!m_owner->BoundInWorld(boundHandle))
	{
		m_owner->AddBoundToWorld(boundHandle);
	}
}
// Takes a bound out of collision but keeps it, so that it can be added again.
void scripting::TScriptCharacter::RemoveBoundFromWorld(int boundHandle) // FUNCTION: SHH 0x105cbe10 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	if (m_owner->BoundInWorld(boundHandle))
	{
		m_owner->RemoveBoundFromWorld(boundHandle);
	}
}
// Sets whether a bound keeps its position up to date or stays where it is.
void scripting::TScriptCharacter::SetBoundIsUpdating(int boundHandle, bool bUpdating) // FUNCTION: SHH 0x105cbeb0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetBoundIsUpdating(boundHandle, bUpdating);
}
// Deletes a bound for good. Unknown handles are ignored.
void scripting::TScriptCharacter::DestroyBound(int boundHandle) // FUNCTION: SHH 0x105cbf40 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->DestroyBound(boundHandle);
}
// Returns whether a bound is set to keep its position up to date.
bool scripting::TScriptCharacter::BoundUpdating(int boundHandle) const // FUNCTION: SHH 0x105cbfc0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->BoundUpdating(boundHandle);
}
// Returns whether the bound exists and takes part in collision at the moment.
bool scripting::TScriptCharacter::BoundInWorld(int boundHandle) const // FUNCTION: SHH 0x105cc040 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->BoundInWorld(boundHandle);
}
// Returns whether the handle belongs to a bound of this character, in collision or not.
bool scripting::TScriptCharacter::BoundExists(int boundHandle) const // FUNCTION: SHH 0x105cc0c0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->BoundExists(boundHandle);
}
// Returns the shape of the bound, or BOUND_TYPE_INVALID for an unknown handle.
EBoundType scripting::TScriptCharacter::GetBoundType(int boundHandle) const // FUNCTION: SHH 0x105cc140 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundType(boundHandle);
}
// Returns the radius of the bound, or 0 for an unknown handle.
float scripting::TScriptCharacter::GetBoundRadius(int boundHandle) const // FUNCTION: SHH 0x105cc1c0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundRadius(boundHandle);
}
// Returns the length of the bound, including the round ends of a capsule, or 0 for an unknown handle.
float scripting::TScriptCharacter::GetBoundHeight(int boundHandle) const // FUNCTION: SHH 0x105cc240 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundHeight(boundHandle);
}
// Returns the first end point of the bound, or zero for an unknown handle.
TVector scripting::TScriptCharacter::GetBoundEndPoint1(int boundHandle) const // FUNCTION: SHH 0x105cc2c0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundEndPoint1(boundHandle);
}
// Returns the second end point of the bound, or zero for an unknown handle.
TVector scripting::TScriptCharacter::GetBoundEndPoint2(int boundHandle) const // FUNCTION: SHH 0x105cc350 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundEndPoint2(boundHandle);
}
bool scripting::TScriptCharacter::CharacterHasCombatBounds() const // FUNCTION: SHH 0x105cc3e0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CharacterHasCombatBounds();
}
// Returns how many bounds the character has. Despite the name, it also counts those not in the world.
int scripting::TScriptCharacter::GetNumberOfBoundsInWorld() const // FUNCTION: SHH 0x105cc460 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetNumberOfBoundsInWorld();
}
// Turns collision between this character's combat bounds and those of other characters on or off.
void scripting::TScriptCharacter::SetCombatBoundsEnabled(bool enable) // FUNCTION: SHH 0x105cc4e0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBoundsEnabled(enable);
}
// Turns the bounds that block the character's movement, and those that touch loose objects, on or off.
void scripting::TScriptCharacter::SetCharacterBoundsEnabled(bool enable) // FUNCTION: SHH 0x105cc560 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCharacterBoundsEnabled(enable);
}
// Has no effect: the collision proxy stores the offset and the time, but never applies them.
void scripting::TScriptCharacter::OffsetCharacterProxy(const TVector& offset, float timeToOffset) // FUNCTION: SHH 0x105cc5e0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->OffsetCharacterProxy(offset, timeToOffset);
}
// Changes the offset of a bound from the point it is attached to.
void scripting::TScriptCharacter::UpdateBoundOffset(int boundHandle, const TVector& offset) // FUNCTION: SHH 0x105cc670 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->UpdateBoundOffset(boundHandle, offset);
}

// Takes the movement bound out of collision, or its replacement if one is in use.
void scripting::TScriptCharacter::RemoveCharacterBoundFromWorld() // FUNCTION: SHH 0x105cc700 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->RemoveCharacterBoundFromWorld();
}
void scripting::TScriptCharacter::RemoveCombatBoundFromWorld() // FUNCTION: SHH 0x105cc780 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->RemoveCombatBoundFromWorld();
}
void scripting::TScriptCharacter::AddCharacterBoundToWorld() // FUNCTION: SHH 0x105cc800 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->AddCharacterBoundToWorld();
}
void scripting::TScriptCharacter::AddCombatBoundToWorld() // FUNCTION: SHH 0x105cc880 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->AddCombatBoundToWorld();
}
void scripting::TScriptCharacter::CharacterBound_Scale(float scaleRadius, float scaleHeight) // FUNCTION: SHH 0x105cc900 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->PrimaryBound_Scale(scaleRadius, scaleHeight);
}
// Sets an upright movement bound and the render bound. Repeating it also needs a replacement combat bound.
void scripting::TScriptCharacter::CharacterBound_SetParams(float Radius, float Height, bool bCharIsUpsideDown) // FUNCTION: SHH 0x105cc9a0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetPrimaryBound(Height, Radius, false);
	if (bCharIsUpsideDown)
		RenderBound_SetUpsideDown();
	else
		RenderBound_Reset();

}
// Sets a movement bound between two points and the render bound. A repeat needs a replacement combat bound.
void scripting::TScriptCharacter::CharacterBound_SetParams(const TVector& ep1, const TVector& ep2, float Radius, bool bCharIsUpsideDown) // FUNCTION: SHH 0x105cca50 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetPrimaryBound(ep1, ep2, Radius);
	if (bCharIsUpsideDown)
		RenderBound_SetUpsideDown();
	else
		RenderBound_Reset();

}
// Moves the render bound down by the height of the movement bound, for a character that hangs upside down.
void scripting::TScriptCharacter::RenderBound_SetUpsideDown() // FUNCTION: SHH 0x105ccb00 // Pending comparison with the retail body.
{
	RenderBound_SetOffset(-TVector::UNITY * m_owner->GetPrimaryBoundHeight());

}
// Puts the render bound back to its normal place on the character.
void scripting::TScriptCharacter::RenderBound_Reset() // FUNCTION: SHH 0x105ccba0
{
	RenderBound_SetOffset(TVector::ZERO);
}

// Shifts the bound that the renderer uses for the character's mesh.
void scripting::TScriptCharacter::RenderBound_SetOffset(const TVector& vOffset) // FUNCTION: SHH 0x105ccbc0 // Pending comparison with the retail body.
{
	m_owner->Render_SetBoundOffset(vOffset);

}
// Resets the render bound, and the movement bound too, but only if a replacement combat bound is in the world.
void scripting::TScriptCharacter::CharacterBound_ResetParams() // FUNCTION: SHH 0x105ccc00 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->ResetPrimaryBound();
	RenderBound_Reset();
}
// Gives the movement bound a new radius. Repeating it works only while a replacement combat bound is in use.
void scripting::TScriptCharacter::CharacterBound_SetRadius(float Radius) // FUNCTION: SHH 0x105ccc90 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetPrimaryBoundRadius(Radius);
}
// Returns the first end point of the movement bound, or zero if it is not in collision.
TVector scripting::TScriptCharacter::CharacterBound_GetEndPoint1() // FUNCTION: SHH 0x105ccd20 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetPrimaryBoundEndPoint1();
}
// Returns the second end point of the movement bound, or zero if it is not in collision.
TVector scripting::TScriptCharacter::CharacterBound_GetEndPoint2() // FUNCTION: SHH 0x105ccdb0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetPrimaryBoundEndPoint2();
}
// Returns the height of the movement bound, as last measured when a bound was added or removed.
float scripting::TScriptCharacter::CharacterBound_GetHeight() // FUNCTION: SHH 0x105cce40 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetPrimaryBoundHeight();
}
// Returns the radius of the movement bound, or the one set by OverrideCharacterBoundRadius().
float scripting::TScriptCharacter::CharacterBound_GetRadius() // FUNCTION: SHH 0x105ccec0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetPrimaryBoundRadius();
}
// Scales the radius and length of the combat bound. Its first end point stays in place.
void scripting::TScriptCharacter::CombatBound_Scale(float scaleRadius, float scaleHeight) // FUNCTION: SHH 0x105ccf50 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->CombatBound_Scale(scaleRadius, scaleHeight);
}
// Replaces the combat bound by an upright one of this size, until CombatBound_ResetParams().
void scripting::TScriptCharacter::CombatBound_SetParams(float Radius, float Height) // FUNCTION: SHH 0x105ccff0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBound(Height, Radius, false);

}
// Replaces the combat bound by one between two points, until CombatBound_ResetParams().
void scripting::TScriptCharacter::CombatBound_SetParams(const TVector& ep1, const TVector& ep2, float Radius) // FUNCTION: SHH 0x105cd080 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBound(ep1, ep2, Radius);
}
// Replaces the combat bound by one with the same end points and a new radius.
void scripting::TScriptCharacter::CombatBound_SetRadius(float Radius) // FUNCTION: SHH 0x105cd110 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBoundRadius(Radius);
}
// Deletes the replacement combat bound, if there is one, and uses the original one again.
void scripting::TScriptCharacter::CombatBound_ResetParams() // FUNCTION: SHH 0x105cd1a0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->ResetCombatBound();
}
// Returns the first end point of the combat bound, or zero if the character has none in use.
TVector scripting::TScriptCharacter::CombatBound_GetEndPoint1() // FUNCTION: SHH 0x105cd220 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetCombatBoundEndPoint1();
}
// Returns the second end point of the combat bound, or zero if the character has none in use.
TVector scripting::TScriptCharacter::CombatBound_GetEndPoint2() // FUNCTION: SHH 0x105cd2b0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetCombatBoundEndPoint2();
}
// Returns the distance between the combat bound's end points, or a stored height if there is no such bound.
float scripting::TScriptCharacter::CombatBound_GetHeight() // FUNCTION: SHH 0x105cd340 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetCombatBoundHeight();
}
// Returns the radius of the combat bound, or that of the character's phantom if there is no such bound.
float scripting::TScriptCharacter::CombatBound_GetRadius() // FUNCTION: SHH 0x105cd3c0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetCombatBoundRadius();
}













































































































































































































// Turns the character's combat bounds on or off, exactly like SetCombatBoundsEnabled().
void scripting::TScriptCharacter::CombatBound_SetEnabled(bool enable) // FUNCTION: SHH 0x105cd440 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBoundsEnabled(enable);
}
// Sets whether the character is held on the floor below it. Entering a new sequence decides this anew.
void scripting::TScriptCharacter::SetStickToGround(bool enabled) // FUNCTION: SHH 0x105cd4c0 // Pending comparison with the retail body.
{


	ASSERT(m_owner);
	m_owner->Phys_SetStickToGround(enabled);


}








// Draws a collision trace for debugging: a small sphere at each end and a line between them.
void scripting::TScriptCharacter::Debug_DisplayTrace(TVector& vPoint1, TVector& vPoint2, const TRGB rgbPoint1, const TRGB rgbPoint2, const TRGB rgbLine) // FUNCTION: SHH 0x105cd520
{

	TRnd3DPrim::Sphere(vPoint1, 0.65f, TRGBA(rgbPoint1), 6, 6, false, false, -1);
	TRnd3DPrim::Sphere(vPoint2, 0.65f, TRGBA(rgbPoint2), 6, 6, false, false, -1);
	TRnd3DPrim::Line(vPoint1, vPoint2, 0.35f, TRGBA(rgbLine), false, -1);

}

// Traces along a vertical line. Returns the height difference to the hit, or 1e38 if nothing is in range.
float scripting::TScriptCharacter::DownwardCast(unsigned int physClasses, const TVector& vTraceStartPos, float rTraceTopOffset, float rTraceBottomOffset, bool bTraceDebug) // FUNCTION: SHH 0x105cd620
{
	TCollision collOutput;
	TVector vTopPoint(vTraceStartPos.x, vTraceStartPos.y + rTraceTopOffset, vTraceStartPos.z);
	TVector vBottomPoint(vTraceStartPos.x, vTraceStartPos.y - rTraceBottomOffset, vTraceStartPos.z);
	float rDist = 1.0e38f;
	float rMaxDist = MAbs(vTopPoint.y - vBottomPoint.y);
	TArray<IObject*> dummyIgnoreList;
	if (TGO::TestCollision_LineTrace(collOutput, vTopPoint, vBottomPoint, 0.0f, physClasses, NULL, &dummyIgnoreList))
	{
		float rHitDist = MAbs(vTraceStartPos.y - collOutput.contactPoint.y);
		if (rHitDist < rMaxDist)
			rDist = rHitDist;
	}
	if (bTraceDebug)
	{
		if (rDist == 1.0e38f)
			Debug_DisplayTrace(vTopPoint, vBottomPoint, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 0.0f));
		else
			Debug_DisplayTrace(vTopPoint, collOutput.contactPoint, TRGB(0.0f, 0.0f, 1.0f), TRGB(0.75f, 0.5f, 1.0f), TRGB(0.75f, 0.5f, 1.0f));
	}
	return rDist;
}



// Returns the height above the floor from the last movement update, for this character or the one with the
// given ID. Returns 1e38 if no floor was in reach or there is no such character. bTraceDebug is ignored.
float scripting::TScriptCharacter::DistToGround(bool bTraceDebug, int* pOptionalID) // FUNCTION: SHH 0x105cda80 // Pending comparison with the retail body.
{


	ICharacter* pCharacter = pOptionalID ? rtti_cast<ICharacter>(TGO::GetObject(*pOptionalID, false)) : m_owner;
	if (!pCharacter)
	{
		return 1.0e38f;
	}
	return pCharacter->m_DistanceToGround;
}
// Returns the height above the ground at a point at this angle and distance from the character, or 1e38.
float scripting::TScriptCharacter::DistToGroundOffset(float rTraceOffsetAngle, float rTraceOffsetDist, float rTraceTopY, float rTraceBottomY, bool bTraceDebug, int* pOptionalID) // FUNCTION: SHH 0x105cdae0
{


	ICharacter* pCharacter = pOptionalID ? rtti_cast<ICharacter>(TGO::GetObject(*pOptionalID, false)) : m_owner;
	if (!pCharacter)
		return 1e38f;

	if (rTraceOffsetDist == 0.0f)
		return DownwardCast(0x6001c, pCharacter->Mtx_GetPosition(), rTraceTopY, rTraceBottomY, bTraceDebug);

	TVector vOffsetPos(0.0f, 0.0f, rTraceOffsetDist);
	TVector vDestination;
	GetOffsetLocalPos(vDestination, pCharacter->Mtx_GetWorld(), rTraceOffsetAngle, vOffsetPos);
	return DownwardCast(0x6001c, vDestination, rTraceTopY, rTraceBottomY, bTraceDebug);
}
// Returns whether the character is held on a floor at the moment.
bool scripting::TScriptCharacter::IsOnGround() // FUNCTION: SHH 0x105cdbf0 // Pending comparison with the retail body.
{
	enum { NAV_ON_GROUND = 0x01 };
	return (m_owner->pScriptData->flags & NAV_ON_GROUND) != 0;
}
// IsSupported
bool scripting::TScriptCharacter::IsSupported() // FUNCTION: SHH 0x105cdc20
{

	if (!m_owner->m_worldCollisionRep)
		return false;
	return m_owner->m_worldCollisionRep->IsSupported();
}
// Returns the distance up to the ceiling, or 1e38 if there is none within 390 units.
float scripting::TScriptCharacter::DistToCeiling(bool bTraceDebug, int* pOptionalID) // FUNCTION: SHH 0x105cdc60
{


	ICharacter* pCharacter = pOptionalID ? rtti_cast<ICharacter>(TGO::GetObject(*pOptionalID, false)) : m_owner;
	if (!pCharacter)
		return 1e38f;

	return DownwardCast(0x6001c, pCharacter->Mtx_GetPosition(), 10.0f, -400.0f, bTraceDebug);
}
// Returns the squared horizontal distance to a wall in the given direction, or 1e38 if none is in reach.
float scripting::TScriptCharacter::DistToWall(float rTraceAngle, float rTraceHeight, float rTraceDist, bool bTraceDebug, int* pOptionalID) // FUNCTION: SHH 0x105cdce0
{
	ICharacter* pCharacter = pOptionalID ? rtti_cast<ICharacter>(TGO::GetObject(*pOptionalID, false)) : m_owner;
	if (!pCharacter)
		return 1.0e38f;

	TMatrix4 matCharWorld;
	matCharWorld = pCharacter->Mtx_GetWorld();
	TVector vFrom;
	vFrom = matCharWorld.rl;
	vFrom.y += rTraceHeight;
	TVector vTo;
	GetOffsetLocalPos(vTo, pCharacter->Mtx_GetWorld(), rTraceAngle, TVector(0.0f, rTraceHeight, rTraceDist));

	TCollision collOutput;
	IObject* pHitObject = NULL;
	bool bHit = false;
	TArray<IObject*> ignoreList;
	ignoreList.Add(pCharacter);
	ignoreList.Add(pCharacter->pCapsules);

	unsigned int mask = 0x2e001c;
	if (m_owner == TGO::GetPlayer())
		mask &= ~0x200000;
	else
		mask &= ~0x80000;

	TVector vOutput;
	if (TGO::TestCollision_LineTrace(collOutput, vFrom, vTo, 0.0f, mask, &pHitObject, &ignoreList))
	{
		if (!pHitObject || rtti_cast<IInteractiveMesh>(pHitObject) || rtti_cast<ICollisionPrimitive>(pHitObject))
		{
			bHit = true;
			vOutput = TVector(vFrom.x - collOutput.contactPoint.x, vFrom.y - collOutput.contactPoint.y, vFrom.z - collOutput.contactPoint.z);
		}
	}

	if (bTraceDebug)
	{
		if (bHit)
			Debug_DisplayTrace(vFrom, collOutput.contactPoint, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 0.0f));
		else
			Debug_DisplayTrace(vFrom, vTo, TRGB(0.0f, 0.0f, 1.0f), TRGB(0.75f, 0.5f, 1.0f), TRGB(0.75f, 0.5f, 1.0f));
	}

	if (bHit)
		return vOutput.LengthHorizSquared();
	else
		return 1.0e38f;
}





// Traces from a point at the given angle, distance and height back towards the character, and returns whether
// level geometry is in between. Tracing inward can find the outer face of a ledge below the character.
bool scripting::TScriptCharacter::CheckForLedgeFace(float rTraceAngle, float rTraceHeight, float rTraceDist, bool bTraceDebug) // FUNCTION: SHH 0x105ce280
{
	if (!m_owner)
		return false;

	TMatrix4 matCharWorld;
	matCharWorld = m_owner->Mtx_GetWorld();
	TVector vFrom;
	vFrom = matCharWorld.rl;
	vFrom.y += rTraceHeight;
	TVector vTo;
	GetOffsetLocalPos(vTo, m_owner->Mtx_GetWorld(), rTraceAngle, TVector(0.0f, rTraceHeight, rTraceDist));

	TCollision collOutput;
	IObject* pHitObject = NULL;
	TArray<IObject*> dummyIgnoreList;
	if (TGO::TestCollision_LineTrace(collOutput, vTo, vFrom, 0.0f, 0x6001c, &pHitObject, &dummyIgnoreList))
	{
		if (bTraceDebug)
			Debug_DisplayTrace(vTo, collOutput.contactPoint, TRGB(0.0f, 0.0f, 1.0f), TRGB(1.0f, 0.0f, 0.0f), TRGB(1.0f, 0.0f, 0.0f));
		return true;
	}
	else
	{
		if (bTraceDebug)
			Debug_DisplayTrace(vTo, vFrom, TRGB(0.0f, 0.0f, 1.0f), TRGB(0.75f, 0.5f, 1.0f), TRGB(0.75f, 0.5f, 1.0f));
	}
	return false;
}





// Deprecated: does nothing except raise an assert.
void scripting::TScriptCharacter::PhysRagdoll_BoneGroupStart(int bonegroup, int ragdollTicks, int drivetoanimTicks) // FUNCTION: SHH 0x105ce620
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));
}





















// Deprecated like PhysRagdoll_BoneGroupStart(): does nothing except raise an assert.
void scripting::TScriptCharacter::PhysRagdoll_BoneGroupStop(int bonegroup, int drivetoanimTicks) // FUNCTION: SHH 0x105ce6c0
{


	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));
}












// Creates a set of capsule bounds that grow in numBounds steps from the current body size by the extra radius
// and height. Returns the index of the set for GrowingBound_Enable().
int scripting::TScriptCharacter::GrowingBound_Create(float extraRadius, float extraHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x105ce760
{
	return m_owner->CreateGrowingBoundSet(extraRadius, extraHeight, numBounds, YOffset);
}
// Creates a set of capsule bounds that grow in steps from an inner to an outer size. Returns its index.
int scripting::TScriptCharacter::GrowingBound_Create(float innerRadius, float outerRadius, float innerHeight, float outerHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x105ce7a0
{
	return m_owner->CreateGrowingBoundSet(innerRadius, outerRadius, innerHeight, outerHeight, numBounds, YOffset);
}
// Returns whether the given growing bound set is active, or whether any is if boundSet is negative.
bool scripting::TScriptCharacter::GrowingBound_IsActive(int boundSet) // FUNCTION: SHH 0x105ce7e0 // Pending comparison with the retail body.
{
	bool bActive = m_owner->IsGrowingBoundActive();
	if (boundSet < 0)
		return bActive;
	else
		return bActive && m_owner->m_growingBoundSet == boundSet;
}
// Starts a bound set that grows over growSpeed seconds, or stops all sets. Returns false for a bad set or time.
bool scripting::TScriptCharacter::GrowingBound_Enable(bool bEnable, int boundSet, float growSpeed) // FUNCTION: SHH 0x105ce840
{
	return m_owner->EnableGrowingBound(bEnable, boundSet, growSpeed);
}
