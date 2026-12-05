#ifndef STDIDSTRING_HPP
#define STDIDSTRING_HPP

struct TString;
struct TArchive;
struct TIDString {
	struct string_literal_initialization_helper; // used before its definition
private:
	friend TIDString TIDStringLiteral(const char* stringLiteral);
	friend TIDString TIDStringLiteralCaseSensitive(const char* stringLiteral);
	TIDString(const char* stringLiteral, TIDString::string_literal_initialization_helper); // stdidstring.cpp:342
public:
	explicit TIDString(const TString& s); // stdidstring.cpp:435
	explicit TIDString(const char* s); // stdidstring.cpp:398
	TIDString(); // stdidstring.cpp:360
	~TIDString(); // stdidstring.cpp:444
	bool IsEmpty() const { return m_CRC_1 == 0 && m_CRC_2 == 0; } // stdidstring.hpp:20
	TArchive& Serialize(TArchive& a); // stdidstring.cpp:494
	TIDString& operator=(const TIDString& otherString); // stdidstring.cpp:538
	TString ToString() const; // stdidstring.cpp:454
	const char* ToCharPtr() const; // stdidstring.cpp:460
	static void FreeStringRegistry(); // stdidstring.cpp:467
	static void OnMapUnload(); // stdidstring.cpp:478
	unsigned __int64 ToUlong() const; // stdidstring.hpp:35
	struct string_literal_initialization_helper {
		unsigned __int64 operator()(const char* str); // stdidstring.cpp:308
	}; // sizeof 0x1
	struct case_sensitive_literal_helper : public TIDString::string_literal_initialization_helper /* +0x0 */ {
		unsigned __int64 operator()(const char* str); // stdidstring.cpp:313
	}; // sizeof 0x1
private:
	unsigned int m_CRC_1; /* +0x000 */
	unsigned int m_CRC_2; /* +0x004 */
	const char* m_Str; /* +0x008 */
}; // sizeof 0xC

inline unsigned __int64 TIDString::ToUlong() const
{
	return ((static_cast<unsigned __int64>(m_CRC_1) << 32) | m_CRC_2) & 0x7fffffff;
}

inline bool operator==(const TIDString& lhs, const TIDString& rhs) // FUNCTION: SHH 0x1009a4b0
{
	return lhs.ToUlong() == rhs.ToUlong();
}

inline bool operator!=(const TIDString& lhs, const TIDString& rhs)
{
	return lhs.ToUlong() != rhs.ToUlong();
}

inline bool operator<(const TIDString& lhs, const TIDString& rhs) // FUNCTION: SHH 0x10ef8dd0
{
	return lhs.ToUlong() < rhs.ToUlong();
}

void ShutdownIDStringsDebugTable();
TIDString TIDStringLiteral(const char* stringLiteral);
TIDString TIDStringLiteralCaseSensitive(const char* stringLiteral);
TArchive& operator<<(TArchive& a, TIDString& id);

#endif
