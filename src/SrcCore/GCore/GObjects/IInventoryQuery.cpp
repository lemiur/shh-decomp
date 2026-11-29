#include "IInventoryQuery.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "IPickup.h"
#include "TWeaponManager.h"
#include "TInstRenderData.h"
#include "StdDynArray.hpp"
#include <limits.h>
INSTANCE_IMPLEMENT(IInventoryQuery, IEntity) // FUNCTION: SHH 0x10848140 // FUNCTION: SHH 0x10848150 // FUNCTION: SHH 0x10848160 // FUNCTION: SHH 0x10848170 // FUNCTION: SHH 0x10848180





enum
{
	QUERY_TEST,
	QUERY_PICKUP,
	QUERY_DROP,
	QUERY_DELETE,
	QUERY_SPAWN_IN_WORLD,
	QUERY_SPAWN_IN_INVENTORY,
	QUERY_REMOVE,
}; // Names describe the recorded query choices.

// GLOBAL: SHH 0x118e9358
const char* g_InventoryQueryTypeString[] =
{
	"Test Has item",
	"Pack world item",
	"Drop item",
	"Delete item",
	"Spawn item in world",
	"Spawn inventory item",
	"Remove and Store Item",
	0,
};

const unsigned short INVENTORY_QUERY_EDITOR_TYPE = 0x102;













IInventoryQuery::IInventoryQuery() : m_ShouldEquip(false), m_VariableQueryType(0), m_ItemCount(1), m_pCharacter(0), m_pPickup(0), m_bPickupInteractive(false) // FUNCTION: SHH 0x108481c0
{
}





IInventoryQuery::~IInventoryQuery() // FUNCTION: SHH 0x108482c0
{
}





void IInventoryQuery::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10848350
{
	Parent::SlayEd_QueryDrawInfo(dList);

	switch (m_VariableQueryType)
	{
	case QUERY_PICKUP:
		dList.Add(new TInstRenderDataLink(this, m_pPickup, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
		break;
	case QUERY_DROP:
		dList.Add(new TInstRenderDataLink(this, m_pPickup, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
		break;
	case QUERY_DELETE:
		dList.Add(new TInstRenderDataLink(this, m_pPickup, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
		break;
	case QUERY_TEST:
		dList.Add(new TInstRenderDataLink(this, m_pPickup, TRGB(1.0f, 0.0f, 0.0f), true, 1.0f, false));
		{
			int i = 0;
			for (int count = m_dTriggerListOnTrue.Length(); i < count; i++)
			
				dList.Add(new TInstRenderDataLink(this, m_dTriggerListOnTrue[i], TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
		}
		{
			int i = 0;
			for (int count = m_dTriggerListOnFalse.Length(); i < count; i++)
			
				dList.Add(new TInstRenderDataLink(this, m_dTriggerListOnFalse[i], TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
		}
	}
}





void IInventoryQuery::Prop_Serialize() // FUNCTION: SHH 0x10848d20
{
	Parent::Prop_Serialize();
	// Query modes supply separate property groups for tests, transfers, and spawning.

	TProperty* pProp = 0;

	pProp = GetScriptDef()->Prop_AddFltrGrpBegin_("Query Type", m_VariableQueryType, 0, __FILE__, __LINE__);

	if (pProp)
	{
		pProp->nSlayEdPropType = INVENTORY_QUERY_EDITOR_TYPE;

		GetScriptDef()->Prop_AddFltrGrp_Label(g_InventoryQueryTypeString[QUERY_TEST]);


		pProp = GetScriptDef()->Prop_AddStr("Item Name", m_ItemName, 0);
		pProp->SetHelpText("This is the \"Name\" property of the IPickup in the pickup XML files.");

		pProp = GetScriptDef()->Prop_AddInstPtr("Pickup", m_pPickup, 0);
		pProp->SetHelpText("This is pickup placed by an LD that the character would have picked up.");

		pProp = GetScriptDef()->Prop_AddInstPtr("Character", m_pCharacter, 0);
		pProp->SetHelpText("Leave blank to indicate the player");

		pProp = GetScriptDef()->Prop_AddInt("Item count", m_ItemCount, 0, INT_MIN, INT_MAX);
		pProp->SetHelpText("Number of items to test for.");

		pProp = GetScriptDef()->Prop_AddInstPtrList("Trigger when true", m_dTriggerListOnTrue, 256, 0);
		pProp->SetHelpText("This list gets triggered if the boolean test is TRUE.");

		pProp = GetScriptDef()->Prop_AddInstPtrList("Trigger when false", m_dTriggerListOnFalse, 256, 0);
		pProp->SetHelpText("This list gets triggered if the boolean test is FALSE.");
		GetScriptDef()->Prop_AddFltrGrp_Label(g_InventoryQueryTypeString[QUERY_PICKUP]);


		pProp = GetScriptDef()->Prop_AddInstPtr("Pickup in world", m_pPickup, 0);
		pProp->SetHelpText("This is pickup placed by an LD.");

		pProp = GetScriptDef()->Prop_AddInstPtr("Character to pack", m_pCharacter, 0);
		pProp->SetHelpText("Leave blank to indicate the player");

		pProp = GetScriptDef()->Prop_AddBool("Use interactive pickup?", m_bPickupInteractive, 0);
		pProp->SetHelpText("If true, interactive pickup screen will appear");

		pProp = GetScriptDef()->Prop_AddBool("Equip item", m_ShouldEquip, 0);
		pProp->SetHelpText("If true, the item will be immediately equipped.");
		GetScriptDef()->Prop_AddFltrGrp_Label(g_InventoryQueryTypeString[QUERY_DROP]);


		pProp = GetScriptDef()->Prop_AddInstPtr("Pickup in world to drop", m_pPickup, 0);
		pProp->SetHelpText("This is pickup placed by an LD that the character would have picked up.");

		pProp = GetScriptDef()->Prop_AddStr("Item Name To Drop", m_ItemName, 0);
		pProp->SetHelpText("This is the \"Name\" property of the IPickup in the pickup XML files.");

		pProp = GetScriptDef()->Prop_AddInstPtr("Character to drop items", m_pCharacter, 0);
		pProp->SetHelpText("Leave blank to indicate the player");

		pProp = GetScriptDef()->Prop_AddInt("Number to drop", m_ItemCount, 0, INT_MIN, INT_MAX);
		pProp->SetHelpText("The character will drop this many items. If the number to drop is greater then the number the character has, then all items are dropped.");
		GetScriptDef()->Prop_AddFltrGrp_Label(g_InventoryQueryTypeString[QUERY_DELETE]);


		pProp = GetScriptDef()->Prop_AddInstPtr("Pickup in world to delete", m_pPickup, 0);
		pProp->SetHelpText("This is pickup placed by an LD that the character would have picked up.");

		pProp = GetScriptDef()->Prop_AddStr("Item Name To Delete", m_ItemName, 0);
		pProp->SetHelpText("This is the \"Name\" property of the IPickup in the pickup XML files.");

		pProp = GetScriptDef()->Prop_AddInstPtr("Character to delete items", m_pCharacter, 0);
		pProp->SetHelpText("Leave blank to indicate the player");

		pProp = GetScriptDef()->Prop_AddInt("Number to delete", m_ItemCount, 0, INT_MIN, INT_MAX);
		pProp->SetHelpText("The character will delete this many items. If the number to delete is greater then the number the character has, then all items are delete.");
		GetScriptDef()->Prop_AddFltrGrp_Label(g_InventoryQueryTypeString[QUERY_SPAWN_IN_WORLD]);


		pProp = GetScriptDef()->Prop_AddStr("Item Name To Spawn In World", m_ItemName, 0);
		pProp->SetHelpText("This is the \"Name\" property of the IPickup in the pickup XML files.");
		pProp = GetScriptDef()->Prop_AddInt("Number to spawn in world", m_ItemCount, 0, INT_MIN, INT_MAX);

		GetScriptDef()->Prop_AddFltrGrp_Label(g_InventoryQueryTypeString[QUERY_SPAWN_IN_INVENTORY]);


		pProp = GetScriptDef()->Prop_AddStr("Item Name To Spawn In Inventory", m_ItemName, 0);
		pProp->SetHelpText("This is the \"Name\" property of the IPickup in the pickup XML files.");

		pProp = GetScriptDef()->Prop_AddInstPtr("Character to create items", m_pCharacter, 0);
		pProp->SetHelpText("Leave blank to indicate the player");
		pProp = GetScriptDef()->Prop_AddInt("Number to spawn in inventory", m_ItemCount, 0, INT_MIN, INT_MAX);


		pProp = GetScriptDef()->Prop_AddBool("Equip item?", m_ShouldEquip, 0);
		pProp->SetHelpText("If true, the item will be immediately equipped.");
		GetScriptDef()->Prop_AddFltrGrp_Label(g_InventoryQueryTypeString[QUERY_REMOVE]);


		pProp = GetScriptDef()->Prop_AddInstPtr("Pickup in world to remove", m_pPickup, 0);
		pProp->SetHelpText("This is pickup placed by an LD that the character would have picked up.");

		pProp = GetScriptDef()->Prop_AddStr("Item Name To Remove From Inventory", m_ItemName, 0);
		pProp->SetHelpText("This is the \"Name\" property of the IPickup in the pickup XML files.");

		pProp = GetScriptDef()->Prop_AddInstPtr("Character to Remove Item From", m_pCharacter, 0);
		pProp->SetHelpText("Leave blank to indicate the player");
		GetScriptDef()->Prop_AddFltrGrp_End();
	}
}



void IInventoryQuery::PreCache() // FUNCTION: SHH 0x10849700
{
	switch (m_VariableQueryType)
	{
	case QUERY_SPAWN_IN_WORLD:
	case QUERY_SPAWN_IN_INVENTORY:
		TWeaponManager::GetInstance()->PreCache(*m_ItemName);
		break;
	}
}





void IInventoryQuery::Trigger() // STUB: SHH 0x10849750
{
	// Requires the pickup and character inventory interfaces.















































































































































































































































}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1084bfb0 ??_EIInventoryQuery@@UAEPAXI@Z
// FUNCTION: SHH 0x1084c400 ??_G?$TScriptDefTemplate@UIInventoryQuery@@@@UAEPAXI@Z
