// flags: /O2 /Ob2
#include "MXML.h"
#include "StdAssert.h"
#include "StdDynArray.hpp"
#include "StdFile.h"
#include "StdFileName.h"






CXMLTree::CXMLTree() : m_pParent(0), m_nChildID(0), m_nLevel(0), m_bConvertToSpaces(true) // FUNCTION: SHH 0x10cb7140
{
	m_data.tag = "CollectiveSlayEd"; m_data.value = "";
}

CXMLTree::~CXMLTree() // FUNCTION: SHH 0x10cb75e0
{
	RemoveChildren();
}

CXMLTree::CXMLTree(const CXMLTree& xmltree) // FUNCTION: SHH 0x10cb85b0
{
	CopyTree(xmltree);
}

CXMLTree& CXMLTree::operator=(const CXMLTree& aXMLTree) // FUNCTION: SHH 0x10cb53c0
{
	CopyTree(aXMLTree);
	return *this;
}

void CXMLTree::CopyTree(const CXMLTree& aXMLTree) // STUB: SHH 0x10cb84f0 // Tree copy temporary lifetimes and array assignment order differ. // Codex lane 7 run 1 matched this in match.exe, but its MXML.cpp edits move ReadNodes 0x10cb7dd0 in the linked /O2 image (gate RED at +0x221); backed out 2026-12-12. Test any edit here with gate.exe --allow-dirty, not only match
{
	m_data.tag = aXMLTree.m_data.tag;
	m_data.value = aXMLTree.m_data.value;
	m_pParent = aXMLTree.m_pParent;
	m_nLevel = aXMLTree.m_nLevel;
	m_nChildID = aXMLTree.m_nChildID;
	m_bConvertToSpaces = aXMLTree.m_bConvertToSpaces;
	RemoveChildren();

	int nCount = aXMLTree.m_node.Length();
	for (int i = 0; i < nCount; ++i)
	{
		m_node.Add(aXMLTree.m_node.At(i));
		m_node.At(m_node.Length() - 1).m_pParent = this;
	}

	m_Schemas = aXMLTree.m_Schemas;
}
bool CXMLTree::IsConvertToSpacesEnabled() // FUNCTION: SHH 0x10cb53e0
{
	return m_pParent ? m_pParent->IsConvertToSpacesEnabled() : m_bConvertToSpaces;
}

void CXMLTree::EnableConvertToSpaces(bool bEnable) // FUNCTION: SHH 0x10cb5400
{
	ASSERT(!m_pParent);
	m_bConvertToSpaces = bEnable;
}

void CXMLTree::ToSpaces(char* pszString) // FUNCTION: SHH 0x10cb5460
{
	ASSERT(pszString);

	if (IsConvertToSpacesEnabled() && *pszString)
	{
		char* p = pszString;
		do
		{
			if (*p == '_')
				*p = ' ';
			++p;
		} while (*p);
	}
}

void CXMLTree::ToUnderscores(char* pszString) // FUNCTION: SHH 0x10cb54e0
{
	ASSERT(pszString);
	if (*pszString)
	{
		char* p = pszString;
		do {
			if (*p == ' ')
				*p = '_';
			++p;
		} while (*p);
	}
}
void CXMLTree::SetKey(const char* pszKey) // FUNCTION: SHH 0x10cb5540
{
	if (pszKey && *pszKey)
	{
		char* pszString = new char[StrLen(pszKey) + 1];

		StrCpy(pszString, pszKey);
		ToUnderscores(pszString);

		m_data.tag = pszString;
		delete[] pszString;
	}
	else
	{
		m_data.tag = "New_Key";
	}
}

TString CXMLTree::GetKey() // FUNCTION: SHH 0x10cb5da0
{
	TString sKey;
	char* pszString = new char[m_data.tag.Length() + 1];

	StrCpy(pszString, *m_data.tag);
	ToSpaces(pszString);
	sKey = TString(pszString);
	delete[] pszString;
	return sKey;
}





bool CXMLTree::IsKey(const char* pszCompareKey) // FUNCTION: SHH 0x10cb5e90
{
	bool bReturn = false;
	TString strKey(m_data.tag);
	strKey.ReplaceCharacter('_', ' ');
	if (StrCmp(*m_data.tag, pszCompareKey) == 0 || StrCmp(*strKey, pszCompareKey) == 0)
		bReturn = true;
	return bReturn;
}





void CXMLTree::RemoveChildren() // FUNCTION: SHH 0x10cb7250
{
	if (m_node.Length() > 0)
		m_node.Clear();
}



bool CXMLTree::RemoveChild(int nChild) // FUNCTION: SHH 0x10cb7690
{
	if (nChild >= 0 && m_node.Length())
	{
		// Retail reports success even when Remove rejects an index past the last child.
		m_node.Remove(nChild);
		return true;
	}
	return false;
}
CXMLTree* CXMLTree::FindChildKey(const char* pszKey) // FUNCTION: SHH 0x10cb7270
{
	return GetChild(HasChildKey(pszKey));
}

CXMLTree* CXMLTree::FindDescendentKey(const char* pszKey, bool bDepthFirst) // STUB: SHH 0x10cb72b0 // The recursive search and its early return have a different branch layout. // Codex lane 7 run 1 matched this in match.exe, but its MXML.cpp edits move ReadNodes 0x10cb7dd0 in the linked /O2 image (gate RED at +0x221); backed out 2026-12-12. Test any edit here with gate.exe --allow-dirty, not only match
{
	if (bDepthFirst)
	{
		for (int i = 0; i < m_node.Length(); ++i)
		{
			if (m_node.At(i).IsKey(pszKey))
				return &m_node.At(i);
			CXMLTree* pNode = m_node.At(i).FindDescendentKey(pszKey, bDepthFirst);
			if (pNode)
				return pNode;
		}
	}
	else
	{
		CXMLTree* pNode = FindChildKey(pszKey);
		if (pNode)
			return pNode;
		for (int i = 0; i < m_node.Length(); ++i)
		{
			pNode = m_node.At(i).FindDescendentKey(pszKey, false);
			if (pNode)
				return pNode;
		}
	}
	return 0;
}











CXMLTree* CXMLTree::FindKey(const char* pszKey, bool bDepthFirst) // FUNCTION: SHH 0x10cb73a0
{
	return IsKey(pszKey) ? this : FindDescendentKey(pszKey, bDepthFirst);
}

CXMLTree* CXMLTree::FindKeyPath(const char* pszKeyPath) // FUNCTION: SHH 0x10cb76d0
{
	CXMLTree* pParent = this;
	CXMLTree* pNode = 0;
	TString strKeyPath(pszKeyPath);
	TArray<TString> aPathArray;
	strKeyPath.GetDelimited(aPathArray, '/', true);

	for (int i = 0, nCount = aPathArray.Length(); i < nCount; ++i)
	{
		pNode = pParent->FindChildKey(*aPathArray.At(i));
		if (!pNode)
			break;
		pParent = pNode;
	}
	return pNode;
}










CXMLTree* CXMLTree::Add(const char* pszKey) // FUNCTION: SHH 0x10cb8430
{
	CXMLTree* pNode = FindChildKey(pszKey);
	if (!pNode)
		pNode = Push(pszKey, 0);
	return pNode;
}





CXMLTree* CXMLTree::Push(const char* pszKey, const char* pszValue) // FUNCTION: SHH 0x10cb7c70
{
	CXMLTree node;
	node.m_pParent = this;
	node.m_nLevel = m_nLevel + 1;
	node.m_nChildID = m_node.Length();
	m_node.Add(node);

	CXMLTree* pNode = &m_node.At(m_node.Length() - 1);
	pNode->SetKey(pszKey);
	if (pszValue)
		pNode->SetValue(pszValue);
	else
		pNode->SetValue("");
	return pNode;
}











CXMLTree* CXMLTree::Pop() // FUNCTION: SHH 0x10cb7800
{
	CXMLTree* pParent = m_pParent;
	int nChild = m_nChildID;
	if (nChild < 0 || nChild >= pParent->m_node.Length())
		return 0;

	pParent->m_node.Remove(nChild);
	return pParent;
}




int CXMLTree::ChildCount() // FUNCTION: SHH 0x10cb5f40
{
	return m_node.Length();
}

CXMLTree* CXMLTree::GetChild(int nIndex) // FUNCTION: SHH 0x10cb61c0
{
	return nIndex >= 0 && nIndex < m_node.Length() ? &m_node.At(nIndex) : 0;
}

bool CXMLTree::IsParentKey(const char* pszParentKey) // FUNCTION: SHH 0x10cb5f50
{
	bool bReturn = false;


	if (m_pParent && m_pParent->IsKey(pszParentKey))
		bReturn = true;

	return bReturn;
}






int CXMLTree::HasChildKey(const char* pszChildKey) // FUNCTION: SHH 0x10cb61f0
{
	int result = -1;
	int nCount = m_node.Length();
	for (int i = 0; i < nCount; ++i)
	{
		if (m_node[i].IsKey(pszChildKey))
		{
			result = i;
			break;
		}
	}

	return result;
}

void CXMLTree::BindToSchema(const char* pszURI, const char* pszXSDFile, const char* pszNamespaceQualifier) // FUNCTION: SHH 0x10cb7d50
{
	m_Schemas.Add(MXMLSchemaSpecifier(pszURI, pszXSDFile, pszNamespaceQualifier));
}

TString CXMLTree::CreateSchemasString() // FUNCTION: SHH 0x10cb6250
{
	TString strThis;

	for (TArray<MXMLSchemaSpecifier>::iterator schema = m_Schemas.Begin(); schema != m_Schemas.End(); ++schema)
	{
		TString strSchema;
		if (schema->GetNamespaceQualifier().IsEmpty())
		{
			strSchema.Set("xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns=\"%s\" xsi:schemaLocation=\"%s %s\" ",
				*schema->GetURI(), *schema->GetURI(), *schema->GetXSD());
		}
		else
		{
			strSchema.Set("xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:%s=\"%s\" xsi:schemaLocation=\"%s %s\" ",
				*schema->GetNamespaceQualifier(), *schema->GetURI(), *schema->GetURI(), *schema->GetXSD());
		}

		strThis += strSchema;
	}
	return strThis;
}



bool CXMLTree::SaveNode(const TStdFileHandle*& fileHandle, int nLevel) // STUB: SHH 0x10cb6510 // The save error path and string cleanup differ. // Codex lane 7 run 1 matched this in match.exe, but its MXML.cpp edits move ReadNodes 0x10cb7dd0 in the linked /O2 image (gate RED at +0x221); backed out 2026-12-12. Test any edit here with gate.exe --allow-dirty, not only match
{

	bool bReturn = false;
	// Retail queries the key length before formatting the opening tag.
	m_data.tag.Length();

	TString strTabs;
	for (int i = 0; i < nLevel; ++i)
		strTabs += TString("\t");

	TString strSchema = CreateSchemasString();
	TString strTagBegin;
	if (strSchema.IsEmpty())
		strTagBegin.Set("%s<%s>", *strTabs, *m_data.tag);
	else
		strTagBegin.Set("%s<%s %s>", *strTabs, *m_data.tag, *strSchema);

	StdFile::Serialize(fileHandle, strTagBegin.Length(), const_cast<char*>(*strTagBegin));
	if (StdFile::GetError(fileHandle) != 0)
		return false;

	char pszLineBreak[2] = { '\r', '\n' };
	if (m_node.Length() > 0)
	{
		StdFile::Serialize(fileHandle, sizeof(pszLineBreak), pszLineBreak);
		if (StdFile::GetError(fileHandle) != 0)
			return false;

		int nCount = m_node.Length();
		for (int i = 0; i < nCount; ++i)
		{
			if (!m_node.At(i).SaveNode(fileHandle, nLevel + 1))
				return false;
		}
	}
	else
	{
		StdFile::Serialize(fileHandle, m_data.value.Length(), const_cast<char*>(*m_data.value));
		if (StdFile::GetError(fileHandle) != 0)
			return false;
	}

	TString strTagEnd;
	if (m_node.Length() > 0)
		strTagEnd.Set("%s</%s>", *strTabs, *m_data.tag);
	else
		strTagEnd.Set("</%s>", *m_data.tag);

	StdFile::Serialize(fileHandle, strTagEnd.Length(), const_cast<char*>(*strTagEnd));
	if (StdFile::GetError(fileHandle) == 0)
	{
		StdFile::Serialize(fileHandle, sizeof(pszLineBreak), pszLineBreak);
		if (StdFile::GetError(fileHandle) == 0)
			bReturn = true;
	}
	return bReturn;
}

































MXML::MXML() : m_pNode(0), m_pFile(0), m_nFilePos(0), m_nTextLength(0), m_nFileSize(0) // FUNCTION: SHH 0x10cb7840
{
}

MXML::~MXML() // FUNCTION: SHH 0x10cb7870
{
	if (m_pFile)
		delete[] m_pFile;
	m_pFile = 0;
}

unsigned int MXML::SeekChar(char aCharacter, unsigned int startPos) // FUNCTION: SHH 0x10cb55d0
{
	for (unsigned int nPos = startPos; nPos < m_nFileSize; ++nPos)
	{
		if (m_pFile[nPos] == aCharacter)
			return nPos;
	}
	return -1;
}







int MXML::SeekAlphaChar(unsigned int startPos) // FUNCTION: SHH 0x10cb5600
{
	for (unsigned int nPos = startPos; nPos < m_nFileSize; ++nPos)
	{
		if (m_pFile[nPos] > ' ' && m_pFile[nPos] < '{')
		{
			if (m_pFile[nPos] == '<')
				return -1;
			return nPos;
		}
	}
	return -1;
}








ETokenType MXML::ReadToken() // FUNCTION: SHH 0x10cb5650
{

	ETokenType token = TokenError;
	unsigned int startPos = SeekChar('<', m_nFilePos);
	unsigned int endPos = SeekChar('>', startPos);

	m_nTextLength = endPos - startPos - 1;
	if (m_nTextLength > 0)
	{
		m_nFilePos = startPos + 1;
		switch (m_pFile[startPos + 1])
		{
		case '!':
			token = TokenComment;
			break;
		case '/':
			token = TokenEnd;
			break;
		case '?':
			token = TokenID;
			break;
		default:
			// Retail skips self-closing tags through the comment path.
			token = m_pFile[endPos - 1] == '/' ? TokenComment : TokenBegin;
			break;
		}
	}

	return token;
}
























int MXML::ReadValue(unsigned int startPos) // STUB: SHH 0x10cb5710 // The inlined SeekChar tail has a different branch layout. // Codex lane 7 run 2 matched ReadValue alone, but its MXML.cpp edit breaks ReadNodes 0x10cb7dd0 (99.4%) in this /O2 unit; backed out 2026-12-12
{
	int endPos = SeekChar('<', startPos);
	int valuePos = SeekAlphaChar(startPos);
	m_nTextLength = 0;
	if (endPos > valuePos && valuePos != -1)
	{
		m_nTextLength = endPos - valuePos;
		if (m_nTextLength > 0)
			return valuePos;
	}
	return -1;
}




bool MXML::ReadNodes() // FUNCTION: SHH 0x10cb7dd0
{

	int nLevel = 0;
	// Retail constructs this pair of strings for the duration of the parse.
	TXMLData xmlData;
	m_pNode = &m_XMLTree;
	bool bReadRoot = false;
	m_nTextLength = 0;

	ETokenType token;
	do
	{
		if (nLevel < 0)
			break;
		token = ReadToken();
		if (token == TokenBegin)
		{
			// The first opening tag names the existing root.
			ASSERT(m_pNode);
			if (bReadRoot)
				m_pNode = m_pNode->Push(0, 0);
			else
				m_pNode = &m_XMLTree;
			bReadRoot = true;

			char* pszKey = new char[m_nTextLength + 1];
			MemSet(pszKey, 0, m_nTextLength);
			MemCpy(pszKey, m_pFile + m_nFilePos, m_nTextLength);
			pszKey[m_nTextLength] = 0;
			m_pNode->SetKey(pszKey);
			delete[] pszKey;
			m_nFilePos += m_nTextLength;

			int nValue = ReadValue(m_nFilePos + 1);
			if (nValue >= 0)
			{
				char* pszValue = new char[m_nTextLength + 1];
				MemSet(pszValue, 0, m_nTextLength);
				MemCpy(pszValue, m_pFile + nValue, m_nTextLength);
				pszValue[m_nTextLength] = 0;
				m_pNode->SetValue(pszValue);
				delete[] pszValue;
			}
			++nLevel;
		}
		else if (token == TokenEnd)
		{
			if (m_pNode)
				m_pNode = m_pNode->GetParent();
			--nLevel;
		}
		m_nFilePos += m_nTextLength;
	}
	while (token != TokenError);

	bool bReturn = nLevel == 0;





















	ASSERTMSG(bReturn, TString("MXML::ReadNodes() - Failed to load XML properly: %d - last value: %s - last key: %s", nLevel, m_pNode ? *m_pNode->GetValue() : "", m_pNode ? *m_pNode->GetKey() : ""));


	m_pNode = &m_XMLTree;
	return bReturn;
}
bool MXML::Load(const char* pszFilename) // FUNCTION: SHH 0x10cb8280
{

	bool bReturn = false;
	if (m_pFile)
	{
		delete[] m_pFile;
		m_pFile = 0;
	}

	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, TFileName(pszFilename, DONT_MODIFYCASE).GetFullFilePath(), false);
	if (StdFile::GetError(fileHandle) == 0)
	{
		m_nFileSize = StdFile::Length(fileHandle);
		m_pFile = new char[m_nFileSize];

		ASSERT(m_pFile);

		if (m_pFile)
		{
			StdFile::Serialize(fileHandle, m_nFileSize, m_pFile);
			if (StdFile::GetError(fileHandle) == 0)
			{
				MakeString();

				m_nFilePos = 0;
				m_XMLTree.RemoveChildren();
				if (ReadNodes())
					bReturn = true;

				delete[] m_pFile;
				m_pFile = 0;
			}
		}

		StdFile::Close(fileHandle);
	}

	return bReturn;
}





bool MXML::Save(const char* pszFilename, const char* pszFileComment) // FUNCTION: SHH 0x10cb6870
{
	bool bReturn = false;

	if (pszFilename && *pszFilename)
	{
		if (m_pFile)
		{
			delete[] m_pFile;
			m_pFile = 0;
		}

		const TStdFileHandle* fileHandle = StdFile::Open(CreateAccess, TFileName(pszFilename, DONT_MODIFYCASE).GetFilePath(KEEP_EXT), false);
		if (StdFile::GetError(fileHandle) == 0)
		{
			const char pszID[] = "<?xml version='1.0' encoding='us-ascii' ?>";
			const char pszCommentBegin[] = "<!-- ";
			const char pszCommentEnd[] = " -->";
			const char pszLineBreak[2] = { '\r', '\n' };

			StdFile::Serialize(fileHandle, StrLen(pszID), const_cast<char*>(pszID));
			StdFile::Serialize(fileHandle, sizeof(pszLineBreak), const_cast<char*>(pszLineBreak));
			StdFile::Serialize(fileHandle, StrLen(pszCommentBegin), const_cast<char*>(pszCommentBegin));
			if (pszFileComment)
				StdFile::Serialize(fileHandle, StrLen(pszFileComment), const_cast<char*>(pszFileComment));

			StdFile::Serialize(fileHandle, StrLen(pszCommentEnd), const_cast<char*>(pszCommentEnd));
			StdFile::Serialize(fileHandle, sizeof(pszLineBreak), const_cast<char*>(pszLineBreak));

			if (m_XMLTree.SaveNode(fileHandle, 0))
				bReturn = true;

			StdFile::Close(fileHandle);
		}
	}

	return bReturn;
}






void MXML::MakeString() // FUNCTION: SHH 0x10cb5780
{
	if (m_pFile)
	{
		for (unsigned int i = 0; i < m_nFileSize; ++i)
		{
			if (m_pFile[i] == '\n' || m_pFile[i] == '\r')
				m_pFile[i] = 0;
		}
	}
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x10cb52c0 ??_GMXMLSchemaSpecifier@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb5300 ??0TXMLData@@QAE@XZ
// FUNCTION: SHH 0x10cb5360 ??1TXMLData@@QAE@XZ
// FUNCTION: SHH 0x10cb5880 ??0MXMLSchemaSpecifier@@QAE@ABV0@@Z
// FUNCTION: SHH 0x10cb5b00 ??4MXMLSchemaSpecifier@@QAEAAV0@ABV0@@Z
// FUNCTION: SHH 0x10cb6d10 ??_G?$TArray@VCXMLTree@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb6d40 ??_G?$TArray@VMXMLSchemaSpecifier@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cb7a80 ??_ECXMLTree@@UAEPAXI@Z

// Header-owned functions emitted by this object.
// FUNCTION: SHH 0x10cb57c0 ??0?$TArray@VCXMLTree@@@@QAE@XZ
// FUNCTION: SHH 0x10cb57f0 ?OnHeapSwitch@?$TArray@VCXMLTree@@@@UAEXXZ
// FUNCTION: SHH 0x10cb5810 ?Length@?$TArray@VCXMLTree@@@@QBEHXZ
// FUNCTION: SHH 0x10cb5820 ??0?$TArray@VMXMLSchemaSpecifier@@@@QAE@XZ
// FUNCTION: SHH 0x10cb5850 ?OnHeapSwitch@?$TArray@VMXMLSchemaSpecifier@@@@UAEXXZ
// FUNCTION: SHH 0x10cb5870 ?Begin@?$TArray@VMXMLSchemaSpecifier@@@@QAEPAVMXMLSchemaSpecifier@@XZ
// FUNCTION: SHH 0x10cb5910 ?IsPtrType@?$type_utils@VMXMLSchemaSpecifier@@@@SA_NXZ
// FUNCTION: SHH 0x10cb5920 ?IsInGlobalHeap@?$type_utils@VMXMLSchemaSpecifier@@@@SA_NABVMXMLSchemaSpecifier@@@Z
// FUNCTION: SHH 0x10cb5930 ?Begin@?$TArray@VCXMLTree@@@@QAEPAVCXMLTree@@XZ
// FUNCTION: SHH 0x10cb5940 ?End@?$TArray@VCXMLTree@@@@QAEPAVCXMLTree@@XZ
// FUNCTION: SHH 0x10cb5950 ?At@?$TArray@VCXMLTree@@@@QAEAAVCXMLTree@@H@Z
// FUNCTION: SHH 0x10cb5a10 ?At@?$TArray@VCXMLTree@@@@QBEABVCXMLTree@@H@Z
// FUNCTION: SHH 0x10cb5ad0 ?Length@?$TArray@VMXMLSchemaSpecifier@@@@QBEHXZ
// FUNCTION: SHH 0x10cb5ae0 ?Begin@?$TArray@VMXMLSchemaSpecifier@@@@QBEPBVMXMLSchemaSpecifier@@XZ
// FUNCTION: SHH 0x10cb5af0 ?End@?$TArray@VMXMLSchemaSpecifier@@@@QBEPBVMXMLSchemaSpecifier@@XZ
// FUNCTION: SHH 0x10cb5b40 ?IsPtrType@?$type_utils@VCXMLTree@@@@SA_NXZ
// FUNCTION: SHH 0x10cb5b50 ?IsInGlobalHeap@?$type_utils@VCXMLTree@@@@SA_NABVCXMLTree@@@Z
// FUNCTION: SHH 0x10cb5b60 ??$DestroyOpt@PAVCXMLTree@@@detail@opt@@YAXPAVCXMLTree@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10cb5b90 ?Allocate@?$TArray@VMXMLSchemaSpecifier@@@@CAPAVMXMLSchemaSpecifier@@H@Z
// FUNCTION: SHH 0x10cb5bc0 ??$DestroyOpt@PAVMXMLSchemaSpecifier@@@detail@opt@@YAXPAVMXMLSchemaSpecifier@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10cb5bf0 ?Allocate@?$TArray@VCXMLTree@@@@CAPAVCXMLTree@@H@Z
// FUNCTION: SHH 0x10cb5c20 ??$UninitializedCopyOpt@PAVCXMLTree@@PAV1@@detail@opt@@YAXPAVCXMLTree@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10cb5cb0 ??$placement_new@VMXMLSchemaSpecifier@@V1@@@YAPAVMXMLSchemaSpecifier@@PAXABV0@@Z
// FUNCTION: SHH 0x10cb5d00 ??$MoveOpt@PAVCXMLTree@@PAV1@@detail@opt@@YAXPAVCXMLTree@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10cb5f80 ?IsEmpty@?$TArray@VCXMLTree@@@@QBE_NXZ
// FUNCTION: SHH 0x10cb5f90 ??A?$TArray@VCXMLTree@@@@QAEAAVCXMLTree@@H@Z
// FUNCTION: SHH 0x10cb5fa0 ??A?$TArray@VCXMLTree@@@@QBEABVCXMLTree@@H@Z
// FUNCTION: SHH 0x10cb5fb0 ?End@?$TArray@VMXMLSchemaSpecifier@@@@QAEPAVMXMLSchemaSpecifier@@XZ
// FUNCTION: SHH 0x10cb5fc0 ?Back@?$TArray@VCXMLTree@@@@QAEAAVCXMLTree@@XZ
// FUNCTION: SHH 0x10cb5fd0 ??$Destroy@PAVCXMLTree@@@opt@@YAXPAVCXMLTree@@0@Z
// FUNCTION: SHH 0x10cb6000 ??$Destroy@PAVMXMLSchemaSpecifier@@@opt@@YAXPAVMXMLSchemaSpecifier@@0@Z
// FUNCTION: SHH 0x10cb6030 ??$UninitializedCopy@PAVCXMLTree@@PAV1@@opt@@YAXPAVCXMLTree@@00@Z
// FUNCTION: SHH 0x10cb6060 ??$UninitializedCopyOpt@PAVMXMLSchemaSpecifier@@PAV1@@detail@opt@@YAXPAVMXMLSchemaSpecifier@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10cb60f0 ??$Move@PAVCXMLTree@@PAV1@@opt@@YAXPAVCXMLTree@@00@Z
// FUNCTION: SHH 0x10cb6120 ??$MoveOpt@PAVMXMLSchemaSpecifier@@PAV1@@detail@opt@@YAXPAVMXMLSchemaSpecifier@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10cb6a40 ??1?$TArray@VCXMLTree@@@@UAE@XZ
// FUNCTION: SHH 0x10cb6b10 ?Clear@?$TArray@VCXMLTree@@@@QAEXXZ
// FUNCTION: SHH 0x10cb6b80 ?OnHeapReset@?$TArray@VCXMLTree@@@@UAEXXZ
// FUNCTION: SHH 0x10cb6be0 ??1?$TArray@VMXMLSchemaSpecifier@@@@UAE@XZ
// FUNCTION: SHH 0x10cb6cb0 ?OnHeapReset@?$TArray@VMXMLSchemaSpecifier@@@@UAEXXZ
// FUNCTION: SHH 0x10cb6d70 ?Erase@?$TArray@VCXMLTree@@@@QAEXPAVCXMLTree@@0@Z
// FUNCTION: SHH 0x10cb6e30 ?Reset@?$TArray@VMXMLSchemaSpecifier@@@@QAEXXZ
// FUNCTION: SHH 0x10cb6eb0 ?Erase@?$TArray@VMXMLSchemaSpecifier@@@@QAEXPAVMXMLSchemaSpecifier@@0@Z
// FUNCTION: SHH 0x10cb6f80 ?MoveToNewBuffer@?$TArray@VCXMLTree@@@@AAEXXZ
// FUNCTION: SHH 0x10cb6ff0 ??$UninitializedCopy@PAVMXMLSchemaSpecifier@@PAV1@@opt@@YAXPAVMXMLSchemaSpecifier@@00@Z
// FUNCTION: SHH 0x10cb7020 ?SetAllocLength@?$TArray@VCXMLTree@@@@QAEXH@Z
// FUNCTION: SHH 0x10cb7110 ??$Move@PAVMXMLSchemaSpecifier@@PAV1@@opt@@YAXPAVMXMLSchemaSpecifier@@00@Z
// FUNCTION: SHH 0x10cb73e0 ?Remove@?$TArray@VCXMLTree@@@@QAE_NH@Z
// FUNCTION: SHH 0x10cb7410 ?MoveToNewBuffer@?$TArray@VMXMLSchemaSpecifier@@@@AAEXXZ
// FUNCTION: SHH 0x10cb7480 ?Expand@?$TArray@VCXMLTree@@@@AAEXH@Z
// FUNCTION: SHH 0x10cb74f0 ?SetAllocLength@?$TArray@VMXMLSchemaSpecifier@@@@QAEXH@Z
// FUNCTION: SHH 0x10cb78a0 ?Add@?$TArray@VCXMLTree@@@@QAEHABVCXMLTree@@@Z
// FUNCTION: SHH 0x10cb79f0 ?Expand@?$TArray@VMXMLSchemaSpecifier@@@@AAEXH@Z
// FUNCTION: SHH 0x10cb7a60 ?Reserve@?$TArray@VMXMLSchemaSpecifier@@@@QAEXH@Z
// FUNCTION: SHH 0x10cb7ab0 ?AddAndGet@?$TArray@VCXMLTree@@@@QAEAAVCXMLTree@@ABV2@@Z
// FUNCTION: SHH 0x10cb7ae0 ?Push@?$TArray@VCXMLTree@@@@QAEXABVCXMLTree@@@Z
// FUNCTION: SHH 0x10cb7af0 ?Add@?$TArray@VMXMLSchemaSpecifier@@@@QAEHABVMXMLSchemaSpecifier@@@Z
// FUNCTION: SHH 0x10cb7c40 ??$Add@PBVMXMLSchemaSpecifier@@@?$TArray@VMXMLSchemaSpecifier@@@@QAEXPBVMXMLSchemaSpecifier@@0@Z
// FUNCTION: SHH 0x10cb83d0 ?Add@?$TArray@VMXMLSchemaSpecifier@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10cb8470 ??4?$TArray@VMXMLSchemaSpecifier@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10cb86a0 ??$placement_new@VCXMLTree@@V1@@@YAPAVCXMLTree@@PAXABV0@@Z

template CXMLTree& TArray<CXMLTree>::operator[](int _idx);
template const CXMLTree& TArray<CXMLTree>::operator[](int _idx) const;
template CXMLTree& TArray<CXMLTree>::Back();
template void TArray<MXMLSchemaSpecifier>::Reserve(int lengthToReserve);
template CXMLTree& TArray<CXMLTree>::AddAndGet(const CXMLTree& value);
template void TArray<CXMLTree>::Push(const CXMLTree& value);

template bool TArray<CXMLTree>::IsEmpty() const;
