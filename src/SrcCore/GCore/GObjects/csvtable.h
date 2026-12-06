#ifndef CSVTABLE_H
#define CSVTABLE_H

#include "StdStringTable.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TString;
struct TTextReaderParams;
struct TTextReader;











struct TCSVTable
{
	TCSVTable() { pTableFile = 0; }
	~TCSVTable();
	bool LoadTable(const TString& filename);
	bool ReadRow(TArray<const char*>& dString);
	bool SeekTo(const char* marker);

	unsigned int GetLineNumber() { return row - 1; }
	void Reset() { row = 0; }
	void SetLineNumber(const unsigned int);
	static void GetReaderParams(TTextReaderParams& output);
private:
	unsigned int row; /* +0x000 */
	TResource<TTextReader> pTableFile; /* +0x004 */
}; // sizeof 0x8















struct TCSVStringTable
{
	TCSVStringTable();
	~TCSVStringTable();
	unsigned short Insert(const TString& source, bool toLowercase);
	unsigned short Insert(const char* source, bool toLowercase);
	int GetCompactedLength() const;
	void Compact(void* pDst);

	int Count() { return m_table.StringCount(); }

	const char* Get(int index) { return m_table[index]; }
protected:
	TStrTable m_table; /* +0x000 */
}; // sizeof 0x58

#endif
