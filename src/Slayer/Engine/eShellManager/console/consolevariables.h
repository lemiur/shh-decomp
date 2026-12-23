#ifndef CONSOLEVARIABLES_H
#define CONSOLEVARIABLES_H

#include "../../../Standard/StdString.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdColor.h"
#include "../../../StdGlobal/EGlobalConsoleInterface.h"
#include <limits.h>
// A setting that can be read and changed as text. m_fPack marks it for saving to vars_pc.cfg.
struct cvar
{
	void (*OnChange)(void*);
	bool m_fPack;
	const char* m_description;

	cvar() : OnChange(0), m_fPack(false), m_description(0) {}
	virtual void getstring(TString* lpstrValue) const = 0;
	virtual void setstring(const TString& strValue) = 0;
	virtual const char* GetType() const { return "unknown"; } // FUNCTION: SHH 0x10f58890
};
// A setting that is linked to a value of type T somewhere in the game; it does not own that value.
template<class T>
struct cvar_type : public cvar
{
	T* m_lpLink;

	cvar_type(T* lpLink) : m_lpLink(lpLink) {}
	virtual void setstring(const TString& value);
};
// A float setting. The limits m_rMin and m_rMax are stored but not enforced.
struct cvfloat : public cvar_type<float>
{
	float m_rMin;
	float m_rMax;

	cvfloat(float* lprValue) : cvar_type<float>(lprValue), m_rMin(-1e38f), m_rMax(1e38f) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const { return "number"; } // FUNCTION: SHH 0x10f58e00
};
// An integer setting. The limits m_iMin and m_iMax are stored but not enforced.
struct cvint : public cvar_type<int>
{
	int m_iMin;
	int m_iMax;

	cvint(int* lpiValue) : cvar_type<int>(lpiValue), m_iMin(INT_MIN + 2), m_iMax(INT_MAX) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const { return "number"; } // FUNCTION: SHH 0x10f58f50
};
// A bool setting, written as true or false; a number above 0 also counts as true.
struct cvbool : public cvar_type<bool>
{
	cvbool(bool* lpfValue) : cvar_type<bool>(lpfValue) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const { return "boolean"; } // FUNCTION: SHH 0x10f58a70
};
// Tells the console that the value was set, and calls OnChange with a pointer to the value.
template<class T>
inline void cvar_type<T>::setstring(const TString&)
{
	if (g_lpConsole)
		g_lpConsole->OnVariableChange(this);
	if (OnChange)
		OnChange(m_lpLink);
}
#include "../../../Standard/StdSimple.h"
#include "../../../Standard/StdMathTrig.h"
inline void cvfloat::setstring(const TString& strValue) { // FUNCTION: SHH 0x10f58bd0
	ASSERT(m_lpLink);
	*m_lpLink = AToF(*strValue);


	float value = *m_lpLink;
	if (MAbs(value) > 1e12f)
	{
		Abort(TErrorString("You have a vars.cfg console value of '%s', which is beyond reasonability!  It is likely corrupted, please delete.", *strValue));
	}
	cvar_type<float>::setstring(strValue);
}

// Writes the value as text with six decimals.
inline void cvfloat::getstring(TString* lpstrValue) const { // FUNCTION: SHH 0x10f58d80
	ASSERT(m_lpLink);
	lpstrValue->Set("%f", *m_lpLink);
}















// Sets the value from text. Text that is not a number gives 0, and the limits are not checked.
inline void cvint::setstring(const TString& strValue) // FUNCTION: SHH 0x10f58e20
{
	ASSERT(m_lpLink);
	*m_lpLink = AToI(*strValue);
	cvar_type<int>::setstring(strValue);
}
// Writes the value as decimal text.
inline void cvint::getstring(TString* lpstrValue) const // FUNCTION: SHH 0x10f58ee0
{
	ASSERT(m_lpLink);
	lpstrValue->Set("%d", *m_lpLink);
}










// Sets the value from text: "true", "false" or a number, where only numbers above 0 count as true.
inline void cvbool::setstring(const TString& strValue) // FUNCTION: SHH 0x10f588b0
{
	ASSERT(m_lpLink);
	if (!StrICmp(*strValue, "true"))
		*m_lpLink = true;
	else if (!StrICmp(*strValue, "false"))
		*m_lpLink = false;
	else
		*m_lpLink = AToI(*strValue) > 0;
	cvar_type<bool>::setstring(strValue);
}







// Writes "true" or "false".
inline void cvbool::getstring(TString* lpstrValue) const // FUNCTION: SHH 0x10f589e0
{
	ASSERT(m_lpLink);
	lpstrValue->Set("%s", *m_lpLink ? "true" : "false");
}


// A text setting.
struct cvstring : public cvar_type<TString>
{
	cvstring(TString* lpcValue) : cvar_type<TString>(lpcValue) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const { return "string"; } // FUNCTION: SHH 0x10f58bb0
};
// Replaces the text.
inline void cvstring::setstring(const TString& strValue) // FUNCTION: SHH 0x10f58a90
{
	ASSERT(m_lpLink);
	*m_lpLink = strValue;
	cvar_type<TString>::setstring(strValue);
}
// Copies the text to lpstrValue.
inline void cvstring::getstring(TString* lpstrValue) const // FUNCTION: SHH 0x10f58b40
{
	ASSERT(m_lpLink);
	*lpstrValue = *m_lpLink;
}




// A color setting, given as r,g,b or r,g,b,a with components from 0 to 255.
struct cvcolor : public cvar_type<TColor>
{
	cvcolor(TColor* lpstrValue) : cvar_type<TColor>(lpstrValue) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const { return "color"; } // FUNCTION: SHH 0x10f59550
};
inline void cvcolor::setstring(const TString& strValue) { // FUNCTION: SHH 0x10f58f70
	ASSERT(m_lpLink);

	char pszBuffer[4];

	int nCurrentPos = 0;


	while (strValue[nCurrentPos] == ' ')
		nCurrentPos++;
	if (nCurrentPos < strValue.Length())
	{
		TString strSub = strValue.Mid(nCurrentPos, strValue.Length() - nCurrentPos);

		int nDelimiter = strSub.InStr(",");
		if (nDelimiter > 0)
		{
			// R36: The original assumes that each component fits the four-byte buffer.
			MemSet(pszBuffer, 0, sizeof(pszBuffer));
			MemCpy(pszBuffer, *strSub, nDelimiter);

			m_lpLink->r = MMin(static_cast<unsigned char>(UCHAR_MAX), static_cast<unsigned char>(AToI(pszBuffer)));


			nCurrentPos += nDelimiter + 1;

			strSub = strValue.Right(strValue.Length() - nCurrentPos);
			nDelimiter = strSub.InStr(",");
			if (nDelimiter > 0)
			{
				MemSet(pszBuffer, 0, sizeof(pszBuffer));
				MemCpy(pszBuffer, *strSub, nDelimiter);

				m_lpLink->g = MMin(static_cast<unsigned char>(UCHAR_MAX), static_cast<unsigned char>(AToI(pszBuffer)));


				nCurrentPos += nDelimiter + 1;

				strSub = strValue.Right(strValue.Length() - nCurrentPos);
				nDelimiter = strSub.InStr(",");
				if (nDelimiter > 0)
				{
					MemSet(pszBuffer, 0, sizeof(pszBuffer));
					MemCpy(pszBuffer, *strSub, nDelimiter);
					// The original parses strSub directly after copying the blue component.
					m_lpLink->b = MMin(static_cast<unsigned char>(UCHAR_MAX), static_cast<unsigned char>(AToI(*strSub)));

					nCurrentPos += nDelimiter + 1;
					strSub = strValue.Right(strValue.Length() - nCurrentPos);

					m_lpLink->a = MMin(static_cast<unsigned char>(UCHAR_MAX), static_cast<unsigned char>(AToI(*strSub)));
				}
				else					// The original parses strSub directly after copying the blue component.
					m_lpLink->b = MMin(static_cast<unsigned char>(UCHAR_MAX), static_cast<unsigned char>(AToI(*strSub)));
			}
		}
	}
	cvar_type<TColor>::setstring(strValue);
}



// Writes the color as "r,g,b". Alpha is left out, so it is not saved with the other variables.
inline void cvcolor::getstring(TString* lpstrValue) const // FUNCTION: SHH 0x10f594b0
{
	ASSERT(m_lpLink);
	if (lpstrValue)
	{
		lpstrValue->Set("%d,%d,%d", m_lpLink->r, m_lpLink->g, m_lpLink->b);
	}
}

#endif
