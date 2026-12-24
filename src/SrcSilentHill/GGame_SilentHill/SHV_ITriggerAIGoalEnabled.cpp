#include <standard\TPropertySystem.h>
#include "SHV_ITriggerAIGoalEnabled.h"
#include "StdDynArray.hpp"
#include "TProperty.h"
#include "StdRtti.h"
#include "InstanceManager.h"
struct TArchive;
struct TProperty;
struct TRTTI;
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "../../SrcCore/GCore/AITools.h"
#include "ICharacter.h"
// include: c:\slayer\PC\Slayer
#include "TInstRenderData.h"
#include "AI.h"
#include "../../SrcCore/GCore/AIGoalMgr.h"
#include "VariableOperationNames.h"


INSTANCE_IMPLEMENT(ITriggerAIGoalEnabled, IEntity) // FUNCTION: SHH 0x10e355e0 // FUNCTION: SHH 0x10e355f0 // FUNCTION: SHH 0x10e35600 // FUNCTION: SHH 0x10e35610 // FUNCTION: SHH 0x10e35620
TArray<const char*> ITriggerAIGoalEnabled::TGoalSwitch::s_dGoalNames; // GLOBAL: SHH 0x11dedb60

// Starts with no characters and no goal changes.
ITriggerAIGoalEnabled::ITriggerAIGoalEnabled() // FUNCTION: SHH 0x10e35660
{

}
// Nothing to release beyond the members.
ITriggerAIGoalEnabled::~ITriggerAIGoalEnabled() // FUNCTION: SHH 0x10e356d0
{

}
// Exposes the characters and the list of goals to switch on or off for them.
void ITriggerAIGoalEnabled::Prop_Serialize() // FUNCTION: SHH 0x10e35740
{
	IObject::Prop_Serialize();
	CheckGoalNamesLoaded();






	GetClassScriptDef()->Prop_AddInstPtrList("Characters", m_dCharacters, 16, 0)->SetHelpText("The characters whose goals will be changed.")->nSlayEdPropType = 2;

	GetClassScriptDef()->Prop_AddGrpList_("Goal Switches", m_dGoalSwitches, 64, 0, __FILE__, __LINE__)->SetHelpText("Specifies the changes to the attached characters goals.")->nSlayEdPropType = 2;


}
// Gives the listed AI goals to the listed characters or takes them away. Each AI then chooses a new action.
void ITriggerAIGoalEnabled::Trigger() // FUNCTION: SHH 0x10e357f0
{
	Parent::Trigger();

	for (unsigned int iSwitch = 0, nSwitches = m_dGoalSwitches.Length(); iSwitch < nSwitches; ++iSwitch)
	{
		TGoalSwitch& goalSwitch = m_dGoalSwitches[iSwitch];
		for (unsigned int iChar = 0, nChars = m_dCharacters.Length(); iChar < nChars; ++iChar)
		{
			ICharacter* pChar = m_dCharacters.At(iChar);
			if (pChar && pChar->GetAI())
			{
				TAIGoalMgr* pGoalMgr = pChar->GetAI()->GetGoalMgr();
				if (goalSwitch.m_bEnable)
					pGoalMgr->AddGoal(static_cast<EAIGoalType>(goalSwitch.m_eGoalType), 0.0f);
				else
					pGoalMgr->RemoveGoal(static_cast<EAIGoalType>(goalSwitch.m_eGoalType));
			}
			// Original dereferences pChar->GetAI() outside the null check above.
			pChar->GetAI()->GetBrain()->Set_SelectAction(true);
		}
	}
}
// Makes sure that the editor has the goal names for its drop-down list.
void ITriggerAIGoalEnabled::SlayEd_Init() // FUNCTION: SHH 0x10e35930
{
	CheckGoalNamesLoaded();

}

// Draws blue editor links to the affected characters.
void ITriggerAIGoalEnabled::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10e35950
{
	Parent::SlayEd_QueryDrawInfo(dList);
	for (unsigned int i = 0, nCharacters = m_dCharacters.Length(); i < nCharacters; i++)
	{
		ICharacter* pCharacter = m_dCharacters.At(i);
		if (pCharacter)
			dList.Add(new TInstRenderDataLink(this, pCharacter, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}





}
// Exposes one goal and whether the trigger enables or disables it.
void ITriggerAIGoalEnabled::TGoalSwitch::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e35b30
{

	pScriptDef->Prop_AddDrp("Goal Type", m_eGoalType, 0, s_dGoalNames)->SetHelpText("The goal to enable or disable.");

	pScriptDef->Prop_AddBool("Enabled?", m_bEnable, 0)->SetHelpText("Whether the goal should be enabled or disabled on trigger.");
}
// Fills the shared list of goal names the first time it is needed.
void ITriggerAIGoalEnabled::CheckGoalNamesLoaded() // FUNCTION: SHH 0x10e35b90
{
	if (TGoalSwitch::s_dGoalNames.Length() == 0)
	{
		unsigned int numGoals = TGCoreInterface::GetGCoreInterface()->AI_GetNumberOfGoals();
		for (unsigned int i = 0; i < numGoals; ++i)
		{
			const char* szGoalName = TAITools::GoalTypeNameFromEnum(static_cast<EAIGoalType>(i));
			TGoalSwitch::s_dGoalNames.Add(szGoalName);
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e35eb0 ??_GITriggerAIGoalEnabled@@UAEPAXI@Z
// FUNCTION: SHH 0x10e361a0 ??_G?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e362d0 ??$Prop_AddGrpList__@UTGoalSwitch@ITriggerAIGoalEnabled@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@FG0H@Z
// FUNCTION: SHH 0x10e365b0 ??1?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAE@XZ
// FUNCTION: SHH 0x10e36f50 ??_E?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e36f90 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e37b70 ??_E?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10e35ef0 ??0?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAE@XZ

// FUNCTION: SHH 0x10e35f70 ??1?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAE@XZ

// FUNCTION: SHH 0x10e36080 ?OnHeapSwitch@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEXXZ

// FUNCTION: SHH 0x10e360c0 ?OnHeapReset@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEXXZ

// FUNCTION: SHH 0x10e361e0 ?At@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEAAUTGoalSwitch@ITriggerAIGoalEnabled@@H@Z

// FUNCTION: SHH 0x10e365d0 ?GetTypeInfo@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e36600 ?IsTypeOf@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x10e36680 ?GetParentTypeInfo@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e366b0 ?GetTypeName@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEPBDXZ

// FUNCTION: SHH 0x10e366d0 ?NewProperty@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10e367b0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x10e367e0 ?GetValue@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UBEPAUTGoalSwitch@ITriggerAIGoalEnabled@@QAXF@Z

// FUNCTION: SHH 0x10e36880 ?SetValue@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UAEXPAXABQAUTGoalSwitch@ITriggerAIGoalEnabled@@F@Z

// FUNCTION: SHH 0x10e36900 ?SerializeList@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x10e369e0 ?SerializeItem@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10e36a40 ?ConstrainItem@?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x10e36a80 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10e36b30 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z

// FUNCTION: SHH 0x10e36ba0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z

// FUNCTION: SHH 0x10e36be0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z

// FUNCTION: SHH 0x10e36c20 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x10e36c80 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10e36d00 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z

// FUNCTION: SHH 0x10e36db0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAX@Z

// FUNCTION: SHH 0x10e36e10 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTGoalSwitch@ITriggerAIGoalEnabled@@QAXF@Z

// FUNCTION: SHH 0x10e36ed0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@UTGoalSwitch@ITriggerAIGoalEnabled@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x10e36fd0 ?SetLength@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEXHABUTGoalSwitch@ITriggerAIGoalEnabled@@@Z

// FUNCTION: SHH 0x10e370e0 ?Add@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEHABUTGoalSwitch@ITriggerAIGoalEnabled@@@Z

// FUNCTION: SHH 0x10e37240 ?Remove@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAE_NH@Z

// FUNCTION: SHH 0x10e372b0 ??$rtti_cast@U?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@@@YAPAU?$TProperty_GroupList@UTGoalSwitch@ITriggerAIGoalEnabled@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10e37320 ?Erase@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEXPAUTGoalSwitch@ITriggerAIGoalEnabled@@0@Z

// FUNCTION: SHH 0x10e37420 ?Expand@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@AAEXH@Z

// FUNCTION: SHH 0x10e374c0 ?MoveToNewBuffer@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@AAEXXZ

// FUNCTION: SHH 0x10e375a0 ?SetAllocLength@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@QAEXH@Z

// FUNCTION: SHH 0x10e377d0 ?Allocate@?$TArray@UTGoalSwitch@ITriggerAIGoalEnabled@@@@CAPAUTGoalSwitch@ITriggerAIGoalEnabled@@H@Z

// FUNCTION: SHH 0x10e37820 ?CreateInstance@?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x10e379a0 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10e379d0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerAIGoalEnabled@@@@MAEPAUIInstance@@XZ


// FUNCTION: SHH 0x10e35d90 ?GetTypeInfo@ITriggerAIGoalEnabled@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e35dc0 ?IsTypeOf@ITriggerAIGoalEnabled@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10e35e50 ?GetParentTypeInfo@ITriggerAIGoalEnabled@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e35e80 ?GetTypeName@ITriggerAIGoalEnabled@@UAEPBDXZ
// FUNCTION: SHH 0x10e35ea0 ?IsEditorType@ITriggerAIGoalEnabled@@UBE_NXZ
