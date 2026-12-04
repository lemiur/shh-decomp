#include "IShellCasingManager.h"
#include "InstanceManager.h"
#include "GPhysicsData.h"
#include "GOTypes.h"












// void TShellCasing::Init(int ndxInCasingsArray, TResource<TRndModel>& pModelTemplate, const TMatrix4& startMtx, const TVector& startLinVel, const TVector& startAngVel, float cylRadius, float cylHeight, float stopTime, float deathTime, float mass, float friction, float angularDamping, float linearDamping, const TString& sfxName, float minVelForSfx, float restitution) // STUB: SHH 0x1023af60 // Needs rigid-body setup, transform and sound declarations.
// {










































// }

// void TShellCasing::UnInit() // STUB: SHH 0x1023b310 // Needs the casing rigid-body and sound teardown calls.
// {













// }


// void TShellCasing::Tick(const TGTickParams& params) // STUB: SHH 0x1023b3b0 // Needs render-transform and rigid-body update helpers.
// {
























// }

// void TShellCasing::OnBump(const TEventParams_Bump& params, int ndxInCasingsArray) // STUB: SHH 0x1023b4b0 // Needs collision-velocity and sound playback helpers.
// {










// }

INSTANCE_IMPLEMENT(IShellCasingManager, IEntity) // FUNCTION: SHH 0x1023b530 // FUNCTION: SHH 0x1023b540 // FUNCTION: SHH 0x1023b550 // FUNCTION: SHH 0x1023b560 // FUNCTION: SHH 0x1023b570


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



void IShellCasingManager::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1023b6c0
{

	params.m_bDestroyObject = false;

}



bool IShellCasingManager::Init() // FUNCTION: SHH 0x1023b6e0
{
	if (!IEntity::Init())
		return false;

	return true;
}



void IShellCasingManager::InitInLevel() // FUNCTION: SHH 0x1023b700
{
}

void IShellCasingManager::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1023b710
{

	const physics::TCollisionRep* pRep = params.m_rep;
	int ndxInCasingsArray = reinterpret_cast<int>(pRep->GetUserData());

	if (ndxInCasingsArray < 0 || ndxInCasingsArray >= MAX_SHELL_CASINGS)
		return;




	m_shellCasings[ndxInCasingsArray].OnBump(params, ndxInCasingsArray);
}



void IShellCasingManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1023b770
{
	for (int i = 0; i < MAX_SHELL_CASINGS; ++i)
	{
		if (m_shellCasings[i].IsAlive())

			m_shellCasings[i].Tick(params);

	}
}



void IShellCasingManager::CleanupSingleton() // FUNCTION: SHH 0x1023b7d0
{
	for (int i = 0; i < MAX_SHELL_CASINGS; ++i)
	{
		if (m_shellCasings[i].IsAlive())


			m_shellCasings[i].UnInit();

	}
}



void IShellCasingManager::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x1023b830
{


}


// void IShellCasingManager::CreateShellCasing(TResource<TRndModel>& pModelTemplate, const TMatrix4& startMtx, const TVector& startLinVel, const TVector& startAngVel, float cylRadius, float cylHeight, float stopTime, float deathTime, float mass, float friction, float angularDamping, float linearDamping, const TString& sfxName, float minVelForSfx, float restitution) // STUB: SHH 0x1023b840 // Needs to recover free-casing selection and eviction.
// {






















// }


// Compiler-generated in this object:
// STUB: SHH 0x1023bd70 ??1TRigidBodyProps@physics@@QAE@XZ
// FUNCTION: SHH 0x1023c300 ??_EIShellCasingManager@@UAEPAXI@Z
// FUNCTION: SHH 0x1023c930 ??_E?$TScriptDefTemplate@UIShellCasingManager@@@@UAEPAXI@Z
// STUB: SHH 0x1023bc90 ??0TRigidBodyData@physics@@QAE@XZ // Needs the constructor body in GPhysicsData.h.
// STUB: SHH 0x1023bda0 ?SetWorldTransform@TRndDynamicRenderable@@QAEXABUTMatrix4@@ABUTVector@@@Z // Needs the retail render-transform caller or an explicit emitter.
// STUB: SHH 0x1023c100 ?RetrieveScale@TMatrix3@@QBEXPAUTVector@@@Z // Needs the retail render-transform caller.
// STUB: SHH 0x1023c340 ?Free@?$TResource@UTRndModel@@@@QAE_N_N@Z // Needs the casing resource teardown caller.
// FUNCTION: SHH 0x1023c5e0 ?CreateInstance@?$TScriptDefTemplate@UIShellCasingManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IShellCasingManager>::CreateInstance();
// FUNCTION: SHH 0x1023c760 ?GetTypeInfo@?$TScriptDefTemplate@UIShellCasingManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IShellCasingManager>::GetTypeInfo();
// FUNCTION: SHH 0x1023c790 ?CreateDefaultInstance@?$TScriptDefTemplate@UIShellCasingManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IShellCasingManager>::CreateDefaultInstance();
