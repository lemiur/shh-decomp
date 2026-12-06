#include "SHV_ISepulcher.h"
#include "SHV_TBossGlass.h"
#include "SHV_IType.h"
#include "StdRTTI.h"
#include "StdAssert.h"
#include "GO.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/AIAttributes.h"
#include "AI.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdDynArray.hpp"

#include "IParticleSynthEffect.h"
struct TRTTI;


#include "../../SrcCore/GCore/GObjects/GameCharState.h"
#include "../../SrcCore/GCore/GObjects/CharScriptImplement.h"
#include "../../SrcCore/GScriptCore/ScriptCharacter.h"
#include "../../SrcCore/GCore/GObjects/GAttackCollision.h"
#include "../../SrcCore/GScriptCore/ScriptAPIDefs.h"


















ISepulcher::ISepulcher() : m_idGlass(0), m_pGlassAttack(0), m_nGlassAttackBlend(4), m_nGlassAttackSkip(4) // FUNCTION: SHH 0x10cd73b0
{
	pBaseInformation = &Info_Sepulcher;
}



void ISepulcher::InitInLevel() // FUNCTION: SHH 0x10cd7470
{
	ICharacterSilentHill::InitInLevel();

	GetAI()->GetAttributes()->Set_AlwaysSeeEnemy(true);

	m_origin = Mtx_GetPosition();
}



bool ISepulcher::Init() // FUNCTION: SHH 0x10cd74d0
{
	if (ICharacterSilentHill::Init())
		return true;
	return false;



}



void ISepulcher::PreCache() // FUNCTION: SHH 0x10cd74f0
{
	ICharacter::PreCache();


	TBossGlass glass;
	glass.PreCache();

	m_glassChunks.PreCache();
	m_glassAmbientShards.PreCache();
}



void ISepulcher::Prop_Serialize() // FUNCTION: SHH 0x10cd7590
{
	ICharacterSilentHill::Prop_Serialize();

	GetClassScriptDef()->Prop_AddGrp_("Glass Breakable Chunks", m_glassChunks, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddGrp_("Glass Ambient Shards", m_glassAmbientShards, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddInstPtrList("Ambient Glass Particles", m_ambientSceneParticles, 8, 0);
}



void ISepulcher::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10cd76c0
{
	ICharacterSilentHill::Tick(params);



	if (!pState->IsCurCategory(_sqcat_fullycommitted))
	{



		TMatrix4 origin(Mtx_GetWorld());
		origin.rl.x = m_origin.x;
		origin.rl.z = m_origin.z;
		Teleport(origin, false, false, false, false, false, false);

		if (m_pGlassAttack)
		{
			m_script->ExecuteTransition(m_pGlassAttack, m_nGlassAttackBlend, m_nGlassAttackSkip, 0, 6, 1.0f, false, false);
			UnqueueGlassAttack();
		}
	}

	if (m_idGlass)
	{
		TBossGlass* pGlass = rtti_cast<TBossGlass>(TGO::GetObject(m_idGlass, false));

		ASSERT(pGlass != NULL);


		if (pGlass && pGlass->GetHitTarget())
		{
			ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pScriptData->pState->pLocals->stalkTarget, false));

			if (pTarget)
			{
				pTarget->ExecuteScript(TIDStringLiteral("HitByGlass"), 0.0f, 0);
			}


			pGlass->SetHitTarget(false);
		}
	}

}




void ISepulcher::Health_Change(float delta, bool overrideGodMode, IObject* pAttacker) // FUNCTION: SHH 0x10cd7900
{

	if (m_health.current + delta > 0.0)
	{
		ICharacterSilentHill::Health_Change(delta, overrideGodMode, pAttacker);
	}
	else
	{
		ExecuteScript(TIDStringLiteral("SepulcherDeathBlow"), 0.0f, 0);
	}
}



void ISepulcher::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x10cd79b0
{
	if (m_idGlass)
	{
		TBossGlass* pGlass = rtti_cast<TBossGlass>(TGO::GetObject(m_idGlass, false));

		if (pGlass)
		{
			TGO::Object_Delete(pGlass);
			m_idGlass = 0;
		}
	}

	ICharacter::Event_Die(params);
}



bool ISepulcher::QueueGlassAttack(scripting::TSequence* pAttack, int blend, int skip) // FUNCTION: SHH 0x10cd7a20
{
	if (m_pGlassAttack == 0)
	{
		m_pGlassAttack = pAttack;
		m_nGlassAttackBlend = blend;
		m_nGlassAttackSkip = skip;

		return true;
	}

	return false;
}



void ISepulcher::UnqueueGlassAttack() // FUNCTION: SHH 0x10cd7a70
{
	m_pGlassAttack = 0;
}



bool ISepulcher::DoGlassAttack(TBossGlass* pGlass, float radius, int targetID) // FUNCTION: SHH 0x10cd7a90
{
	if (pGlass)
	{
		m_glassChunks.Break(m_glassChunks.CreateBreakDamage(pGlass, 0));
		m_glassAmbientShards.Break(m_glassAmbientShards.CreateBreakDamage(pGlass, 0));

		for (int i = 0; i < m_ambientSceneParticles.Length(); i++)
		{
			m_ambientSceneParticles[i]->Trigger();
		}


		TVector dir = -Mtx_GetWorld().ry;
		pGlass->SetDropDirection(dir, 110.0f);

		pGlass->SetProjectileRadius(radius);

		IObject* pTarget = TGO::GetObject(targetID, false);

		if (pTarget)
		{
			pGlass->SetTargetPos(pTarget->Mtx_GetPosition() + 36.0f);
			return true;
		}
	}
	return false;
}



bool ISepulcher::SpawnGlassAttack(const TVector& location, float radius, int targetID) // FUNCTION: SHH 0x10cd7c70
{


	TBossGlass* pGlass = 0;



	if (m_idGlass == 0)
	{
		TMatrix4 matrix(TMatrix4::IDENTITY);
		matrix.rl = location;
		pGlass = (TBossGlass*)TGO::Object_Spawn(TBossGlass::GetRTTI(), 0, matrix);
		ASSERT(pGlass != NULL);

		if (pGlass)
		{
			m_idGlass = pGlass->GetID();

			m_glassChunks.Init(pGlass);
			m_glassAmbientShards.Init(pGlass);
		}
	}
	else
	{
		pGlass = rtti_cast<TBossGlass>(TGO::GetObject(m_idGlass, false));

		ASSERT(pGlass != NULL);

		if (pGlass)
		{
			TMatrix4 matrix(pGlass->Mtx_GetWorld());
			matrix.rl = location;
			pGlass->Mtx_SetWorld(matrix, true);

			m_glassChunks.m_broken = false;
			m_glassAmbientShards.m_broken = false;
		}
	}

	return DoGlassAttack(pGlass, radius, targetID);
}



void ISepulcher::Kill() // FUNCTION: SHH 0x10cd7eb0
{
	TEventParams_Die params;

	params.m_allowDeath = true;
	params.m_pDamage = 0;
	params.m_pKilledBy = 0;

	ICharacterSilentHill::Health_Change(-10000.0f, false, 0);

	Event_Die(params);
}








IMeatsack::IMeatsack() : m_sepulcherID(0) // FUNCTION: SHH 0x10cd7f00
{
	pBaseInformation = &Info_Meatsack;
}



void IMeatsack::InitInLevel() // FUNCTION: SHH 0x10cd7f40
{
	ICharacterSilentHill::InitInLevel();

	TArray<IObject*> dSepulcher;

	TGO::List_GetNearObject(dSepulcher, TProximity(Mtx_GetPosition(), 800.0f), ISepulcher::GetClassScriptDef(), false, -1, true);

	ASSERTMSG(dSepulcher.Length() == 1, "Invalid number of Sepulchers.");

	if (dSepulcher.Length())
	{
		m_sepulcherID = dSepulcher[0]->GetID();
	}
}



bool IMeatsack::Reaction_Call(const TEventParams_Bump* params, TAttackCollision& data, scripting::TSequence** ppSequence) // FUNCTION: SHH 0x10cd80d0
{
	ASSERTMSG(TGO::GetObject(m_sepulcherID) != NULL, "Out of Sepulchers!");
	bool success = false;
	if (data.m_pAttacker->GetID() != m_sepulcherID && (!data.m_pAttackerCharacter || data.m_pAttackerCharacter->GetID() != m_sepulcherID))
	{
		float prevHealth = Health_Get();
		success = ICharacterSilentHill::Reaction_Call(params, data, ppSequence);
		if (success)
		{
			TSackData data;
			data.health = Health_Get();
			data.damage = prevHealth - data.health;
			ICharacter* pSepulcher = rtti_cast<ICharacter>(TGO::GetObject(m_sepulcherID));
			if (pSepulcher)
			{
				TVector dir = (Mtx_GetPosition() - pSepulcher->Mtx_GetPosition()).Normal();
				float forward = pSepulcher->Mtx_GetWorld().rz ^ dir;
				float right = pSepulcher->Mtx_GetWorld().rx ^ dir;
				if (forward > 0.66745716f)
					data.facing = 0;
				else if (right > 0.66745716f)
					data.facing = 2;
				else if (right < -0.66745716f)
					data.facing = 6;
				else
					data.facing = 4;
				pSepulcher->ExecuteScript(TIDStringLiteral("HitInTheSack"), 0.0f, &data);
			}
			else
			{
				data.facing = 0;
			}
		}
	}
	return success;
}

// FUNCTION: SHH 0x10cd8a40 ??_GISepulcher@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd8a80 ??1ISepulcher@@UAE@XZ
// FUNCTION: SHH 0x10cd8b20 ??1TBossGlass@@UAE@XZ
// FUNCTION: SHH 0x10cd8d20 ??_GIMeatsack@@UAEPAXI@Z

// FUNCTION: SHH 0x10cd8d60 ??0?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@QAE@XZ
template TArray<IInstancePtr<IParticleSynthEffect> >::TArray();
// FUNCTION: SHH 0x10cd8de0 ??1?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAE@XZ
template TArray<IInstancePtr<IParticleSynthEffect> >::~TArray();
// FUNCTION: SHH 0x10cd8f10 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEXXZ
template void TArray<IInstancePtr<IParticleSynthEffect> >::OnHeapSwitch();
// FUNCTION: SHH 0x10cd8f50 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEXXZ
template void TArray<IInstancePtr<IParticleSynthEffect> >::OnHeapReset();
// FUNCTION: SHH 0x10cd91c0 ?At@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@QAEAAU?$IInstancePtr@UIParticleSynthEffect@@@@H@Z
template IInstancePtr<IParticleSynthEffect>& TArray<IInstancePtr<IParticleSynthEffect> >::At(int);
// FUNCTION: SHH 0x10cd9180 ??_G?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd9110 ??$rtti_cast@UTBossGlass@@@@YAPAUTBossGlass@@PAUTRTTI@@@Z
template TBossGlass* rtti_cast<TBossGlass>(TRTTI*);
// FUNCTION: SHH 0x10cd9050 ??$Prop_AddInstPtrList@UIParticleSynthEffect@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@FG@Z
