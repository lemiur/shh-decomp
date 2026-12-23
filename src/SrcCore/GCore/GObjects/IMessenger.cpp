#include "IMessenger.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "TInstRenderData.h"









INSTANCE_IMPLEMENT(IMessenger, IEntity) // FUNCTION: SHH 0x103723e0 // FUNCTION: SHH 0x103723f0 // FUNCTION: SHH 0x10372400 // FUNCTION: SHH 0x10372410 // FUNCTION: SHH 0x10372420

// Starts with "None" as the only message to choose from in the editor.
IMessenger::IMessenger() // FUNCTION: SHH 0x10372460
{
	m_dMessageTags.Add("None");


}

// Nothing to release beyond the members.
IMessenger::~IMessenger() // FUNCTION: SHH 0x10372530
{
}
// Draws a link to each receiver, drops empty ones and collects the messages the receivers understand.
void IMessenger::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x103725c0
{
	Parent::SlayEd_QueryDrawInfo(dList);
	m_dMessageTags.Clear();
	for (int i = m_dReceivers.Length() - 1; i >= 0; i--)
	{
		IObject* pObject = m_dReceivers[i];
		if (!pObject)
		{
			m_dReceivers.Remove(i);
			continue;
		}
		dList.Add(new TInstRenderDataLink(this, pObject, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
		TArray<TString> dMessages;
		pObject->QueryMessages(dMessages);
		for (int n = 0; n < dMessages.Length(); n++)
		{
			if (!m_dMessageTags.Contains(dMessages[n]))
				m_dMessageTags.Add(dMessages.At(n));
		}
	}
	if (m_dMessageTags.IsEmpty())
		m_dMessageTags.Add("None");
	dList.Add(new TInstRenderDataSprite("messenger", 32.0f));
}



























































// Exposes the message to send, chosen from the receivers' own messages or typed in freely, and up to 16
// receivers. A typed message takes precedence.
void IMessenger::Prop_Serialize() // FUNCTION: SHH 0x103729f0 // The property serializer differs in setup and property registrations.
{
	IObject::Prop_Serialize();


	TProperty* pProperty = GetClassScriptDef()->Prop_AddStr("Editable Message", m_EditableMessage, 0);
	pProperty->SetHelpText("If set this property will take precedence over \"Message Tag\".");

	GetClassScriptDef()->Prop_AddDataDrpStr("Message Tag", m_tag, 0, m_dMessageTags);


	GetClassScriptDef()->Prop_AddInstPtrList("Receivers", m_dReceivers, 16, 0)->nSlayEdPropType = 2;






}

// Uses the typed message, if there is one, in place of the one chosen from the list.
bool IMessenger::Init() // FUNCTION: SHH 0x10372aa0
{
	if (!IEntity::Init()) return false;
	if (!m_EditableMessage.IsEmpty())
		m_tag = m_EditableMessage;
	return true;



}

// Sends the message with the value true to all receivers or, without any, to the object that triggered this.
void IMessenger::Trigger() // FUNCTION: SHH 0x10372b20
{
	TTriggerMessageBoolean msg(TIDString(m_tag), true);
	if (m_dReceivers.Length() <= 0)
	{
		IObject* pObject = m_pPreviousTrigger; // NOTE: Retail resolves the previous trigger before resolving it again for dispatch.
		if (m_pPreviousTrigger)
			m_pPreviousTrigger->ReceiveMessage(&msg);
	}
	else
	{
		for (int i = 0; i < m_dReceivers.Length(); i++)
		{
			m_dReceivers[i]->ReceiveMessage(&msg);
		}
	}
}

// Sends the message with the value false to all receivers or, without any, to the last triggering object.
void IMessenger::UnTrigger() // FUNCTION: SHH 0x10372c90
{
	TTriggerMessageBoolean msg(TIDString(m_tag), false);
	if (m_dReceivers.Length() <= 0)
	{
		IObject* pObject = m_pPreviousTrigger; // NOTE: Retail resolves the previous trigger before resolving it again for dispatch.
		if (m_pPreviousTrigger)
			m_pPreviousTrigger->ReceiveMessage(&msg);
	}
	else
	{
		for (int i = 0; i < m_dReceivers.Length(); i++)
		{
			m_dReceivers[i]->ReceiveMessage(&msg);
		}
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x103731b0 ??_GIMessenger@@UAEPAXI@Z
// FUNCTION: SHH 0x10373310 ??_ETTriggerMessage@@UAEPAXI@Z
// FUNCTION: SHH 0x10373490 ??_ETTriggerMessageBoolean@@UAEPAXI@Z
// FUNCTION: SHH 0x10373510 ??1TTriggerMessageBoolean@@UAE@XZ
// FUNCTION: SHH 0x103738c0 ??_G?$TScriptDefTemplate@UIMessenger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10373570 ?CreateInstance@?$TScriptDefTemplate@UIMessenger@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x103736f0 ?GetTypeInfo@?$TScriptDefTemplate@UIMessenger@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10373720 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMessenger@@@@MAEPAUIInstance@@XZ

