#ifndef TXMLPROPERTYFORMATTER_H
#define TXMLPROPERTYFORMATTER_H

#include "TXMLPropertyTextStream.h"
#include "TXMLPropertyBinaryStream.h"
#include "StdAssert.h"
struct TXMLPropertyFormatter
{
	enum TFormat
	{
		FORMAT_TextRead,
		FORMAT_TextWrite,
		FORMAT_BinaryRead,
		FORMAT_BinaryWrite
	};

	TXMLPropertyFormatter(bool bReading);
	TXMLPropertyFormatter(TArchive& archive);

	bool XML_IsReading() const { return m_format == FORMAT_TextRead || m_format == FORMAT_BinaryRead; }
	bool XML_IsBinary() const { return m_format == FORMAT_BinaryRead || m_format == FORMAT_BinaryWrite; }
	bool XML_ChildValueExists(const char* elementName);

	template <class T> bool XML_Attr(const char* name, T& value);
	template <class T> bool XML_EnumAttr(const char* name, T& value, const char* const* names);
	template <class T> void XML_Element(const char* name, T& value, const char* attrName = 0, const char* attrValue = "id");
	template <class T> void XML_ChildValue(const char* name, T& value);
	template <class T> void XML_ChildValueList(const char* name, TArray<T>& values);
	template <class T> void XML_ElementList(const char* name, TArray<T>& values, int limit = 0x7fffffff);
	template <class T> void XML_ElementList(const char* name, TArray<T>& values, const T& value, const int limit = 0x7fffffff);
	template <class T> void XML_ElementList(const char* name, T* values, int& count, int limit);
	template <class T, class Factory>
	void XML_ElementInstanceList(const Factory& factory, TArray<T*>& items, int limit);

private:
	friend struct TXMLPropertyArchiveHandler;
	template <class T> void Serialize(const char* rootName, T& data, TArchive& archive);
	template <class T> void Deserialize(const char* rootName, T& data, const TXMLPropNodeLink* pRoot);
	TFormat m_format;
	TXMLPropertyTextStreamReader m_textReader;
	TXMLPropertyBinaryStreamReader m_binaryReader;
	TXMLPropertyTextStreamWriter m_textWriter;
	TXMLPropertyBinaryStreamWriter m_binaryWriter;
};





static void ValidateName(const char* name)
{
	for (int i = 0, length = StrLen(name); i < length; ++i)
		if (name[i] == ' ' || name[i] == '\t')
		{
			ASSERTMSG(FALSE, TString("Invalid XML element/attribute name '%s'", name));
			break;
		}
}

inline TXMLPropertyFormatter::TXMLPropertyFormatter(bool bReading)
	: m_format(bReading ? FORMAT_TextRead : FORMAT_TextWrite),
	  m_binaryReader(0), m_binaryWriter(0)
{
}

#endif
