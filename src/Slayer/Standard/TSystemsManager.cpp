#include "TSystemsManager.h"
#include "StdDynArray.hpp"
#include <exception>
struct TSystemsManagerData
{
	TSystemsManagerData() : m_pFirst(0), m_pLast(0), m_nInitCount(0), m_nRefCount(0) {}

	inline void InitSystemManager();
	inline void DeinitSystemManager();
	inline void AddItem(TSystemsManagerItemBase* pItemBase);
	inline void RemoveItem(TSystemsManagerItemBase* pItemBase) {}
	inline void InitItem(TSystemsManagerItemBase* pItemBase);
	inline void DeinitItem(TSystemsManagerItemBase* pItemBase);

	TSystemsManagerItemBase* m_pFirst;
	TSystemsManagerItemBase* m_pLast;
	int m_nInitCount;
	int m_nRefCount;
};
void TSystemsManagerData::InitSystemManager() // FUNCTION: SHH 0x101076e0
{
	if (m_nRefCount == 0)
	{
		for (TSystemsManagerItemBase* pItemBase = m_pFirst; pItemBase; pItemBase = pItemBase->m_pNext)
		{
			InitItem(pItemBase);
		}
	}
	++m_nRefCount;

}
// Shuts the systems down in reverse order of their start, once the last user has called this.
void TSystemsManagerData::DeinitSystemManager() // FUNCTION: SHH 0x101077c0
{
	--m_nRefCount;

	if (m_nRefCount == 0)
	{
		TArray<TSystemsManagerItemBase*> aSystemsManagerItemBaseList;

		aSystemsManagerItemBaseList.SetLength(m_nInitCount, 0);

		for (TSystemsManagerItemBase* pItemBase = m_pFirst; pItemBase; pItemBase = pItemBase->m_pNext)
		{
			aSystemsManagerItemBaseList[pItemBase->m_nInitIndex] = pItemBase;
		}

		for (int i = aSystemsManagerItemBaseList.Length() - 1; i >= 0; --i)
		{
			DeinitItem(aSystemsManagerItemBaseList[i]);
		}
	}
}


















// Appends the item to the linked list, whose order decides the order of initialization.
inline void TSystemsManagerData::AddItem(TSystemsManagerItemBase* pItemBase)
{
	if (m_pLast)
	{
		m_pLast->m_pNext = pItemBase;
		m_pLast = pItemBase;
	}
	else
	{
		m_pFirst = pItemBase;
		m_pLast = pItemBase;
	}
}
// Starts a system that isn't running yet, but first the system that it depends on.
void TSystemsManagerData::InitItem(TSystemsManagerItemBase* pItemBase) // FUNCTION: SHH 0x10107740
{
	if (pItemBase->m_nInitIndex == -1)
	{


		TSystemsManagerItemBase* pInitAfter = pItemBase->GetInitAfter();

		if (pInitAfter != pItemBase)

			InitItem(pInitAfter);


		pItemBase->m_nInitIndex = m_nInitCount;
		++m_nInitCount;

		pItemBase->SystemInit();
	}
}





















// Shuts a system down, but only if it is the one that was started last. Otherwise it does nothing.
inline void TSystemsManagerData::DeinitItem(TSystemsManagerItemBase* pItemBase)
{
	if (pItemBase->m_nInitIndex == m_nInitCount - 1)
	{
		--m_nInitCount;
		pItemBase->m_nInitIndex = -1;
		pItemBase->SystemDeinit();
	}
}
// Registers the item with the layer it belongs to. It is started later, by InitSystemManager().
TSystemsManagerItemBase::TSystemsManagerItemBase(ESystemManagerType eSystemManagerType)
	: m_eSystemManagerType(eSystemManagerType), m_pNext(0), m_nInitIndex(-1) // FUNCTION: SHH 0x10107390
{
	TSystemsManager::AddItem(this);
}
// RemoveItem() does nothing, so the list still points to the item after this.
TSystemsManagerItemBase::~TSystemsManagerItemBase() // FUNCTION: SHH 0x101073e0
{
	TSystemsManager::RemoveItem(this);
}




// Starts all systems of every layer from Standard up to the given one. The calls are counted per layer, and
// only the first one starts anything.
void TSystemsManager::InitSystemManager(ESystemManagerType eSystemManagerType) // FUNCTION: SHH 0x10107400
{
	for (int i = esmtBegin; i <= eSystemManagerType; ++i)
	{
		GetSystemsManagerData((ESystemManagerType)i).InitSystemManager();
	}
}
// Gives up one use of every layer from the given one down to Standard; the last use shuts a layer down.
void TSystemsManager::DeinitSystemManager(ESystemManagerType eSystemManagerType) // FUNCTION: SHH 0x10107440
{
	for (int i = eSystemManagerType; i >= esmtBegin; --i)
	{
		GetSystemsManagerData((ESystemManagerType)i).DeinitSystemManager();
	}
}
// Starts a single system, along with the systems that it depends on.
void TSystemsManager::InitItem(TSystemsManagerItemBase* pItemBase) // FUNCTION: SHH 0x10107480
{
	GetSystemsManagerData(pItemBase->m_eSystemManagerType).InitItem(pItemBase);
}
// Shuts down a single system, provided that it was the last one started in its layer.
void TSystemsManager::DeinitItem(TSystemsManagerItemBase* pItemBase) // FUNCTION: SHH 0x101074b0
{
	GetSystemsManagerData(pItemBase->m_eSystemManagerType).DeinitItem(pItemBase);
}
// Adds the item to the list of its layer.
void TSystemsManager::AddItem(TSystemsManagerItemBase* pThis) // FUNCTION: SHH 0x10107510
{
	GetSystemsManagerData(pThis->m_eSystemManagerType).AddItem(pThis);
}
// Has no effect: the list function that it calls is empty.
void TSystemsManager::RemoveItem(TSystemsManagerItemBase* pThis) // FUNCTION: SHH 0x10107560
{
	GetSystemsManagerData(pThis->m_eSystemManagerType).RemoveItem(pThis);
}

// Returns the list and the counters of a layer, which are created on first use.
TSystemsManagerData& TSystemsManager::GetSystemsManagerData(ESystemManagerType eSystemManagerType) // FUNCTION: SHH 0x10107580
{
	static TSystemsManagerData aSystemsManagerData[esmtTotal];
	return aSystemsManagerData[eSystemManagerType];
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x101076a0 ??_ETSystemsManagerItemBase@@MAEPAXI@Z
// FUNCTION: SHH 0x10107ca0 ??_E?$TArray@PAUTSystemsManagerItemBase@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10107930 ??0?$TArray@PAUTSystemsManagerItemBase@@@@QAE@XZ
// FUNCTION: SHH 0x101079b0 ??1?$TArray@PAUTSystemsManagerItemBase@@@@UAE@XZ
// FUNCTION: SHH 0x10107aa0 ?OnHeapSwitch@?$TArray@PAUTSystemsManagerItemBase@@@@UAEXXZ
// FUNCTION: SHH 0x10107ae0 ?OnHeapReset@?$TArray@PAUTSystemsManagerItemBase@@@@UAEXXZ
// FUNCTION: SHH 0x10107ba0 ?SetLength@?$TArray@PAUTSystemsManagerItemBase@@@@QAEXHABQAUTSystemsManagerItemBase@@@Z
// FUNCTION: SHH 0x10107ce0 ?At@?$TArray@PAUTSystemsManagerItemBase@@@@QAEAAPAUTSystemsManagerItemBase@@H@Z
// FUNCTION: SHH 0x10107dd0 ?Erase@?$TArray@PAUTSystemsManagerItemBase@@@@QAEXPAPAUTSystemsManagerItemBase@@0@Z
// FUNCTION: SHH 0x10107eb0 ?Expand@?$TArray@PAUTSystemsManagerItemBase@@@@AAEXH@Z
// FUNCTION: SHH 0x10107f50 ?SetAllocLength@?$TArray@PAUTSystemsManagerItemBase@@@@QAEXH@Z
// FUNCTION: SHH 0x10108100 ?Allocate@?$TArray@PAUTSystemsManagerItemBase@@@@CAPAPAUTSystemsManagerItemBase@@H@Z
