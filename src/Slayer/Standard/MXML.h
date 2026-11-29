#ifndef MXML_H
#define MXML_H

#include "StdDynArray.h"
#include "StdString.h"

struct TStdFileHandle;

struct TXMLData
{
	TString tag;
	TString value;
};

class MXMLSchemaSpecifier
{
public:
	MXMLSchemaSpecifier(const char* pszURI, const char* pszXSD, const char* pszNamespaceQualifier) // FUNCTION: SHH 0x10cb5110
		: m_strURI(pszURI), m_strXSD(pszXSD)
	{
		if (pszNamespaceQualifier)
			m_strNamespaceQualifier = pszNamespaceQualifier;
	}
	virtual ~MXMLSchemaSpecifier() {} // FUNCTION: SHH 0x10cb51b0
	TString GetXSD() { return m_strXSD; } // FUNCTION: SHH 0x10cb5230
	TString GetURI() { return m_strURI; } // FUNCTION: SHH 0x10cb5260
	TString GetNamespaceQualifier() { return m_strNamespaceQualifier; } // FUNCTION: SHH 0x10cb5290
protected:
	TString m_strURI;
	TString m_strXSD;
	TString m_strNamespaceQualifier;
};

class CXMLTree
{
protected:
	TXMLData m_data;
	TArray<CXMLTree> m_node;
	TArray<MXMLSchemaSpecifier> m_Schemas;
	CXMLTree* m_pParent;
	unsigned int m_nChildID;
	unsigned int m_nLevel;
	bool m_bConvertToSpaces;
	void ToSpaces(char* pszString);
	void ToUnderscores(char* pszString);
public:
	CXMLTree();
	CXMLTree(const CXMLTree& xmltree);
	virtual ~CXMLTree();
	CXMLTree& operator=(const CXMLTree& aXMLTree);
	void CopyTree(const CXMLTree& aXMLTree);
	bool IsConvertToSpacesEnabled();
	void EnableConvertToSpaces(bool bEnable);
	CXMLTree* FindKey(const char* pszKey, bool bDepthFirst);
	CXMLTree* FindDescendentKey(const char* pszKey, bool bDepthFirst);
	CXMLTree* FindChildKey(const char* pszKey);
	CXMLTree* FindKeyPath(const char* pszKeyPath);
	CXMLTree* Add(const char* pszKey);
	CXMLTree* Push(const char* pszKey, const char* pszValue);
	CXMLTree* Pop();
	CXMLTree* GetParent() { return m_pParent; } // FUNCTION: SHH 0x10cb52f0
	int ChildCount();
	void RemoveChildren();
	bool RemoveChild(int nChild);
	void SetKey(const char* pszKey);
	void SetValue(const char* pszValue) { m_data.value = pszValue; } // FUNCTION: SHH 0x10104910
	TString GetKey();
	bool IsKey(const char* pszCompareKey);
	TString GetValue() { return m_data.value; } // FUNCTION: SHH 0x10104920
	TString& GetValueReference();
	TString& GetKeyReference();
	bool SaveNode(const TStdFileHandle*& fileHandle, int nLevel);
	void BindToSchema(const char* pszURI, const char* pszXSDFile, const char* pszNamespaceQualifier);
	TString CreateSchemasString();
	CXMLTree* GetChild(int nIndex);
	bool IsParentKey(const char* pszParentKey);
	int HasChildKey(const char* pszChildKey);
};

enum ETokenType
{
	TokenError = 0,
	TokenBegin = 1,
	TokenEnd = 2,
	TokenValue = 3,
	TokenComment = 4,
	TokenID = 5,
};

class MXML
{
protected:
	CXMLTree m_XMLTree;
private:
	CXMLTree* m_pNode;
	char* m_pFile;
	unsigned int m_nFilePos;
	int m_nTextLength;
	unsigned int m_nFileSize;
public:
	MXML();
	~MXML();
	CXMLTree* GetRoot() { return &m_XMLTree; } // FUNCTION: SHH 0x10104950
	CXMLTree* FindNode(const char*);
	bool Load(const char* pszFilename);
	bool Save(const char* pszFilename, const char* pszFileComment);
	ETokenType ReadToken();
	int ReadValue(unsigned int startPos);
	bool ReadNodes();
	CXMLTree* GetCurrentNode();
	unsigned int GetFileSize();
	unsigned int SeekChar(char aCharacter, unsigned int startPos);
	int SeekAlphaChar(unsigned int startPos);
	void MakeString();
};

#endif
