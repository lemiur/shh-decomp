#include "StdStringManage.h"
#include "StdCriticalSection.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include <StdStrHashNode.hpp>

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
		inline TStrHashTable<N>::TStrHashTable() : m_AllocCounter(0), m_EmptyString(0)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				m_Nodes[i] = 0;
		}

		template <unsigned int N>
		inline TStrHashTable<N>::~TStrHashTable()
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
		inline const char* TStrHashTable<N>::Insert(const char* str)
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
		inline void TStrHashTable<N>::Erase(TStrHashNode* n)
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
		inline void TStrHashTable<N>::AccumulateNames(TArray<const char*>& dName)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				for (TStrHashNode* n = m_Nodes[i]; n; n = n->Next())
					dName.Add(n->Value());
		}

		template <unsigned int N>
		inline void TStrHashTable<N>::AccumulateRefCounts(TArray<int>& dCounter)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				for (TStrHashNode* n = m_Nodes[i]; n; n = n->Next())
					dCounter.Add(n->RefCount());
		}

		template <unsigned int N>
		inline void TStrHashTable<N>::AccumulateUseCounts(TArray<int>& dCounter)
		{
			for (unsigned int i = 0, size = Size(); i != size; ++i)
				for (TStrHashNode* n = m_Nodes[i]; n; n = n->Next())
					dCounter.Add(n->UseCount());
		}

		template <unsigned int N>
		inline void TStrHashTable<N>::ComputeHashDistribution(TArray<int>& dHashDistribution)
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
		inline unsigned int TStrHashTable<N>::ComputeHash(const char* str, unsigned int& length) const
		{
			length = 1;
			const unsigned int seed = 0x24955664;
			unsigned int hash = seed ^ *str;
			while (*++str)
			{
				hash += (*str + length) << ((length & 7) * 4);
				++length;
			}
			return hash;
		}





		template <unsigned int N>
		inline TStrHashNode* const* TStrHashTable<N>::Find(const char* str, unsigned int& length, bool requiredToBeInList, bool bUseBackupList) const
		{
			if (!*str)
			{
				length = 0;
				return &m_EmptyString;
			}

			const TStrHashNode* pOriginal;
			if (requiredToBeInList)
				pOriginal = TStrHashNode::CastFromCharPtr(str);
			unsigned int hash = ComputeHash(str, length);
			TStrHashNode* const* p = &m_Nodes[hash % N];
			for (; *p; p = &(*p)->Next())
			{
				const TStrHashNode& n = **p;
				if (requiredToBeInList)
				{
					if (pOriginal == *p)
						return p;
					else




						ASSERTMSG(length != n.Length() || StrCmp(n.Value(), str), TErrorString("String table conflict, string %s has mismatching data pointers!", n.Value(), pOriginal->Value()));
				}
				else if (length == n.Length() && !StrCmp(n.Value(), str))
					return p;
			}
			return p;
		}











		typedef TStrHashTable<7001> TStringRegistry;

		TStringRegistry* CreateHashTable() // STUB: SHH 0x10c983d0 // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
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






void StringsManager::QueryStringAllocs(int& output, bool clear) // STUB: SHH 0x10c98460 // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	TStringRegistry& table = TheHashTable();
	output = table.AllocCounter();
	if (clear)
		table.AllocCounter() = 0;
}


const char* StringsManager::RegisterString(const char* str) // STUB: SHH 0x10c98510 // The string return temporary and registry initialization emit different instructions.
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	const char* pString = TheHashTable().Insert(str ? str : "");
	return pString;

}



void StringsManager::AddStringRef(char* str) // STUB: SHH 0x10c985d0 // The critical-section guard occupies a different unwind slot.
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	TStrHashNode* n = TStrHashNode::CastFromCharPtr(str);
	if (n->IsRegistered())
		n->AddRef();
}



void StringsManager::UnregisterString(char* str) // STUB: SHH 0x10c98650 // The lock guard and node pointer occupy different stack slots in the unwind path.
{
	TCriticalSectionLocker lock(TCriticalSection::StdCriticalSection(STD_CRITSEC_TSTRING_REGISTERY));
	ASSERT(str);
	TStrHashNode* n = TStrHashNode::CastFromCharPtr(str);
	if (n->IsRegistered())
		TheHashTable().Erase(n);
}



void StringsManager::ClearStringUseCounts() // STUB: SHH 0x10c98730 // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
{
	TheHashTable().ClearStringUseCounts();
}
















int StringsManager::L_CompareEntry(const StringsManager::TStrEntry* p1, const StringsManager::TStrEntry* p2) // STUB: SHH 0x10c987a0 // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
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

void StringsManager::LogStrings() // STUB: SHH 0x10c98810 // The loop temporaries and logging exception cleanup frame differ.
{
	TStringRegistry& table = TheHashTable();
	TArray<const char*> dName;
	table.AccumulateNames(dName);
	TArray<int> dRefCount;
	table.AccumulateRefCounts(dRefCount);
	TArray<int> dUseCount;
	table.AccumulateUseCounts(dUseCount);
	TArray<int> dHashDistribution;
	table.ComputeHashDistribution(dHashDistribution);
	TArray<TStrEntry> dEntry;
	for (int i = 0; i < dName.Length(); ++i)
		dEntry.Add(TStrEntry(dRefCount[i], dUseCount[i], dName[i]));
	dEntry.Sort(L_CompareEntry);

	int totalStrings = 0;
	int totalChars = 0;
	int totalMemBytes = 0;
	for (int i = 0; i < dEntry.Length(); ++i)
	{
		const TStrEntry& entry = dEntry[i];
		totalStrings += entry.count;
		int length = StrLen(entry.pString);
		totalChars += length;
		totalMemBytes += TStrHashNode::ComputeRawMemorySize(length);
	}
	dEntry.Sort(L_CompareEntry);

	Log("==========================");
	Log(" Logging all strings");
	Log("==========================");
	Log(TErrorString("Total strings   : %6d", totalStrings));
	Log(TErrorString("Unique strings  : %6d", dEntry.Length()));
	Log(TErrorString("Total chars     : %6d", totalChars));
	Log(TErrorString("Total mem bytes : %6d", totalMemBytes));
	Log("==========================");
	for (int i = 0; i < dEntry.Length(); ++i)
		Log(TErrorString("[%7d] [%3d] %s", dEntry[i].count, dEntry[i].useCount, dEntry[i].pString));
	Log("==========================");
	for (int i = 0; i < dHashDistribution.Length(); ++i)
		Log(TErrorString("%d", dHashDistribution[i]));






}

void StringsManager::Init() // STUB: SHH 0x10c99020 // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
{

}

void StringsManager::Shutdown() // STUB: SHH 0x10c99030 // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
{
	delete &TheHashTable();
}
















// Compiler-generated in this object:
// STUB: SHH 0x10c99e80 ??_G?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@UAEPAXI@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c99fa0 ??_E?$TArray@UTStrEntry@StringsManager@@@@UAEPAXI@Z // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.


// STUB: SHH 0x10c99470 ??0?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAE@XZ // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c994f0 ?OnHeapSwitch@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@UAEXXZ // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c99500 ?OnHeapReset@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@UAEXXZ // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c99510 ?Insert@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEPBDPBD@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c996a0 ?Erase@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXPAUTStrHashNode@3@@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.

// STUB: SHH 0x10c997c0 ?ClearStringUseCounts@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXXZ // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c99830 ?AccumulateNames@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXAAU?$TArray@PBD@@@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c998b0 ?AccumulateRefCounts@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXAAU?$TArray@H@@@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.

// STUB: SHH 0x10c999a0 ?AccumulateUseCounts@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXAAU?$TArray@H@@@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c99a20 ?ComputeHashDistribution@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QAEXAAU?$TArray@H@@@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c99ab0 ??1?$TArray@UTStrEntry@StringsManager@@@@UAE@XZ // The shared TArray destructor emits a different sequence for the buffer cleanup.
// STUB: SHH 0x10c99bc0 ?OnHeapSwitch@?$TArray@UTStrEntry@StringsManager@@@@UAEXXZ // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
// STUB: SHH 0x10c99c00 ?OnHeapReset@?$TArray@UTStrEntry@StringsManager@@@@UAEXXZ // The shared OnHeapReset body emits a different sequence for the buffer cleanup.
// STUB: SHH 0x10c99ce0 ?Add@?$TArray@UTStrEntry@StringsManager@@@@QAEHABUTStrEntry@StringsManager@@@Z // The shared TArray::Add body stages the appended entry differently.
// STUB: SHH 0x10c99e50 ?Sort@?$TArray@UTStrEntry@StringsManager@@@@QAEXP6AHPBUTStrEntry@StringsManager@@0@Z@Z // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
// STUB: SHH 0x10c99ec0 ??1?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@UAE@XZ // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c99fe0 ?Find@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@QBEPBQAUTStrHashNode@3@PBDAAI_N2@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c9a1d0 ?At@?$TArray@UTStrEntry@StringsManager@@@@QAEAAUTStrEntry@StringsManager@@H@Z // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
// STUB: SHH 0x10c9a2c0 ?Sort@?$TArray@UTStrEntry@StringsManager@@@@QAEXHHP6AHPBUTStrEntry@StringsManager@@0@Z@Z // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
// STUB: SHH 0x10c9a3d0 ?Expand@?$TArray@UTStrEntry@StringsManager@@@@AAEXH@Z // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
// STUB: SHH 0x10c9a470 ?MoveToNewBuffer@?$TArray@UTStrEntry@StringsManager@@@@AAEXXZ // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
// STUB: SHH 0x10c9a550 ?ComputeHash@?$TStrHashTable@$0BLFJ@@?A0x13561710@StringsManager@@ABEIPBDAAI@Z // VC8 emits a different anonymous-namespace key, so the tool cannot locate the retail symbol in the object.
// STUB: SHH 0x10c9a5e0 ?SetAllocLength@?$TArray@UTStrEntry@StringsManager@@@@QAEXH@Z // The shared SetAllocLength body differs on the buffer allocation and copy path.
// STUB: SHH 0x10c9a820 ?Allocate@?$TArray@UTStrEntry@StringsManager@@@@CAPAUTStrEntry@StringsManager@@H@Z // The shared TArray allocator emits a different allocation expression.
// STUB: SHH 0x10c9a870 ?Erase@?$TArray@UTStrEntry@StringsManager@@@@QAEXPAUTStrEntry@StringsManager@@0@Z // The unit comparison reports MATCH, but the anonymous hash-table vtable cannot pass vtables.
