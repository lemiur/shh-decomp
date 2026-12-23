#include "ITriggerInteract.h"
#include "InstanceManager.h"
#include "GO.h"
#include "StdArchive.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "IMesh.h"
#include "../../GMesh/GMAnimMesh.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "StdAssert.h"
#include "StdMathTransform.h"
#include "StdMathQuat.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "CharScriptImplement.h"

const float c_fSlideDelay = 0.1f;










INSTANCE_IMPLEMENT(ITriggerInteract, ITriggerActivate) // FUNCTION: SHH 0x104f3390 // FUNCTION: SHH 0x104f33a0 // FUNCTION: SHH 0x104f33b0 // FUNCTION: SHH 0x104f33c0 // FUNCTION: SHH 0x104f33d0

// Starts with collision, without ping-pong mode, and with one second to move the character into place.
ITriggerInteract::ITriggerInteract() // FUNCTION: SHH 0x104f3410
{
	m_SlideTime = 1.0f;
	m_bImediateSequenceTrans = true;
	m_vMeshOffset.Zero();
	m_fSlideTimer = 0.0f;
	m_bPingpongMode = false;
	m_bStartAtPong = false;
	m_pingpongState = STAY_PING;
	m_bHasCollision = true;
	m_pCollisionContainer = 0;




}
// Nothing to release; Event_Delete() has already deleted the collision object.
ITriggerInteract::~ITriggerInteract() // FUNCTION: SHH 0x104f34e0
{

}
// Also deletes the object that holds the collision of the mesh.
void ITriggerInteract::Event_Delete() // FUNCTION: SHH 0x104f3500
{ if (m_pCollisionContainer) { 	 TGO::Object_Delete(m_pCollisionContainer); 	 m_pCollisionContainer = 0; } ITriggerActivate::Event_Delete();






}
// Loads the mesh and, if set, adds its collision object. "Start at Pong" needs a subclass's animation name.
bool ITriggerInteract::Init() // FUNCTION: SHH 0x104f3540
{
	m_meshToTriggerMat.rl = m_vMeshOffset;

	if (!ITriggerActivate::Init())
		return false;

	if (m_bHasCollision)
	{
		m_pCollisionContainer = TGO::Object_Spawn(IObject::GetClassScriptDef(), this, GetMeshMatrix());
		if (m_pCollisionContainer)
		{
			m_pCollisionContainer->m_health.max = 9999999.0f;
			m_pCollisionContainer->m_health.current = 9999999.0f;


			IMesh::InitBounds(m_pCollisionContainer, m_pMesh, PHYSICS_CLASS(2), 3, true, false);



			TGO::Hier_SetParent(this, m_pCollisionContainer);
		}
	}

	if (!InitAnimation())
		return false;

	if (m_bPingpongMode && m_bStartAtPong && GetAnimationName() && m_pMesh)
	{
		m_pMesh->Update_Base(GetMeshMatrix(), 0.0f, 1.0f, TVector::ZERO);
		if (m_bPingpongMode)
			m_pingpongState = MOVE_TO_PONG;
	}



	return true;
}
// Also exposes the mesh offset along Z, ping-pong mode, its starting state and the mesh collision.
void ITriggerInteract::Prop_Serialize() // FUNCTION: SHH 0x104f3790
{
	ITriggerActivate::Prop_Serialize();
	GetClassScriptDef()->Prop_AddFlt("Z axies mesh offset", m_vMeshOffset.z, 0, 0.0f, 1.0e38f)->SetHelpText("Mesh Offset in Z direction.");
	GetClassScriptDef()->Prop_AddBool("Ping Pong Mode", m_bPingpongMode, 0);
	GetClassScriptDef()->Prop_AddBool("Start at Pong Mode", m_bStartAtPong, 0);
	GetClassScriptDef()->Prop_AddBool("Has collision", m_bHasCollision, 0);
}
// Starts the activation, fades down the held item, stops the character and calls StartAnimation().
void ITriggerInteract::Start(ICharacter* pCharacter) // FUNCTION: SHH 0x104f3860
{
	ITriggerActivate::Start(pCharacter);


	if (pCharacter->Inventory() && pCharacter->Inventory()->HeldItem())
		pCharacter->Inventory()->HeldItem()->FadeDown(5.0f);


	m_fSlideTimer = m_SlideTime;
	m_fSlideDelayTimer = c_fSlideDelay;
	if (m_pSlideCharacter)
		{ ICharacter* pChar = m_pSlideCharacter; pChar->SetVelocity(TVector(0.0f, 0.0f, 0.0f)); }

	StartAnimation();










}
// Starts moving the mesh to pong in ping-pong mode. Does nothing unless a subclass names an animation.
void ITriggerInteract::StartAnimation() // FUNCTION: SHH 0x104f39a0
{

	if (GetAnimationName() && m_pMesh)
	{
		m_pMesh->Update_Base(GetMeshMatrix(), 0.0f, 1.0f, TVector::ZERO);
		if (m_bPingpongMode)
			m_pingpongState = MOVE_TO_PONG;
	}

}
// Returns where the character should stand at the mesh, upright. Uses a matrix that is never initialized.
TMatrix4 ITriggerInteract::GetDesiredCharacterMatrix(ICharacter* pCharacter, float fElapsed) // FUNCTION: SHH 0x104f3a40
{
	pCharacter->m_pMesh->Update_Base(pCharacter->Mtx_GetWorld(), 0.0f, 1.0f, TVector::ZERO);













	TMatrix4 mTemp; // Quirk: retail passes an uninitialized local TMatrix4 to Matrix4Inverse (lines 156-168 removed).
	TMatrix4 deltaInv;
	Matrix4Inverse(&deltaInv, &mTemp);
	TMatrix4 mLever = pCharacter->Mtx_GetWorld() * deltaInv;



	TMatrix4 m = mLever * GetMeshMatrix();


	m.ry.Set(0.0f, 1.0f, 0.0f); m.rx = m.ry % m.rz; m.rx.Normalize(); m.rz = m.rx % m.ry; return m;
}
// Blends the character into its place at the mesh, on the ground. Calls Execute() when time is up.
void ITriggerInteract::SlideCharacter(float elapsed) // FUNCTION: SHH 0x104f3be0
{
	ASSERTMSG(m_pSlideCharacter, "Don't disable the \"use direction\"property for ITriggerInteract");



	m_fSlideDelayTimer -= elapsed;
	if (m_fSlideDelayTimer > 0.0f)
		return;

	m_targetCharacterMat = GetDesiredCharacterMatrix(m_pSlideCharacter, elapsed);


	TVector vTargetPosition = m_targetCharacterMat.rl;


	TVector vOldPosition = m_pSlideCharacter->Mtx_GetPosition();
	TQuat qTarget = MQuatFromMatrix(m_targetCharacterMat);





	TQuat qOld = MQuatFromMatrix(m_pSlideCharacter->Mtx_GetWorld());




	TQuat qCurrent(false);

	float bDone = 0.0f;
	TVector vCurrentPosition;
	m_fSlideTimer -= elapsed;
	if (m_fSlideTimer <= 0.0f) { vCurrentPosition = vTargetPosition; qCurrent = qTarget; bDone = 1.0f; }
	else { float t = 1.0f - m_fSlideTimer / m_SlideTime; vCurrentPosition = vOldPosition + (vTargetPosition - vOldPosition) * t; qCurrent = MQuatSlerp(qOld, qTarget, t, true); }


	ASSERTMSG((vCurrentPosition).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", vCurrentPosition.x, vCurrentPosition.y, vCurrentPosition.z, __LINE__, __FILE__));


	TCollision output;
	TVector vOffset(0.0f, 50.0f, 0.0f); TGO::TestCollision_LineTrace(output, vCurrentPosition + vOffset, vCurrentPosition - vOffset, 0.0f, 0x6001c, 0, 0);

	if (output.detected)
		vCurrentPosition.y = output.contactPoint.y;


	TRotation rot(qCurrent / qOld);
	TGO::MoveRelative(m_pSlideCharacter, elapsed, vCurrentPosition - vOldPosition, &rot, true);

	m_pSlideCharacter->m_intendedFacingDir = m_pSlideCharacter->Mtx_GetWorld().rz;
	m_pSlideCharacter->pScriptData->nav.vScriptDir = m_pSlideCharacter->Mtx_GetWorld().rz;





	if (bDone)
		Execute(m_pSlideCharacter);
}
// Returns the world matrix of the mesh, including its offset from the trigger.
TMatrix4 ITriggerInteract::GetMeshMatrix() // FUNCTION: SHH 0x104f46d0
{
	return m_meshToTriggerMat * Mtx_GetWorld();
}
// Draws the axes of the target place and the trigger, if mesh origins are shown. Doesn't move the mesh.
void ITriggerInteract::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x104f4720
{


































	if (IStandard->base.pIF->pDynamicParams->drawMeshOrigin)
	{
		TRnd3DPrim::CoordinateSystem(m_targetCharacterMat, TVector(20.0f, 20.0f, 20.0f), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
		TRnd3DPrim::CoordinateSystem(Mtx_GetWorld(), TVector(20.0f, 20.0f, 20.0f), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
	}
}
// Does nothing; this kind of trigger can't be untriggered.
void ITriggerInteract::UnTrigger() // FUNCTION: SHH 0x104f49f0
{














}
// Also requires that the character is idle and, in ping-pong mode, that the mesh rests in ping state.
bool ITriggerInteract::CanApplyTo(ICharacter* pCharacter) // FUNCTION: SHH 0x104f4a00
{


	if (m_bPingpongMode && m_pingpongState != STAY_PING)
		return false;


	if (!pCharacter->pState->IsCurCategory(12))
		return false;

	return ITriggerActivate::CanApplyTo(pCharacter);
}
// Also saves or loads the ping-pong state.
bool ITriggerInteract::SerializeSaveGame(TArchive& aArchive) // FUNCTION: SHH 0x104f4a60
{
	if (!ITriggerActivate::SerializeSaveGame(aArchive))
		return false;

	int state = m_pingpongState;
	aArchive << state;
	m_pingpongState = static_cast<PingpongState>(state);
	return true;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x104f51e0 ??_EITriggerInteract@@UAEPAXI@Z
// FUNCTION: SHH 0x104f5630 ??_G?$TScriptDefTemplate@VITriggerInteract@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104f5080 ?GetTypeInfo@ITriggerInteract@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f50b0 ?IsTypeOf@ITriggerInteract@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5150 ?GetParentTypeInfo@ITriggerInteract@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5180 ?GetTypeName@ITriggerInteract@@UAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f51a0 ?IsEditorType@ITriggerInteract@@UBE_NXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f51b0 ?InitAnimation@ITriggerInteract@@MAE_NXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f51c0 ?GetAnimationName@ITriggerInteract@@MAEPBDXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f51d0 ?GetPingPongSwitchTime@ITriggerInteract@@MAEMXZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5220 ??0TRotation@@QAE@ABUTQuat@@@Z
// FUNCTION: SHH 0x104f52e0 ?CreateInstance@?$TScriptDefTemplate@VITriggerInteract@@@@UAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5460 ?GetTypeInfo@?$TScriptDefTemplate@VITriggerInteract@@@@UAE?AUTTypeInfoPrim@@XZ // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x104f5490 ?CreateDefaultInstance@?$TScriptDefTemplate@VITriggerInteract@@@@MAEPAUIInstance@@XZ // Needs the corresponding declaration, inline body or caller.
