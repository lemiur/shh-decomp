#ifndef SHV_SCRIPTMESSAGE_H
#define SHV_SCRIPTMESSAGE_H

struct TScriptMessage
{
	int m_MessageId;
	int m_Size;
	TScriptMessage(int MessageId, int Size) : m_MessageId(MessageId), m_Size(Size) {}
	TScriptMessage() : m_MessageId(-1), m_Size(sizeof(TScriptMessage)) {}
};

struct TFloatMessage : public TScriptMessage
{
	float m_Value;
	TFloatMessage(int MessageId, float Value) : TScriptMessage(MessageId, sizeof(TFloatMessage)), m_Value(Value) {}
};

struct TBoolMessage : public TScriptMessage
{
	bool m_Value;
	TBoolMessage(int MessageId, bool Value) : TScriptMessage(MessageId, sizeof(TBoolMessage)), m_Value(Value) {}
};

#endif
