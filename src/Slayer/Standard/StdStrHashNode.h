// StdStrHashNode.h -- a registered string: the node TString::pData points into. The X360 PDB records the
// accessors in stdstrhashnode.hpp (lines 11-118); they are kept with the class here.
#ifndef STDSTRHASHNODE_H
#define STDSTRHASHNODE_H

#include <stddef.h>

namespace StringsManager
{
	struct TStrHashNode {
		const char* Value() const { return m_Value; } // FUNCTION: SHH 0x1009a580
		int Length() const { return m_Length; } // FUNCTION: SHH 0x1009a590
		int RefCount() const; // stdstrhashnode.hpp:27
		void AddRef(); // stdstrhashnode.hpp:36
		bool RemoveRef(); // stdstrhashnode.hpp:45
		void AddUse() {} // FUNCTION: SHH 0x1009a5a0
		int UseCount() const; // stdstrhashnode.hpp:54
		void ClearUseCount(); // stdstrhashnode.hpp:66
		const TStrHashNode* Next() const; // stdstrhashnode.hpp:86
		TStrHashNode*& Next(); // stdstrhashnode.hpp:94
		bool IsRegistered() const; // stdstrhashnode.hpp:101
		static const TStrHashNode* CastFromCharPtr(const char* str) { return reinterpret_cast<const TStrHashNode*>(str - offsetof(TStrHashNode, m_Value)); } // FUNCTION: SHH 0x1009a5b0
		// A registered string's characters are the tail of its node, so the node is found from them.
		static TStrHashNode* CastFromCharPtr(char* str) { return reinterpret_cast<TStrHashNode*>(str - offsetof(TStrHashNode, m_Value)); } // FUNCTION: SHH 0x1009a5c0
		static unsigned int ComputeRawMemorySize(int length); // stdstrhashnode.cpp:687
		struct empty_ctor_helper {
		}; // sizeof 0x1
	private:
		friend TStrHashNode& EmptyStrHashNode();
		friend void CreateStrHashNode(TStrHashNode** p, const char* value, int length);
		friend void DestroyStrHashNode(TStrHashNode** p);
		TStrHashNode(empty_ctor_helper); // stdstrhashnode.cpp:715
		TStrHashNode(const char* value, int length); // stdstrhashnode.cpp:671

		TStrHashNode(const TStrHashNode&);
		~TStrHashNode(); // stdstrhashnode.cpp:679
		TStrHashNode& operator=(const TStrHashNode&);
		static TStrHashNode& MSVC_BugWorkaround(); // stdstrhashnode.cpp:721
		TStrHashNode* m_Next; /* +0x000 */
		unsigned int m_RefCount; /* +0x004 */
		unsigned short m_Length; /* +0x008 */
		char m_Value[1]; /* +0x00A */
	}; // sizeof 0xC

	TStrHashNode& EmptyStrHashNode();
	void CreateStrHashNode(TStrHashNode** p, const char* value, int length);
	void DestroyStrHashNode(TStrHashNode** p);
	void GetDebugInfo(unsigned int& numBytesInUse, unsigned int& numStringsInUse,
		unsigned int& lgBlockCount, unsigned int& medBlockCount, unsigned int& smBlockCount,
		unsigned int& lgBlocksAllocated, unsigned int& medBlocksAllocated, unsigned int& smBlocksAllocated,
		unsigned int& bytesWasted, unsigned int& largeStringBytes);
}

#endif
