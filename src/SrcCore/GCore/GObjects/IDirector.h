#ifndef IDIRECTOR_H
#define IDIRECTOR_H

#include "StdDynArray.h"
#include "../IInstancePtr.hpp"
#include "StdString.h"
#include "StdHash.h"
#include "TProperty.h"
#include "IStreamedCinematicManager.h"
#include "GOTypes.h"

struct IObject;
struct TArchive;
template <class T> struct THash;
struct TCinematic;
struct TDirectorItem {
	// vfptr /* +0x000 */, 5-slot vtable
	struct TItemList : public TArray<TDirectorItem *> /* +0x0 */ {
		int ChildIdx(IObject* pObject, const char* pszName); // idirector.cpp:22
		void RemoveChild(int nIndex); // idirector.cpp:43
		void Reorder(TDirectorItem* pItemChild, TDirectorItem* pItemAfter); // idirector.cpp:70
		void Init(TDirectorItem::TItemList& aRuntimeList); // idirector.cpp:49
	}; // sizeof 0x20
	TDirectorItem(IObject* pObject, const char* pszName); // idirector.cpp:82
	TDirectorItem(const TDirectorItem& aItem); // idirector.cpp:91
	~TDirectorItem(); // idirector.cpp:103
	virtual void Serialize(TArchive& aArchive); // vtbl slot 0, idirector.cpp:141
	virtual bool UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, int nRefType); // vtbl slot 1, idirector.cpp:167
	virtual bool IsRef(unsigned char* nRef, int nRefType); // vtbl slot 2, idirector.cpp:217
	virtual bool UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, int nRefType); // vtbl slot 3, idirector.cpp:245
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, int nRefType); // vtbl slot 4, idirector.cpp:287
	IObject* GetObject() { return m_pObject; } // idirector.h:38
	TCinematic* GetCinematic(); // idirector.cpp:119
	TDirectorItem::TItemList& GetItemList() { return m_aItemList; } // idirector.h:40
	void Init(); // idirector.cpp:108
	const char* GetName() { return *m_strName; } // idirector.h:44
	void SetName(const char*);
	void Run(float fTime); // idirector.cpp:352
	void UpdateCinematicTree(); // idirector.cpp:304
	int ChildIdx(IObject*, const char*);
protected: friend struct IDirector;
	IInstancePtr<IObject> m_pObject; /* +0x004 */
	int m_nCinematicIndex; /* +0x008 */
	TCinematic* m_pCinematic; /* +0x00C */
	TString m_strName; /* +0x010 */
	TDirectorItem::TItemList m_aItemList; /* +0x014 */
}; // sizeof 0x34

struct TDirectorItemListImpl : public TDirectorItem::TItemList, public TRefLinkBase
{
	virtual void Serialize(TArchive& aArchive);
	virtual void UpdateRefLinks(THash<unsigned char*>& aRefLinkHash, int nRefType);
	virtual bool IsRef(unsigned char* nRef, int nRefType);
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, int nRefType);
	virtual void AccumulateRef(TArray<unsigned char*>& aRefArray, int nRefType);
}; // sizeof 0x24

struct TDirectorItemHash : public THash<TDirectorItem*>
{
}; // sizeof 0x1C

struct IDirector : public IStreamedCinematicManager
{
	INSTANCE_DECLARE(IDirector, IStreamedCinematicManager, true)
	IDirector();
	virtual ~IDirector();
	virtual bool Init();
	virtual void SlayEd_Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Cine_Tick(float fElapsed);
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Event_CineStart(IStreamedCinematicManager* cine);
	virtual void Event_CineEnd();
	virtual bool Cine_IsEventTypeSupported(int nType);
	virtual bool Cine_IsFinished();
	virtual float Cine_GetLastEventTime();
	virtual void UpdateCinematicTree();
	virtual TDirectorItem::TItemList& GetItemList(TDirectorItem* pItem);
	virtual TDirectorItem* AddCinematicItem(TDirectorItem* pItem, const char* pszName, IObject* pObject, TDirectorItem* pItemAfter);
	virtual void RemoveCinematicItem(TDirectorItem* pItemParent, TDirectorItem* pItem);
	virtual void StartRunning(TDirectorItem* pItem, float fSplitTime);
	virtual void StopRunning(TDirectorItem* pItem, float fSplitTime);
	virtual float GetLastEventTime();
	virtual void ElapseToEnd();
	bool PlayIfPlayerIsDead() const { return m_playIfPlayerIsDead; }
	virtual void Tick(const TGTickParams& params);
	virtual void StopStreamedCinematic(bool skipAll, bool allowLoop, bool bDeleting);
protected:
	TDirectorItemListImpl m_aItemList;
	TDirectorItem::TItemList m_aRuntimeList;
	TDirectorItemHash m_aRunningHash;
	TArray<IInstancePtr<IObject> > m_dTriggerWhenDone;
	CINESTATE m_eStateWhenTriggered;
	CINESTATE m_eStateWhenUntriggered;
	bool m_bElapseToEndNextTick;
	bool m_playIfPlayerIsDead;
	bool m_bDirectChildren;
	float m_endFadeInTime;
	float m_endFadeOutTime;
	bool m_bFadeOnEnd;
	float m_startFadeInTime;
	float m_startFadeOutTime;
	bool m_bFadeOnStart;
	TRGB m_startFadeColor;
	TRGB m_endFadeColor;
	int m_numHoldFadeInTicks;
	int m_numHoldFadeOutTicks;
	int m_fadingInTicks;
	bool m_bIsFadingOnStart;
	bool m_bIsFadingOnEnd;
};

#endif
