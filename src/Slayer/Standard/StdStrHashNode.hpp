#ifndef STDSTRHASHNODE_HPP
#define STDSTRHASHNODE_HPP

#include "StdStrHashNode.h"
#include "StdAssert.h"



















// Returns how many strings use this text. The string table's own reference is not included.
inline int StringsManager::TStrHashNode::RefCount() const // FUNCTION: SHH 0x10c99940
{
	ASSERT(IsRegistered());
	return m_RefCount - 1;
}



// Counts one more string that uses this text.
inline void StringsManager::TStrHashNode::AddRef() // FUNCTION: SHH 0x10c99400
{
	ASSERT(IsRegistered());
	++m_RefCount;
}



// Counts one string less. Returns true when only the string table still refers to the node, so it can be freed.
inline bool StringsManager::TStrHashNode::RemoveRef() // FUNCTION: SHH 0x10c99740
{
	ASSERT(IsRegistered());
	--m_RefCount;
	return m_RefCount == 1;
}


// Always returns -1, because uses are not counted.
inline int StringsManager::TStrHashNode::UseCount() const
{
	return -1;
}







// Does nothing, because uses are not counted.
inline void StringsManager::TStrHashNode::ClearUseCount()
{
}
















// Returns the next node in the same hash chain, or null at the end.
inline const StringsManager::TStrHashNode* StringsManager::TStrHashNode::Next() const
{
	return m_Next;
}



// Returns the link to the next node, so that the string table can insert or remove nodes there.
inline StringsManager::TStrHashNode*& StringsManager::TStrHashNode::Next()
{
	return m_Next;
}


// Returns false only for the static empty string from EmptyStrHashNode(), which is not in the string table.
inline bool StringsManager::TStrHashNode::IsRegistered() const
{
	return m_RefCount != 0;
}

#endif
