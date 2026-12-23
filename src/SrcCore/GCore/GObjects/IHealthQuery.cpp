#include "IHealthQuery.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "ICharacter.h"
#include "GO.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
const char* g_HealthQueryTypeString[] = // GLOBAL: SHH 0x118e92ec
{
	"Equals",
	"Less Than",
	"Greater Than",
	"Less Than or Equals",
	"Greater Than or Equals", 0
};
const char* g_HealthTypeString[] = // GLOBAL: SHH 0x118e9304
{
	"Percent",
	"Value", 0
};

bool IHealthChange::m_sbDontTriggerHealthBar = false; // GLOBAL: SHH 0x11aa3210

















INSTANCE_IMPLEMENT(IHealthQuery, IEntity) // FUNCTION: SHH 0x10845040 // FUNCTION: SHH 0x10845050 // FUNCTION: SHH 0x10845060 // FUNCTION: SHH 0x10845070 // FUNCTION: SHH 0x10845080





// Starts by testing whether the target's health equals 50 percent of its maximum, once per trigger.
IHealthQuery::IHealthQuery() : m_healthQueryType(0), m_testAgainstType(0), m_testAgainstNumber(50.0f), m_bUsePlayerAsTarget(false), m_bKeepTestingUntilTrue(false) // FUNCTION: SHH 0x108450c0
{
}
// Makes the player the target, if the query is set to use the player.
bool IHealthQuery::Init() // FUNCTION: SHH 0x10845190
{
	if (!Parent::Init())
		return false;

	if (m_bUsePlayerAsTarget)
		m_pTarget = TGO::GetPlayer();

	return true;
}
// Makes the query test the target on each tick.
void IHealthQuery::EnableTick() // FUNCTION: SHH 0x10845210
{
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
}
// Stops the query from testing on each tick.
void IHealthQuery::DisableTick() // FUNCTION: SHH 0x10845230
{
	SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
}
// Tests the target on each tick until the test is true, then fires. Gives up if the target is gone or dead.
void IHealthQuery::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10845250
{
	Parent::Tick(params);

	if (m_pTarget.GetPtr() == 0)
	{
		DisableTick();
		return;
	}

	if (m_pTarget->m_health.isDead)
	{
		DisableTick();
		return;
	}

	if (TestHealth())
	{
		TriggerOnTrue();
		DisableTick();
	}
}
// Tests the target and fires the list for true or false. After a false result it can go on testing.
void IHealthQuery::Trigger() // FUNCTION: SHH 0x108452e0
{
	Parent::Trigger();

	if (TestHealth())
	{
		TriggerOnTrue();
	}
	else
	{
		TriggerOnFalse();
		if (m_bKeepTestingUntilTrue)
		{
			EnableTick();
		}
	}
}
// Returns true if the target's health passes the chosen comparison. Warns if there is no target.
bool IHealthQuery::TestHealth() // FUNCTION: SHH 0x10845330
{
	if (m_pTarget.GetPtr() == 0)
	{
		Warning(WARNING_LevelDesign, TString("IHealthQuery %d testing health without being linked to a valid target.", GetID()));
		return false;
	}

	float currentNumber;

	switch (m_testAgainstType)
	{
	case 0:
		currentNumber = (m_pTarget->m_health.current / m_pTarget->m_health.max) * 100.0;
		break;
	case 1:
		currentNumber = m_pTarget->m_health.current;
		break;
	default:
		Warning(WARNING_LevelDesign, TString("IHealthQuery %d has invalid test against type.", GetID()));
		return false;
	}

	switch (m_healthQueryType)
	{
	case 0:
		if (currentNumber == m_testAgainstNumber)
			return true;
		break;
	case 1:
		if (currentNumber < m_testAgainstNumber)
			return true;
		break;
	case 2:
		if (currentNumber > m_testAgainstNumber)
			return true;
		break;
	case 3:
		if (currentNumber <= m_testAgainstNumber)
			return true;
		break;
	case 4:
		if (currentNumber >= m_testAgainstNumber)
			return true;
		break;
	default:
		Warning(WARNING_LevelDesign, TString("IHealthQuery %d has invalid health query type.", GetID()));
		return false;
	}

	return false;
}
// Triggers every object in the "Trigger when true" list.
void IHealthQuery::TriggerOnTrue() // FUNCTION: SHH 0x108456f0
{
	for (int i = 0; i < m_dTriggerListOnTrue.Length(); i++)
	{
		SendTrigger(m_dTriggerListOnTrue.At(i), false);
	}
}
// Triggers every object in the "Trigger when false" list.
void IHealthQuery::TriggerOnFalse() // FUNCTION: SHH 0x10845770
{
	for (int i = 0; i < m_dTriggerListOnFalse.Length(); i++)
	{
		SendTrigger(m_dTriggerListOnFalse.At(i), false);
	}
}
// Exposes the comparison, the target, the option to keep testing and the two trigger lists.
void IHealthQuery::Prop_Serialize() // FUNCTION: SHH 0x108457f0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;

	pProp = GetScriptDef()->Prop_AddDrp("Logical Test", m_healthQueryType, 0, g_HealthQueryTypeString, 5);
	pProp->SetHelpText("The logical test to perform against the target's health.");

	pProp = GetScriptDef()->Prop_AddDrp("Test Against Type", m_testAgainstType, 0, g_HealthTypeString, 2);
	pProp->SetHelpText("Are we testing against a percent of the target's health or a flat value.");

	pProp = GetScriptDef()->Prop_AddFlt("Test Against Number", m_testAgainstNumber, 0, -1e38f, 1e38f);
	pProp->SetHelpText("The number to test against the logic of the previous two properties.");

	pProp = GetScriptDef()->Prop_AddInstPtr("Target", m_pTarget, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("The target who's health we are interested in. If using the player, ignore this property and set 'Use Player' property to true.");

	pProp = GetScriptDef()->Prop_AddBool("Use Player as Target", m_bUsePlayerAsTarget, 0);
	pProp->SetHelpText("Should the player be the target of this query.");

	pProp = GetScriptDef()->Prop_AddBool("Keep Testing Until True", m_bKeepTestingUntilTrue, 0);
	pProp->SetHelpText("Should the query happen every frame until it returns a true value.");

	pProp = GetScriptDef()->Prop_AddInstPtrList("Trigger when true", m_dTriggerListOnTrue, 256, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("This list gets triggered if the test is TRUE.");

	pProp = GetScriptDef()->Prop_AddInstPtrList("Trigger when false", m_dTriggerListOnFalse, 256, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("This list gets triggered if the test is FALSE.");
}
// Draws lines in the editor: red to the target, green to the true list and blue to the false list.
void IHealthQuery::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10845ab0
{
	Parent::SlayEd_QueryDrawInfo(dList);

	dList.Add(new TInstRenderDataLink(this, m_pTarget, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));

	for (int i = 0, Count = m_dTriggerListOnTrue.Length(); i < Count; i++)
		dList.Add(new TInstRenderDataLink(this, m_dTriggerListOnTrue[i], TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));

	for (int i = 0, Count = m_dTriggerListOnFalse.Length(); i < Count; i++)
		dList.Add(new TInstRenderDataLink(this, m_dTriggerListOnFalse[i], TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
}
// Names the icon that marks a health query in the editor.
const char* IHealthQuery::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10845f40
{
	return "health_query";
}




INSTANCE_IMPLEMENT(IHealthChange, IEntity) // FUNCTION: SHH 0x10845f50 // FUNCTION: SHH 0x10845f60 // FUNCTION: SHH 0x10845f70 // FUNCTION: SHH 0x10845f80 // FUNCTION: SHH 0x10845f90






// Starts by setting the target to 50 percent of its maximum health when triggered.
IHealthChange::IHealthChange() : m_changeType(0), m_changeNumber(50.0f), m_bUsePlayerAsTarget(false), m_bSilent(false) // FUNCTION: SHH 0x10845fd0
{
}
// Makes the player the target, if the health change is set to use the player.
bool IHealthChange::Init() // FUNCTION: SHH 0x10846040
{
	if (!Parent::Init())
		return false;

	if (m_bUsePlayerAsTarget)
		m_pTarget = TGO::GetPlayer();

	return true;
}
// Sets the target's health.
void IHealthChange::Trigger() // FUNCTION: SHH 0x108460c0
{
	Parent::Trigger();
	ChangeTargetHealth();
}
// Sets the target's health to a percentage or a value. "Silent" keeps the player's health bar from showing.
void IHealthChange::ChangeTargetHealth() // FUNCTION: SHH 0x108460e0
{
	if (m_pTarget.GetPtr() == 0)
	{
		Warning(WARNING_LevelDesign, TString("%s changing target health without being linked to a valid target.", m_instanceName.ToCharPtr()));
		return;
	}

	float currentNumber;

	switch (m_changeType)
	{
	case 0:
		currentNumber = (m_changeNumber * m_pTarget->m_health.max) / 100.0;
		break;
	case 1:
		currentNumber = m_changeNumber;
		break;
	}

	m_pTarget->m_health.current = currentNumber;

	if (m_bSilent && TGO::GetPlayer() == m_pTarget)
		m_sbDontTriggerHealthBar = true;
}
// Exposes the new health, its unit, the target and the option to keep the health bar from showing.
void IHealthChange::Prop_Serialize() // FUNCTION: SHH 0x108462a0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;

	pProp = GetScriptDef()->Prop_AddDrp("Health Type", m_changeType, 0, g_HealthTypeString, 2);
	pProp->SetHelpText("Are we setting a percent of the target's health or a flat value.");

	pProp = GetScriptDef()->Prop_AddFlt("Health Number", m_changeNumber, 0, -1e38f, 1e38f);
	pProp->SetHelpText("The number to which to change the target's health. (Percent or value based on the 'Health Type' property)");

	pProp = GetScriptDef()->Prop_AddInstPtr("Target", m_pTarget, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("The target who's health we are interested in. If using the player, ignore this property and set 'Use Player' property to true.");

	pProp = GetScriptDef()->Prop_AddBool("Use Player as Target", m_bUsePlayerAsTarget, 0);
	pProp->SetHelpText("Should the player be the target of this change.");

	pProp = GetScriptDef()->Prop_AddBool("Silent", m_bSilent, 0);
	pProp->SetHelpText("If TRUE, the health bar won't activate.");
}
// Draws a red line in the editor to the object whose health is set.
void IHealthChange::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10846410
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pTarget, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}
// Names the icon that marks a health change in the editor, which is the same as for a health query.
const char* IHealthChange::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10846570
{
	return "health_query";
}




INSTANCE_IMPLEMENT(IToggleCharacterInvincible, IEntity) // FUNCTION: SHH 0x10846580 // FUNCTION: SHH 0x10846590 // FUNCTION: SHH 0x108465a0 // FUNCTION: SHH 0x108465b0 // FUNCTION: SHH 0x108465c0


// Starts so that the first trigger makes the target invincible.
IToggleCharacterInvincible::IToggleCharacterInvincible() : m_bUsePlayerAsTarget(false), m_bSetInvincible(true) // FUNCTION: SHH 0x10846600
{
}
// Makes the player the target, if the invincibility switch is set to use the player.
bool IToggleCharacterInvincible::Init() // FUNCTION: SHH 0x10846650
{
	if (!Parent::Init())
		return false;

	if (m_bUsePlayerAsTarget)
		m_pTarget = TGO::GetPlayer();

	return true;
}
// Switches the target's invincibility on or off.
void IToggleCharacterInvincible::Trigger() // FUNCTION: SHH 0x108466d0
{
	Parent::Trigger();
	ToggleTargetInvincible();
}
// Makes the target invincible or vulnerable, and does the opposite the next time.
void IToggleCharacterInvincible::ToggleTargetInvincible() // FUNCTION: SHH 0x108466f0
{
	if (m_pTarget.GetPtr() == 0)
	{
		Warning(WARNING_LevelDesign, TString("%s not linked to a valid target.", m_instanceName.ToCharPtr()));
		return;
	}

	ICharacter* pCharacter = static_cast<ICharacter*>(m_pTarget.GetPtr());
	if (!pCharacter)
	{
		Warning(WARNING_LevelDesign, TString("%s not linked to an ICharacter.", m_instanceName.ToCharPtr()));
		return;
	}

	pCharacter->m_bInvincible = m_bSetInvincible;

	if (m_bSetInvincible)
		m_bSetInvincible = false;
	else
		m_bSetInvincible = true;
}
// Exposes the target, and whether the first trigger switches its invincibility on or off.
void IToggleCharacterInvincible::Prop_Serialize() // FUNCTION: SHH 0x108468d0
{
	Parent::Prop_Serialize();

	TProperty* pProp = 0;

	pProp = GetScriptDef()->Prop_AddBool("Invincible", m_bSetInvincible, 0);
	pProp->SetHelpText("Will the first trigger to this entity set the character invincible.  After the first trigger it will function like an on/off toggle.");

	pProp = GetScriptDef()->Prop_AddInstPtr("Target", m_pTarget, 0);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("The target who we're going to toggle invincible. If using the player, ignore this property and set 'Use Player' property to true.");

	pProp = GetScriptDef()->Prop_AddBool("Use Player as Target", m_bUsePlayerAsTarget, 0);
	pProp->SetHelpText("Should the player be the target of this toggle.");
}
// Draws a red line in the editor to the character whose invincibility is switched.
void IToggleCharacterInvincible::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x108469b0
{
	Parent::SlayEd_QueryDrawInfo(dList);
	dList.Add(new TInstRenderDataLink(this, m_pTarget, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
}
// Names the icon that marks an invincibility switch in the editor.
const char* IToggleCharacterInvincible::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10846b10
{
	return "invincible";
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x10847300 ??_GIHealthQuery@@UAEPAXI@Z
// FUNCTION: SHH 0x108474c0 ??_EIHealthChange@@UAEPAXI@Z
// FUNCTION: SHH 0x10847620 ??_EIToggleCharacterInvincible@@UAEPAXI@Z
// FUNCTION: SHH 0x10847660 ?CreateInstance@?$TScriptDefTemplate@UIHealthQuery@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x108477e0 ?GetTypeInfo@?$TScriptDefTemplate@UIHealthQuery@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10847810 ?CreateDefaultInstance@?$TScriptDefTemplate@UIHealthQuery@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x108479b0 ??_G?$TScriptDefTemplate@UIHealthQuery@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10847a00 ?CreateInstance@?$TScriptDefTemplate@UIHealthChange@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10847b80 ?GetTypeInfo@?$TScriptDefTemplate@UIHealthChange@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10847bb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIHealthChange@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10847d50 ??_E?$TScriptDefTemplate@UIHealthChange@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10847da0 ?CreateInstance@?$TScriptDefTemplate@UIToggleCharacterInvincible@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10847f20 ?GetTypeInfo@?$TScriptDefTemplate@UIToggleCharacterInvincible@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10847f50 ?CreateDefaultInstance@?$TScriptDefTemplate@UIToggleCharacterInvincible@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x108480f0 ??_G?$TScriptDefTemplate@UIToggleCharacterInvincible@@@@UAEPAXI@Z
