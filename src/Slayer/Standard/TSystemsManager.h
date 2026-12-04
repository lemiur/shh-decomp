#ifndef TSYSTEMSMANAGER_H
#define TSYSTEMSMANAGER_H

enum ESystemManagerType
{
	esmtBegin = 0,
	esmtStandard = 0,
	esmtEngine = 1,
	esmtGame = 2,
	esmtTool = 3,
	esmtGameTool = 4,
	esmtTotal = 5
};

struct TSystemsManagerItemBase;
struct TSystemsManagerData;

struct TSystemsManager
{
	friend struct TSystemsManagerItemBase;

	static void InitSystemManager(ESystemManagerType eSystemManagerType);
	static void DeinitSystemManager(ESystemManagerType eSystemManagerType);

protected:
	static void AddItem(TSystemsManagerItemBase* pThis);
	static void RemoveItem(TSystemsManagerItemBase* pThis);
	static void InitItem(TSystemsManagerItemBase* pItemBase);
	static void DeinitItem(TSystemsManagerItemBase* pItemBase);
	static TSystemsManagerData& GetSystemsManagerData(ESystemManagerType eSystemManagerType);
};

struct TSystemsManagerItemBase
{
	friend struct TSystemsManager;
	friend struct TSystemsManagerData;

protected:
	TSystemsManagerItemBase(ESystemManagerType eSystemManagerType);
	virtual ~TSystemsManagerItemBase();
	virtual void SystemInit() = 0;
	virtual void SystemDeinit() = 0;
	virtual TSystemsManagerItemBase* GetInitAfter() = 0;

	ESystemManagerType m_eSystemManagerType;
	TSystemsManagerItemBase* m_pNext;
	int m_nInitIndex;
};

template <class T, class TInitAfter>
struct TSystemsManagerItem : public TSystemsManagerItemBase
{
	TSystemsManagerItem(ESystemManagerType eSystemManagerType) : TSystemsManagerItemBase(eSystemManagerType) {}

	virtual void SystemInit() { T::Init(); }
	virtual void SystemDeinit() { T::Deinit(); }

protected:
	virtual TSystemsManagerItemBase* GetInitAfter() { return TInitAfter::GetSystemsManagerItemBase(); }
};

#endif
