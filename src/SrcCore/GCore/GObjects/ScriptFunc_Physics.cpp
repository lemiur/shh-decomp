#include "../../GScriptCore/ScriptCharacter.h"
#include "ICharacter.h"
#include "CharScriptImplement.h"
#include "ICharacterCapsules.h"















































// STUB: SHH 0x105c9f00 ?GetCharacterPosition@TScriptCharacter@scripting@@QAEABUTVector@@H@Z // Retail body remains to be reconstructed.














// STUB: SHH 0x105c9f50 ?GetCharacterMatrix@TScriptCharacter@scripting@@QAE?AUTMatrix4@@H@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x105c9fa0 ?GetOffsetLocalPos@TScriptCharacter@scripting@@QAEXAAUTVector@@ABUTMatrix4@@MABU3@@Z // Retail body remains to be reconstructed.
















// STUB: SHH 0x105ca050 ?ConvertStickInputToCamRel@TScriptCharacter@scripting@@QAEXAAM0@Z // Retail body remains to be reconstructed.










































// STUB: SHH 0x105ca360 ?Phys_SetCharacterCollision@TScriptCharacter@scripting@@QAEX_N@Z // Retail body remains to be reconstructed.





void scripting::TScriptCharacter::Phys_SetWorldCollision(bool bState, bool bPositionInValidSpace) // FUNCTION: SHH 0x105ca3a0
{
	m_owner->Phys_SetEnvironCollisions(bState);
}








void scripting::TScriptCharacter::Phys_EnableDeathCollision(bool enabled) // FUNCTION: SHH 0x105ca3c0
{
	m_owner->Phys_SetDeathCollision(enabled);
}



// STUB: SHH 0x105ca3e0 ?Phys_RemoveController@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x105ca440 ?Phys_IsControllerActive@TScriptCharacter@scripting@@QAE_NH@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105ca490 ?Phys_GetControllerType@TScriptCharacter@scripting@@QAEHXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x105ca4d0 ?Phys_EnableMomentumDistance@TScriptCharacter@scripting@@QAEX_N0HMM@Z // Retail body remains to be reconstructed.






void scripting::TScriptCharacter::Phys_DisableMomentum() // FUNCTION: SHH 0x105ca530
{
	m_owner->Momentum_Clear();
}

// STUB: SHH 0x105ca550 ?Phys_ScaleMyGravity@TScriptCharacter@scripting@@QAEMM@Z // Retail body remains to be reconstructed.

















// STUB: SHH 0x105ca630 ?Phys_GetGravityScale@TScriptCharacter@scripting@@QAEMXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x105ca650 ?Phys_EnableEnvironCollisions@TScriptCharacter@scripting@@QAE_N_N@Z // Retail body remains to be reconstructed.






bool scripting::TScriptCharacter::Phys_TurnOffAllCollisions() // FUNCTION: SHH 0x105ca670
{
	return m_owner->Phys_TurnOffAllCollisions();
}



bool scripting::TScriptCharacter::Phys_RestoreCollisions() // FUNCTION: SHH 0x105ca690
{
	return m_owner->Phys_RestoreCollisions();
}



// STUB: SHH 0x105ca6b0 ?Phys_GetVelocity@TScriptCharacter@scripting@@QAEABUTVector@@XZ // Retail body remains to be reconstructed.




// STUB: SHH 0x105ca6d0 ?Phys_SetVeloc@TScriptCharacter@scripting@@QAEXMMM@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x105ca880 ?Phys_AddVeloc@TScriptCharacter@scripting@@QAEXMMM@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x105caa30 ?Phys_ScaleVeloc@TScriptCharacter@scripting@@QAEXMMM@Z // Retail body remains to be reconstructed.























// STUB: SHH 0x105cac10 ?Phys_Nudge@TScriptCharacter@scripting@@QAEXMMM@Z // Retail body remains to be reconstructed.













// STUB: SHH 0x105cae50 ?Coll_CapsuleScale@TScriptCharacter@scripting@@QAEXHMM@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x105caed0 ?Coll_GetCapsuleRadius@TScriptCharacter@scripting@@QAEMH@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105caf20 ?Coll_GetCapsuleLength@TScriptCharacter@scripting@@QAEMH@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105caf70 ?Coll_CapsuleScaleReset@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x105caff0 ?Coll_CapsuleScaleResetAll@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.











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




// STUB: SHH 0x105cb170 ?Coll_EnableAllDefensive@TScriptCharacter@scripting@@QAEX_N@Z // The fallback defensive flag belongs to the unrecovered PC ICharacter layout.










// STUB: SHH 0x105cb1b0 ?Coll_ReEnableOffensive@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb1e0 ?Coll_GetCollisionsThisSequence@TScriptCharacter@scripting@@QAEHH@Z // Retail body remains to be reconstructed.


















// STUB: SHH 0x105cb240 ?SetFriction@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb270 ?SnapFriction@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb2a0 ?SetLinearDamping@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.




// STUB: SHH 0x105cb2d0 ?GetLinearDamping@TScriptCharacter@scripting@@QBEMXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x105cb300 ?Projectile_PreCache@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.








// STUB: SHH 0x105cb340 ?Projectile_Delete@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105cb380 ?Projectile@TScriptCharacter@scripting@@QAEHIABUTProjectileInfo@@0H@Z // Retail body remains to be reconstructed.





























// STUB: SHH 0x105cb4f0 ?OverrideCharacterBoundRadius@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb580 ?CreateBoundToAttachmentCharacterProxyBoundSphere@TScriptCharacter@scripting@@QAEH_NMABUTIDString@@ABUTVector@@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb610 ?CreateBoundToBoneCharacterProxyBoundSphere@TScriptCharacter@scripting@@QAEH_NMABUTIDString@@ABUTVector@@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb6a0 ?CreateBoundToOffsetCharacterProxyBoundSphere@TScriptCharacter@scripting@@QAEH_NMABUTVector@@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb730 ?CreateBoundToAttachmentCharacterProxyBoundCylinder@TScriptCharacter@scripting@@QAEH_NMABUTVector@@1ABUTIDString@@1@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb7d0 ?CreateBoundToBoneCharacterProxyBoundCylinder@TScriptCharacter@scripting@@QAEH_NMABUTVector@@1ABUTIDString@@1@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb870 ?CreateBoundToOffsetCharacterProxyBoundCylinder@TScriptCharacter@scripting@@QAEH_NMABUTVector@@11@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb910 ?CreateCharacterProxyBoundCylinderByAttachment@TScriptCharacter@scripting@@QAEH_NMABUTIDString@@1ABUTVector@@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cb9b0 ?CreateCharacterProxyBoundCylinderByBone@TScriptCharacter@scripting@@QAEH_NMABUTIDString@@1ABUTVector@@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cba50 ?CreateBoundToAttachmentCharacterProxyBoundCapsule@TScriptCharacter@scripting@@QAEH_NMABUTVector@@1ABUTIDString@@1@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cbaf0 ?CreateBoundToBoneCharacterProxyBoundCapsule@TScriptCharacter@scripting@@QAEH_NMABUTVector@@1ABUTIDString@@1@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cbb90 ?CreateBoundToOffsetCharacterProxyBoundCapsule@TScriptCharacter@scripting@@QAEH_NMABUTVector@@11@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cbc30 ?CreateCharacterProxyBoundCapsuleByAttachment@TScriptCharacter@scripting@@QAEH_NMABUTIDString@@1ABUTVector@@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cbcd0 ?CreateCharacterProxyBoundCapsuleByBone@TScriptCharacter@scripting@@QAEH_NMABUTIDString@@1ABUTVector@@@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cbd70 ?AddBoundToWorld@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x105cbe10 ?RemoveBoundFromWorld@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x105cbeb0 ?SetBoundIsUpdating@TScriptCharacter@scripting@@QAEXH_N@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cbf40 ?DestroyBound@TScriptCharacter@scripting@@QAEXH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cbfc0 ?BoundUpdating@TScriptCharacter@scripting@@QBE_NH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc040 ?BoundInWorld@TScriptCharacter@scripting@@QBE_NH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc0c0 ?BoundExists@TScriptCharacter@scripting@@QBE_NH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc140 ?GetBoundType@TScriptCharacter@scripting@@QBE?AW4EBoundType@@H@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc1c0 ?GetBoundRadius@TScriptCharacter@scripting@@QBEMH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc240 ?GetBoundHeight@TScriptCharacter@scripting@@QBEMH@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc2c0 ?GetBoundEndPoint1@TScriptCharacter@scripting@@QBE?AUTVector@@H@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc350 ?GetBoundEndPoint2@TScriptCharacter@scripting@@QBE?AUTVector@@H@Z // Retail body remains to be reconstructed.





// STUB: SHH 0x105cc3e0 ?CharacterHasCombatBounds@TScriptCharacter@scripting@@QBE_NXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc460 ?GetNumberOfBoundsInWorld@TScriptCharacter@scripting@@QBEHXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc4e0 ?SetCombatBoundsEnabled@TScriptCharacter@scripting@@QAEX_N@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc560 ?SetCharacterBoundsEnabled@TScriptCharacter@scripting@@QAEX_N@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc5e0 ?OffsetCharacterProxy@TScriptCharacter@scripting@@QAEXABUTVector@@M@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc670 ?UpdateBoundOffset@TScriptCharacter@scripting@@QAEXHABUTVector@@@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105cc700 ?RemoveCharacterBoundFromWorld@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105cc780 ?RemoveCombatBoundFromWorld@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105cc800 ?AddCharacterBoundToWorld@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105cc880 ?AddCombatBoundToWorld@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





// STUB: SHH 0x105cc900 ?CharacterBound_Scale@TScriptCharacter@scripting@@QAEXMM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cc9a0 ?CharacterBound_SetParams@TScriptCharacter@scripting@@QAEXMM_N@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105cca50 ?CharacterBound_SetParams@TScriptCharacter@scripting@@QAEXABUTVector@@0M_N@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105ccb00 ?RenderBound_SetUpsideDown@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.





void scripting::TScriptCharacter::RenderBound_Reset() // FUNCTION: SHH 0x105ccba0
{
	RenderBound_SetOffset(TVector::ZERO);
}


// STUB: SHH 0x105ccbc0 ?RenderBound_SetOffset@TScriptCharacter@scripting@@QAEXABUTVector@@@Z // Retail body remains to be reconstructed.





// STUB: SHH 0x105ccc00 ?CharacterBound_ResetParams@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.







// STUB: SHH 0x105ccc90 ?CharacterBound_SetRadius@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105ccd20 ?CharacterBound_GetEndPoint1@TScriptCharacter@scripting@@QAE?AUTVector@@XZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105ccdb0 ?CharacterBound_GetEndPoint2@TScriptCharacter@scripting@@QAE?AUTVector@@XZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cce40 ?CharacterBound_GetHeight@TScriptCharacter@scripting@@QAEMXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105ccec0 ?CharacterBound_GetRadius@TScriptCharacter@scripting@@QAEMXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105ccf50 ?CombatBound_Scale@TScriptCharacter@scripting@@QAEXMM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105ccff0 ?CombatBound_SetParams@TScriptCharacter@scripting@@QAEXMM@Z // Retail body remains to be reconstructed.







// STUB: SHH 0x105cd080 ?CombatBound_SetParams@TScriptCharacter@scripting@@QAEXABUTVector@@0M@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cd110 ?CombatBound_SetRadius@TScriptCharacter@scripting@@QAEXM@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cd1a0 ?CombatBound_ResetParams@TScriptCharacter@scripting@@QAEXXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cd220 ?CombatBound_GetEndPoint1@TScriptCharacter@scripting@@QAE?AUTVector@@XZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cd2b0 ?CombatBound_GetEndPoint2@TScriptCharacter@scripting@@QAE?AUTVector@@XZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cd340 ?CombatBound_GetHeight@TScriptCharacter@scripting@@QAEMXZ // Retail body remains to be reconstructed.






// STUB: SHH 0x105cd3c0 ?CombatBound_GetRadius@TScriptCharacter@scripting@@QAEMXZ // Retail body remains to be reconstructed.



















































































































































































































// STUB: SHH 0x105cd440 ?CombatBound_SetEnabled@TScriptCharacter@scripting@@QAEX_N@Z // Retail body remains to be reconstructed.






// STUB: SHH 0x105cd4c0 ?SetStickToGround@TScriptCharacter@scripting@@QAEX_N@Z // Retail body remains to be reconstructed.

















// STUB: SHH 0x105cd520 ?Debug_DisplayTrace@TScriptCharacter@scripting@@QAEXAAUTVector@@0UTRGB@@11@Z // Retail body remains to be reconstructed.









// STUB: SHH 0x105cd620 ?DownwardCast@TScriptCharacter@scripting@@IAEMIABUTVector@@MM_N@Z // Retail body remains to be reconstructed.


























// STUB: SHH 0x105cda80 ?DistToGround@TScriptCharacter@scripting@@QAEM_NPAH@Z // Retail body remains to be reconstructed.











// STUB: SHH 0x105cdae0 ?DistToGroundOffset@TScriptCharacter@scripting@@QAEMMMMM_NPAH@Z // Retail body remains to be reconstructed.
















// STUB: SHH 0x105cdbf0 ?IsOnGround@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.




// STUB: SHH 0x105cdc20 ?IsSupported@TScriptCharacter@scripting@@QAE_NXZ // Retail body remains to be reconstructed.








// STUB: SHH 0x105cdc60 ?DistToCeiling@TScriptCharacter@scripting@@QAEM_NPAH@Z // Retail body remains to be reconstructed.










// STUB: SHH 0x105cdce0 ?DistToWall@TScriptCharacter@scripting@@QAEMMMM_NPAH@Z // Retail body remains to be reconstructed.
























































// STUB: SHH 0x105ce280 ?CheckForLedgeFace@TScriptCharacter@scripting@@QAE_NMMM_N@Z // Retail body remains to be reconstructed.



































// STUB: SHH 0x105ce620 ?PhysRagdoll_BoneGroupStart@TScriptCharacter@scripting@@QAEXHHH@Z // Retail body remains to be reconstructed.


























// STUB: SHH 0x105ce6c0 ?PhysRagdoll_BoneGroupStop@TScriptCharacter@scripting@@QAEXHH@Z // Retail body remains to be reconstructed.



















int scripting::TScriptCharacter::GrowingBound_Create(float extraRadius, float extraHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x105ce760
{
	return m_owner->CreateGrowingBoundSet(extraRadius, extraHeight, numBounds, YOffset);
}

int scripting::TScriptCharacter::GrowingBound_Create(float innerRadius, float outerRadius, float innerHeight, float outerHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x105ce7a0
{
	return m_owner->CreateGrowingBoundSet(innerRadius, outerRadius, innerHeight, outerHeight, numBounds, YOffset);
}

// STUB: SHH 0x105ce7e0 ?GrowingBound_IsActive@TScriptCharacter@scripting@@QAE_NH@Z // Retail body remains to be reconstructed.








bool scripting::TScriptCharacter::GrowingBound_Enable(bool bEnable, int boundSet, float growSpeed) // FUNCTION: SHH 0x105ce840
{
	return m_owner->EnableGrowingBound(bEnable, boundSet, growSpeed);
}
