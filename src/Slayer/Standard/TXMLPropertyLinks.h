#ifndef TXMLPROPERTYLINKS_H
#define TXMLPROPERTYLINKS_H

#include "StdString.h"
#include "StdDynArray.h"
#include "TXMLSerializationDelegates.hpp"

struct TArchive;

struct TXMLPropDataLink
{
	TXMLPropDataLink(const TString&);

	TString& GetValue() { return m_value; }
	const TString& GetValue() const { return m_value;
	}
protected:
	TString m_value;


};

struct TXMLPropValueLink : public TXMLPropDataLink
{
	TXMLPropValueLink(const TString& value);




};

struct TXMLPropAttrLink : public TXMLPropDataLink
{
	TXMLPropAttrLink(const TString&, const TString&);

	const TString& GetName() const { return m_attrName;
	}
private:
	TString m_attrName;


};

struct TXMLPropNodeLink
{
	template <class T> void SerializeValue(const T& data);
	TXMLPropNodeLink(const TString& name) { m_name = name; m_pSibling = 0; m_pChild = 0; m_ppLastChild = 0; m_ppLastSibling = 0; m_pValue = 0; }

	virtual ~TXMLPropNodeLink();
	void Serialize(TArchive& archive, int indent);
	void AddSibling(TXMLPropNodeLink*);
	void AddChild(TXMLPropNodeLink*);
	void AddAttr(TXMLPropAttrLink* pAttr);
	template <class T> void SerializeAttribute(const char* name, const T& value);
	template <class T> bool DeserializeAttribute(const char* attrName, T& data) const;
	void SetValue(TXMLPropValueLink* pValue);
	bool MeetsCriteria(const char* name, const char* selectAttrValue, const char* selectAttrName) const;
	const TString& GetName() const;
	TXMLPropNodeLink* GetSibling() { return m_pSibling; }
	const TXMLPropNodeLink* GetSibling() const { return m_pSibling; }
	const TXMLPropNodeLink* GetSibling(const char* name) const;
	TXMLPropNodeLink* GetChild() { return m_pChild; }
	const TXMLPropNodeLink* GetChild() const { return m_pChild; }
	static void SetAttributesOnSeparateLines(bool);
	static bool GetAttributesOnSeparateLines();
private:
	TXMLPropAttrLink* FindAttr(const char* name) const;
	typedef TArray<TXMLPropAttrLink *> TXMLPropAttrLinkList;
	TString m_name;
	TXMLPropNodeLink* m_pSibling;
	TXMLPropNodeLink** m_ppLastSibling;
	TXMLPropNodeLink* m_pChild;
	TXMLPropNodeLink** m_ppLastChild;
	TArray<TXMLPropAttrLink *> m_attrList;
	TXMLPropValueLink* m_pValue;
	static bool sm_bAttrsOnSeparateLines;
public:
	template <class T> bool DeserializeValue(T& data) const;
};

inline TXMLPropDataLink::TXMLPropDataLink(const TString& value) : m_value(value)
{
}

inline TXMLPropValueLink::TXMLPropValueLink(const TString& value) : TXMLPropDataLink(value)
{
}

inline TXMLPropAttrLink::TXMLPropAttrLink(const TString& name, const TString& value)
	: TXMLPropDataLink(value), m_attrName(name)
{
}

inline void TXMLPropNodeLink::AddChild(TXMLPropNodeLink* pNode)
{
	if (!m_ppLastChild)
		m_ppLastChild = &m_pChild;
	for (; *m_ppLastChild; m_ppLastChild = &(*m_ppLastChild)->m_pSibling)
		;
	*m_ppLastChild = pNode;
}

inline void TXMLPropNodeLink::AddAttr(TXMLPropAttrLink* pAttr)
{
	m_attrList.Add(pAttr);
}

inline void TXMLPropNodeLink::SetValue(TXMLPropValueLink* pValue)
{
	m_pValue = pValue;
}

inline const TString& TXMLPropNodeLink::GetName() const
{
	return m_name;
}

template <class T>
inline void TXMLPropNodeLink::SerializeAttribute(const char* attrName, const T& data)
{
	TString value;
	XML_SerializationDelegate(value, data);
	if (!value.IsEmpty())
	{
		TXMLPropAttrLink* pAttr = new TXMLPropAttrLink(attrName, value);
		m_attrList.Add(pAttr);
	}
}

template <class T>
inline bool TXMLPropNodeLink::DeserializeAttribute(const char* attrName, T& data) const
{
	TXMLPropAttrLink* pAttr = FindAttr(attrName);
	if (pAttr)
	{
		XML_DeserializationDelegate(data, pAttr->GetValue());
		return true;
	}
	return false;
}

template <class T>
inline void TXMLPropNodeLink::SerializeValue(const T& data)
{
	TString value;
	XML_SerializationDelegate(value, data);
	if (!value.IsEmpty())
	{
		m_pValue = new TXMLPropValueLink(value);
	}
}

template <class T>
inline bool TXMLPropNodeLink::DeserializeValue(T& data) const
{
	if (m_pValue)
	{
		XML_DeserializationDelegate(data, m_pValue->GetValue());
		return true;
	}
	return false;
}

#endif
