#ifndef STDSTRHASHNODE_HPP
#define STDSTRHASHNODE_HPP

#include "StdStrHashNode.h"
#include "StdAssert.h"




















inline int StringsManager::TStrHashNode::RefCount() const // FUNCTION: SHH 0x10c99940
{
	ASSERT(IsRegistered());
	return m_RefCount - 1;
}




inline void StringsManager::TStrHashNode::AddRef() // FUNCTION: SHH 0x10c99400
{
	ASSERT(IsRegistered());
	++m_RefCount;
}




inline bool StringsManager::TStrHashNode::RemoveRef() // FUNCTION: SHH 0x10c99740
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
