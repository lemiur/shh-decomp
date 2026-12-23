#include "TInstRenderData.h"
#include "InstanceManager.h"
#include "StdGlobalResource.h"
#include "IShellCasingManager.h"
#include "GPhysicsData.h"
#include "GOTypes.h"
#include "RenderAPI.h"
#include "GPhysicsInterface.h"
#include "../GSound.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "StdMem_Track.h"
#include "Scene/RndScene.h"
#include "GO.h"
// include: c:\slayer\pc\slayer\stdglobal
// Creates the casing's model, physics body and optional sound, and throws it. stopTime has no effect.
void TShellCasing::Init(int ndxInCasingsArray, TResource<TRndModel>& pModelTemplate, const TMatrix4& startMtx, const TVector& startLinVel, const TVector& startAngVel, float cylRadius, float cylHeight, float stopTime, float deathTime, float mass, float friction, float angularDamping, float linearDamping, const TString& sfxName, float minVelForSfx, float restitution) // FUNCTION: SHH 0x1023af60
{

	m_ndxInCasingsArray = ndxInCasingsArray;

	m_pModel.Allocate(RESOURCETYPE_MODEL);
	m_pModel->CreateFromTemplate(pModelTemplate, 0);


	physics::TRigidBodyProps props(PHYSICS_CLASS_DEBRIS);
	props.m_motionType = physics::TRigidBodyProps::Dynamic;
	props.m_data.m_mass = mass;
	props.m_data.m_friction = friction;
	props.m_data.m_angularDamping = angularDamping;
	props.m_data.m_linearDamping = linearDamping;
	props.m_data.m_restitution = restitution;


	props.m_userData = reinterpret_cast<void*>(ndxInCasingsArray);

	m_collisionRep = physics::collision::CreateRigidBody(static_cast<IObject*>(IShellCasingManager::GetSingleton()), props, physics::CreateShape(physics::TCylinderProps(cylRadius, cylHeight)));
	m_collisionRep->Disable();
	m_collisionRep->SetWorldTransform(startMtx);

	m_collisionRep->Enable();
	m_collisionRep->SetLinearVelocity(startLinVel);
	m_collisionRep->SetAngularVelocity(startAngVel);

	m_pPlinkSound = 0;

	if (sfxName.Length())
	{
		m_pPlinkSound = new GSound;
		if (m_pPlinkSound)
		{
			m_pPlinkSound->Init("bullets", *sfxName);
			m_pPlinkSound->Set3D(true);
			m_pPlinkSound->SetVolume(0.1f);
		}
	}
	m_minVelForSfxSq = minVelForSfx * minVelForSfx;
	m_age = 0.0f;
	m_state = STATE_ALIVE;
	m_deathTime = deathTime;
	m_stopTime = stopTime;
}
void TShellCasing::UnInit() // FUNCTION: SHH 0x1023b310
{

	m_age = 0.0f;
	m_state = STATE_FREE;

	m_pModel.Free(false);
	m_pModel = TResource<TRndModel>::Null;

	if (m_collisionRep)
		physics::collision::DeletePhysicsEntity(m_collisionRep);
	m_collisionRep = 0;
	if (m_pPlinkSound) {
		delete m_pPlinkSound; m_pPlinkSound = 0;
	}
}

// Moves the model along with the physics body and draws it, or removes the casing when it is too old.
void TShellCasing::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1023b3b0
{
	ASSERT(IsAlive());













	m_age += params.elapsed;

	if (m_deathTime > 0.0f && m_age > m_deathTime)
		UnInit();

	if (m_collisionRep)
	{
		m_pModel->SetWorldTransform(m_collisionRep->GetWorldTransform(), TVector::ZERO);
		m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 1);
	}
}
// Plays the casing's sound at about one in 20 impacts, if the impact is fast enough.
void TShellCasing::OnBump(const TEventParams_Bump& params, int ndxInCasingsArray) // FUNCTION: SHH 0x1023b4b0
{
	if (params.m_incomingVelocity.LengthSquared() < m_minVelForSfxSq)
		return;



	if (m_pPlinkSound && m_collisionRep && TGO::RandInt(20) == 1)
	{
		m_pPlinkSound->Set3DPosition(m_collisionRep->GetWorldTransform());
		m_pPlinkSound->Play();
	}
}

INSTANCE_IMPLEMENT(IShellCasingManager, IEntity) // FUNCTION: SHH 0x1023b530 // FUNCTION: SHH 0x1023b540 // FUNCTION: SHH 0x1023b550 // FUNCTION: SHH 0x1023b560 // FUNCTION: SHH 0x1023b570

// Starts as a singleton with no shell casings in the world.
IShellCasingManager::IShellCasingManager() // FUNCTION: SHH 0x1023b5b0
{
	m_nextFree = 0;
	managerFlags |= MANAGERFLAG_SINGLETON | MANAGERFLAG_UNK40 | MANAGERFLAG_UNK8;
	m_canDeleteIfStatic = false;
	m_timerGroup = 12;
}
IShellCasingManager::~IShellCasingManager() // FUNCTION: SHH 0x1023b650
{
}


// Keeps the manager from ever being destroyed by damage.
void IShellCasingManager::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1023b6c0
{

	params.m_bDestroyObject = false;

}


// Adds nothing to the base entity's setup.
bool IShellCasingManager::Init() // FUNCTION: SHH 0x1023b6e0
{
	if (!IEntity::Init())
		return false;

	return true;
}


// Does nothing when a level starts, not even the base entity's setup.
void IShellCasingManager::InitInLevel() // FUNCTION: SHH 0x1023b700
{
}
// Passes a collision on to the shell casing that hit something.
void IShellCasingManager::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1023b710
{

	const physics::TCollisionRep* pRep = params.m_rep;
	int ndxInCasingsArray = reinterpret_cast<int>(pRep->GetUserData());

	if (ndxInCasingsArray < 0 || ndxInCasingsArray >= MAX_SHELL_CASINGS)
		return;




	m_shellCasings[ndxInCasingsArray].OnBump(params, ndxInCasingsArray);
}


// Updates all shell casings that are in the world.
void IShellCasingManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1023b770
{
	for (int i = 0; i < MAX_SHELL_CASINGS; ++i)
	{
		if (m_shellCasings[i].IsAlive())

			m_shellCasings[i].Tick(params);

	}
}


// Removes all shell casings from the world.
void IShellCasingManager::CleanupSingleton() // FUNCTION: SHH 0x1023b7d0
{
	for (int i = 0; i < MAX_SHELL_CASINGS; ++i)
	{
		if (m_shellCasings[i].IsAlive())


			m_shellCasings[i].UnInit();

	}
}


// Draws nothing.
void IShellCasingManager::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x1023b830
{


}

// Ejects a shell casing into the world. Does nothing if all 64 casings are in use.
void IShellCasingManager::CreateShellCasing(TResource<TRndModel>& pModelTemplate, const TMatrix4& startMtx, const TVector& startLinVel, const TVector& startAngVel, float cylRadius, float cylHeight, float stopTime, float deathTime, float mass, float friction, float angularDamping, float linearDamping, const TString& sfxName, float minVelForSfx, float restitution) // FUNCTION: SHH 0x1023b840
{

	int theOne = m_nextFree;
	int attempts = 0;

	while (!m_shellCasings[theOne].IsFree() && attempts < MAX_SHELL_CASINGS)
	{
		if (++theOne >= MAX_SHELL_CASINGS)
			theOne = 0;
		++attempts;
	}
	if (attempts == MAX_SHELL_CASINGS)
		return;
	if (m_shellCasings[theOne].IsAlive())
		m_shellCasings[theOne].UnInit();

	m_shellCasings[theOne].Init(theOne, pModelTemplate, startMtx, startLinVel, startAngVel, cylRadius, cylHeight, stopTime, deathTime, mass, friction, angularDamping, linearDamping, sfxName, minVelForSfx, restitution);

	ASSERT(((theOne+1) % MAX_SHELL_CASINGS) >= 0);
	m_nextFree = (theOne + 1) % MAX_SHELL_CASINGS;
	ASSERT(m_nextFree >= 0);


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1023bd70 ??1TRigidBodyProps@physics@@QAE@XZ
// FUNCTION: SHH 0x1023c300 ??_EIShellCasingManager@@UAEPAXI@Z
// FUNCTION: SHH 0x1023c930 ??_E?$TScriptDefTemplate@UIShellCasingManager@@@@UAEPAXI@Z

// Outputs the scale along each axis, taken from the length of the matrix rows.
inline void TMatrix3::RetrieveScale(TVector* pDst) const { pDst->x = rx.Length(); pDst->y = ry.Length(); pDst->z = rz.Length(); } // FUNCTION: SHH 0x1023c100
// FUNCTION: SHH 0x1023c340 ?Free@?$TResource@UTRndModel@@@@QAE_N_N@Z

// FUNCTION: SHH 0x1023c5e0 ?CreateInstance@?$TScriptDefTemplate@UIShellCasingManager@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1023c760 ?GetTypeInfo@?$TScriptDefTemplate@UIShellCasingManager@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1023c790 ?CreateDefaultInstance@?$TScriptDefTemplate@UIShellCasingManager@@@@MAEPAUIInstance@@XZ

