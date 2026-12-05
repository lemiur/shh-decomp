#include "../../GScriptCore/ScriptCharacter.h"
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
#include "../../GHavokPhysics/HavokCharacterPhysics.h"

static const double DEGREES_TO_RADIANS = 0.017453292f;

#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "TargetFinder.h"
#include "IInteractiveMesh.h"
#include "ICollisionPrimitive.h"
#include "StdMathTrig.h"
#undef GetObject






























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
void scripting::TScriptCharacter::ConvertStickInputToCamRel(float& rNavX, float& rNavZ) // STUB: SHH 0x105ca050 // Open: retail frame is 32 bytes larger and reads the cross product from its temporary, not eax (as in grCtrlAngle).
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
	mCameraOmniMat.rx = mCameraOmniMat.ry % mCameraOmniMat.rz;

	TVector vCamSpaceStick = mCameraOmniMat.rx * vStickVec.x + mCameraOmniMat.rz * vStickVec.z;

	const TMatrix3* pmCharMat = GetCharacterMatrix(-1).Get_Matrix3();
	TMatrix3 mInvCharMat;
	Matrix3Inverse(&mInvCharMat, pmCharMat);

	TVector vCharRelStick;
	Matrix3Transform(&vCharRelStick, &mInvCharMat, &vCamSpaceStick);

	rNavX = vCharRelStick.x;
	rNavZ = vCharRelStick.z;
}














void scripting::TScriptCharacter::Phys_SetCharacterCollision(bool bState) // FUNCTION: SHH 0x105ca360 // Pending comparison with the retail body.
{
	m_owner->Phys_SetCharacterCollisions(bState);
	m_owner->m_bIgnoreCharacterCollisions = !bState;
}

void scripting::TScriptCharacter::Phys_SetWorldCollision(bool bState, bool bPositionInValidSpace) // FUNCTION: SHH 0x105ca3a0
{
	m_owner->Phys_SetEnvironCollisions(bState);
}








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

void scripting::TScriptCharacter::Phys_EnableMomentumDistance(bool horiz, bool vert, int ticks, float power, float scale) // FUNCTION: SHH 0x105ca4d0 // Pending comparison with the retail body.
{
	m_owner->ApplyMomentumDistance(horiz, vert, TTickTime::TicksToTime(ticks), power, scale);


}

void scripting::TScriptCharacter::Phys_DisableMomentum() // FUNCTION: SHH 0x105ca530
{
	m_owner->Momentum_Clear();
}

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

float scripting::TScriptCharacter::Phys_GetGravityScale() // FUNCTION: SHH 0x105ca630 // Pending comparison with the retail body.
{
	return m_owner->m_scaleGravity;
}

bool scripting::TScriptCharacter::Phys_EnableEnvironCollisions(bool enabled) // FUNCTION: SHH 0x105ca650 // Pending comparison with the retail body.
{
	return m_owner->Phys_SetEnvironCollisions(enabled);

}


bool scripting::TScriptCharacter::Phys_TurnOffAllCollisions() // FUNCTION: SHH 0x105ca670
{
	return m_owner->Phys_TurnOffAllCollisions();
}



bool scripting::TScriptCharacter::Phys_RestoreCollisions() // FUNCTION: SHH 0x105ca690
{
	return m_owner->Phys_RestoreCollisions();
}



const TVector& scripting::TScriptCharacter::Phys_GetVelocity() // FUNCTION: SHH 0x105ca6b0
{
	return m_owner->GetVelocity();
}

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


void scripting::TScriptCharacter::Phys_Nudge(float x, float y, float z) // FUNCTION: SHH 0x105cac10
{
	if (ScriptFunc_GetStreamMode())
		return;



	ASSERTMSG(MAbs(x) < 1000000 && MAbs(y) < 1000000 && MAbs(z) < 1000000, "Huge velocity passed to Phys_Nudge()");

	TVector globSpace;
	m_scriptData->ConvertCharToGlob(TVector(x, y, z), globSpace);
	m_scriptData->physical.queuedDeltas += globSpace;
}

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

void scripting::TScriptCharacter::Coll_EnableOffensive(int capIndex, bool enabled) // FUNCTION: SHH 0x105cb080
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return;
	m_scriptData->pCapsules->Cap_OffenseStatus(capIndex, enabled);
}




void scripting::TScriptCharacter::Coll_EnableDefensive(int capIndex, bool enabled) // FUNCTION: SHH 0x105cb0c0
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return;
	m_scriptData->pCapsules->Cap_DefenseStatus(capIndex, enabled);
}




void scripting::TScriptCharacter::Coll_HomingTarget(int capIndex, bool enabled) // FUNCTION: SHH 0x105cb100
{
	if (!m_scriptData->pCapsules || capIndex == -1)
		return;
	m_scriptData->pCapsules->Cap_HomingState(capIndex, enabled);
}





void scripting::TScriptCharacter::Coll_EnableAllOffensive(bool enabled) // FUNCTION: SHH 0x105cb140
{
	if (m_scriptData->pCapsules)
		m_scriptData->pCapsules->Cap_OffenseStatusAll(enabled);
}




void scripting::TScriptCharacter::Coll_EnableAllDefensive(bool enabled) // FUNCTION: SHH 0x105cb170
{


	if (m_scriptData->pCapsules)
		m_scriptData->pCapsules->Cap_DefenseStatusAll(enabled);
	else
		m_owner->m_bInitialCapsuleDefensiveEnabled = enabled;
}


void scripting::TScriptCharacter::Coll_ReEnableOffensive() // FUNCTION: SHH 0x105cb1b0 // Pending comparison with the retail body.
{
	m_scriptData->pState->SeqCollision_ClearDisable();


}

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


void scripting::TScriptCharacter::SetFriction(float friction) // FUNCTION: SHH 0x105cb240 // Pending comparison with the retail body.
{
	m_owner->SetFriction(friction);

}


void scripting::TScriptCharacter::SnapFriction() // FUNCTION: SHH 0x105cb270 // Pending comparison with the retail body.
{
	m_owner->SnapFriction();

}


void scripting::TScriptCharacter::SetLinearDamping(float damping) // FUNCTION: SHH 0x105cb2a0 // Pending comparison with the retail body.
{
	m_owner->SetLinearDamping(damping);
}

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









void scripting::TScriptCharacter::OverrideCharacterBoundRadius(float radius) // FUNCTION: SHH 0x105cb4f0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->OverridePrimaryBoundRadius(radius);
}

int scripting::TScriptCharacter::CreateBoundToAttachmentCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x105cb580 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToAttachmentCharacterProxyBoundSphere(bCharacterBound, radius, idsAttachmentName, offset);
}

int scripting::TScriptCharacter::CreateBoundToBoneCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x105cb610 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToBoneCharacterProxyBoundSphere(bCharacterBound, radius, idsBoneName, offset);
}

int scripting::TScriptCharacter::CreateBoundToOffsetCharacterProxyBoundSphere(bool bCharacterBound, float radius, const TVector& offset) // FUNCTION: SHH 0x105cb6a0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToOffsetCharacterProxyBoundSphere(bCharacterBound, radius, offset);
}

int scripting::TScriptCharacter::CreateBoundToAttachmentCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x105cb730 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToAttachmentCharacterProxyBoundCylinder(bCharacterBound, radius, endPoint1, endPoint2, idsAttachmentName, offset);
}

int scripting::TScriptCharacter::CreateBoundToBoneCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x105cb7d0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToBoneCharacterProxyBoundCylinder(bCharacterBound, radius, endPoint1, endPoint2, idsBoneName, offset);
}

int scripting::TScriptCharacter::CreateBoundToOffsetCharacterProxyBoundCylinder(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset) // FUNCTION: SHH 0x105cb870 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToOffsetCharacterProxyBoundCylinder(bCharacterBound, radius, endPoint1, endPoint2, offset);
}

int scripting::TScriptCharacter::CreateCharacterProxyBoundCylinderByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset) // FUNCTION: SHH 0x105cb910 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateCharacterProxyBoundCylinderByAttachment(bCharacterBound, radius, idsAttachment1Name, idsAttachment2Name, offset);
}

int scripting::TScriptCharacter::CreateCharacterProxyBoundCylinderByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset) // FUNCTION: SHH 0x105cb9b0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateCharacterProxyBoundCylinderByBone(bCharacterBound, radius, idsBone1Name, idsBone2Name, offset);
}

int scripting::TScriptCharacter::CreateBoundToAttachmentCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsAttachmentName, const TVector& offset) // FUNCTION: SHH 0x105cba50 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToAttachmentCharacterProxyBoundCapsule(bCharacterBound, radius, endPoint1, endPoint2, idsAttachmentName, offset);
}

int scripting::TScriptCharacter::CreateBoundToBoneCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TIDString& idsBoneName, const TVector& offset) // FUNCTION: SHH 0x105cbaf0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToBoneCharacterProxyBoundCapsule(bCharacterBound, radius, endPoint1, endPoint2, idsBoneName, offset);
}

int scripting::TScriptCharacter::CreateBoundToOffsetCharacterProxyBoundCapsule(bool bCharacterBound, float radius, const TVector& endPoint1, const TVector& endPoint2, const TVector& offset) // FUNCTION: SHH 0x105cbb90 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateBoundToOffsetCharacterProxyBoundCapsule(bCharacterBound, radius, endPoint1, endPoint2, offset);
}

int scripting::TScriptCharacter::CreateCharacterProxyBoundCapsuleByAttachment(bool bCharacterBound, float radius, const TIDString& idsAttachment1Name, const TIDString& idsAttachment2Name, const TVector& offset) // FUNCTION: SHH 0x105cbc30 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateCharacterProxyBoundCapsuleByAttachment(bCharacterBound, radius, idsAttachment1Name, idsAttachment2Name, offset);
}

int scripting::TScriptCharacter::CreateCharacterProxyBoundCapsuleByBone(bool bCharacterBound, float radius, const TIDString& idsBone1Name, const TIDString& idsBone2Name, const TVector& offset) // FUNCTION: SHH 0x105cbcd0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->CreateCharacterProxyBoundCapsuleByBone(bCharacterBound, radius, idsBone1Name, idsBone2Name, offset);
}

void scripting::TScriptCharacter::AddBoundToWorld(int boundHandle) // FUNCTION: SHH 0x105cbd70 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	if (!m_owner->BoundInWorld(boundHandle))
	{
		m_owner->AddBoundToWorld(boundHandle);
	}
}

void scripting::TScriptCharacter::RemoveBoundFromWorld(int boundHandle) // FUNCTION: SHH 0x105cbe10 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	if (m_owner->BoundInWorld(boundHandle))
	{
		m_owner->RemoveBoundFromWorld(boundHandle);
	}
}

void scripting::TScriptCharacter::SetBoundIsUpdating(int boundHandle, bool bUpdating) // FUNCTION: SHH 0x105cbeb0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetBoundIsUpdating(boundHandle, bUpdating);
}

void scripting::TScriptCharacter::DestroyBound(int boundHandle) // FUNCTION: SHH 0x105cbf40 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->DestroyBound(boundHandle);
}

bool scripting::TScriptCharacter::BoundUpdating(int boundHandle) const // FUNCTION: SHH 0x105cbfc0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->BoundUpdating(boundHandle);
}

bool scripting::TScriptCharacter::BoundInWorld(int boundHandle) const // FUNCTION: SHH 0x105cc040 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->BoundInWorld(boundHandle);
}

bool scripting::TScriptCharacter::BoundExists(int boundHandle) const // FUNCTION: SHH 0x105cc0c0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->BoundExists(boundHandle);
}

EBoundType scripting::TScriptCharacter::GetBoundType(int boundHandle) const // FUNCTION: SHH 0x105cc140 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundType(boundHandle);
}

float scripting::TScriptCharacter::GetBoundRadius(int boundHandle) const // FUNCTION: SHH 0x105cc1c0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundRadius(boundHandle);
}

float scripting::TScriptCharacter::GetBoundHeight(int boundHandle) const // FUNCTION: SHH 0x105cc240 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundHeight(boundHandle);
}

TVector scripting::TScriptCharacter::GetBoundEndPoint1(int boundHandle) const // FUNCTION: SHH 0x105cc2c0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetBoundEndPoint1(boundHandle);
}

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

int scripting::TScriptCharacter::GetNumberOfBoundsInWorld() const // FUNCTION: SHH 0x105cc460 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetNumberOfBoundsInWorld();
}

void scripting::TScriptCharacter::SetCombatBoundsEnabled(bool enable) // FUNCTION: SHH 0x105cc4e0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBoundsEnabled(enable);
}

void scripting::TScriptCharacter::SetCharacterBoundsEnabled(bool enable) // FUNCTION: SHH 0x105cc560 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCharacterBoundsEnabled(enable);
}

void scripting::TScriptCharacter::OffsetCharacterProxy(const TVector& offset, float timeToOffset) // FUNCTION: SHH 0x105cc5e0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->OffsetCharacterProxy(offset, timeToOffset);
}

void scripting::TScriptCharacter::UpdateBoundOffset(int boundHandle, const TVector& offset) // FUNCTION: SHH 0x105cc670 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->UpdateBoundOffset(boundHandle, offset);
}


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

void scripting::TScriptCharacter::CharacterBound_SetParams(float Radius, float Height, bool bCharIsUpsideDown) // FUNCTION: SHH 0x105cc9a0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetPrimaryBound(Height, Radius, false);
	if (bCharIsUpsideDown)
		RenderBound_SetUpsideDown();
	else
		RenderBound_Reset();

}

void scripting::TScriptCharacter::CharacterBound_SetParams(const TVector& ep1, const TVector& ep2, float Radius, bool bCharIsUpsideDown) // FUNCTION: SHH 0x105cca50 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetPrimaryBound(ep1, ep2, Radius);
	if (bCharIsUpsideDown)
		RenderBound_SetUpsideDown();
	else
		RenderBound_Reset();

}

void scripting::TScriptCharacter::RenderBound_SetUpsideDown() // FUNCTION: SHH 0x105ccb00 // Pending comparison with the retail body.
{
	RenderBound_SetOffset(-TVector::UNITY * m_owner->GetPrimaryBoundHeight());

}

void scripting::TScriptCharacter::RenderBound_Reset() // FUNCTION: SHH 0x105ccba0
{
	RenderBound_SetOffset(TVector::ZERO);
}


void scripting::TScriptCharacter::RenderBound_SetOffset(const TVector& vOffset) // FUNCTION: SHH 0x105ccbc0 // Pending comparison with the retail body.
{
	m_owner->Render_SetBoundOffset(vOffset);

}

void scripting::TScriptCharacter::CharacterBound_ResetParams() // FUNCTION: SHH 0x105ccc00 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->ResetPrimaryBound();
	RenderBound_Reset();
}

void scripting::TScriptCharacter::CharacterBound_SetRadius(float Radius) // FUNCTION: SHH 0x105ccc90 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetPrimaryBoundRadius(Radius);
}

TVector scripting::TScriptCharacter::CharacterBound_GetEndPoint1() // FUNCTION: SHH 0x105ccd20 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetPrimaryBoundEndPoint1();
}

TVector scripting::TScriptCharacter::CharacterBound_GetEndPoint2() // FUNCTION: SHH 0x105ccdb0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetPrimaryBoundEndPoint2();
}

float scripting::TScriptCharacter::CharacterBound_GetHeight() // FUNCTION: SHH 0x105cce40 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetPrimaryBoundHeight();
}

float scripting::TScriptCharacter::CharacterBound_GetRadius() // FUNCTION: SHH 0x105ccec0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetPrimaryBoundRadius();
}

void scripting::TScriptCharacter::CombatBound_Scale(float scaleRadius, float scaleHeight) // FUNCTION: SHH 0x105ccf50 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->CombatBound_Scale(scaleRadius, scaleHeight);
}

void scripting::TScriptCharacter::CombatBound_SetParams(float Radius, float Height) // FUNCTION: SHH 0x105ccff0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBound(Height, Radius, false);

}

void scripting::TScriptCharacter::CombatBound_SetParams(const TVector& ep1, const TVector& ep2, float Radius) // FUNCTION: SHH 0x105cd080 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBound(ep1, ep2, Radius);
}

void scripting::TScriptCharacter::CombatBound_SetRadius(float Radius) // FUNCTION: SHH 0x105cd110 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBoundRadius(Radius);
}

void scripting::TScriptCharacter::CombatBound_ResetParams() // FUNCTION: SHH 0x105cd1a0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->ResetCombatBound();
}

TVector scripting::TScriptCharacter::CombatBound_GetEndPoint1() // FUNCTION: SHH 0x105cd220 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetCombatBoundEndPoint1();
}

TVector scripting::TScriptCharacter::CombatBound_GetEndPoint2() // FUNCTION: SHH 0x105cd2b0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetCombatBoundEndPoint2();
}

float scripting::TScriptCharacter::CombatBound_GetHeight() // FUNCTION: SHH 0x105cd340 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetCombatBoundHeight();
}

float scripting::TScriptCharacter::CombatBound_GetRadius() // FUNCTION: SHH 0x105cd3c0 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	return m_owner->GetCombatBoundRadius();
}














































































































































































































void scripting::TScriptCharacter::CombatBound_SetEnabled(bool enable) // FUNCTION: SHH 0x105cd440 // Pending comparison with the retail body.
{

	ASSERT(m_owner->IsTypeOf(ICharacter::GetRTTI()));
	m_owner->SetCombatBoundsEnabled(enable);
}

void scripting::TScriptCharacter::SetStickToGround(bool enabled) // FUNCTION: SHH 0x105cd4c0 // Pending comparison with the retail body.
{


	ASSERT(m_owner);
	m_owner->Phys_SetStickToGround(enabled);


}









void scripting::TScriptCharacter::Debug_DisplayTrace(TVector& vPoint1, TVector& vPoint2, const TRGB rgbPoint1, const TRGB rgbPoint2, const TRGB rgbLine) // FUNCTION: SHH 0x105cd520
{

	TRnd3DPrim::Sphere(vPoint1, 0.65f, TRGBA(rgbPoint1), 6, 6, false, false, -1);
	TRnd3DPrim::Sphere(vPoint2, 0.65f, TRGBA(rgbPoint2), 6, 6, false, false, -1);
	TRnd3DPrim::Line(vPoint1, vPoint2, 0.35f, TRGBA(rgbLine), false, -1);

}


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





float scripting::TScriptCharacter::DistToGround(bool bTraceDebug, int* pOptionalID) // FUNCTION: SHH 0x105cda80 // Pending comparison with the retail body.
{


	ICharacter* pCharacter = pOptionalID ? rtti_cast<ICharacter>(TGO::GetObject(*pOptionalID, false)) : m_owner;
	if (!pCharacter)
	{
		return 1.0e38f;
	}
	return pCharacter->m_DistanceToGround;
}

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

float scripting::TScriptCharacter::DistToCeiling(bool bTraceDebug, int* pOptionalID) // FUNCTION: SHH 0x105cdc60
{


	ICharacter* pCharacter = pOptionalID ? rtti_cast<ICharacter>(TGO::GetObject(*pOptionalID, false)) : m_owner;
	if (!pCharacter)
		return 1e38f;

	return DownwardCast(0x6001c, pCharacter->Mtx_GetPosition(), 10.0f, -400.0f, bTraceDebug);
}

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






void scripting::TScriptCharacter::PhysRagdoll_BoneGroupStart(int bonegroup, int ragdollTicks, int drivetoanimTicks) // FUNCTION: SHH 0x105ce620
{

	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));
}






















void scripting::TScriptCharacter::PhysRagdoll_BoneGroupStop(int bonegroup, int drivetoanimTicks) // FUNCTION: SHH 0x105ce6c0
{


	ASSERTMSG(FALSE, TErrorString("Function Deprecated talk to Neal"));
}














int scripting::TScriptCharacter::GrowingBound_Create(float extraRadius, float extraHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x105ce760
{
	return m_owner->CreateGrowingBoundSet(extraRadius, extraHeight, numBounds, YOffset);
}

int scripting::TScriptCharacter::GrowingBound_Create(float innerRadius, float outerRadius, float innerHeight, float outerHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x105ce7a0
{
	return m_owner->CreateGrowingBoundSet(innerRadius, outerRadius, innerHeight, outerHeight, numBounds, YOffset);
}

bool scripting::TScriptCharacter::GrowingBound_IsActive(int boundSet) // FUNCTION: SHH 0x105ce7e0 // Pending comparison with the retail body.
{
	bool bActive = m_owner->IsGrowingBoundActive();
	if (boundSet < 0)
		return bActive;
	else
		return bActive && m_owner->m_growingBoundSet == boundSet;
}

bool scripting::TScriptCharacter::GrowingBound_Enable(bool bEnable, int boundSet, float growSpeed) // FUNCTION: SHH 0x105ce840
{
	return m_owner->EnableGrowingBound(bEnable, boundSet, growSpeed);
}
