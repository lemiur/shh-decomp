// flags: /O2 /Ob2
#include "MXMLProfile.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdMem_Helper.h"





MXMLProfile::MXMLProfile() : m_pBranch(0), m_bDebug(false), m_bSettingsCreated(false) // FUNCTION: SHH 0x10104960
{
}

MXMLProfile::~MXMLProfile() // FUNCTION: SHH 0x101049e0
{
}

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
unsigned char MXMLProfile::HexToByte(const char* hex) // STUB: SHH 0x10104ab0 // The hex-digit decoder allocates different byte registers for the nibbles.
{
	unsigned char hi = 0;
	unsigned char lo = 0;
	if (hex[0] >= '0' && hex[0] <= '9')
		hi = hex[0] - '0';
	else if (hex[0] >= 'A' && hex[0] <= 'F')
		hi = hex[0] - ('A' - 10);
	if (hex[1] >= '0' && hex[1] <= '9')
		lo = hex[1] - '0';
	else if (hex[1] >= 'A' && hex[1] <= 'F')
		lo = hex[1] - ('A' - 10);
	return (hi << 4) | lo;













}

void MXMLProfile::SetGeneralBranch() // FUNCTION: SHH 0x10104b20
{
	ChooseBranch("General", true);
}

bool MXMLProfile::Open(const char* pszFilename) // FUNCTION: SHH 0x10105630
{
	m_strFilename = pszFilename;
	m_pBranch = GetRoot();
	if (Load(*m_strFilename))
		return true;
	return false;











}

bool MXMLProfile::SaveAs(const char* pszFilename, const char* pszComment) // FUNCTION: SHH 0x10104b40
{
	return Save(pszFilename, pszComment);
}

bool MXMLProfile::Commit(const char* pszComment) // FUNCTION: SHH 0x10105670
{
	return Save(*m_strFilename, pszComment);
}

int MXMLProfile::BranchCount() // FUNCTION: SHH 0x10104b50
{
	return GetRoot()->ChildCount();
}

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

bool MXMLProfile::ChooseBranch(const char* pszBranchName, bool bCreate) // STUB: SHH 0x10104c30 // The branch search uses different saved registers and return blocks.
{
	CXMLTree* pRoot = GetRoot();
	for (int nBranch = 0; nBranch < BranchCount(); ++nBranch)
	{
		CXMLTree* pBranchNode = pRoot->GetChild(nBranch);
		if (pBranchNode && pBranchNode->IsKey(pszBranchName))
		{
			m_pBranch = pBranchNode;
			return true;
		}
	}

	bool bResult = false;
	if (bCreate)
	{
		m_pBranch = pRoot->Push(pszBranchName, 0);
		if (m_pBranch)
			bResult = true;
	}
	return bResult;









}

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

CXMLTree* MXMLProfile::GetKey(const char* pszSection, const char* pszEntry) // STUB: SHH 0x10104d20 // The section lookup uses different saved registers and a different null return tail.
{
	CXMLTree* pSection = 0;
	int nSection = m_pBranch->HasChildKey(pszSection);
	if (nSection >= 0 && nSection < m_pBranch->ChildCount())
	{
		pSection = m_pBranch->GetChild(nSection);
		if (pSection)
		{
			if (!pszEntry)
				pSection->Pop();
			else
			{
				int nEntry = pSection->HasChildKey(pszEntry);
				if (nEntry >= 0 && nEntry < pSection->ChildCount())
					return pSection->GetChild(nEntry);
			}
			return 0;
		}
	}
	return pSection;










}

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

CXMLTree* MXMLProfile::GetEntry(const char* pszSection, const char* pszEntry, bool bCreate) // FUNCTION: SHH 0x10104e70
{
	return GetEntry("General", pszSection, pszEntry, bCreate);
}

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

int MXMLProfile::GetInt(const char* pszSection, const char* pszEntry, int nDefault) // FUNCTION: SHH 0x10105170
{
	return GetInt("General", pszSection, pszEntry, nDefault);
}

void MXMLProfile::WriteInt(const char* pszSection, const char* pszEntry, int nValue) // FUNCTION: SHH 0x101051a0
{
	WriteInt("General", pszSection, pszEntry, nValue);
}

TString MXMLProfile::GetString(const char* pszSection, const char* pszEntry, const char* pszDefault) // FUNCTION: SHH 0x101051d0
{
	return GetString("General", pszSection, pszEntry, pszDefault);
}

void MXMLProfile::WriteString(const char* pszSection, const char* pszEntry, const char* pszValue) // FUNCTION: SHH 0x10105210
{
	WriteString("General", pszSection, pszEntry, pszValue);
}

float MXMLProfile::GetFloat(const char* pszSection, const char* pszEntry, float fDefault) // FUNCTION: SHH 0x10105240
{
	return GetFloat("General", pszSection, pszEntry, fDefault);
}

void MXMLProfile::WriteFloat(const char* pszSection, const char* pszEntry, float fValue) // FUNCTION: SHH 0x10105270
{
	WriteFloat("General", pszSection, pszEntry, fValue);
}

bool MXMLProfile::GetData(const char* pszSection, const char* pszEntry, unsigned char** ppData, unsigned int* pBytes) // FUNCTION: SHH 0x101052a0
{
	return GetData("General", pszSection, pszEntry, ppData, pBytes);
}

bool MXMLProfile::WriteData(const char* pszSection, const char* pszEntry, unsigned char* pData, unsigned int nBytes) // FUNCTION: SHH 0x101052d0
{
	return WriteData("General", pszSection, pszEntry, pData, nBytes);
}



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

int MXMLProfile::GetInt(const char* pszBranch, const char* pszSection, const char* pszEntry, int nDefault) // FUNCTION: SHH 0x10105690
{
	return GetString(pszBranch, pszSection, pszEntry, *TString("%d", nDefault)).ToInt();
}

void MXMLProfile::WriteInt(const char* pszBranch, const char* pszSection, const char* pszEntry, int nValue) // FUNCTION: SHH 0x10105750
{
	WriteString(pszBranch, pszSection, pszEntry, *TString("%d", nValue));
}

TString MXMLProfile::GetString(const char* pszBranch, const char* pszSection, const char* pszEntry, const char* pszDefault) // FUNCTION: SHH 0x10105350
{
	CXMLTree* pEntry = GetEntry(pszBranch, pszSection, pszEntry, false);
	return pEntry ? pEntry->GetValue() : TString(pszDefault);
}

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

float MXMLProfile::GetFloat(const char* pszBranch, const char* pszSection, const char* pszEntry, float fDefault) // FUNCTION: SHH 0x101057f0
{
	return GetString(pszBranch, pszSection, pszEntry, *TString("%f", fDefault)).ToFloat();
}

void MXMLProfile::WriteFloat(const char* pszBranch, const char* pszSection, const char* pszEntry, float fValue) // FUNCTION: SHH 0x101058d0
{
	WriteString(pszBranch, pszSection, pszEntry, *TString("%f", fValue));
}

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





