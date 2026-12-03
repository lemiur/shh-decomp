#ifndef STDGLOBALLOCALIZEDTEXT_H
#define STDGLOBALLOCALIZEDTEXT_H

#include "../Standard/StdContainerManager.h"
#include "../Standard/StdString.h"

namespace localization
{
	struct TTextModified;

	struct TText : public TStdContainerManaged
	{
		TText();

	protected:
		TText(unsigned short* value);
		friend struct TTextTable;

	private:
		TText(const TTextModified&);

	public:
		virtual ~TText() {}
		bool IsEmpty() const;
		void Clear();
		int Length() const;
		const unsigned short* UnicodeString() const;
		TString ASCIIString() const;
		virtual void OnHeapSwitch();
		virtual void OnHeapReset();

	protected:
		unsigned short* m_Value;
		unsigned short* m_ValuePersistent;
	};

	struct TTextModified : public TText
	{
		TTextModified() {}
		TTextModified(const TText& copy);

	private:
		TTextModified(const unsigned short* value, int length);

	public:
		virtual ~TTextModified();
		virtual void Clear();
		void AppendText(const TText& textToAppend);
		void AppendText(const char* textToAppend);
		void Remove(int startIndex, int numCharacters);
		void Trim(int lastChar);
		void ReplaceCharacterWithString(char characterToReplace, const char* stringToInsert);
		void ReplaceCharacterWithString(char characterToReplace, const TString& stringToInsert);

	private:
		void SetValue(const unsigned short* value, int length);
	};
}

#include "StdGlobalLocalizedText.hpp"

#endif
