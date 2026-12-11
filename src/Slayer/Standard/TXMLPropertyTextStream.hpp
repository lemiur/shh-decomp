#ifndef TXMLPROPERTYTEXTSTREAM_HPP
#define TXMLPROPERTYTEXTSTREAM_HPP

#include "TXMLPropertyFormatter.h"
#include "TXMLPropertyLinks.h"









inline TXMLPropNodeLink* TXMLPropertyTextStream::GetCurrentNode() { ASSERT(m_pCurrent); return const_cast<TXMLPropNodeLink*>(m_pCurrent); }
inline const TXMLPropNodeLink* TXMLPropertyTextStream::GetCurrentNode() const { ASSERT(m_pCurrent); return m_pCurrent; }





template <class T>
inline void TXMLPropertyTextStreamReader::Deserialize(TXMLPropertyFormatter& f, const char* rootName, T& data, const TXMLPropNodeLink* pRoot)
{
	m_pCurrent = pRoot->GetChild();
	if (m_pCurrent)
	{
		if (StrICmp(*m_pCurrent->GetName(), rootName) == 0)
			data.XML_Serialize(f);
	}
}
template <class T>
inline void TXMLPropertyTextStreamReader::Serialize(TXMLPropertyFormatter& f, const char* rootName, T& data, TArchive& archive)
{ ASSERT(FALSE); }
template <class T>
inline bool TXMLPropertyTextStreamReader::XML_Attr(TXMLPropertyFormatter& f, const char* attrName, T& data)
{
	ValidateName(attrName);
	return GetCurrentNode()->DeserializeAttribute(attrName, data);
}
template <class T> inline bool TXMLPropertyTextStreamReader::XML_EnumAttr(TXMLPropertyFormatter& f, const char* attrName, T& data, const char* const* enumList)
{
	ValidateName(attrName);
	TString temp;
	if (!GetCurrentNode()->DeserializeAttribute(attrName, temp))
		return false;
	for (unsigned int i = 0; enumList[i]; ++i)
	{
		if (StrICmp(temp.GetBufPtr(), enumList[i]) == 0)
		{
			data = static_cast<T>(i);
			return true;
		}
	}
	return false;
}



template <class T>
inline void TXMLPropertyTextStreamReader::XML_ChildValue(TXMLPropertyFormatter& f, const char* elementName, T& data)
{
	const TXMLPropNodeLink* pNode = FindChild(elementName, 0, 0);
	if (pNode)
	{
		pNode->DeserializeValue(data);
	}
}
template <class T> inline void TXMLPropertyTextStreamReader::XML_ChildValueList(TXMLPropertyFormatter& f, const char* elementName, TArray<T>& list)
{
	int nElements = 0;
	for (const TXMLPropNodeLink* pWalk = GetCurrentNode()->GetChild(); pWalk; pWalk = pWalk->GetSibling())
	{
		if (StrICmp(*pWalk->GetName(), elementName) == 0)
		{
			++nElements;
		}
	}

	list.Reserve(nElements);
	for (const TXMLPropNodeLink* pWalk = GetCurrentNode()->GetChild(); pWalk; pWalk = pWalk->GetSibling())
	{
		if (StrICmp(*pWalk->GetName(), elementName) == 0)
		{

			list.Add(T());
			if (!pWalk->DeserializeValue(list[list.Length() - 1]))
				list.Remove(list.Length() - 1);
		}
	}

}
template <class T> inline void TXMLPropertyTextStreamReader::XML_Element(TXMLPropertyFormatter& f, const char* name, T& data, const char* selectAttrValue, const char* selectAttrName)
{
	const TXMLPropNodeLink* pParent = m_pCurrent;
	if (const TXMLPropNodeLink* pNode = FindChild(name, selectAttrValue, selectAttrName))
	{
		m_pCurrent = pNode;
		XML_SerializationDelegate(data, f);
		m_pCurrent = pParent;
	}
}
template <class T> inline void TXMLPropertyTextStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const int max)
{
	int nElements = 0;
	const TXMLPropNodeLink* pFirstChildNode = FindChild(name, 0, 0);


	if (pFirstChildNode)
	{
		const TXMLPropNodeLink* pNode = pFirstChildNode;

		do
		{
			++nElements;
		}
		while ((pNode = pNode->GetSibling(name)) != 0 && nElements < max);
	}

	if (nElements)
	{
		const TXMLPropNodeLink* pNode = pFirstChildNode;
		int count = 0;

		list.Reserve(nElements);

		do
		{
			const TXMLPropNodeLink* pParent = m_pCurrent;

			m_pCurrent = pNode;


			T& data = list.AddAndGet(); // the default argument, as SetLength in the binary reader

			XML_SerializationDelegate(data, f);


			m_pCurrent = pParent;
			++count;
			pNode = pNode->GetSibling(name);
		}
		while (count < nElements);
	}
}







template <class T> inline void TXMLPropertyTextStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const T& value, const int max)
{
	int nElements = 0;
	const TXMLPropNodeLink* pFirstChildNode = FindChild(name, 0, 0);
	if (pFirstChildNode)
	{
		const TXMLPropNodeLink* pNode = pFirstChildNode;
		do
		{
			++nElements;
			pNode = pNode->GetSibling(name);
		}
		while (pNode && nElements < max);
	}
	if (nElements)
	{
		const TXMLPropNodeLink* pNode = pFirstChildNode;
		int count = 0;
		list.Reserve(nElements);
		do
		{
			const TXMLPropNodeLink* pParent = m_pCurrent;
			m_pCurrent = pNode;
			list.Add(value);
			XML_SerializationDelegate(list[list.Length() - 1], f);
			m_pCurrent = pParent;
			++count;
			pNode = pNode->GetSibling(name);
		}
		while (count < nElements);
	}
}
template <class T> inline void TXMLPropertyTextStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, T* array, int& arrayLength, int max)
{
	const char* elementName = T::XML_GetName();
	const TXMLPropNodeLink* pChild = FindChild(name, 0, 0);
	if (pChild)
	{
		arrayLength = 0;
		do
		{
			const TXMLPropNodeLink* pParent = m_pCurrent;
			m_pCurrent = pChild;
			XML_SerializationDelegate(array[arrayLength++], f);
			m_pCurrent = pParent;
			pChild = pChild->GetSibling(name);
		} while (pChild && arrayLength < max);
	}
}



template <class T, class Factory> inline void TXMLPropertyTextStreamReader::XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& controller, TArray<T*>& list, const int max)
{
	int num = 0;
	for (const TXMLPropNodeLink* pChild = GetCurrentNode()->GetChild(); pChild && num < max; pChild = pChild->GetSibling())
	{
		const TXMLPropNodeLink* pOld = m_pCurrent;
		m_pCurrent = pChild;

		if (T* pNew = controller(f, *pChild->GetName()))
		{
			list.Add(pNew);
			++num;
		}

		m_pCurrent = pOld;
	}
}
// Inline, but VC8 /Ob1 keeps the loop out of line; its callers reserve its locals.
inline const TXMLPropNodeLink* TXMLPropertyTextStream::FindChild(const char* name, const char* attrName, const char* attrValue) const // FUNCTION: SHH 0x101b2e50
{
	for (const TXMLPropNodeLink* pChild = GetCurrentNode()->GetChild(); pChild; pChild = pChild->GetSibling())
		if (pChild->MeetsCriteria(name, attrName, attrValue))
			return pChild;
	return 0;
}



















template <class T> inline void TXMLPropertyTextStreamWriter::Serialize(TXMLPropertyFormatter& f, const char* rootName, T& data, TArchive& archive)
{
	TXMLPropNodeLink* pRoot = new TXMLPropNodeLink(rootName);
	m_pCurrent = pRoot;
	data.XML_Serialize(f);
	pRoot->Serialize(archive, 0);
	delete pRoot;
	m_pCurrent = 0;
}
template <class T> inline void TXMLPropertyTextStreamWriter::Deserialize(TXMLPropertyFormatter& f, const char* rootName, T& data, const TXMLPropNodeLink* pRoot)
{
	ASSERT(FALSE);
}
template <class T> inline bool TXMLPropertyTextStreamWriter::XML_Attr(TXMLPropertyFormatter& f, const char* attrName, T& data)
{
	GetCurrentNode()->SerializeAttribute(attrName, data);
	return true;
}
template <class T> inline bool TXMLPropertyTextStreamWriter::XML_EnumAttr(TXMLPropertyFormatter& f, const char* attrName, T& data, const char* const* enumList)
{
	int count = 0;
	for (unsigned int i = 0; enumList[i]; ++i)
		++count;
	if (data < count)
	{
		TString temp(enumList[data]);
		if (!temp.IsEmpty())
			GetCurrentNode()->SerializeAttribute(attrName, temp);
	}
	return true;
}





template <class T> inline void TXMLPropertyTextStreamWriter::XML_ChildValue(TXMLPropertyFormatter& f, const char* elementName, T& data)
{
	TXMLPropNodeLink* pNode = new TXMLPropNodeLink(elementName);
	pNode->SerializeValue(data);
	GetCurrentNode()->AddChild(pNode);
}
template <class T> inline void TXMLPropertyTextStreamWriter::XML_ChildValueList(TXMLPropertyFormatter& f, const char* elementName, TArray<T>& list)
{
	for (int i = 0; i < list.Length(); ++i)
	{
		TXMLPropNodeLink* pNode = new TXMLPropNodeLink(elementName);
		pNode->SerializeValue(list[i]);
		GetCurrentNode()->AddChild(pNode);
	}
}
template <class T> inline void TXMLPropertyTextStreamWriter::XML_Element(TXMLPropertyFormatter& f, const char* name, T& data, const char* selectAttrValue, const char* selectAttrName)
{
	const TXMLPropNodeLink* pParent = m_pCurrent;
	TXMLPropNodeLink* pNode = new TXMLPropNodeLink(name);
	if (selectAttrValue)
		pNode->AddAttr(new TXMLPropAttrLink(selectAttrName, selectAttrValue));
	const_cast<TXMLPropNodeLink*>(m_pCurrent)->AddChild(pNode);
	m_pCurrent = pNode;
	XML_SerializationDelegate(data, f);
	m_pCurrent = pParent;
}
template <class T> inline void TXMLPropertyTextStreamWriter::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const int max)
{
	const TXMLPropNodeLink* pParent = m_pCurrent;
	for (int i = 0; i < list.Length() && i < max; ++i)
	{
		TXMLPropNodeLink* pChild = new TXMLPropNodeLink(name);
		const_cast<TXMLPropNodeLink*>(m_pCurrent)->AddChild(pChild);
		m_pCurrent = pChild;
		XML_SerializationDelegate(list[i], f);
		m_pCurrent = pParent;
	}
}
template <class T> inline void TXMLPropertyTextStreamWriter::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, const T& value, const int max)
{
	const TXMLPropNodeLink* pParent = m_pCurrent;
	for (int i = 0; i < list.Length() && i < max; ++i)
	{
		TXMLPropNodeLink* pNode = new TXMLPropNodeLink(name);
		const_cast<TXMLPropNodeLink*>(m_pCurrent)->AddChild(pNode);
		m_pCurrent = pNode;
		XML_SerializationDelegate(list[i], f);
		m_pCurrent = pParent;
	}
}
template <class T> inline void TXMLPropertyTextStreamWriter::XML_ElementList(TXMLPropertyFormatter& f, const char* name, T* array, int& arrayLength, int max)
{
	const char* elementName = T::XML_GetName();
	for (int i = 0; i < arrayLength && i < max; ++i)
	{
		TXMLPropNodeLink* pChild = new TXMLPropNodeLink(name);
		const_cast<TXMLPropNodeLink*>(m_pCurrent)->AddChild(pChild);
		const TXMLPropNodeLink* pParent = m_pCurrent;
		m_pCurrent = pChild;
		XML_SerializationDelegate(array[i], f);
		m_pCurrent = pParent;
	}
}
template <class T, class Factory> inline void TXMLPropertyTextStreamWriter::XML_ElementInstanceList(TXMLPropertyFormatter& f, const Factory& controller, TArray<T*>& list, const int max)
{
	const TXMLPropNodeLink* pParent = m_pCurrent;
	for (int i = 0; i < list.Length() && i < max; ++i)
	{
		TXMLPropNodeLink* pChild = new TXMLPropNodeLink(list[i]->XML_GetInstName());
		const_cast<TXMLPropNodeLink*>(m_pCurrent)->AddChild(pChild);
		m_pCurrent = pChild;
		list[i]->XML_Serialize(f);
		m_pCurrent = pParent;
	}
}























inline bool TXMLPropertyTextStreamReader::XML_ChildValueExists(TXMLPropertyFormatter& f, const char* elementName) { return FindChild(elementName, 0, 0) != 0; }
inline bool TXMLPropertyTextStreamWriter::XML_ChildValueExists(TXMLPropertyFormatter& f, const char* elementName) { return true; }

#endif
