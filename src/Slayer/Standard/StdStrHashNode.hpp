#ifndef STDSTRHASHNODE_HPP
#define STDSTRHASHNODE_HPP

#include "StdStrHashNode.h"
#include "StdAssert.h"




















inline int StringsManager::TStrHashNode::RefCount() const // STUB: SHH 0x10c99940 // The header assertion filename has different directory capitalization.
{
	ASSERT(IsRegistered());
	return m_RefCount - 1;
}




inline void StringsManager::TStrHashNode::AddRef() // STUB: SHH 0x10c99400 // The header assertion filename has different directory capitalization.
{
	ASSERT(IsRegistered());
	++m_RefCount;
}




inline bool StringsManager::TStrHashNode::RemoveRef() // STUB: SHH 0x10c99740 // The header assertion filename has different directory capitalization.
{
	ASSERT(IsRegistered());
	--m_RefCount;
	return m_RefCount == 1;
}



inline int StringsManager::TStrHashNode::UseCount() const
{
	return -1;
}








inline void StringsManager::TStrHashNode::ClearUseCount()
{
}

















inline const StringsManager::TStrHashNode* StringsManager::TStrHashNode::Next() const
{
	return m_Next;
}




inline StringsManager::TStrHashNode*& StringsManager::TStrHashNode::Next()
{
	return m_Next;
}



inline bool StringsManager::TStrHashNode::IsRegistered() const
{
	return m_RefCount != 0;
}

#endif
