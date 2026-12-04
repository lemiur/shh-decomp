#include "IExplosion.h"
#include "InstanceManager.h"
#include "GO.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Standard/StdColor.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdSimple.h"
#include "TInstRenderData.h"
#include "IFXHandleManager.h"
#include "ReactionSystem.h"
#include "StdFileName.h"






















TExplosionProperties::TExplosionProperties() // FUNCTION: SHH 0x10357c50
	: m_offset(0.0f, 0.0f, 0.0f), m_pParent(0), m_reactionName("EXPLOSION"), m_dealDamage(0),
	  m_fxRotationOffset(0.0f, 0.0f, 0.0f), m_startRadius(128.0f), m_endRadius(128.0f),
	  m_explosionForce(6250.0f), m_maxDamage(10.0f), m_minDamage(0.0f), m_lifetime(0.5f),
	  m_explodeOnce(true), m_hitReactingCharacters(true), m_attenuateDamage(false), m_attenuateForce(false)
{}
void TExplosionProperties::Init(IObject* pParent) // FUNCTION: SHH 0x10357db0
{
	m_pParent = pParent;
	TReactionTable::Cache("r_projectile", 0);
	if (!m_fxID.IsEmpty() && !IFXHandleManager::PreCacheEffect(m_fxID))
		m_fxID = TIDString();

	if (!mSound.IsValid())
	{
		mSound.Init();
		mSound.LinkToObject(pParent->GetID());
	}
}






void TExplosionProperties::PreCache(IObject* pParent) // FUNCTION: SHH 0x10357eb0
{
	TReactionTable::Cache("r_projectile", 0);
	if (!m_fxID.IsEmpty())
		IFXHandleManager::PreCacheEffect(m_fxID);
}




// STUB: SHH 0x10357f10 // void TExplosionProperties::Prop_Serialize(TScriptDef* pDef). Body reconstruction is open.









































INSTANCE_IMPLEMENT(IExplosion, IEntity) // FUNCTION: SHH 0x10358460 // FUNCTION: SHH 0x10358470 // FUNCTION: SHH 0x10358480 // FUNCTION: SHH 0x10358490 // FUNCTION: SHH 0x103584a0


IExplosion::IExplosion() // FUNCTION: SHH 0x103584e0
	: m_active(false), m_deleteMe(false), m_elapsed(0.0f), m_radius(0.0f),
	  m_pReaction(0), m_pReactionTable(0), m_explosionHandle(0), m_pOnlyDamageThisObject(0)
{
	managerFlags |= MANAGERFLAG_UNK40;
}


// STUB: SHH 0x103585d0 // IExplosion::~IExplosion(). Requires TReactionTable and TAttackCollision definitions.








void IExplosion::Prop_Serialize() // FUNCTION: SHH 0x103586b0
{
	Parent::Prop_Serialize();
	m_props.Prop_Serialize(GetClassScriptDef());
}



void IExplosion::PreCache() // STUB: SHH 0x103586e0 // The TFileName local is two bytes away from its retail stack slot.
{
	TFileName name(IFXHandleManager::GetStringTable()->GetGroupFilePath(m_props.m_fxID), LOWERCASE);
	IStandard->base.pIF->pRes->PreCache(name, RESOURCETYPE_PARTICLE_GROUP, 0);
}


// STUB: SHH 0x10358760 // bool IExplosion::Init(). Body reconstruction is open.































// STUB: SHH 0x10358980 // void IExplosion::Tick(const TGTickParams& params). Body reconstruction is open.




































void IExplosion::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x10358b00 // Verify the debug flag load and inline color constructor.
{

	if (IStandard->base.pIF->pDynamicParams->drawProjectiles)
		if (m_active)
			TRnd3DPrim::Sphere(Mtx_GetWorld(), m_radius, TRGBA(0.3f, 1.0f, 0.0f, 0.0f), 12, 12, true, false, -1);

}

void IExplosion::OnlyCauseDamageTo(IObject* onlyDamageThisObject) // FUNCTION: SHH 0x10358b90
{
	m_pOnlyDamageThisObject = onlyDamageThisObject;
}


void IExplosion::Trigger() // FUNCTION: SHH 0x10358bb0 // Verify the matrix copy and translation helper.
{
	if (m_active)
		return;


	TMatrix4 world(Mtx_GetWorld());

	world.GetTranslation() += m_props.m_offset;

	Mtx_SetWorld(world, true);
	Explode();
}


// STUB: SHH 0x10358c20 // void IExplosion::Explode(). Body reconstruction is open.














































void IExplosion::RemoveFromVictimList(IObject* pObjToRemove) // FUNCTION: SHH 0x103593d0 // Verify the length reload in the loop condition.
{
	int victimID = pObjToRemove->GetID();
	for (int i = 0; i < m_victimList.Length(); ++i)
		if (victimID == m_victimList[i])
			m_victimList[i] = 0;
}



void IExplosion::Extinguish() // FUNCTION: SHH 0x10359460
{
	m_active = false;
	m_victimList.Clear();
	if (m_props.m_explodeOnce)
	{
		m_deleteMe = true;
		TGO::Object_Delete(this);
	}
	else
	{
		Ghost();
	}
}


void IExplosion::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x103594c0
{
	output.m_ignoreCollision = true;
}



// STUB: SHH 0x103594e0 // void IExplosion::Event_Touch(const TEventParams_Touch& params). Requires the reaction and character collision APIs.



































































































































void IExplosion::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x10359fa0
{
	*params.m_healthAfter = *params.m_healthBefore;
	params.m_bDestroyObject = false;
}

// STUB: SHH 0x10358220 (no PDB evidence: ?SlayEd_QueryDrawInfo@TExplosionProperties@@QAEXPAUIObject@@AAU?$TArray@PAUTInstRenderData@@@@@Z)

void IExplosion::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // STUB: SHH 0x10359ff0 // Verify the inline sprite construction and temporary cleanup.
{
	dList.Add(new TInstRenderDataSprite(TString("P_Fire"), 32.0f));
	m_props.SlayEd_QueryDrawInfo(this, dList);
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1035ab60 ??_GIExplosion@@UAEPAXI@Z
// STUB: SHH 0x1035aba0 ??_GTAttackCollision@@QAEPAXI@Z
// FUNCTION: SHH 0x1035b270 ??_E?$TScriptDefTemplate@UIExplosion@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1035aa40 ?GetTypeInfo@IExplosion@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1035aa70 ?IsTypeOf@IExplosion@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1035ab00 ?GetParentTypeInfo@IExplosion@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1035ab30 ?GetTypeName@IExplosion@@UAEPBDXZ
// FUNCTION: SHH 0x1035ab50 ?IsEditorType@IExplosion@@UBE_NXZ
// FUNCTION: SHH 0x1035af20 ?CreateInstance@?$TScriptDefTemplate@UIExplosion@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1035b0a0 ?GetTypeInfo@?$TScriptDefTemplate@UIExplosion@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1035b0d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIExplosion@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x1035ac40 ??$rtti_cast@UIExplosion@@@@YAPAUIExplosion@@PAUTRTTI@@@Z
template IExplosion* rtti_cast<IExplosion>(TRTTI*);
#include "ICharacterCapsules.h"
// FUNCTION: SHH 0x1035acb0 ??$rtti_cast@UICharacterCapsules@@@@YAPAUICharacterCapsules@@PAUTRTTI@@@Z
template ICharacterCapsules* rtti_cast<ICharacterCapsules>(TRTTI*);
#include "ChunkSystem.h"
// FUNCTION: SHH 0x1035ad20 ??$rtti_cast@UIChunkSystemManager@ChunkSystem@@@@YAPAUIChunkSystemManager@ChunkSystem@@PAUTRTTI@@@Z
template ChunkSystem::IChunkSystemManager* rtti_cast<ChunkSystem::IChunkSystemManager>(TRTTI*);
// FUNCTION: SHH 0x1035ad90 ?At@?$TArray@UTRegisterCapsule@@@@QAEAAUTRegisterCapsule@@H@Z
template TRegisterCapsule& TArray<TRegisterCapsule>::At(int);
// STUB: SHH 0x1035ae80 ??$Prop_AddGrp__@UGSound@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUGSound@@G0H@Z // The template calls GSound::Prop_Serialize(TScriptDef*), which GSound.h declares with a second argument.
