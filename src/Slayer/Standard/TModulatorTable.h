#ifndef TMODULATORTABLE_H
#define TMODULATORTABLE_H

#include "TModulator.h"

struct TVector;
struct TModulatorTableArchive;
// A modulator that looks its values up in a table of 64 entries instead of computing them each time.
struct TModulatorTable : public TModulator
{
protected:
	unsigned char m_LookupTable[64];
	char m_pszName[16];
public:
	TModulatorTable();

	virtual ~TModulatorTable();
	virtual float GetValue(float aTime);
	virtual void GetValueList(int count, float* list);
	virtual void GenerateTable() {}
	virtual void AppendKnot(int, float, float) {}
	virtual int GetKnotCount() { return 0; }
	virtual bool GetKnotPos(int, TVector&) { return false; }
	virtual void ClearKnots() {}
	virtual int GetType() { return 1; }
	virtual void SetProgramValue(float fValue);
	virtual bool SetName(const char* pszName);
	virtual bool SetName(TString);
	virtual const char* GetName();
	virtual bool IsName(const char* isname);
	virtual unsigned char GetTableEntry(int nIndex);
	virtual void CopyArchive(TModulatorTableArchive* pSrc);
	virtual bool Serialize(TArchive& aArchive);



};
// The name and table of a modulator in the form that is stored in files.
struct TModulatorTableArchive
{
	unsigned char m_LookupTable[64];
	char m_pszName[16];

	void Copy(TModulatorTable* pSrc);
	virtual bool Serialize(TArchive& aArchive);
};

TArchive& operator<<(TArchive& archive, TModulatorTableArchive& aModulatorTableArchive);
// Does nothing; a table has no program value.
inline void TModulatorTable::SetProgramValue(float fValue) // FUNCTION: SHH 0x100f6ee0
{
}
// Returns one raw table entry from 0 to 255. The index is not checked.
inline unsigned char TModulatorTable::GetTableEntry(int nIndex) // FUNCTION: SHH 0x100f6ef0
{
	return m_LookupTable[nIndex];
}

#endif
