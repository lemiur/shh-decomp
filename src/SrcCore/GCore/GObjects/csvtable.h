#ifndef CSVTABLE_H
#define CSVTABLE_H

#include "StdStringTable.h"

struct TString;

struct TCSVStringTable
{
	TCSVStringTable();
	~TCSVStringTable();
	unsigned short Insert(const TString& source, bool toLowercase);
	unsigned short Insert(const char* source, bool toLowercase);
	int GetCompactedLength() const;
	void Compact(void* pDst);
	int Count();
	const char* Get(int index);
protected:
	TStrTable m_table; /* +0x000 */
}; // sizeof 0x58

#endif
