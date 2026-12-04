#ifndef IMESSENGER_H
#define IMESSENGER_H

#include "IEntity.h"
#include "StdIDString.hpp"









struct TTriggerMessage : public TRTTI
{
	RTTI_DECLARE(TTriggerMessage, TRTTI) // FUNCTION: SHH 0x103731f0 // FUNCTION: SHH 0x10373220 // FUNCTION: SHH 0x103732c0 // FUNCTION: SHH 0x103732f0
	TIDString m_tag;







	TTriggerMessage();
	TTriggerMessage(const TIDString& Tag) : m_tag(Tag) {}
};











struct TTriggerMessageBoolean : public TTriggerMessage
{
	RTTI_DECLARE(TTriggerMessageBoolean, TTriggerMessage) // FUNCTION: SHH 0x10373390 // FUNCTION: SHH 0x103733c0 // FUNCTION: SHH 0x10373440 // FUNCTION: SHH 0x10373470
	bool m_bValue;
	TTriggerMessageBoolean(const TIDString& Tag, bool bValue) : TTriggerMessage(Tag), m_bValue(bValue) {}
};



struct IMessenger : public IEntity
{
	INSTANCE_DECLARE(IMessenger, IEntity, true) // FUNCTION: SHH 0x10373090 // FUNCTION: SHH 0x103730c0 // FUNCTION: SHH 0x10373150 // FUNCTION: SHH 0x10373180 // FUNCTION: SHH 0x103731a0
	IMessenger();
	virtual ~IMessenger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();

protected:
	TString m_EditableMessage;
	TString m_tag;
	TArray<IInstancePtr<IObject> > m_dReceivers;
	TArray<TString> m_dMessageTags; // PC message-tag choices.
};

#endif
