#include "StdStringManage.h"
#include "StdCriticalSection.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include <StdStrHashNode.hpp>
#include <exception>
namespace StringsManager
{
	struct TStrEntry
	{
		int count;
		int useCount;
		const char* pString;
		TStrEntry(int c, int u, const char* s) : count(c), useCount(u), pString(s) {}
	};

	int L_CompareEntry(const TStrEntry* p1, const TStrEntry* p2);

	namespace
	{
		template <unsigned int N>
		struct TStrHashTable : public TStdContainerManaged
		{
			TStrHashTable();
			virtual ~TStrHashTable();
			int& AllocCounter() { return m_AllocCounter; }
			const char* Insert(const char* str);
			void Erase(TStrHashNode* n);
			void ClearStringUseCounts();
			void AccumulateNames(TArray<const char*>& dName);
			void AccumulateRefCounts(TArray<int>& dCounter);
			void AccumulateUseCounts(TArray<int>& dCounter);
			void ComputeHashDistribution(TArray<int>& dHashDistribution);
			void CountCollisions(unsigned int&, unsigned int&, unsigned int&) const;
			virtual void OnHeapSwitch() {}
			virtual void OnHeapReset() {}

		private:
			int m_AllocCounter;
			TStrHashNode* m_EmptyString;
			TStrHashNode* m_Nodes[N];

			unsigned int Size() const { return N; }
			unsigned int ComputeHash(const char* str, unsigned int& length) const;

		public:
			TStrHashNode* const* Find(const char* str, unsigned int& length, bool requiredToBeInList, bool bUseBackupList) const;
		};





































































		template <unsigned int N>
		TStrHashTable<N>::TStrHashTable() : m_AllocCounter(0), m_EmptyString(0)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				m_Nodes[i] = 0;
		}

		template <unsigned int N>
		TStrHashTable<N>::~TStrHashTable()
		{
			Managed_UnRegister();
			for (unsigned int i = 0, size = Size(); i != size; ++i)
			{
				while (m_Nodes[i])
					DestroyStrHashNode(&m_Nodes[i]);
			}
			if (m_EmptyString)
				DestroyStrHashNode(&m_EmptyString);
		}












		template <unsigned int N>
		const char* TStrHashTable<N>::Insert(const char* str)
		{
			ASSERT(str);
			Managed_Register();

			unsigned int length;
			TStrHashNode** p = const_cast<TStrHashNode**>(Find(str, length, false, false));
			if (!*p)
			{
				++AllocCounter();
				CreateStrHashNode(p, str, length);








				ASSERTMSG(*p, "Failed to allocate hash node!");
			}
			TStrHashNode* n = *p;
			n->AddRef();
			return n->Value();
		}


		template <unsigned int N>
		void TStrHashTable<N>::Erase(TStrHashNode* n)
		{
			unsigned int length;
			TStrHashNode** p = const_cast<TStrHashNode**>(Find(n->Value(), length, false, false));
			if (!p)
			{
				if (n)
				{
					p = &n;
					DestroyStrHashNode(p);
				}
			}
			else if (*p && (*p)->RemoveRef())
			{
				DestroyStrHashNode(p);
			}
		}








		template <unsigned int N>
		void TStrHashTable<N>::ClearStringUseCounts()
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				for (TStrHashNode* n = m_Nodes[i]; n; n = n->Next())
					n->ClearUseCount();
		}

		template <unsigned int N>
		void TStrHashTable<N>::AccumulateNames(TArray<const char*>& dName)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				for (TStrHashNode* n = m_Nodes[i]; n; n = n->Next())
					dName.Add(n->Value());
		}

		template <unsigned int N>
		void TStrHashTable<N>::AccumulateRefCounts(TArray<int>& dCounter)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				for (TStrHashNode* n = m_Nodes[i]; n; n = n->Next())
					dCounter.Add(n->RefCount());
		}

		template <unsigned int N>
		void TStrHashTable<N>::AccumulateUseCounts(TArray<int>& dCounter)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				for (TStrHashNode* n = m_Nodes[i]; n; n = n->Next())
					dCounter.Add(n->UseCount());
		}

		template <unsigned int N>
		void TStrHashTable<N>::ComputeHashDistribution(TArray<int>& dHashDistribution)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
			{
				int count = 0;
				for (TStrHashNode* n = m_Nodes[i]; n; n = n->Next())
					++count;
				dHashDistribution.Add(count);
			}
		}

























		template <unsigned int N>
		unsigned int TStrHashTable<N>::ComputeHash(const char* str, unsigned int& length) const
		{
			length = 1;
			const unsigned int seed = 0x24955664;
			unsigned int hash = seed ^ *str;
			while (*++str)
			{
				hash += (length + *str) << ((length & 7) * 4);
				++length;
			}
			return hash;
		}





		template <unsigned int N>
		TStrHashNode* const* TStrHashTable<N>::Find(const char* str, unsigned int& length, bool requiredToBeInList, bool bUseBackupList) const
		{
			if (!*str)
			{
				length = 0;
				return &m_EmptyString;
			}

			const TStrHashNode* pOrig;
			if (requiredToBeInList)
				pOrig = TStrHashNode::CastFromCharPtr(str);
			unsigned int hash = ComputeHash(str, length);
			TStrHashNode* const* p = &m_Nodes[hash % N];
			for (; *p; p = &(*p)->Next())
			{
				const TStrHashNode& n = **p;
				if (requiredToBeInList)
				{
					if (pOrig == *p)
						return p;
					else




						ASSERTMSG(length != n.Length() || StrCmp(n.Value(), str), TErrorString("String table conflict, string %s has mismatching data pointers!", n.Value(), pOrig->Value()));
				}
				else if (length == n.Length() && !StrCmp(n.Value(), str))
					return p;
			}
			return p;
		}











		typedef TStrHashTable<7001> TStringRegistry;
		// Creates the empty table of shared strings and books its memory under strings.
		TStringRegistry* CreateHashTable() // FUNCTION: SHH 0x10c983d0
		{
			Mem_Cat_SetStrings(true);
			TStringRegistry* t = new TStringRegistry;
			Mem_Cat_SetStrings(false);
			return t;
		}

		inline TStringRegistry& TheHashTable()
		{
			static TStringRegistry* t = CreateHashTable();
			return *t;
		}
	}
}




// Reports how many new texts were added to the string table since the counter was last cleared. With clear set,
// the counter starts again at 0.
void StringsManager::QueryStringAllocs(int& output, bool clear) // FUNCTION: SHH 0x10c98460
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	TStringRegistry& table = TheHashTable();
	output = table.AllocCounter();
	if (clear)
		table.AllocCounter() = 0;
}

// Returns the shared copy of a text, adding it to the table if it is new. Null counts as an empty text.
const char* StringsManager::RegisterString(const char* str) // FUNCTION: SHH 0x10c98510
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	const char* pString = TheHashTable().Insert(str ? str : "");
	return pString;

}


// Counts one more user of a shared text. The static empty string, which is not in the table, is left alone.
void StringsManager::AddStringRef(char* str) // FUNCTION: SHH 0x10c985d0
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	TStrHashNode* n = TStrHashNode::CastFromCharPtr(str);
	if (n->IsRegistered())
		n->AddRef();
}


// Counts one user less of a shared text and frees the text when nobody uses it any more.
void StringsManager::UnregisterString(char* str) // FUNCTION: SHH 0x10c98650
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	ASSERT(str);
	TStrHashNode* n = TStrHashNode::CastFromCharPtr(str);
	if (n->IsRegistered())
		TheHashTable().Erase(n);
}


// Has no effect: it visits every shared string, but uses of a string are not counted.
void StringsManager::ClearStringUseCounts() // FUNCTION: SHH 0x10c98730
{
	TheHashTable().ClearStringUseCounts();
}














// Sort order for LogStrings(): the strings with the most references come first, equal ones by name, ignoring
// case. The use counts are compared before that, but they are always -1 and decide nothing.
int StringsManager::L_CompareEntry(const StringsManager::TStrEntry* p1, const StringsManager::TStrEntry* p2) // FUNCTION: SHH 0x10c987a0
{
	if (p1->useCount > p2->useCount)
		return -1;
	if (p1->useCount < p2->useCount)
		return 1;
	if (p1->count > p2->count)
		return -1;
	if (p1->count < p2->count)
		return 1;
	return StrICmp(p1->pString, p2->pString);
}
// Logs the total memory of all shared strings, then each one with its counts, then the hash chain lengths.
void StringsManager::LogStrings() // FUNCTION: SHH 0x10c98810
{
	TStringRegistry& t = TheHashTable();

	TArray<const char*> dString;
	t.AccumulateNames(dString);

	TArray<int> dCount;
	t.AccumulateRefCounts(dCount);

	TArray<int> dUseCount;
	t.AccumulateUseCounts(dUseCount);

	TArray<int> dHashDistribution;
	t.ComputeHashDistribution(dHashDistribution);

	TArray<TStrEntry> dEntry;
	for (int i = 0, len = dString.Length(); i != len; ++i)
		dEntry.Add(TStrEntry(dCount[i], dUseCount[i], dString[i]));
	dEntry.Sort(L_CompareEntry);

	int totalStrings = 0;
	int totalCharacters = 0;
	int totalMem = 0;
	for (int i = 0, len = dEntry.Length(); i != len; ++i)
	{
		const TStrEntry& entry = dEntry[i];
		totalStrings += entry.count;
		int length = StrLen(entry.pString);
		totalCharacters += length + 1;
		int memSize = ((TStrHashNode::ComputeRawMemorySize(length) + 15) & ~15) + 16;
		totalMem += memSize;
	}

	dEntry.Sort(L_CompareEntry);

	Log(TErrorString("=========================="));
	Log(TErrorString(" Logging all strings"));
	Log(TErrorString("=========================="));
	Log(TErrorString("Total strings   : %6d", totalStrings));
	Log(TErrorString("Unique strings  : %6d", dEntry.Length()));
	Log(TErrorString("Total chars     : %6d", totalCharacters));
	Log(TErrorString("Total mem bytes : %6d", totalMem));
	Log(TErrorString("=========================="));
	for (int i = 0, len = dEntry.Length(); i != len; ++i)
		Log(TErrorString("[%7d] [%3d] %s", dEntry[i].useCount, dEntry[i].count, dEntry[i].pString));
	Log(TErrorString("=========================="));
	for (int i = 0, len = dHashDistribution.Length(); i != len; ++i)
		Log(TErrorString("%d", dHashDistribution[i]));
}
// Does nothing; the string table is created when it is first needed.
void StringsManager::Init() // FUNCTION: SHH 0x10c99020
{

}
// Frees the string table with all texts still in it. No string may be registered or released after this.
void StringsManager::Shutdown() // FUNCTION: SHH 0x10c99030
{
	delete &TheHashTable();
}
















// Compiler-generated in this object:
// FUNCTION: SHH 0x10c99e80 ??_G?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10c99fa0 ??_E?$TArray@UTStrEntry@StringsManager@@@@UAEPAXI@Z


// FUNCTION: SHH 0x10c99470 ??0?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAE@XZ
// FUNCTION: SHH 0x10c994f0 ?OnHeapSwitch@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@UAEXXZ
// FUNCTION: SHH 0x10c99500 ?OnHeapReset@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@UAEXXZ
// FUNCTION: SHH 0x10c99510 ?Insert@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEPBDPBD@Z
// FUNCTION: SHH 0x10c996a0 ?Erase@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXPAUTStrHashNode@3@@Z

// FUNCTION: SHH 0x10c997c0 ?ClearStringUseCounts@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXXZ
// FUNCTION: SHH 0x10c99830 ?AccumulateNames@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXAAU?$TArray@PBD@@@Z
// FUNCTION: SHH 0x10c998b0 ?AccumulateRefCounts@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXAAU?$TArray@H@@@Z

// FUNCTION: SHH 0x10c999a0 ?AccumulateUseCounts@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXAAU?$TArray@H@@@Z
// FUNCTION: SHH 0x10c99a20 ?ComputeHashDistribution@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXAAU?$TArray@H@@@Z
// FUNCTION: SHH 0x10c99ab0 ??1?$TArray@UTStrEntry@StringsManager@@@@UAE@XZ
// FUNCTION: SHH 0x10c99bc0 ?OnHeapSwitch@?$TArray@UTStrEntry@StringsManager@@@@UAEXXZ
// FUNCTION: SHH 0x10c99c00 ?OnHeapReset@?$TArray@UTStrEntry@StringsManager@@@@UAEXXZ
// FUNCTION: SHH 0x10c99ce0 ?Add@?$TArray@UTStrEntry@StringsManager@@@@QAEHABUTStrEntry@StringsManager@@@Z
// FUNCTION: SHH 0x10c99e50 ?Sort@?$TArray@UTStrEntry@StringsManager@@@@QAEXP6AHPBUTStrEntry@StringsManager@@0@Z@Z
// FUNCTION: SHH 0x10c99ec0 ??1?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@UAE@XZ
// FUNCTION: SHH 0x10c99fe0 ?Find@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QBEPBQAUTStrHashNode@3@PBDAAI_N2@Z
// FUNCTION: SHH 0x10c9a1d0 ?At@?$TArray@UTStrEntry@StringsManager@@@@QAEAAUTStrEntry@StringsManager@@H@Z
// FUNCTION: SHH 0x10c9a2c0 ?Sort@?$TArray@UTStrEntry@StringsManager@@@@QAEXHHP6AHPBUTStrEntry@StringsManager@@0@Z@Z
// FUNCTION: SHH 0x10c9a3d0 ?Expand@?$TArray@UTStrEntry@StringsManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10c9a470 ?MoveToNewBuffer@?$TArray@UTStrEntry@StringsManager@@@@AAEXXZ
// FUNCTION: SHH 0x10c9a550 ?ComputeHash@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@ABEIPBDAAI@Z
// FUNCTION: SHH 0x10c9a5e0 ?SetAllocLength@?$TArray@UTStrEntry@StringsManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10c9a820 ?Allocate@?$TArray@UTStrEntry@StringsManager@@@@CAPAUTStrEntry@StringsManager@@H@Z
// FUNCTION: SHH 0x10c9a870 ?Erase@?$TArray@UTStrEntry@StringsManager@@@@QAEXPAUTStrEntry@StringsManager@@0@Z
