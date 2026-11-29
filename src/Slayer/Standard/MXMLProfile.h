#ifndef MXMLPROFILE_H
#define MXMLPROFILE_H

#include "MXML.h"

class MXMLProfile : public MXML 
{
	CXMLTree* m_pBranch;
	TString m_strFilename;
protected:
	bool m_bDebug;
	bool m_bSettingsCreated;
	void ByteToHex(char* hex, unsigned char value);
	unsigned char HexToByte(const char* hex);
	void SetGeneralBranch();
public:
	MXMLProfile();
	virtual ~MXMLProfile();
	virtual bool Open(const char* pszFilename);
	virtual bool Commit(const char* pszComment);
	virtual bool SaveAs(const char* pszFilename, const char* pszComment);
	virtual void Debug(bool bDebug) { m_bDebug = bDebug; } // FUNCTION: SHH 0x101049d0
	virtual int BranchCount();
	virtual void DeleteSection(const char* pszBranch, const char* pszSection);
	virtual bool DeleteSection(const char* pszSection);
	virtual TString GetBranchName(int nBranchIndex);
	virtual bool ChooseBranch(int nBranchIndex);
	virtual bool ChooseBranch(const char* pszBranchName, bool bCreate);
	virtual CXMLTree* GetKey(const char* pszSection, const char* pszEntry);
	virtual CXMLTree* CreateKey(const char* pszSection, const char* pszEntry);
	virtual CXMLTree* GetEntry(const char* pszSection, const char* pszEntry, bool bCreate);
	virtual CXMLTree* GetEntry(const char* pszBranch, const char* pszSection, const char* pszEntry, bool bCreate);
	virtual bool HasSection(const char* pszSection);
	virtual bool GetBool(const char* pszSection, const char* pszEntry, bool bDefault);
	virtual bool GetBool(const char* pszBranch, const char* pszSection, const char* pszEntry, bool bDefault);
	virtual void WriteBool(const char* pszSection, const char* pszEntry, bool bValue);
	virtual void WriteBool(const char* pszBranch, const char* pszSection, const char* pszEntry, bool bValue);
	virtual int GetInt(const char* pszSection, const char* pszEntry, int nDefault);
	virtual int GetInt(const char* pszBranch, const char* pszSection, const char* pszEntry, int nDefault);
	virtual void WriteInt(const char* pszSection, const char* pszEntry, int nValue);
	virtual void WriteInt(const char* pszBranch, const char* pszSection, const char* pszEntry, int nValue);
	virtual TString GetString(const char* pszSection, const char* pszEntry, const char* pszDefault);
	virtual TString GetString(const char* pszBranch, const char* pszSection, const char* pszEntry, const char* pszDefault);
	virtual void WriteString(const char* pszSection, const char* pszEntry, const char* pszValue);
	virtual void WriteString(const char* pszBranch, const char* pszSection, const char* pszEntry, const char* pszValue);
	virtual float GetFloat(const char* pszSection, const char* pszEntry, float fDefault);
	virtual float GetFloat(const char* pszBranch, const char* pszSection, const char* pszEntry, float fDefault);
	virtual void WriteFloat(const char* pszSection, const char* pszEntry, float fValue);
	virtual void WriteFloat(const char* pszBranch, const char* pszSection, const char* pszEntry, float fValue);
	virtual bool GetData(const char* pszSection, const char* pszEntry, unsigned char** ppData, unsigned int* pBytes);
	virtual bool GetData(const char* pszBranch, const char* pszSection, const char* pszEntry, unsigned char** ppData, unsigned int* pBytes);
	virtual bool WriteData(const char* pszSection, const char* pszEntry, unsigned char* pData, unsigned int nBytes);
	virtual bool WriteData(const char* pszBranch, const char* pszSection, const char* pszEntry, unsigned char* pData, unsigned int nBytes);
};

#endif
