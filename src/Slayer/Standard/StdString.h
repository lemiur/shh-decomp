#ifndef STDSTRING_H
#define STDSTRING_H

#include "StdMem_Helper.h"
#include "StdStrHashNode.h"

template <class T> struct TArray;

struct TArchive;
struct TString {
	friend TArchive& operator<<(TArchive& archive, TString& string); // it serializes pData in place
	struct static_initialization_helper; // used before its definition
protected:
	public: TString(); // stdstring.cpp:298
 protected:
public:
	TString(const TString& ws); // stdstring.cpp:444
	TString(const char* cs); // stdstring.cpp:345
	explicit TString(const unsigned short* cs); // stdstring.cpp:354; explicit, so THashString<TString,N>::Find can return 0
	TString(int len, const unsigned short* cs); // stdstring.cpp:383
	TString(int len, const char* cs); // stdstring.cpp:420
	explicit TString(char* fmt, ...); // stdstring.cpp:467
	protected: TString(TString::static_initialization_helper); // stdstring.cpp:310
 public:
	~TString(); // stdstring.cpp:449
	TString& SetLength(int _len); // stdstring.cpp:853
	TString& SetSimple(const char* cs); // stdstring.cpp:372
	TString& Set(const char* fmt, ...); // stdstring.cpp:508
	TString& Append(const TString& string); // stdstring.cpp:880
	TString& Append(char ch); // stdstring.cpp:901
	TString& SetToChar(char ch, int count); // stdstring.cpp:924
	void Empty(); // stdstring.cpp:945
	TString Left(int count) const; // stdstring.cpp:957
	TString Mid(int index, int count) const; // stdstring.cpp:963
	TString Right(int count) const; // stdstring.cpp:970
	TString Caps() const; // stdstring.cpp:976
	const char* operator*() const { return GetBufPtr(); }
	TString& operator=(const TString& src); // stdstring.cpp:983
	TString& operator=(const char* pSrc); // stdstring.cpp:990
	TString operator+(const TString& str) const; // stdstring.cpp:996
	TString& operator+=(const TString& str); // stdstring.cpp:1003
	TString& operator+=(char ch); // stdstring.cpp:1009
	bool operator>(const TString& str) const; // stdstring.cpp:1015
	bool operator<(const TString& str) const; // stdstring.cpp:1020
	bool operator>=(const TString& str) const; // stdstring.cpp:1025
	bool operator<=(const TString& str) const; // stdstring.cpp:1030
	bool operator==(const char* pSrc) const; // stdstring.cpp:1035
	bool operator==(const TString&) const;
	bool operator!=(const char* pSrc) const; // stdstring.cpp:1040
	bool operator!=(const TString&) const;
	void ToUpper(); // stdstring.cpp:1045
	void ToLower(); // stdstring.cpp:1076
	unsigned short* UnicodeString(unsigned short* result, int maxResultSize) const; // stdstring.cpp:31
	bool IsInt() const; // stdstring.cpp:1107
	int ToInt() const; // stdstring.cpp:1126
	float ToFloat() const; // stdstring.cpp:1131
	TString FromHexDump() const; // stdstring.cpp:1137
	TString ToHexDump() const; // stdstring.cpp:1191
	const char* GetBufPtr() const { return pData; }
	int Length() const; // stdstring.cpp:1916
	bool IsEmpty() const { return GetBufPtr() == 0 || Length() == 0; } // FUNCTION: SHH 0x1009b240
	const char& operator[](int idx) const { return GetBufPtr()[idx]; } // stdstring.h:144 // FUNCTION: SHH 0x1009a560
	char GetLastChar() const; // stdstring.h:145
	const char* GetSubStr(int startPos) const { return GetBufPtr() + startPos; } // stdstring.h:147 // FUNCTION: SHH 0x1009a570
	bool Contains(char ch) const { const char* pBuf = GetBufPtr(); for (int i = 0, length = Length(); i < length; i++) if (pBuf[i] == ch) return true; return false; } // stdstring.h:148 // FUNCTION: SHH 0x1009b260
	int InStr(const char* pSrc) const; // stdstring.h:149
	void GetDelimited(TArray<TString>& dList, char delimiter, bool keepEmptyStrings) const; // stdstring.cpp:614
	void GetMultiDelimited(TArray<TString>& dList, int nDelimiters, char* delimiters, bool keepEmptyStrings) const; // stdstring.cpp:660
	void RemoveCharacter(char ch); // stdstring.cpp:715
	void ReplaceCharacter(char from, char to); // stdstring.cpp:757
	void ReplaceSingleCharacter(int idx, char newChar); // stdstring.cpp:806
	int GenerateHashIndex(); // stdstring.cpp:829
	unsigned int GetBetterHash() const; // stdstring.cpp:842
	static unsigned int GetBetterHash(const char* str); // stdstring.cpp:844
	void Path_StripExt(); // stdstring.cpp:1244
	void Path_StripPath(); // stdstring.cpp:1257
	void Path_StripName(); // stdstring.cpp:1274
	void Path_GetFullName(); // stdstring.cpp:1291
	void Path_GetName(); // stdstring.cpp:1298
	void Path_GetExt(); // stdstring.cpp:1308
	void Path_GetPath(); // stdstring.cpp:1315
	void Path_GetFolderPath(); // stdstring.cpp:1322
	void Path_Split(TString* pDstPath, TString* pDstName, TString* pDstExt) const; // stdstring.cpp:1329
	void Path_ReplaceExtension(const TString& newExt); // stdstring.cpp:1341
	bool Path_ContainsExtension() const; // stdstring.cpp:1475
	TString Res_GetName() const; // stdstring.cpp:1488
	TString Res_GetFile() const; // stdstring.cpp:1501
	void ToBufferCap(char* pDst, int bufferSize) const; // stdstring.cpp:1515
	void ToBuffer(char* pDst, int bufferSize) const; // stdstring.cpp:1521
	int FindNext(const TString& searchStr, unsigned int startPos, bool bCaseSensitive) const; // stdstring.cpp:1350
	unsigned int ReplaceAll(const TString& searchStr, const TString& replaceStr, bool bCaseSensitive); // stdstring.cpp:1368
	void Remove(const unsigned int pos, const unsigned int numChars); // stdstring.cpp:1413
	void Insert(const unsigned int& pos, const TString& str); // stdstring.cpp:1449
private:
	const char* pData; /* +0x000 */
	void IndicateUse() const; // stdstring.cpp:1922
	void Register(const char* str); // stdstring.cpp:1928
	void AddRef(); // stdstring.cpp:1939
	void Unregister(); // stdstring.cpp:1947
public:
	struct static_initialization_helper {
	}; // sizeof 0x1
}; // sizeof 0x4

struct TString;
// A TString for static storage: it starts as the shared empty string without registering one. PC only (the
// X360 PDB does not have it); its home is not known.
struct TXString : public TString {
	TXString();
	TXString(const TString& string);
	TString& operator=(const char* pSrc);
	TString& operator=(const TString& src);
};

struct TArchive;
inline int TString::InStr(const char* pSrc) const
{
	const char* pStr = GetBufPtr();
	const char* pFound = StrStr(pStr, pSrc);
	if (pFound)
		return pFound - pStr;
	else
		return -1;
}
// Compares pointers, because equal strings share one copy. Two empty strings are equal at any address.
inline bool TString::operator==(const TString& str) const
{
	const char* pBuf = GetBufPtr();
	const char* pSrc = str.GetBufPtr();
	if (pBuf == pSrc)
		return true;
	if (!*pBuf && !*pSrc)
		return true;
	return false;
}
// Returns true if the two strings have different text; case matters.
inline bool TString::operator!=(const TString& str) const
{
	return !(*this == str);
}

TArchive& operator<<(TArchive& archive, TString& string); // stdstring.cpp:1527
TArchive& operator<<(TArchive& archive, TString*& string); // stdstring.cpp:1563

int VSPrintf(char* buffer, const char* format, void* argList); // stdstring.cpp:88
char* FToA(float f, char* result, int precision); // stdstring.cpp:94
float AToF(const char* data); // stdstring.cpp:135
int AToI(const char* data); // stdstring.cpp:256

// Helpers on plain character arrays.
struct TOpCharArray {
	static int GetDelimited_Count(const char* pInput, const char* pDelimiters); // stdstring.cpp:1712
	static bool GetDelimited_Value(char* pDst, const char*& pSrc, const char* pDelimiters, int maxLen); // stdstring.cpp:1734
	static bool IsInt(const char* data); // stdstring.cpp:1770
	static int RemoveCharacter(char* buffer, char characterToRemove); // stdstring.cpp:1789
	static int GetCommaDelimitedNumberArray(const char* pInput, int* dDst, int maxDst); // stdstring.cpp:1815
	static int GetCommaDelimitedFloatArray(const char* pInput, float* dDst, int maxDst); // stdstring.cpp:1840
	static void ToLower(char* buffer); // stdstring.cpp:1865
	static float ToFloat(const char* buffer); // stdstring.cpp:1876
	static unsigned int SimpleHash(const char* buffer); // stdstring.cpp:1883
	static unsigned int SimpleHashI(const char* buffer); // stdstring.cpp:1900
};
// A temporary message for asserts and logs, in a shared static buffer of 2048 bytes. A format can overrun it.
class TErrorString {
	char* m_pBuffer; /* +0x000 */
	void PushStringMemory(); // stdstring.cpp:1964
	void PopStringMemory(); // stdstring.cpp:1977
	void Copy(const char* string, int len); // stdstring.cpp:1985
public:
	TErrorString(const TString& string) { PushStringMemory(); Copy(string.GetBufPtr(), StrLen(string.GetBufPtr())); }
	TErrorString(const char* string) { PushStringMemory(); Copy(string, StrLen(string)); }
	TErrorString(int len, const char* string) { PushStringMemory(); Copy(string, len); }
	TErrorString(char* fmt, ...); // stdstring.cpp:1996
private:
	TErrorString();
public:
	~TErrorString() { PopStringMemory(); }
	const char* GetBuffer() const { return m_pBuffer; }
}; // sizeof 0x4
// Compares two strings, ignoring upper and lower case.
inline bool EqualsI(const TString& str1, const TString& str2) // FUNCTION: SHH 0x10f40200
{
	return StrICmp(str1.GetBufPtr(), str2.GetBufPtr()) == 0;
}
// Compares two plain character strings, ignoring upper and lower case; neither may be null.
inline bool EqualsI(const char* str1, const char* str2)
{
	return StrICmp(str1, str2) == 0;
}
// Returns the last character. The string must not be empty.
inline char TString::GetLastChar() const
{
	return GetBufPtr()[Length() - 1];
}

#endif
