#include "TProperty.h"
#include <Slayer\standard\TPropertySystem.h>
#include "AIConditions.h"
#include "StdRtti.h"
#include "StdDynArray.hpp"
struct TArchive;
struct TProperty;
struct TRTTI;
#include "AIConditionMgr.h"
#include "InstanceManager.h"
#include <limits.h>
#include "VariableOperationNames.h"
// include: c:\slayer\PC






// GLOBAL: SHH 0x118e6494
const char* s_conditionOpFloat_Names[5] =
{
	"Greater Than",
	"Less Than",
	"Equal To",
	"Not Equal To",
	0
};
TAIConditionProps::~TAIConditionProps() // FUNCTION: SHH 0x10626c80
{

	delete GetData();
	m_pData = 0;
	m_nTrait = 0;
}
// Shows a menu of the available conditions, or "None", with the settings of the chosen one below it.
void TAIConditionProps::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626d40
{
	pScriptDef->Prop_Controller_Begin_("Condition Type", *GetController(), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");


	TAIConditionMgr::GetInstance()->SerializeConditionControllers(pScriptDef);

	pScriptDef->Prop_Controller_End();
}
// Exposes the list of arguments to pass to the condition.
void TAIConditionControllerBase::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626dc0
{

	pScriptDef->Prop_AddGrpList_("Arguments", m_dArguments, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Arguments to pass to AICondition.");
}
// Exposes one argument: its type (boolean, float, integer, string or object) and a value of that type.
void TAIConditionControllerBase::TAIConditionArg::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626e10
{
	if (pScriptDef->Prop_AddFltrGrpBegin_("Variable Type", m_eArgumentType, 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddFltrGrp_Label("[None]");
		pScriptDef->Prop_AddFltrGrp_Label("Boolean");
		pScriptDef->Prop_AddBool("Bool Value", m_bValue, 0);
		pScriptDef->Prop_AddFltrGrp_Label("Float");
		pScriptDef->Prop_AddFlt("Float Value", m_fValue, 0, -1.0e38f, 1.0e38f);
		pScriptDef->Prop_AddFltrGrp_Label("Integer");
		pScriptDef->Prop_AddInt("Integer Value", m_nValue, 0, INT_MIN, INT_MAX);
		pScriptDef->Prop_AddFltrGrp_Label("String");
		pScriptDef->Prop_AddStr("String Value", m_sValue, 0);
		pScriptDef->Prop_AddFltrGrp_Label("Object");
		pScriptDef->Prop_AddInstPtr("Object Value", m_pValue, 0);

		pScriptDef->Prop_AddFltrGrp_End();
	}
}









// Exposes the arguments and the answer, true or false, that the condition has to give.
void TAIConditionController_Bool::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626f80
{
	Parent::Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddBool("Value", m_bValue, 0);
}









// Exposes the arguments, the comparison to make and the number to compare the condition's result with.
void TAIConditionController_Float::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10626fc0
{
	Parent::Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddDrp("Op", m_eOp, 0, s_conditionOpFloat_Names, 4);
	pScriptDef->Prop_AddFlt("Value", m_fValue, 0, -1.0e38f, 1.0e38f);
}









// Exposes the arguments and the variable test.
void TAIConditionController_Var::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10627030
{
	Parent::Prop_Serialize(pScriptDef);

	m_variable.Prop_Serialize(pScriptDef);
}
// Refreshes the name of the tested variable after the editor has changed the selection.
void TAIConditionController_Var::UpdateProps() // FUNCTION: SHH 0x10627060
{
	m_variable.UpdateProps();
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x106274d0 ??1?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UAE@XZ

// FUNCTION: SHH 0x106274f0 ??1TAIConditionArg@TAIConditionControllerBase@@QAE@XZ
// FUNCTION: SHH 0x10627ff0 ??_E?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10628030 ??4TAIConditionArg@TAIConditionControllerBase@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x106280b0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x106284d0 ??0TAIConditionArg@TAIConditionControllerBase@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10627190 ??$Prop_AddGrpList__@UTAIConditionArg@TAIConditionControllerBase@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@FG0H@Z
// FUNCTION: SHH 0x10627180 ??1?$TControllerInterface@IUTAIConditionControllerBase@@@@QAE@XZ

// FUNCTION: SHH 0x10627510 ?GetTypeInfo@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10627540 ?IsTypeOf@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x106275c0 ?GetParentTypeInfo@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x106275f0 ?GetTypeName@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UAEPBDXZ

// FUNCTION: SHH 0x10627610 ?NewProperty@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x106276f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x10627720 ?GetValue@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UBEPAUTAIConditionArg@TAIConditionControllerBase@@QAXF@Z

// FUNCTION: SHH 0x106277c0 ?SetValue@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UAEXPAXABQAUTAIConditionArg@TAIConditionControllerBase@@F@Z

// FUNCTION: SHH 0x106278c0 ?SerializeList@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x10627a10 ?SerializeItem@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10627a70 ?ConstrainItem@?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x10627ab0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10627b60 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z

// FUNCTION: SHH 0x10627c40 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z

// FUNCTION: SHH 0x10627c80 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z

// FUNCTION: SHH 0x10627cc0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x10627d20 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10627da0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z

// FUNCTION: SHH 0x10627e50 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAX@Z

// FUNCTION: SHH 0x10627eb0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTAIConditionArg@TAIConditionControllerBase@@QAXF@Z

// FUNCTION: SHH 0x10627f70 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@UTAIConditionArg@TAIConditionControllerBase@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x106280f0 ?SetLength@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEXHABUTAIConditionArg@TAIConditionControllerBase@@@Z

// FUNCTION: SHH 0x10628230 ?Add@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEHABUTAIConditionArg@TAIConditionControllerBase@@@Z

// FUNCTION: SHH 0x106283f0 ?Remove@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAE_NH@Z

// FUNCTION: SHH 0x10628460 ??$rtti_cast@U?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@@@YAPAU?$TProperty_GroupList@UTAIConditionArg@TAIConditionControllerBase@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10628550 ?At@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEAAUTAIConditionArg@TAIConditionControllerBase@@H@Z

// FUNCTION: SHH 0x10628640 ?Erase@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEXPAUTAIConditionArg@TAIConditionControllerBase@@0@Z

// FUNCTION: SHH 0x10628720 ?Expand@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@AAEXH@Z

// FUNCTION: SHH 0x106287c0 ?MoveToNewBuffer@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@AAEXXZ

// FUNCTION: SHH 0x10628840 ?SetAllocLength@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@QAEXH@Z

// FUNCTION: SHH 0x106289b0 ?Allocate@?$TArray@UTAIConditionArg@TAIConditionControllerBase@@@@CAPAUTAIConditionArg@TAIConditionControllerBase@@H@Z


// FUNCTION: SHH 0x10628a00 ??$UninitializedCopy@PAUTAIConditionArg@TAIConditionControllerBase@@PAU12@@opt@@YAXPAUTAIConditionArg@TAIConditionControllerBase@@00@Z
// FUNCTION: SHH 0x10628ac0 ??$MoveOpt@PAUTAIConditionArg@TAIConditionControllerBase@@PAU12@@detail@opt@@YAXPAUTAIConditionArg@TAIConditionControllerBase@@00U?$IsPODTag@$0A@@01@@Z
