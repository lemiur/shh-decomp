#include "IPain.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GO.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "IPoint.h"
#include "TInstRenderData.h"
#include "GameCharState.h"
#include "VariableOperationNames.h"
static const char* s_pDamageModeDesc[] =
{
	"Steady",
	"Attack",
	"Instant kill",
	"Threat",
	"Instant Attack",
	0
};

// macro expansion (lines 28-28): IPain::GetClassScriptDef, IPain::GetScriptDef, IPain::GetScriptSize, IPain::GetScriptName, IPain::GetSingleton
INSTANCE_IMPLEMENT(IPain, IEntity) // FUNCTION: SHH 0x104d4ca0 // FUNCTION: SHH 0x104d4cb0 // FUNCTION: SHH 0x104d4cc0 // FUNCTION: SHH 0x104d4cd0 // FUNCTION: SHH 0x104d4ce0
// Starts as an enabled box that steadily hurts the player, but not enemies, by 50 points per second.
IPain::IPain() // FUNCTION: SHH 0x104d4d20
	: m_AffectsTargetOnTrigger(false)
	, m_pTargetOnTrigger(0)
{
	managerFlags |= MANAGERFLAG_UNK40;
	managerFlags |= 0x100000;
	managerFlags |= MANAGERFLAG_UNK8;
	m_orFlags = 0;
	m_andFlags = 0;
	m_TurnOffAfterHit = false;
	m_affectsPlayer = true;
	m_affectsEnemies = false;
	m_multisample = false;
	m_damageMode = DAMAGEMODE_STEADY;
	m_damageAmount = 50;
	m_attackDelay = 0.1f;
	m_pTriggerWhenInflicting = (IObject*)0;
	m_allowRetrigger = true;
	m_enabled = true;
	m_triggerToggles = false;
	m_elapsedSinceUpdate = 0.0f;
	m_alreadyTriggered = false;
	m_bound.m_type = TCollisionBound::CB_BOX;
}
// Nothing to release beyond the members.
IPain::~IPain() // FUNCTION: SHH 0x104d4f20
{
}
// Creates the volume that detects characters. A player spawn point as target stands for the player.
bool IPain::Init() // FUNCTION: SHH 0x104d4fa0
{
	m_bound.Init(this, PHYSICS_CLASS_ALL_CHARACTERS_TRIGGER, TVector(0.0f, 0.0f, 0.0f));
	if (!Parent::Init())
		return false;

	if (m_pTargetOnTrigger && m_pTargetOnTrigger->IsTypeOf(IPointSpawnPlayer::GetRTTI()))
		m_pTargetOnTrigger = TGO::GetPlayer();

	return true;
}
// Returns whether the zone is active, that is, enabled and not hidden.
bool IPain::InitModifyNetworkOn() // FUNCTION: SHH 0x104d50d0
{
	return m_enabled && !Ghosted();
}
// Turns off the zone's collision if it starts out disabled.
void IPain::InitInLevel() // FUNCTION: SHH 0x104d5120
{
	IObject::InitInLevel();
	if (!m_enabled)
		GetPhysics()->EnableAllCollision(false);
}
































// Exposes the volume, who is affected, the damage mode and amount, the attack type, and what is triggered when
// pain starts. It can also be set up to hurt one fixed target when triggered.
void IPain::Prop_Serialize() // FUNCTION: SHH 0x104d5160
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Enabled?", m_enabled, 0);
	GetClassScriptDef()->Prop_AddBool("Trigger toggles?", m_triggerToggles, 0);
	GetClassScriptDef()->Prop_AddGrp_("Bound volume", m_bound, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddBool("Affects player?", m_affectsPlayer, 0);
	GetClassScriptDef()->Prop_AddBool("Affects enemies?", m_affectsEnemies, 0);
	GetClassScriptDef()->Prop_AddInstPtrList("Ignore Characters", m_dpAllowedCharacters, 256, 0)->SetHelpText("These characters ignore this IPain.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Multisample?", m_multisample, 0)->SetHelpText("If set, then characters who are partially within the volume will only be partially affected");
	GetClassScriptDef()->Prop_AddDrp("Damage mode", (unsigned int&)m_damageMode, 0, s_pDamageModeDesc, 5);
	GetClassScriptDef()->Prop_AddInt("Damage", m_damageAmount, 0, 0, 100000)->SetHelpText("If steady mode, this is damage per second.  If attack mode, this is points of damage");
	GetClassScriptDef()->Prop_AddFlt("Attack delay", m_attackDelay, 0, 0.0f, 100.0f)->SetHelpText("If attack mode, this is how long to wait between attacks");
	m_aAttackType.Prop_Serialize(GetClassScriptDef());
	GetClassScriptDef()->Prop_AddInstPtr("Trigger when initiated", m_pTriggerWhenInflicting, 0)->SetHelpText("When pain is being inflicted, this target object will be triggered");
	GetClassScriptDef()->Prop_AddBool("Allow retrigger", m_allowRetrigger, 0)->SetHelpText("If set then the triggered object will be triggered every time the pain zone is re-entered");
	GetClassScriptDef()->Prop_AddBool("Turn Off After Hit", m_TurnOffAfterHit, 0)->SetHelpText("If true the IPain will turn off collision when it hits something.");
	GetClassScriptDef()->Prop_AddBool("Affects Target On Trigger", m_AffectsTargetOnTrigger, 0)->SetHelpText("If true when the IPain is triggered it will start affecting the target.");
	GetClassScriptDef()->Prop_AddInstPtr("Target On Trigger", m_pTargetOnTrigger, 0)->SetHelpText("When the IPain is triggered this target will be affected. Set to IPointSpawnPlayer for the player.");
}
// Names the environmental attack type, which characters use to choose their hit reaction.
bool IPain::QueryReactionClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x104d5530
{
	dList.Add(TEnvironmentalAttackProperty::GetEnvAttackTypeName(m_aAttackType.m_nType));
	return true;
}
// Hurts the characters inside: steadily, by timed attacks, or once. Threat mode does no damage.
void IPain::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104d55a0
{
	Parent::Tick(params);
	if (m_enabled)
	{
		switch (m_damageMode)
		{
		case DAMAGEMODE_STEADY:
			{
				m_elapsedSinceUpdate += params.elapsed;
				if (m_elapsedSinceUpdate < 0.1f)
					return;

				TGDamage damage;
				float fDamage = m_elapsedSinceUpdate * (float)m_damageAmount;
			damage.pObjectAttacker = this;
			for (int i = 0; i < m_dDamaging.Length(); ++i)
			{
				IObject* pObject = TGO::GetObject(m_dDamaging[i].m_object, false);
				if (pObject)
				{
					damage.damage = Multisample(pObject, m_dDamaging[i].m_handle) * fDamage;
					damage.pObject = pObject;
					if (!TGO::GodMode() || (TGO::GodMode() && pObject->GetID() != TGO::GetPlayer()->GetID()))
						TGO::Object_Damage(damage.pObject, damage);
				}
			}
			m_elapsedSinceUpdate = 0.0f;
		}
		break;
	case DAMAGEMODE_ATTACK:
	case DAMAGEMODE_INSTANTKILL:
		{
			for (int i = 0; i < m_dDamaging.Length(); ++i)
			{
				IObject* pObject = TGO::GetObject(m_dDamaging[i].m_object, false);
				if (pObject)
				{
					ICharacter* pChar = rtti_cast<ICharacter>(pObject);
					if (m_damageMode == DAMAGEMODE_INSTANTKILL)
						pChar->InstantKill(0);
					if (pChar && (pChar->pState->GetCurrentSequence() == m_dDamaging[i].m_pSequence || pChar->Health_Get() <= 0.0f))
						continue;
					m_dDamaging[i].m_pSequence = 0;
					m_dDamaging[i].m_timeUntilAttack -= params.elapsed;
					if (m_dDamaging[i].m_timeUntilAttack < 0.0)
					{
						m_dDamaging[i].m_timeUntilAttack = m_attackDelay;
						TGDamage damage;
						damage.damage = (float)m_damageAmount;
						if (!TGO::GodMode() || (TGO::GodMode() && pObject->GetID() != TGO::GetPlayer()->GetID()))
							TGO::Object_Damage(pObject, damage);
						m_dDamaging[i].m_pSequence = TGO::EnvironmentalAttack(pObject, this, TEnvironmentalAttackProperty::GetEnvAttackTypeName(m_aAttackType.m_nType), Mtx_GetPosition(), 0, 0.0f, true, 0);
					}
				}
				if (m_damageMode == DAMAGEMODE_INSTANTKILL)
					m_dDamaging.Remove(i--);
			}
		}
		break;
	case DAMAGEMODE_INSTANTATTACK:
		{
			for (int i = 0; i < m_dDamaging.Length(); ++i)
			{
				IObject* pObject = TGO::GetObject(m_dDamaging[i].m_object, false);
				if (!pObject)
					continue;
				ICharacter* pChar = rtti_cast<ICharacter>(pObject);
				if (pChar && (pChar->pState->GetCurrentSequence() == m_dDamaging[i].m_pSequence || pChar->Health_Get() <= 0.0f))
					continue;
				m_dDamaging[i].m_pSequence = 0;
				TGDamage damage;
				damage.damage = (float)m_damageAmount;
				if (!TGO::GodMode() || (TGO::GodMode() && pObject->GetID() != TGO::GetPlayer()->GetID()))
					TGO::Object_Damage(pObject, damage);
				bool bEnvAttack = true;
				if (pChar && (pChar->pState->IsCurCategory(14) || pChar->pState->IsCurCategory(17)))
					bEnvAttack = false;
				if (bEnvAttack)
					m_dDamaging[i].m_pSequence = TGO::EnvironmentalAttack(pObject, this, TEnvironmentalAttackProperty::GetEnvAttackTypeName(m_aAttackType.m_nType), Mtx_GetPosition(), 0, 0.0f, true, 0);
				if (m_TurnOffAfterHit)
					SetState(false);
				m_dDamaging.Remove(i--);
			}
		}
		break;
		}
	}
}
// Starts hurting the fixed target if there is one; otherwise turns the zone on, or off if it toggles.
void IPain::Trigger() // FUNCTION: SHH 0x104d5e80
{
	if (TGO::RunningEditor())
		return;

	if (m_AffectsTargetOnTrigger && m_pTargetOnTrigger)
	{
		SetState(true);
		TEventParams_Touch Params; // The original trigger leaves the collision-representation pointers unset.
		Params.m_pObject = m_pTargetOnTrigger;
		Params.m_handle = 0;
		Params.m_subIndex = 0;
		Params.m_otherHandle = 0;
		Params.m_otherSubIndex = 0;
		Event_Touch(Params);
	}
	else if (!m_enabled || m_triggerToggles)
		SetState(!m_enabled);
}
// Turns the zone off and stops hurting the fixed target, if there is one.
void IPain::UnTrigger() // FUNCTION: SHH 0x104d5f60
{
	if (TGO::RunningEditor())
		return;

	if (m_AffectsTargetOnTrigger && m_pTargetOnTrigger)
	{
		TEventParams_UnTouch Params; // The original trigger supplies only the object.
		Params.m_pObject = m_pTargetOnTrigger;
		Event_UnTouch(Params);
	}

	if (m_enabled)
		SetState(false);
}
// Turns the zone on or off, along with its collision unless it is hidden.
void IPain::SetState(bool bState) // FUNCTION: SHH 0x104d5ff0
{
	m_enabled = bState;
	if (!Ghosted())
		GetPhysics()->EnableAllCollision(m_enabled);
}
// Hides the zone and stops it from detecting characters.
void IPain::Ghost() // FUNCTION: SHH 0x104d6040
{
	IObject::Ghost();
	GetPhysics()->EnableAllCollision(false);
}
// Brings the zone back; it detects characters again only if it is enabled.
void IPain::UnGhost() // FUNCTION: SHH 0x104d6070
{
	IObject::UnGhost();
	SetState(m_enabled);
}
// Adds nothing to the base object's deletion.
void IPain::Event_Delete() // FUNCTION: SHH 0x104d60a0
{
	IObject::Event_Delete();
}
// Starts hurting a character that enters, unless it is ignored or in a cinematic. May fire a trigger.
void IPain::Event_Touch(const TEventParams_Touch& params) // FUNCTION: SHH 0x104d60c0
{
	ICharacter* pChar = rtti_cast<ICharacter>(params.m_pObject);
	if (!pChar)
		return;
	if (!Affects(pChar))
		return;
	if (pChar->PlayingCinematic())
		return;

	if (m_pTriggerWhenInflicting && (!m_alreadyTriggered || m_allowRetrigger))
	{
		SendTrigger(m_pTriggerWhenInflicting, false);
		m_alreadyTriggered = true;
	}

	Object_Enter(pChar);

	if (m_damageMode == DAMAGEMODE_INSTANTKILL)
	{
		if (TGO::GodMode() && params.m_pObject->GetID() == TGO::GetPlayer()->GetID())
			return;
		else
		{
			params.m_pObject->InstantKill(this);
			if (params.m_pObject->IsTypeOf(ICharacter::GetRTTI()))
			{
				ICharacter* pKillChar = static_cast<ICharacter*>(params.m_pObject);
				pKillChar->ExecuteScript(TIDStringLiteral("InstantKill"), 0.0f, 0);
			}
		}
	}

	TTrackObject data;
	data.m_object = pChar->GetID();
	data.m_timeUntilAttack = 0.0f;
	data.m_pSequence = 0;
	data.m_handle = params.m_handle;
	m_dDamaging.Add(data);
}
// Stops hurting an object that leaves the zone. Does nothing in instant attack mode.
void IPain::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x104d6300
{
	if (m_damageMode == DAMAGEMODE_INSTANTATTACK)
		return;

	for (int i = m_dDamaging.Length() - 1; i >= 0; --i)
	{
		if (m_dDamaging[i].m_object == params.m_pObject->GetID())
		{
			Object_Exit(params.m_pObject);
			m_dDamaging.Remove(i);
		}
	}
}
// Draws the zone's volume in the editor, with lines to the ignored characters and the fixed target.
void IPain::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104d63b0
{
	Parent::SlayEd_QueryDrawInfo(dList);
	m_bound.SlayEd_QueryDrawInfo(dList, 0);
	for (int i = 0; i < m_dpAllowedCharacters.Length(); ++i)
		dList.Add(new TInstRenderDataLink(this, m_dpAllowedCharacters[i], TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
	dList.Add(new TInstRenderDataLink(this, m_pTargetOnTrigger, TRGB(0.8f, 0.8f, 0.0f), true, 1.0f, false));
}
// Returns whether the zone hurts this object, from the ignore list and the player and enemy settings.
bool IPain::Affects(IObject* pObject) // FUNCTION: SHH 0x104d66c0
{
	for (int i = 0; i < m_dpAllowedCharacters.Length(); i++)
	{
		if (m_dpAllowedCharacters[i] == pObject)
			return false;
	}
	if (pObject == TGO::GetPlayer())
		return m_affectsPlayer;
	else
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
		if (pCharacter)
			return m_affectsEnemies;
		return m_affectsEnemies;
	}
}
// Always returns 1, for full damage, even if the Multisample option is on.
float IPain::Multisample(IObject* pObject, int handle) // FUNCTION: SHH 0x104d6770
{
	// Both retail paths use full damage.
	if (!m_multisample)
		return 1.0f;
	return 1.0f;
}

// FUNCTION: SHH 0x104d6fb0 ??_EIPain@@UAEPAXI@Z

// FUNCTION: SHH 0x104d7bc0 ?CreateInstance@?$TScriptDefTemplate@UIPain@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104d7d40 ?GetTypeInfo@?$TScriptDefTemplate@UIPain@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104d7d70 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPain@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104d7f10 ??_G?$TScriptDefTemplate@UIPain@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104d6ff0 ??0?$TArray@UTTrackObject@IPain@@@@QAE@XZ
// FUNCTION: SHH 0x104d7070 ??1?$TArray@UTTrackObject@IPain@@@@UAE@XZ
// FUNCTION: SHH 0x104d7180 ?OnHeapSwitch@?$TArray@UTTrackObject@IPain@@@@UAEXXZ
// FUNCTION: SHH 0x104d71c0 ?OnHeapReset@?$TArray@UTTrackObject@IPain@@@@UAEXXZ
// FUNCTION: SHH 0x104d72a0 ?Add@?$TArray@UTTrackObject@IPain@@@@QAEHABUTTrackObject@IPain@@@Z
// FUNCTION: SHH 0x104d7420 ?Remove@?$TArray@UTTrackObject@IPain@@@@QAE_NH@Z
// FUNCTION: SHH 0x104d7550 ??_E?$TArray@UTTrackObject@IPain@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104d7590 ?At@?$TArray@UTTrackObject@IPain@@@@QAEAAUTTrackObject@IPain@@H@Z
// FUNCTION: SHH 0x104d7680 ?Erase@?$TArray@UTTrackObject@IPain@@@@QAEXPAUTTrackObject@IPain@@0@Z
// FUNCTION: SHH 0x104d7790 ?Expand@?$TArray@UTTrackObject@IPain@@@@AAEXH@Z
// FUNCTION: SHH 0x104d7830 ?MoveToNewBuffer@?$TArray@UTTrackObject@IPain@@@@AAEXXZ
// FUNCTION: SHH 0x104d7920 ?SetAllocLength@?$TArray@UTTrackObject@IPain@@@@QAEXH@Z
// FUNCTION: SHH 0x104d7b70 ?Allocate@?$TArray@UTTrackObject@IPain@@@@CAPAUTTrackObject@IPain@@H@Z













// FUNCTION: SHH 0x104d7490 ??$Prop_AddInstPtrList@UICharacter@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UICharacter@@@@@@FG@Z

