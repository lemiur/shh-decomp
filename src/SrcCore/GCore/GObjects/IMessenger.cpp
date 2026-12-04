#include "IMessenger.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"










INSTANCE_IMPLEMENT(IMessenger, IEntity) // FUNCTION: SHH 0x103723e0 // FUNCTION: SHH 0x103723f0 // FUNCTION: SHH 0x10372400 // FUNCTION: SHH 0x10372410 // FUNCTION: SHH 0x10372420


IMessenger::IMessenger() // FUNCTION: SHH 0x10372460
{
	m_dMessageTags.Add("None");


}


IMessenger::~IMessenger() // FUNCTION: SHH 0x10372530
{
}





























































void IMessenger::Prop_Serialize() // STUB: SHH 0x103729f0 // The property serializer differs in setup and property registrations.
{
	IEntity::Prop_Serialize();


	GetClassScriptDef()->Prop_AddStr("Editable Message", m_EditableMessage, 0)->SetHelpText("If set this property will take precedence over \"Message Tag\".");


	GetClassScriptDef()->Prop_AddDynDrpStr("Message Tag", m_tag, 0, m_dMessageTags);


	GetClassScriptDef()->Prop_AddInstPtrList("Receivers", m_dReceivers, 16, 0)->nSlayEdPropType = 2;






}


bool IMessenger::Init() // FUNCTION: SHH 0x10372aa0
{
	if (!IEntity::Init()) return false;
	if (!m_EditableMessage.IsEmpty())
		m_tag = m_EditableMessage;
	return true;



}


// void IMessenger::Trigger() // STUB: SHH 0x10372b20 // Needs trigger-message receiver dispatch, including the parent fallback.
// {














// }


// void IMessenger::UnTrigger() // STUB: SHH 0x10372c90 // Needs trigger-message receiver dispatch, including the parent fallback.
// {














// }

// STUB: SHH 0x103725c0 (no PDB evidence: ?SlayEd_QueryDrawInfo@IMessenger@@UAEXAAU?$TArray@PAUTInstRenderData@@@@@Z)


// Compiler-generated in this object:
// FUNCTION: SHH 0x103731b0 ??_GIMessenger@@UAEPAXI@Z
// STUB: SHH 0x10373310 ??_ETTriggerMessage@@UAEPAXI@Z
// STUB: SHH 0x10373490 ??_ETTriggerMessageBoolean@@UAEPAXI@Z
// STUB: SHH 0x10373510 ??1TTriggerMessageBoolean@@UAE@XZ
// FUNCTION: SHH 0x103738c0 ??_G?$TScriptDefTemplate@UIMessenger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10373570 ?CreateInstance@?$TScriptDefTemplate@UIMessenger@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMessenger>::CreateInstance();
// FUNCTION: SHH 0x103736f0 ?GetTypeInfo@?$TScriptDefTemplate@UIMessenger@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IMessenger>::GetTypeInfo();
// FUNCTION: SHH 0x10373720 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMessenger@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IMessenger>::CreateDefaultInstance();
// STUB: SHH 0x103731f0 ?GetTypeInfo@TTriggerMessage@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding inline body or a retail caller that emits it.
// STUB: SHH 0x10373220 ?IsTypeOf@TTriggerMessage@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding inline body or a retail caller that emits it.
// STUB: SHH 0x103732c0 ?GetParentTypeInfo@TTriggerMessage@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding inline body or a retail caller that emits it.
// STUB: SHH 0x103732f0 ?GetTypeName@TTriggerMessage@@UAEPBDXZ // Needs the corresponding inline body or a retail caller that emits it.
// STUB: SHH 0x10373390 ?GetTypeInfo@TTriggerMessageBoolean@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding inline body or a retail caller that emits it.
// STUB: SHH 0x103733c0 ?IsTypeOf@TTriggerMessageBoolean@@UBE_NUTTypeInfoPrim@@@Z // Needs the corresponding inline body or a retail caller that emits it.
// STUB: SHH 0x10373440 ?GetParentTypeInfo@TTriggerMessageBoolean@@UBE?AUTTypeInfoPrim@@XZ // Needs the corresponding inline body or a retail caller that emits it.
// STUB: SHH 0x10373470 ?GetTypeName@TTriggerMessageBoolean@@UAEPBDXZ // Needs the corresponding inline body or a retail caller that emits it.
