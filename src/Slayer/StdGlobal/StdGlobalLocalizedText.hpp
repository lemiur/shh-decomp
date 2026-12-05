#ifndef STDGLOBALLOCALIZEDTEXT_HPP
#define STDGLOBALLOCALIZEDTEXT_HPP

namespace localization
{
	extern const unsigned short g_EmptyUnicodeString[1];

	inline TText::TText() : m_Value(0), m_ValuePersistent(0)
	{
	}

	inline bool TText::IsEmpty() const
	{
		return !m_Value || !m_Value[0];
	}

	inline int TText::Length() const
	{
		if (m_Value)
			return m_Value[0];
		else
			return 0;
	}

	inline const unsigned short* TText::UnicodeString() const
	{
		if (m_Value)
			return m_Value + 1;
		else
			return reinterpret_cast<const unsigned short*>(L"");
	}
}

#endif
