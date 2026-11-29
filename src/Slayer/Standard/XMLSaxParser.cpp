// XMLSaxParser.cpp -- SAX parsing for text held in memory.
#include "XMLSaxParser.h"
#include "StdTextReader.h"
#include "TXMLAttribute.h"
#include "TSaxNode.h"
#include <string.h>

// GLOBAL: SHH 0x11de5060
char xml::TEMP_BUF[xml::TEMP_BUF_SIZE];

const char* const xml::END_COMMENT = "-->";
const char EQUALS_CHAR = '=';
const char PARAN_CHAR = '"';
const char OPEN_TAG = '<';
const char CLOSE_TAG = '>';
















void xml::TInputReader::Reset() // FUNCTION: SHH 0x10caeb20
{
	m_pos = 0;
}

char xml::TInputReader::PeekChar() // FUNCTION: SHH 0x10caeb40
{
	int pos = GetPosition();
	char ch = ReadChar();
	SetPosition(pos);
	return ch;
}

char xml::TInputReader::ReadChar() // FUNCTION: SHH 0x10caeb70
{
	if (IsEOF())
		return 0;

	return m_buffer[m_pos++];
}

int xml::TInputReader::PeekString(char* buf, int maxLen) // FUNCTION: SHH 0x10caebc0
{
	int pos = GetPosition();
	int len = ReadString(buf, maxLen);
	SetPosition(pos);
	return len;
}

int xml::TInputReader::ReadString(char* buf, int maxLen) // FUNCTION: SHH 0x10caec00
{
	SkipSpaces();

	int len = 0;
	while (!IsEOF() && m_buffer[m_pos] != ' ' && (!maxLen || len < maxLen))
	{
		buf[len++] = m_buffer[m_pos++];
	}

	buf[len] = '\0';
	return len;
}
void xml::TInputReader::SkipSpaces() // FUNCTION: SHH 0x10caeca0
{

	while (!IsEOF() && (m_buffer[m_pos] == ' ' || m_buffer[m_pos] == '\t' || m_buffer[m_pos] == '\r' || m_buffer[m_pos] == '\n' || m_buffer[m_pos] == '\0'))
		++m_pos;
}

void xml::TInputReader::SkipOver(const char* str) // FUNCTION: SHH 0x10caed40
{
	const char* found = strstr(m_buffer + m_pos, str);
	if (found) m_pos += found + strlen(str) - (m_buffer + m_pos);
}


























inline xml::TTag::TTag() : m_type(Meta) // FUNCTION: SHH 0x10cb0500
{
}




bool xml::IsValidNameCharacter(char ch) // FUNCTION: SHH 0x10caedc0
{
	return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == ':' || ch == '_';
}

TString xml::ReadName(xml::TInputReader& reader) // STUB: SHH 0x10caee30 // The character and length locals occupy different stack slots.
{
	int bufLen = 0;
	char ch;
	while ((ch = reader.PeekChar()) != 0)
	{
		if (!IsValidNameCharacter(ch)) break;

		ch = reader.ReadChar();
		TEMP_BUF[bufLen++] = ch;
	}

	TEMP_BUF[bufLen] = '\0';
	return TString(static_cast<const char*>(TEMP_BUF));
}

TString xml::ReadAttrValue(xml::TInputReader& reader) // STUB: SHH 0x10caeec0 // The character and length locals occupy different stack slots across both assertions.
{
	reader.SkipSpaces();
	int bufLen;
	char ch = reader.ReadChar();
	ASSERTMSG(ch == EQUALS_CHAR, TString("XML Parser Error: Expected '=' but found '%c' instead.", ch));

	reader.SkipSpaces();
	ch = reader.ReadChar();
	ASSERTMSG(ch == PARAN_CHAR, TString("XML Parser Error: Expected '\"' but found '%c' instead.", ch));
	bufLen = 0;
	while ((ch = reader.ReadChar()) != PARAN_CHAR)
	{

		TEMP_BUF[bufLen++] = ch;
	}
	TEMP_BUF[bufLen] = '\0';
	return TString(static_cast<const char*>(TEMP_BUF));
}

TString xml::ReadValue(xml::TInputReader& reader) // FUNCTION: SHH 0x10caf0d0
{
	int len = 0;
	while (!reader.IsEOF())
	{
		if (reader.PeekChar() == '<') break;

		TEMP_BUF[len++] = reader.ReadChar();
	}

	TEMP_BUF[len] = '\0';
	return TString(static_cast<const char*>(TEMP_BUF));
}

bool xml::ParseAttr(xml::TNameValue& attr, xml::TInputReader& reader) // FUNCTION: SHH 0x10caf160
{
	reader.SkipSpaces();

	attr.m_name = ReadName(reader);
	if (attr.m_name.IsEmpty())
		return false;

	attr.m_value = ReadAttrValue(reader);
	return true;
}

bool xml::ParseTag(xml::TTag& tag, xml::TInputReader& reader, bool lookAhead) // FUNCTION: SHH 0x10caf250
{

	tag.m_type = TTag::Meta;
	tag.m_attrs.Clear();


	int pos = reader.GetPosition();

	reader.SkipSpaces();
	char ch = reader.ReadChar();

	while (ch != OPEN_TAG)
	{
		if (reader.IsEOF())
			return false;

		ch = reader.ReadChar();
	}

	ch = reader.PeekChar();


	if (ch == '?')
	{
		while ((ch = reader.ReadChar()) != CLOSE_TAG) {}

		tag.m_type = TTag::Meta;

		if (lookAhead)
			reader.SetPosition(pos);
		return true;
	}
	else if (ch == '!')
	{
		reader.SkipOver(END_COMMENT);

		tag.m_type = TTag::Meta;
		if (lookAhead)
			reader.SetPosition(pos);

		return true;
	}
	else if (ch == '/')
	{
		tag.m_type = TTag::Close;
		reader.ReadChar();
	}

	tag.m_name = ReadName(reader);

	if (tag.m_type != TTag::Close)
	{
		tag.m_type = TTag::Open;
		TNameValue attr;
		while (ParseAttr(attr, reader))
			tag.m_attrs.Add(attr);
	}
	reader.SkipSpaces();
	ch = reader.ReadChar();
	if (ch == '/')
	{ tag.m_type = TTag::OpenClose; reader.SkipSpaces(); ch = reader.ReadChar(); }
	ASSERTMSG(ch == CLOSE_TAG || reader.IsEOF(), TString("XML Parser Error: Expected close tag but found '%c' instead in buffer '%s' at pos '%d'.", ch, reader.GetBuffer(), reader.GetPosition()));

	if (lookAhead)
		reader.SetPosition(pos);

	return true;
}










bool xml::TSaxParserImpl::Parse(TSaxXMLHandlerInterface* eventHandler, TTextReader* textReader) // FUNCTION: SHH 0x10caf560
{
	return Parse(eventHandler, textReader->pBuffer, textReader->nBuffer);
}

bool xml::TSaxParserImpl::Parse(TSaxXMLHandlerInterface* eventHandler, const char* data, int len) // FUNCTION: SHH 0x10caf590
{
	TInputReader reader(data, len);

	eventHandler->Event_StartDocument();

	TTag tag;
	while (ParseTag(tag, reader, false))
		ParseNode(eventHandler, tag, reader);



	ASSERTMSG(m_elementStack.IsEmpty(), TString("XML Parser Error: Elements still on stack, last element not closed was '%s'", *m_elementStack.Back()));

	eventHandler->Event_EndDocument();

	return true;
}

void xml::TSaxParserImpl::ParseNode(TSaxXMLHandlerInterface* eventHandler, const xml::TTag& tag, xml::TInputReader& reader) // FUNCTION: SHH 0x10caf760
{
	switch (tag.m_type)
	{
	case TTag::Meta:
		break;


	case TTag::Open:
	case TTag::OpenClose:
		{
			TSaxNode node;

			TXMLLeafData data(0, *tag.m_name, *tag.m_name);
			TArray<TXMLAttribute> attrs;
			attrs.Reserve(tag.m_attrs.Length());


			for (int i = 0; i < tag.m_attrs.Length(); ++i)
			{
				const char* name = *tag.m_attrs[i].m_name;
				const char* attributeValue = *tag.m_attrs[i].m_value;
				attrs.Add(TXMLAttribute(0, name, name, attributeValue));
			}
			node.m_pData = &data;
			TSaxNameAttribMap attrMap;
			attrMap.m_dataMap = &attrs;
			node.m_pAttributes = &attrMap;
			eventHandler->Event_StartElement(node);

			TString value;
			if (tag.m_type == TTag::Open)
			{
				m_elementStack.Add(tag.m_name);

				TTag nextTag;
				if (ParseTag(nextTag, reader, true) && nextTag.m_type == TTag::Close)
				{

					ASSERTMSG(!StrICmp(*nextTag.m_name, *tag.m_name), TString("XML Parser Error: Expected close element named '%s' but found '%s'.", *tag.m_name, *nextTag.m_name));
					value = ReadValue(reader);
					if (!value.IsEmpty())
						eventHandler->Event_StringLiteral(value);
				}
			}


			else
				eventHandler->Event_EndElement(tag.m_name);

			break;

		}



	case TTag::Close:

		ASSERTMSG(!m_elementStack.IsEmpty(), TString("XML Parser Error: Close element found, but not expected."));
		ASSERTMSG(!StrICmp(*m_elementStack.Back(), *tag.m_name), TString("XML Parser Error: Expected close element named '%s' but found '%s'.", *m_elementStack.Back(), *tag.m_name));
		m_elementStack.Pop();
		eventHandler->Event_EndElement(tag.m_name);
		break;
	}
}

TSaxParserInterface* xml::CreateSaxParser() // FUNCTION: SHH 0x10cafe50
{
	return new TSaxParserImpl;
}

void xml::DestroySaxParser(TSaxParserInterface* pParser) // FUNCTION: SHH 0x10cafef0
{
	delete pParser;
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10cb0430 ??1TNameValue@xml@@QAE@XZ
// FUNCTION: SHH 0x10cb0490 ??1TTag@xml@@QAE@XZ
// FUNCTION: SHH 0x10cb0570 ??_GTSaxParserInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb05f0 ??_ETSaxParser@xml@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb0630 ??1TSaxParser@xml@@UAE@XZ
// FUNCTION: SHH 0x10cb0650 ??_GTSaxParserImpl@xml@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb10a0 ??_E?$TArray@UTXMLAttribute@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb10e0 ??_E?$TArray@UTNameValue@xml@@@@UAEPAXI@Z
// STUB: SHH 0x10cb06d0 ?Pop@?$TArray@UTString@@@@QAE?AUTString@@XZ // The shared TArray::Pop return and destruction sequence differs.
// STUB: SHH 0x10cb0790 ??1?$TArray@UTXMLAttribute@@@@UAE@XZ // The shared destructor uses different temporary slots for element destruction.
// FUNCTION: SHH 0x10cb08a0 ?OnHeapSwitch@?$TArray@UTXMLAttribute@@@@UAEXXZ
// STUB: SHH 0x10cb08e0 ?OnHeapReset@?$TArray@UTXMLAttribute@@@@UAEXXZ // The shared OnHeapReset uses different temporary slots for element destruction.
// STUB: SHH 0x10cb09c0 ?Add@?$TArray@UTXMLAttribute@@@@QAEHABUTXMLAttribute@@@Z // The shared Add has a different growth branch and copy-constructor sequence.
// FUNCTION: SHH 0x10cb0b40 ??0?$TArray@UTNameValue@xml@@@@QAE@XZ
// STUB: SHH 0x10cb0bc0 ??1?$TArray@UTNameValue@xml@@@@UAE@XZ // The shared destructor uses different temporary slots for element destruction.
// FUNCTION: SHH 0x10cb0cc0 ?Clear@?$TArray@UTNameValue@xml@@@@QAEXXZ
// FUNCTION: SHH 0x10cb0d50 ?OnHeapSwitch@?$TArray@UTNameValue@xml@@@@UAEXXZ
// STUB: SHH 0x10cb0d90 ?OnHeapReset@?$TArray@UTNameValue@xml@@@@UAEXXZ // The shared OnHeapReset uses different temporary slots for element destruction.
// STUB: SHH 0x10cb0e60 ?Add@?$TArray@UTNameValue@xml@@@@QAEHABUTNameValue@xml@@@Z // The shared Add has a different growth branch and copy sequence for name/value pairs.
// STUB: SHH 0x10cb1120 ?SetAllocLength@?$TArray@UTXMLAttribute@@@@QAEXH@Z // The shared SetAllocLength has a different resize and element lifetime sequence.
// FUNCTION: SHH 0x10cb1370 ?Expand@?$TArray@UTXMLAttribute@@@@AAEXH@Z
// FUNCTION: SHH 0x10cb1410 ?MoveToNewBuffer@?$TArray@UTXMLAttribute@@@@AAEXXZ
// FUNCTION: SHH 0x10cb1500 ?At@?$TArray@UTNameValue@xml@@@@QBEABUTNameValue@xml@@H@Z
// FUNCTION: SHH 0x10cb15f0 ?Expand@?$TArray@UTNameValue@xml@@@@AAEXH@Z
// FUNCTION: SHH 0x10cb1690 ?MoveToNewBuffer@?$TArray@UTNameValue@xml@@@@AAEXXZ
// FUNCTION: SHH 0x10cb1710 ??$Destroy@PAUTNameValue@xml@@@opt@@YAXPAUTNameValue@xml@@0@Z
// FUNCTION: SHH 0x10cb17c0 ?Erase@?$TArray@UTXMLAttribute@@@@QAEXPAUTXMLAttribute@@0@Z
// STUB: SHH 0x10cb18d0 ?Allocate@?$TArray@UTXMLAttribute@@@@CAPAUTXMLAttribute@@H@Z // The shared Allocate generates different size and allocator argument code.
// STUB: SHH 0x10cb1920 ?SetAllocLength@?$TArray@UTNameValue@xml@@@@QAEXH@Z // The shared SetAllocLength has a different resize and element lifetime sequence.
// STUB: SHH 0x10cb1a90 ?Allocate@?$TArray@UTNameValue@xml@@@@CAPAUTNameValue@xml@@H@Z // The shared Allocate generates different size and allocator argument code.
// FUNCTION: SHH 0x10cb1ae0 ??$UninitializedCopy@PAUTNameValue@xml@@PAU12@@opt@@YAXPAUTNameValue@xml@@00@Z
// FUNCTION: SHH 0x10cb1bc0 ?Erase@?$TArray@UTNameValue@xml@@@@QAEXPAUTNameValue@xml@@0@Z
// FUNCTION: SHH 0x10cb1cc0 ??$MoveOpt@PAUTNameValue@xml@@PAU12@@detail@opt@@YAXPAUTNameValue@xml@@00U?$IsPODTag@$0A@@01@@Z





