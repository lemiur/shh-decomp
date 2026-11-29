#ifndef TXMLPROPERTYLINKS_H
#define TXMLPROPERTYLINKS_H

#include "StdString.h"
#include "StdDynArray.h"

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

	TXMLPropNodeLink(const TString&);

	virtual ~TXMLPropNodeLink();
	void Serialize(TArchive& archive, int indent);
	void AddSibling(TXMLPropNodeLink*);
	void AddChild(TXMLPropNodeLink*);
	void AddAttr(TXMLPropAttrLink* pAttr);
	void SetValue(TXMLPropValueLink* pValue);
	bool MeetsCriteria(const char* name, const char* selectAttrValue, const char* selectAttrName) const;
	const TString& GetName() const;
	TXMLPropNodeLink* GetSibling();
	const TXMLPropNodeLink* GetSibling() const;
	const TXMLPropNodeLink* GetSibling(const char* name) const;
	TXMLPropNodeLink* GetChild();
	const TXMLPropNodeLink* GetChild() const;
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


};

#endif
