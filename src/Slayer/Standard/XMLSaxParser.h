#ifndef XMLSAXPARSER_H
#define XMLSAXPARSER_H

#include "StdDynArray.hpp"
#include "TSaxXMLHandlerInterface.h"

namespace xml
{
	struct TSaxParser : public TSaxParserInterface
	{
		virtual bool Parse(TSaxXMLHandlerInterface*, const char*, int) { return false; } // FUNCTION: SHH 0x10cb05b0
		virtual bool Parse(TSaxXMLHandlerInterface*, TTextReader*) { return false; } // FUNCTION: SHH 0x10cb05d0
	protected:
		TSaxParser() {}
	};

	struct TInputReader
	{
		TInputReader(const char* buffer, int len) : m_buffer(buffer), m_len(len), m_pos(0) {}
		char PeekChar();
		char ReadChar();
		int PeekString(char* buf, int maxLen);
		int ReadString(char* buf, int maxLen);
		void SkipSpaces();
		void SkipOver(const char* str);
		void SetPosition(int pos) { m_pos = pos; }
		int GetPosition() const { return m_pos; }
		void Reset();
		bool IsEOF() const { return m_pos >= m_len; }
		const char* GetBuffer() const { return m_buffer; }

	private:
		const char* m_buffer;
		int m_len;
		int m_pos;
	};

	struct TNameValue
	{
		TString m_name;
		TString m_value;
	};

	struct TTag
	{
		enum Type
		{
			Meta,
			Open,
			OpenClose,
			Close
		};

		TTag();
		Type m_type;
		TString m_name;
		TArray<TNameValue> m_attrs;
	};

	struct TSaxParserImpl : public TSaxParser
	{
		TSaxParserImpl() {}
		virtual bool Parse(TSaxXMLHandlerInterface* eventHandler, TTextReader* textReader);
		virtual bool Parse(TSaxXMLHandlerInterface* eventHandler, const char* data, int len);
		void ParseNode(TSaxXMLHandlerInterface* eventHandler, const TTag& tag, TInputReader& reader);

		TArray<TString> m_elementStack;
	};

	enum { TEMP_BUF_SIZE = 512 };
	extern char TEMP_BUF[TEMP_BUF_SIZE];
	extern const char* const END_COMMENT;

	bool IsValidNameCharacter(char ch);
	TString ReadName(TInputReader& reader);
	TString ReadAttrValue(TInputReader& reader);
	TString ReadValue(TInputReader& reader);
	bool ParseAttr(TNameValue& attr, TInputReader& reader);
	bool ParseTag(TTag& tag, TInputReader& reader, bool lookAhead);
}

#endif

