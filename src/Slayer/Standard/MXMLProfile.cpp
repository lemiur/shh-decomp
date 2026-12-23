// flags: /O2 /Ob2
#include "MXMLProfile.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"
#include <exception>



// Starts with an empty settings tree. Its branches contain sections, and the sections contain the entries.
MXMLProfile::MXMLProfile() : m_pBranch(0), m_bDebug(false), m_bSettingsCreated(false) // FUNCTION: SHH 0x10104960
{
}
// Nothing to release beyond the members and the tree in the base class.
MXMLProfile::~MXMLProfile() // FUNCTION: SHH 0x101049e0
{
}
// Writes a byte as two upper case hex digits, without a terminating 0.
void MXMLProfile::ByteToHex(char* hex, unsigned char value) // FUNCTION: SHH 0x10104a50
{
	hex[0] = value / 16;
	if (hex[0] < 10)
		hex[0] += '0';
	else
		hex[0] += 'A' - 10;
	hex[1] = value % 16;
	if (hex[1] < 10)
		hex[1] += '0';
	else
		hex[1] += 'A' - 10;
}
unsigned char MXMLProfile::HexToByte(const char* hex) // FUNCTION: SHH 0x10104ab0
{
	unsigned char hi = 0;
	unsigned char lo = 0;
	if (hex[0] >= '0' && hex[0] <= '9')
		hi = hex[0] - '0';
	else if (hex[0] >= 'A' && hex[0] <= 'F')
		hi = hex[0] - ('A' - 10);
	hi <<= 4;
	if (hex[1] >= '0' && hex[1] <= '9')
		lo = hex[1] - '0';
	else if (hex[1] >= 'A' && hex[1] <= 'F')
		lo = hex[1] - ('A' - 10);
	return hi | lo;













}
// Selects the branch "General", which is the default for all settings, and creates it if needed.
void MXMLProfile::SetGeneralBranch() // FUNCTION: SHH 0x10104b20
{
	ChooseBranch("General", true);
}
// Loads a settings file. Its name is kept for Commit(), even if loading fails and false is returned.
bool MXMLProfile::Open(const char* pszFilename) // FUNCTION: SHH 0x10105630
{
	m_strFilename = pszFilename;
	m_pBranch = GetRoot();
	if (Load(*m_strFilename))
		return true;
	return false;











}
// Writes all settings to another file; Commit() keeps using the file that was opened.
bool MXMLProfile::SaveAs(const char* pszFilename, const char* pszComment) // FUNCTION: SHH 0x10104b40
{
	return Save(pszFilename, pszComment);
}
// Writes all settings back to the file that was opened.
bool MXMLProfile::Commit(const char* pszComment) // FUNCTION: SHH 0x10105670
{
	return Save(*m_strFilename, pszComment);
}
// Returns the number of branches in the settings tree.
int MXMLProfile::BranchCount() // FUNCTION: SHH 0x10104b50
{
	return GetRoot()->ChildCount();
}
// Returns the name of a branch, or an empty string if the index is out of range.
TString MXMLProfile::GetBranchName(int nBranchIndex) // FUNCTION: SHH 0x10104b60
{
	TString strBranch;
	if (nBranchIndex >= 0 && nBranchIndex < BranchCount())
	{
		CXMLTree* pBranch = GetRoot()->GetChild(nBranchIndex);
		if (pBranch)
			strBranch = pBranch->GetKey();
	}
	return strBranch;





}
// Selects a branch by name. If there is none, bCreate adds it; otherwise the old one stays selected.
bool MXMLProfile::ChooseBranch(const char* pszBranchName, bool bCreate) // FUNCTION: SHH 0x10104c30
{
	CXMLTree* pRoot = GetRoot();
	CXMLTree* pBranchNode;
	bool bFound = false;
	for (int nBranch = 0; nBranch < BranchCount(); ++nBranch)
	{
		pBranchNode = pRoot->GetChild(nBranch);
		if (pBranchNode)
		{
			if (pBranchNode->IsKey(pszBranchName))
			{
				bFound = true;
				break;
			}
		}
	}

	if (!bFound && bCreate)
	{
		m_pBranch = pRoot->Push(pszBranchName, 0);
		if (m_pBranch)
			bFound = true;
	}
	else if (bFound)
	{
		m_pBranch = pBranchNode;
	}
	return bFound;
}
// Selects a branch by index. Returns false if the index is out of range.
bool MXMLProfile::ChooseBranch(int nBranchIndex) // FUNCTION: SHH 0x10104cd0
{
	bool bSuccess = false;
	if (nBranchIndex >= 0 && nBranchIndex < BranchCount())
	{
		m_pBranch = GetRoot()->GetChild(nBranchIndex);
		if (m_pBranch)
			bSuccess = true;
	}
	return bSuccess;


}
// Finds an entry in the selected branch, or null. Without an entry name it deletes the whole section.
CXMLTree* MXMLProfile::GetKey(const char* pszSection, const char* pszEntry) // FUNCTION: SHH 0x10104d20
{
	CXMLTree* pNode = 0;
	int nSection = m_pBranch->HasChildKey(pszSection);
	if (nSection >= 0 && nSection < m_pBranch->ChildCount())
	{
		pNode = m_pBranch->GetChild(nSection);
		if (pNode)
		{
			if (!pszEntry)
			{
				pNode->Pop();
				pNode = 0;
			}
			else
			{
				int nEntry = pNode->HasChildKey(pszEntry);
				if (nEntry >= 0 && nEntry < pNode->ChildCount())
				{
					pNode = pNode->GetChild(nEntry);
				}
				else
				{
					pNode = 0;
				}
			}
		}
	}
	return pNode;


}
// Returns an entry of the selected branch and adds it, and its section, if they are missing.
CXMLTree* MXMLProfile::CreateKey(const char* pszSection, const char* pszEntry) // FUNCTION: SHH 0x10104dc0
{
	if (!pszEntry)
		return 0;
	int nSection = m_pBranch->HasChildKey(pszSection);
	CXMLTree* pSection;
	if (nSection == -1)
	{
		pSection = m_pBranch->Push(pszSection, 0);
		nSection = m_pBranch->HasChildKey(pszSection);
	}
	else
		pSection = m_pBranch->GetChild(nSection);

	CXMLTree* pEntry = pSection;
	if (pSection)
	{
		int nEntry = pSection->HasChildKey(pszEntry);
		if (nEntry == -1)
		{
			pEntry = pSection->Push(pszEntry, 0);
			pEntry->HasChildKey(pszEntry);
		}
		else
			pEntry = pSection->GetChild(nEntry);
	}
	return pEntry;









}
// Finds an entry in the branch "General", or null. bCreate adds it if it is missing.
CXMLTree* MXMLProfile::GetEntry(const char* pszSection, const char* pszEntry, bool bCreate) // FUNCTION: SHH 0x10104e70
{
	return GetEntry("General", pszSection, pszEntry, bCreate);
}
// Selects a branch and finds an entry in it, or null. bCreate adds whatever is missing on the way.
CXMLTree* MXMLProfile::GetEntry(const char* pszBranch, const char* pszSection, const char* pszEntry, bool bCreate) // FUNCTION: SHH 0x10104ea0
{
	CXMLTree* pEntry = 0;
	if (ChooseBranch(pszBranch, bCreate))
	{
		pEntry = GetKey(pszSection, pszEntry);
		if (!pEntry && bCreate)
			pEntry = CreateKey(pszSection, pszEntry);
	}
	return pEntry;




}
bool MXMLProfile::HasSection(const char* pszSection) // FUNCTION: SHH 0x10104f10
{
	bool bHasSection = false;
	if (ChooseBranch("General", false))
		bHasSection = m_pBranch->HasChildKey(pszSection) != -1;
	return bHasSection;
}
void MXMLProfile::DeleteSection(const char* pszBranch, const char* pszSection) // FUNCTION: SHH 0x10104f60
{



	ASSERTMSG(0, TString("MXMLProfile::DeleteSection(%s,%s) - Under NO circumstances should we be here! -DAM", pszBranch, pszSection));
	if (ChooseBranch(pszBranch, false))
	{
		int nSection = m_pBranch->HasChildKey(pszSection);
		if (nSection >= 0 && nSection < m_pBranch->ChildCount())
		{
			CXMLTree* pSection = m_pBranch->GetChild(nSection);
			if (pSection)
				pSection->Pop();
		}
	}





}
// Deletes a section of the branch "General" with all its entries. Returns false if there is none.
bool MXMLProfile::DeleteSection(const char* pszSection) // FUNCTION: SHH 0x101050b0
{
	if (ChooseBranch("General", false))
	{
		int nSection = m_pBranch->HasChildKey(pszSection);
		if (nSection >= 0 && nSection < m_pBranch->ChildCount())
		{
			CXMLTree* pSection = m_pBranch->GetChild(nSection);
			if (pSection)
			{
				pSection->Pop();
				return true;
			}
		}
	}
	return false;


}
// Reads a yes/no setting from the branch "General"; any number except 0 means yes.
bool MXMLProfile::GetBool(const char* pszSection, const char* pszEntry, bool bDefault) // FUNCTION: SHH 0x10105120
{
	if (GetInt(pszSection, pszEntry, bDefault))
		return true;
	return false;
}
void MXMLProfile::WriteBool(const char* pszSection, const char* pszEntry, bool bValue) // FUNCTION: SHH 0x10105150
{
	WriteInt(pszSection, pszEntry, bValue);
}
// Reads a whole number from the branch "General", or returns nDefault if the entry is missing.
int MXMLProfile::GetInt(const char* pszSection, const char* pszEntry, int nDefault) // FUNCTION: SHH 0x10105170
{
	return GetInt("General", pszSection, pszEntry, nDefault);
}
// Stores a whole number in the branch "General".
void MXMLProfile::WriteInt(const char* pszSection, const char* pszEntry, int nValue) // FUNCTION: SHH 0x101051a0
{
	WriteInt("General", pszSection, pszEntry, nValue);
}
// Reads a text from the branch "General", or returns pszDefault if the entry is missing.
TString MXMLProfile::GetString(const char* pszSection, const char* pszEntry, const char* pszDefault) // FUNCTION: SHH 0x101051d0
{
	return GetString("General", pszSection, pszEntry, pszDefault);
}
// Stores a text in the branch "General".
void MXMLProfile::WriteString(const char* pszSection, const char* pszEntry, const char* pszValue) // FUNCTION: SHH 0x10105210
{
	WriteString("General", pszSection, pszEntry, pszValue);
}
// Reads a decimal number from the branch "General", or returns fDefault if the entry is missing.
float MXMLProfile::GetFloat(const char* pszSection, const char* pszEntry, float fDefault) // FUNCTION: SHH 0x10105240
{
	return GetFloat("General", pszSection, pszEntry, fDefault);
}
// Stores a decimal number in the branch "General".
void MXMLProfile::WriteFloat(const char* pszSection, const char* pszEntry, float fValue) // FUNCTION: SHH 0x10105270
{
	WriteFloat("General", pszSection, pszEntry, fValue);
}
// Reads binary data from the branch "General". The caller must free *ppData with delete[].
bool MXMLProfile::GetData(const char* pszSection, const char* pszEntry, unsigned char** ppData, unsigned int* pBytes) // FUNCTION: SHH 0x101052a0
{
	return GetData("General", pszSection, pszEntry, ppData, pBytes);
}
// Stores binary data as hex digits in the branch "General".
bool MXMLProfile::WriteData(const char* pszSection, const char* pszEntry, unsigned char* pData, unsigned int nBytes) // FUNCTION: SHH 0x101052d0
{
	return WriteData("General", pszSection, pszEntry, pData, nBytes);
}

// Reads a yes/no setting from the given branch; any number except 0 means yes. Returns bDefault if the entry is
// missing.
bool MXMLProfile::GetBool(const char* pszBranch, const char* pszSection, const char* pszEntry, bool bDefault) // FUNCTION: SHH 0x10105300
{
	if (GetInt(pszBranch, pszSection, pszEntry, bDefault))
		return true;
	return false;
}
void MXMLProfile::WriteBool(const char* pszBranch, const char* pszSection, const char* pszEntry, bool bValue) // FUNCTION: SHH 0x10105330
{
	WriteInt(pszBranch, pszSection, pszEntry, bValue);
}
// Reads a whole number from the given branch, or returns nDefault if the entry is missing.
int MXMLProfile::GetInt(const char* pszBranch, const char* pszSection, const char* pszEntry, int nDefault) // FUNCTION: SHH 0x10105690
{
	return GetString(pszBranch, pszSection, pszEntry, *TString("%d", nDefault)).ToInt();
}
// Stores a whole number as text in the given branch.
void MXMLProfile::WriteInt(const char* pszBranch, const char* pszSection, const char* pszEntry, int nValue) // FUNCTION: SHH 0x10105750
{
	WriteString(pszBranch, pszSection, pszEntry, *TString("%d", nValue));
}
// Reads a text from the given branch, or returns pszDefault if the entry is missing.
TString MXMLProfile::GetString(const char* pszBranch, const char* pszSection, const char* pszEntry, const char* pszDefault) // FUNCTION: SHH 0x10105350
{
	CXMLTree* pEntry = GetEntry(pszBranch, pszSection, pszEntry, false);
	return pEntry ? pEntry->GetValue() : TString(pszDefault);
}
// Stores a text, adding a missing entry. Without an entry name it asserts, then deletes the section.
void MXMLProfile::WriteString(const char* pszBranch, const char* pszSection, const char* pszEntry, const char* pszValue) // FUNCTION: SHH 0x10105450
{
	if (pszEntry)
	{
		CXMLTree* pEntry = GetEntry(pszBranch, pszSection, pszEntry, true);
		if (pEntry)
		{
			pEntry->SetValue(pszValue);
			if (m_bDebug && !StrICmp(pszSection, "Settings"))
				m_bSettingsCreated = true;
		}
	}
	else
		DeleteSection(pszBranch, pszSection);



}
// Reads a decimal number from the given branch, or returns fDefault, rounded to six decimals.
float MXMLProfile::GetFloat(const char* pszBranch, const char* pszSection, const char* pszEntry, float fDefault) // FUNCTION: SHH 0x101057f0
{
	return GetString(pszBranch, pszSection, pszEntry, *TString("%f", fDefault)).ToFloat();
}
// Stores a decimal number in the given branch, as text with six decimals.
void MXMLProfile::WriteFloat(const char* pszBranch, const char* pszSection, const char* pszEntry, float fValue) // FUNCTION: SHH 0x101058d0
{
	WriteString(pszBranch, pszSection, pszEntry, *TString("%f", fValue));
}
// Reads binary data stored as hex digits. False if there is none. The caller frees *ppData with delete[].
bool MXMLProfile::GetData(const char* pszBranch, const char* pszSection, const char* pszEntry, unsigned char** ppData, unsigned int* pBytes) // FUNCTION: SHH 0x10105980
{
	bool bResult = false;
	if (ChooseBranch(pszBranch, false))
	{
		CXMLTree* pEntry = GetKey(pszSection, pszEntry);
		*ppData = 0;
		*pBytes = 0;
		if (pEntry)
		{
			TString strData = pEntry->GetValue();
			int nBytes = strData.Length() / 2;
			*pBytes = nBytes;
			*ppData = new unsigned char[nBytes];
			int i = 0;
			if (nBytes > 0)
			{
				const char* pHex = *strData;
				do
				{
					(*ppData)[i] = HexToByte(pHex);
					pHex += 2;
				}
				while (++i < nBytes);
			}
			bResult = true;
		}
	}
	return bResult;












}
// Stores binary data as hex digits and adds the entry if it is missing. False if pData is null.
bool MXMLProfile::WriteData(const char* pszBranch, const char* pszSection, const char* pszEntry, unsigned char* pData, unsigned int nBytes) // FUNCTION: SHH 0x101054d0
{
	bool bResult = false;
	if (ChooseBranch(pszBranch, true))
	{
		CXMLTree* pEntry = GetKey(pszSection, pszEntry);
		if (!pEntry)
			pEntry = CreateKey(pszSection, pszEntry);
		if (pEntry && pData)
		{
			char* pHex = new char[nBytes * 2 + 1];
			for (unsigned int i = 0; i < nBytes; ++i)
				ByteToHex(pHex + i * 2, pData[i]);
			pHex[nBytes * 2] = '\0';
			pEntry->SetValue(pHex);
			delete[] pHex;
			bResult = true;
		}
	}
	return bResult;













}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10105600 ??_GMXMLProfile@@UAEPAXI@Z





