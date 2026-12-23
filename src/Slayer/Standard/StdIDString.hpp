#ifndef STDIDSTRING_HPP
#define STDIDSTRING_HPP

struct TString;
struct TArchive;

// The legacy ID mask discards the upper word and the high bit of the lower word.
inline unsigned __int64 ConvertToCRC64(unsigned int crc1, unsigned int crc2) // FUNCTION: SHH 0x100cc110
{
	return ((static_cast<unsigned __int64>(crc1) << 32) | crc2) & 0x7fffffff;
}
// A name that is compared by a checksum of its text, which is as fast as comparing numbers. Case is ignored.
struct TIDString {
	struct string_literal_initialization_helper; // used before its definition
private:
	friend TIDString TIDStringLiteral(const char* stringLiteral);
	friend TIDString TIDStringLiteralCaseSensitive(const char* stringLiteral);
	friend bool operator==(const TIDString& lhs, const TIDString& rhs);
	friend bool operator!=(const TIDString& lhs, const TIDString& rhs);
	friend bool operator<(const TIDString& l, const TIDString& r);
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
// Returns the part of the checksum that identifies the string, its lowest 31 bits.
inline unsigned __int64 TIDString::ToUlong() const
{
	return ConvertToCRC64(m_CRC_1, m_CRC_2);
}

// The comparisons combine the CRCs themselves: retail builds their left operand high word first, which a nested
// ToUlong() expansion does not.
// Returns true when the lowest 31 bits of both checksums are equal; upper and lower case make no difference.
inline bool operator==(const TIDString& lhs, const TIDString& rhs) // FUNCTION: SHH 0x1009a4b0
{
	return ConvertToCRC64(lhs.m_CRC_1, lhs.m_CRC_2) == ConvertToCRC64(rhs.m_CRC_1, rhs.m_CRC_2);
}
// Returns true when the checksums differ, which means that the texts are different.
inline bool operator!=(const TIDString& lhs, const TIDString& rhs)
{
	return ConvertToCRC64(lhs.m_CRC_1, lhs.m_CRC_2) != ConvertToCRC64(rhs.m_CRC_1, rhs.m_CRC_2);
}
// Gives IDs an order for sorted lists: by checksum, not by alphabet.
inline bool operator<(const TIDString& l, const TIDString& r) // FUNCTION: SHH 0x10ef8dd0
{
	return ConvertToCRC64(l.m_CRC_1, l.m_CRC_2) < ConvertToCRC64(r.m_CRC_1, r.m_CRC_2);
}

void ShutdownIDStringsDebugTable();
TIDString TIDStringLiteral(const char* stringLiteral);
TIDString TIDStringLiteralCaseSensitive(const char* stringLiteral);
TArchive& operator<<(TArchive& a, TIDString& id);

#endif
