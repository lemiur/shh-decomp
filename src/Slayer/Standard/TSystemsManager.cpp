#include "TSystemsManager.h"
#include "StdDynArray.hpp"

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






















inline void TSystemsManagerData::DeinitItem(TSystemsManagerItemBase* pItemBase)
{
	if (pItemBase->m_nInitIndex == m_nInitCount - 1)
	{
		--m_nInitCount;
		pItemBase->m_nInitIndex = -1;
		pItemBase->SystemDeinit();
	}
}

TSystemsManagerItemBase::TSystemsManagerItemBase(ESystemManagerType eSystemManagerType)
	: m_eSystemManagerType(eSystemManagerType), m_pNext(0), m_nInitIndex(-1) // FUNCTION: SHH 0x10107390
{
	TSystemsManager::AddItem(this);
}

TSystemsManagerItemBase::~TSystemsManagerItemBase() // FUNCTION: SHH 0x101073e0
{
	TSystemsManager::RemoveItem(this);
}






void TSystemsManager::InitSystemManager(ESystemManagerType eSystemManagerType) // FUNCTION: SHH 0x10107400
{
	for (int i = esmtBegin; i <= eSystemManagerType; ++i)
	{
		GetSystemsManagerData((ESystemManagerType)i).InitSystemManager();
	}
}

void TSystemsManager::DeinitSystemManager(ESystemManagerType eSystemManagerType) // FUNCTION: SHH 0x10107440
{
	for (int i = eSystemManagerType; i >= esmtBegin; --i)
	{
		GetSystemsManagerData((ESystemManagerType)i).DeinitSystemManager();
	}
}

void TSystemsManager::InitItem(TSystemsManagerItemBase* pItemBase) // FUNCTION: SHH 0x10107480
{
	GetSystemsManagerData(pItemBase->m_eSystemManagerType).InitItem(pItemBase);
}

void TSystemsManager::DeinitItem(TSystemsManagerItemBase* pItemBase) // FUNCTION: SHH 0x101074b0
{
	GetSystemsManagerData(pItemBase->m_eSystemManagerType).DeinitItem(pItemBase);
}

void TSystemsManager::AddItem(TSystemsManagerItemBase* pThis) // FUNCTION: SHH 0x10107510
{
	GetSystemsManagerData(pThis->m_eSystemManagerType).AddItem(pThis);
}

void TSystemsManager::RemoveItem(TSystemsManagerItemBase* pThis) // FUNCTION: SHH 0x10107560
{
	GetSystemsManagerData(pThis->m_eSystemManagerType).RemoveItem(pThis);
}


TSystemsManagerData& TSystemsManager::GetSystemsManagerData(ESystemManagerType eSystemManagerType) // FUNCTION: SHH 0x10107580
{
	static TSystemsManagerData aSystemsManagerData[esmtTotal];
	return aSystemsManagerData[eSystemManagerType];
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x101076a0 ??_ETSystemsManagerItemBase@@MAEPAXI@Z
// FUNCTION: SHH 0x10107ca0 ??_E?$TArray@PAUTSystemsManagerItemBase@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10107930 ??0?$TArray@PAUTSystemsManagerItemBase@@@@QAE@XZ
// STUB: SHH 0x101079b0 ??1?$TArray@PAUTSystemsManagerItemBase@@@@UAE@XZ // The inlined destruction temporaries occupy different stack slots.
// FUNCTION: SHH 0x10107aa0 ?OnHeapSwitch@?$TArray@PAUTSystemsManagerItemBase@@@@UAEXXZ
// STUB: SHH 0x10107ae0 ?OnHeapReset@?$TArray@PAUTSystemsManagerItemBase@@@@UAEXXZ // The inlined destruction temporaries occupy different stack slots.
// FUNCTION: SHH 0x10107ba0 ?SetLength@?$TArray@PAUTSystemsManagerItemBase@@@@QAEXHABQAUTSystemsManagerItemBase@@@Z
// FUNCTION: SHH 0x10107ce0 ?At@?$TArray@PAUTSystemsManagerItemBase@@@@QAEAAPAUTSystemsManagerItemBase@@H@Z
// FUNCTION: SHH 0x10107dd0 ?Erase@?$TArray@PAUTSystemsManagerItemBase@@@@QAEXPAPAUTSystemsManagerItemBase@@0@Z
// FUNCTION: SHH 0x10107eb0 ?Expand@?$TArray@PAUTSystemsManagerItemBase@@@@AAEXH@Z
// STUB: SHH 0x10107f50 ?SetAllocLength@?$TArray@PAUTSystemsManagerItemBase@@@@QAEXH@Z // The allocation and buffer-move inline expansions differ.
// STUB: SHH 0x10108100 ?Allocate@?$TArray@PAUTSystemsManagerItemBase@@@@CAPAPAUTSystemsManagerItemBase@@H@Z // The raw byte-array allocation has a different result temporary.
