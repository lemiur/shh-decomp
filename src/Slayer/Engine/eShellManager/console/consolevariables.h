#ifndef CONSOLEVARIABLES_H
#define CONSOLEVARIABLES_H

#include "../../../Standard/StdString.h"
#include <float.h>
#include <limits.h>

struct cvar
{
	void (*OnChange)(void*);
	bool m_fPack;
	const char* m_description;

	cvar() : OnChange(0), m_fPack(false), m_description(0) {}
	virtual void getstring(TString* lpstrValue) const = 0;
	virtual void setstring(const TString& strValue) = 0;
	virtual const char* GetType() const;
};

template<class T>
struct cvar_type : public cvar
{
	T* m_lpLink;

	cvar_type(T* lpLink) : m_lpLink(lpLink) {}
	virtual void setstring(const TString& value);
};

struct cvfloat : public cvar_type<float>
{
	float m_rMin;
	float m_rMax;

	cvfloat(float* lprValue) : cvar_type<float>(lprValue), m_rMin(-FLT_MAX), m_rMax(FLT_MAX) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const;
};

struct cvint : public cvar_type<int>
{
	int m_iMin;
	int m_iMax;

	cvint(int* lpiValue) : cvar_type<int>(lpiValue), m_iMin(INT_MIN + 2), m_iMax(INT_MAX) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const;
};

struct cvbool : public cvar_type<bool>
{
	cvbool(bool* lpfValue) : cvar_type<bool>(lpfValue) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const;
};

struct cvstring : public cvar_type<TString>
{
	cvstring(TString* lpcValue) : cvar_type<TString>(lpcValue) {}
	virtual void setstring(const TString& strValue);
	virtual void getstring(TString* lpstrValue) const;
	virtual const char* GetType() const;
};

#endif
