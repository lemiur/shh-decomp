#include "StdDynArray.hpp"
#include "AIConditionMgr.h"
#include "AIConditions.h"
#include "AIConditions_Common.h"
#include "AIConditions_Target.h"
#include "AITriggers.h"
#include "InstanceManager.h"
#include "StdAssert.h"
#include "StdString.h"

TAIConditionMgr* TAIConditionMgr::s_pConditionMgr = 0;

#define REGISTER_CONDITION_CONTROLLER(pScriptDef, condName) \
	TAIConditionController_##condName controller_##condName; \
	pScriptDef->Prop_Controller_Add_(#condName, controller_##condName, __FILE__, __LINE__)->SetHelpText(controller_##condName.m_szConditionDesc)


















// Registers the built-in conditions that AI hints and AI event handlers can test: target type, distance and
// visibility, a script variable, a random percentage, an inventory item and the distance to an object.
void TAIConditionMgr::InitializeConditions() // FUNCTION: SHH 0x10620e40
{


	TAIConditionMgr::GetInstance()->RegisterCondition(TAICondition_Tgt_IsCharacter::GetInstance());
	TAIConditionMgr::GetInstance()->RegisterCondition(TAICondition_Tgt_Distance::GetInstance());
	TAIConditionMgr::GetInstance()->RegisterCondition(TAICondition_Tgt_IsVisible::GetInstance());

	TAIConditionMgr::GetInstance()->RegisterCondition(TAICondition_Util_VarTest::GetInstance());
	TAIConditionMgr::GetInstance()->RegisterCondition(TAICondition_Util_RandPercent::GetInstance());

	TAIConditionMgr::GetInstance()->RegisterCondition(TAICondition_Inv_ItemInInventory::GetInstance());

	TAIConditionMgr::GetInstance()->RegisterCondition(TAICondition_Obj_CheckProximityToObject::GetInstance());
	TAIConditionMgr::GetInstance()->RegisterCondition(TAICondition_Obj_GetProximityToObject::GetInstance());

}
// Lists the built-in conditions in the editor's condition menu, each with its description as help text.
void TAIConditionMgr::SerializeConditionControllers(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10620ee0
{





	REGISTER_CONDITION_CONTROLLER(pScriptDef, Tgt_IsCharacter);
	REGISTER_CONDITION_CONTROLLER(pScriptDef, Tgt_Distance);
	REGISTER_CONDITION_CONTROLLER(pScriptDef, Tgt_IsVisible);

	REGISTER_CONDITION_CONTROLLER(pScriptDef, Util_VarTest);
	REGISTER_CONDITION_CONTROLLER(pScriptDef, Util_RandPercent);

	REGISTER_CONDITION_CONTROLLER(pScriptDef, Inv_ItemInInventory);

	REGISTER_CONDITION_CONTROLLER(pScriptDef, Obj_CheckProximityToObject);
	REGISTER_CONDITION_CONTROLLER(pScriptDef, Obj_GetProximityToObject);

}
// Lists the actions of an AI trigger in the editor: trigger, ghost, run a script, change confidence, use hints.
void TAIConditionMgr::SerializeTriggers(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106211f0
{




	TAITrigger_Standard standard;
	pScriptDef->Prop_Controller_Add_("Trigger/UnTrigger", standard, __FILE__, __LINE__)->SetHelpText("Trigger/UnTrigger multiple objects.");

	TAITrigger_Ghosting ghosting;
	pScriptDef->Prop_Controller_Add_("Ghost/UnGhost", ghosting, __FILE__, __LINE__)->SetHelpText("Ghost/UnGhost multiple objects.");

	TAITrigger_Script script;
	pScriptDef->Prop_Controller_Add_("Script", script, __FILE__, __LINE__)->SetHelpText("Execute a Sweep script function.");










	TAITrigger_Confidence confidence;
	pScriptDef->Prop_Controller_Add_("Modify Confidence", confidence, __FILE__, __LINE__)->SetHelpText("Modify an AI's Confidence.");

	TAITrigger_HintList hintList;
	pScriptDef->Prop_Controller_Add_("Hint List", hintList, __FILE__, __LINE__)->SetHelpText("Trigger an AI hint.");

}








// Starts with no registered conditions.
TAIConditionMgr::TAIConditionMgr() // FUNCTION: SHH 0x10621420
{

}
// Deletes the registered conditions. Their map entries mostly stay, as ClearAt() gets an index, not a key.
TAIConditionMgr::~TAIConditionMgr() // FUNCTION: SHH 0x10621490
{


	const TArray<unsigned int> dKeys = m_dRegisteredConditions.EnumerateKeys();
	for (unsigned int iKey = 0; iKey < (unsigned int)dKeys.Length(); ++iKey)
	{
		TAIConditionBase* pCondition = 0;
		m_dRegisteredConditions.Get(dKeys[iKey], pCondition);
		if (pCondition)
		{
			delete pCondition;
			m_dRegisteredConditions.ClearAt(iKey); // original quirk: passes loop index iKey instead of dKeys[iKey]
		}
	}
}








// Adds a condition under the hash of its name. A condition with the same name is replaced, but not deleted.
void TAIConditionMgr::RegisterCondition(TAIConditionBase* pCondition) // FUNCTION: SHH 0x106215f0
{
	ASSERT(pCondition);


	m_dRegisteredConditions.Set((unsigned int)pCondition->GetName().ToUlong(), pCondition);
}






// Tests a condition for an AI, with the arguments and the comparison set in the editor. Returns false if the
// condition is not registered. A variable test has no expected answer of its own, but is compared as if it had
// one.
bool TAIConditionMgr::EvaluateCondition(TAI* pAI, const TAIConditionProps* pConditionProps) // FUNCTION: SHH 0x10621670
{
	ASSERT(pConditionProps);

	TAIConditionBase* pCondition = FindCondition(pConditionProps->GetConditionID());
	ASSERT(pCondition);
	if (!pCondition)
	{
		return false;
	}

	switch (pCondition->GetType())
	{
	case AICONDITION_Bool:



		ASSERT(pConditionProps->GetData()->m_eControllerType == AICONDITIONCONTROLLER_Bool || pConditionProps->GetData()->m_eControllerType == AICONDITIONCONTROLLER_Var);
		return EvaluateCondition_Bool(pAI, pConditionProps, pCondition);
	case AICONDITION_Float:
		ASSERT(pConditionProps->GetData()->m_eControllerType == AICONDITIONCONTROLLER_Float);
		return EvaluateCondition_Float(pAI, pConditionProps, pCondition);
	}

	return false;
}
// Runs a yes/no condition and returns true if its answer equals the value chosen in the editor.
bool TAIConditionMgr::EvaluateCondition_Bool(TAI* pAI, const TAIConditionProps* pProps, TAIConditionBase* pCondition) // FUNCTION: SHH 0x106217e0
{
	ASSERT(pAI);
	ASSERT(pProps);
	ASSERT(pCondition);



	TAIConditionController_Bool* pBoolProps = static_cast<TAIConditionController_Bool*>(pProps->GetData());



	bool (*pfnEvaluator)(TAI*, TAIConditionControllerBase*) = 0;
	bool bValue = false;

	switch (pCondition->GetType())
	{
	case AICONDITION_Bool:
		pfnEvaluator = (bool (*)(TAI*, TAIConditionControllerBase*))pCondition->GetEvaluator();
		bValue = (*pfnEvaluator)(pAI, pBoolProps);
		break;
	default:

		ASSERTMSG(0, TErrorString("Invalid boolean condition type: %d for condition \"s\"", pCondition->GetType(), pCondition->GetName().ToString().GetBufPtr()));
		return false;
	}



	return (bValue == pBoolProps->m_bValue);
}
// Runs a numeric condition and compares the result with the editor's value: >=, <=, equal or not equal.
bool TAIConditionMgr::EvaluateCondition_Float(TAI* pAI, const TAIConditionProps* pProps, TAIConditionBase* pCondition) // FUNCTION: SHH 0x106219b0
{
	ASSERT(pAI);
	ASSERT(pProps);
	ASSERT(pCondition);



	TAIConditionController_Float* pFloatProps = static_cast<TAIConditionController_Float*>(pProps->GetData());



	float (*pfnEvaluator)(TAI*, TAIConditionControllerBase*) = 0;
	float fValue = 0.0f;

	switch (pCondition->GetType())
	{
	case AICONDITION_Float:
		pfnEvaluator = (float (*)(TAI*, TAIConditionControllerBase*))pCondition->GetEvaluator();
		fValue = (*pfnEvaluator)(pAI, pFloatProps);
		break;
	default:

		ASSERTMSG(0, TErrorString("Invalid float condition type: %d for condition \"s\"", pCondition->GetType(), pCondition->GetName().ToString().GetBufPtr()));
		return false;
	}



	switch (pFloatProps->m_eOp)
	{
	case 2:
		return (fValue == pFloatProps->m_fValue);
	case 3:
		return (fValue != pFloatProps->m_fValue);
	case 0:
		return (fValue >= pFloatProps->m_fValue);
	case 1:
		return (fValue <= pFloatProps->m_fValue);
	default:

		ASSERTMSG(0, TErrorString("Invalid condition op: %d for condition \"s\"", pCondition->GetType(), pCondition->GetName().ToString().GetBufPtr()));
		break;
	}
	return false;
}









// Finds a registered condition by name. Returns NULL if there is none.
TAIConditionBase* TAIConditionMgr::FindCondition(const TIDString& conditionName) // FUNCTION: SHH 0x10621d00
{
	TAIConditionBase* pCondition = 0;
	m_dRegisteredConditions.Get((unsigned int)conditionName.ToUlong(), pCondition);
	return pCondition;
}
// Finds a registered condition by the hash of its name. Returns NULL if there is none.
TAIConditionBase* TAIConditionMgr::FindCondition(unsigned int conditionID) // FUNCTION: SHH 0x10621d60
{
	TAIConditionBase* pCondition = 0;
	m_dRegisteredConditions.Get(conditionID, pCondition);
	return pCondition;
}


// FUNCTION: SHH 0x106243e0 ??0?$TArray@PAUTAIConditionBase@@@@QAE@XZ
// FUNCTION: SHH 0x10624460 ??1?$TArray@PAUTAIConditionBase@@@@UAE@XZ
// FUNCTION: SHH 0x10624550 ?OnHeapSwitch@?$TArray@PAUTAIConditionBase@@@@UAEXXZ
// FUNCTION: SHH 0x10624590 ?OnHeapReset@?$TArray@PAUTAIConditionBase@@@@UAEXXZ
// FUNCTION: SHH 0x10624860 ??_E?$TArray@PAUTAIConditionBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106257a0 ?Add@?$TArray@PAUTAIConditionBase@@@@QAEHABQAUTAIConditionBase@@@Z
// FUNCTION: SHH 0x10625900 ?Remove@?$TArray@PAUTAIConditionBase@@@@QAE_NH@Z
// FUNCTION: SHH 0x10625970 ?At@?$TArray@PAUTAIConditionBase@@@@QAEAAPAUTAIConditionBase@@H@Z
// FUNCTION: SHH 0x10625a60 ?At@?$TArray@PAUTAIConditionBase@@@@QBEABQAUTAIConditionBase@@H@Z
// FUNCTION: SHH 0x10625b50 ?Erase@?$TArray@PAUTAIConditionBase@@@@QAEXPAPAUTAIConditionBase@@0@Z
// FUNCTION: SHH 0x10625c30 ?Expand@?$TArray@PAUTAIConditionBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10625cd0 ?MoveToNewBuffer@?$TArray@PAUTAIConditionBase@@@@AAEXXZ
// FUNCTION: SHH 0x10626a80 ?SetAllocLength@?$TArray@PAUTAIConditionBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10626c30 ?Allocate@?$TArray@PAUTAIConditionBase@@@@CAPAPAUTAIConditionBase@@H@Z

// FUNCTION: SHH 0x10624150 ??0?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAE@XZ
// FUNCTION: SHH 0x106241d0 ??1?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@UAE@XZ
// FUNCTION: SHH 0x106242d0 ?OnHeapSwitch@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@UAEXXZ
// FUNCTION: SHH 0x10624310 ?OnHeapReset@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@UAEXXZ
// FUNCTION: SHH 0x10625730 ??$Destroy@PAUTAIConditionArg@TAIConditionControllerBase@@@opt@@YAXPAUTAIConditionArg@TAIConditionControllerBase@@0@Z
// FUNCTION: SHH 0x10624820 ??_G?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@UAEPAXI@Z

// Compiler-generated and template instantiations in this object:
// FUNCTION: SHH 0x106222e0 ??1TAIConditionBase@@QAE@XZ
// FUNCTION: SHH 0x10622d80 ??1TAIConditionControllerBase@@QAE@XZ
// FUNCTION: SHH 0x10622f30 ??1TAIConditionController_Var@@QAE@XZ
// FUNCTION: SHH 0x106230f0 ??1TAIConditionController_Float@@QAE@XZ
// FUNCTION: SHH 0x10623250 ??1TAIConditionController_Bool@@QAE@XZ
// FUNCTION: SHH 0x10623680 ??1TAIConditionController_Tgt_IsCharacter@@QAE@XZ
// FUNCTION: SHH 0x106236a0 ??1TAIConditionController_Tgt_Distance@@QAE@XZ
// FUNCTION: SHH 0x106236c0 ??1TAIConditionController_Tgt_IsVisible@@QAE@XZ
// FUNCTION: SHH 0x106236e0 ??1TAIConditionController_Util_VarTest@@QAE@XZ
// FUNCTION: SHH 0x10623750 ??1TAIConditionController_Util_RandPercent@@QAE@XZ
// FUNCTION: SHH 0x10623770 ??1TAIConditionController_Inv_ItemInInventory@@QAE@XZ
// FUNCTION: SHH 0x10623790 ??1TAIConditionController_Obj_CheckProximityToObject@@QAE@XZ
// FUNCTION: SHH 0x106237b0 ??1TAIConditionController_Obj_GetProximityToObject@@QAE@XZ
// FUNCTION: SHH 0x10623920 ??_ETAITrigger_Standard@@UAEPAXI@Z
// FUNCTION: SHH 0x106239c0 ??1TAITrigger_Standard@@UAE@XZ
// FUNCTION: SHH 0x10623b20 ??_GTAITrigger_Ghosting@@UAEPAXI@Z
// FUNCTION: SHH 0x10623bc0 ??1TAITrigger_Ghosting@@UAE@XZ
// FUNCTION: SHH 0x10623d10 ??_ETAITrigger_Confidence@@UAEPAXI@Z
// FUNCTION: SHH 0x10623d50 ??1TAITrigger_Confidence@@UAE@XZ
// FUNCTION: SHH 0x10623ec0 ??_GTAITrigger_HintList@@UAEPAXI@Z
// FUNCTION: SHH 0x10623f40 ??1TAITrigger_HintList@@UAE@XZ
// FUNCTION: SHH 0x10623fa0 ??_ETAITrigger_Script@@UAEPAXI@Z
// FUNCTION: SHH 0x10624020 ??1TAITrigger_Script@@UAE@XZ
// FUNCTION: SHH 0x10624080 ??1?$TMap@IPAUTAIConditionBase@@@@QAE@XZ
// FUNCTION: SHH 0x10624650 ?Get@?$TMap@IPAUTAIConditionBase@@@@QBE_NABIAAPAUTAIConditionBase@@@Z

// FUNCTION: SHH 0x106246e0 ?Set@?$TMap@IPAUTAIConditionBase@@@@QAEXABIABQAUTAIConditionBase@@@Z
// FUNCTION: SHH 0x10624790 ?ClearAt@?$TMap@IPAUTAIConditionBase@@@@QAEXABI@Z
// FUNCTION: SHH 0x106248a0 ?PropConstructor@?$TControllerItemInterface@UTAITrigger_Standard@@@@SAPAXXZ
// FUNCTION: SHH 0x106248c0 ?Destructor@?$TControllerItemInterface@UTAITrigger_Standard@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624910 ?PropConstructor@?$TControllerItemInterface@UTAITrigger_Ghosting@@@@SAPAXXZ
// FUNCTION: SHH 0x10624930 ?Destructor@?$TControllerItemInterface@UTAITrigger_Ghosting@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624980 ?PropConstructor@?$TControllerItemInterface@UTAITrigger_Confidence@@@@SAPAXXZ
// FUNCTION: SHH 0x106249a0 ?Destructor@?$TControllerItemInterface@UTAITrigger_Confidence@@@@SAXPAX@Z
// FUNCTION: SHH 0x106249f0 ?PropConstructor@?$TControllerItemInterface@UTAITrigger_HintList@@@@SAPAXXZ
// FUNCTION: SHH 0x10624a10 ?Destructor@?$TControllerItemInterface@UTAITrigger_HintList@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624a60 ?PropConstructor@?$TControllerItemInterface@UTAITrigger_Script@@@@SAPAXXZ
// FUNCTION: SHH 0x10624a80 ?Destructor@?$TControllerItemInterface@UTAITrigger_Script@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624ad0 ?PropConstructor@?$TControllerItemInterface@UTAIConditionController_Util_VarTest@@@@SAPAXXZ
// FUNCTION: SHH 0x10624af0 ?Destructor@?$TControllerItemInterface@UTAIConditionController_Util_VarTest@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624ba0 ?PropConstructor@?$TControllerItemInterface@UTAIConditionController_Util_RandPercent@@@@SAPAXXZ
// FUNCTION: SHH 0x10624bc0 ?Destructor@?$TControllerItemInterface@UTAIConditionController_Util_RandPercent@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624c20 ?PropConstructor@?$TControllerItemInterface@UTAIConditionController_Inv_ItemInInventory@@@@SAPAXXZ
// FUNCTION: SHH 0x10624c40 ?Destructor@?$TControllerItemInterface@UTAIConditionController_Inv_ItemInInventory@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624ca0 ?PropConstructor@?$TControllerItemInterface@UTAIConditionController_Obj_CheckProximityToObject@@@@SAPAXXZ
// FUNCTION: SHH 0x10624cc0 ?Destructor@?$TControllerItemInterface@UTAIConditionController_Obj_CheckProximityToObject@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624d20 ?PropConstructor@?$TControllerItemInterface@UTAIConditionController_Obj_GetProximityToObject@@@@SAPAXXZ
// FUNCTION: SHH 0x10624d40 ?Destructor@?$TControllerItemInterface@UTAIConditionController_Obj_GetProximityToObject@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624da0 ?PropConstructor@?$TControllerItemInterface@UTAIConditionController_Tgt_IsCharacter@@@@SAPAXXZ
// FUNCTION: SHH 0x10624dc0 ?Destructor@?$TControllerItemInterface@UTAIConditionController_Tgt_IsCharacter@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624e20 ?PropConstructor@?$TControllerItemInterface@UTAIConditionController_Tgt_Distance@@@@SAPAXXZ
// FUNCTION: SHH 0x10624e40 ?Destructor@?$TControllerItemInterface@UTAIConditionController_Tgt_Distance@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624ea0 ?PropConstructor@?$TControllerItemInterface@UTAIConditionController_Tgt_IsVisible@@@@SAPAXXZ
// FUNCTION: SHH 0x10624ec0 ?Destructor@?$TControllerItemInterface@UTAIConditionController_Tgt_IsVisible@@@@SAXPAX@Z
// FUNCTION: SHH 0x10624f20 ?Constructor@?$TControllerItemInterface@UTAITrigger_Standard@@@@SAPAUTAITrigger_Standard@@XZ
// FUNCTION: SHH 0x10624fb0 ?Constructor@?$TControllerItemInterface@UTAITrigger_Ghosting@@@@SAPAUTAITrigger_Ghosting@@XZ
// FUNCTION: SHH 0x10625040 ?Constructor@?$TControllerItemInterface@UTAITrigger_Confidence@@@@SAPAUTAITrigger_Confidence@@XZ
// FUNCTION: SHH 0x106250d0 ?Constructor@?$TControllerItemInterface@UTAITrigger_HintList@@@@SAPAUTAITrigger_HintList@@XZ
// FUNCTION: SHH 0x10625160 ?Constructor@?$TControllerItemInterface@UTAITrigger_Script@@@@SAPAUTAITrigger_Script@@XZ
// FUNCTION: SHH 0x106252b0 ?Constructor@?$TControllerItemInterface@UTAIConditionController_Util_VarTest@@@@SAPAUTAIConditionController_Util_VarTest@@XZ
// FUNCTION: SHH 0x10625340 ?Constructor@?$TControllerItemInterface@UTAIConditionController_Util_RandPercent@@@@SAPAUTAIConditionController_Util_RandPercent@@XZ
// FUNCTION: SHH 0x106253d0 ?Constructor@?$TControllerItemInterface@UTAIConditionController_Inv_ItemInInventory@@@@SAPAUTAIConditionController_Inv_ItemInInventory@@XZ
// FUNCTION: SHH 0x10625460 ?Constructor@?$TControllerItemInterface@UTAIConditionController_Obj_CheckProximityToObject@@@@SAPAUTAIConditionController_Obj_CheckProximityToObject@@XZ
// FUNCTION: SHH 0x106254f0 ?Constructor@?$TControllerItemInterface@UTAIConditionController_Obj_GetProximityToObject@@@@SAPAUTAIConditionController_Obj_GetProximityToObject@@XZ
// FUNCTION: SHH 0x10625580 ?Constructor@?$TControllerItemInterface@UTAIConditionController_Tgt_IsCharacter@@@@SAPAUTAIConditionController_Tgt_IsCharacter@@XZ
// FUNCTION: SHH 0x10625610 ?Constructor@?$TControllerItemInterface@UTAIConditionController_Tgt_Distance@@@@SAPAUTAIConditionController_Tgt_Distance@@XZ
// FUNCTION: SHH 0x106256a0 ?Constructor@?$TControllerItemInterface@UTAIConditionController_Tgt_IsVisible@@@@SAPAUTAIConditionController_Tgt_IsVisible@@XZ
// FUNCTION: SHH 0x10625d80 ??$Prop_Controller_Add__@UTAIConditionController_Tgt_IsCharacter@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIConditionController_Tgt_IsCharacter@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10625e80 ??$Prop_Controller_Add__@UTAIConditionController_Tgt_Distance@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIConditionController_Tgt_Distance@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10625f80 ??$Prop_Controller_Add__@UTAIConditionController_Tgt_IsVisible@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIConditionController_Tgt_IsVisible@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626080 ??$Prop_Controller_Add__@UTAIConditionController_Util_VarTest@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIConditionController_Util_VarTest@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626180 ??$Prop_Controller_Add__@UTAIConditionController_Util_RandPercent@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIConditionController_Util_RandPercent@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626280 ??$Prop_Controller_Add__@UTAIConditionController_Inv_ItemInInventory@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIConditionController_Inv_ItemInInventory@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626380 ??$Prop_Controller_Add__@UTAIConditionController_Obj_CheckProximityToObject@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIConditionController_Obj_CheckProximityToObject@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626480 ??$Prop_Controller_Add__@UTAIConditionController_Obj_GetProximityToObject@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIConditionController_Obj_GetProximityToObject@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626580 ??$Prop_Controller_Add__@UTAITrigger_Standard@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAITrigger_Standard@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626680 ??$Prop_Controller_Add__@UTAITrigger_Ghosting@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAITrigger_Ghosting@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626780 ??$Prop_Controller_Add__@UTAITrigger_Script@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAITrigger_Script@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626880 ??$Prop_Controller_Add__@UTAITrigger_Confidence@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAITrigger_Confidence@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x10626980 ??$Prop_Controller_Add__@UTAITrigger_HintList@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAITrigger_HintList@@P6APAXXZP6AXPAX@Z0H@Z
