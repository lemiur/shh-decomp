#ifndef IDIRECTOR_H
#define IDIRECTOR_H

#include "StdDynArray.h"
#include "../IInstancePtr.hpp"
#include "StdString.h"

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
	IObject* GetObject(); // idirector.h:38
	TCinematic* GetCinematic(); // idirector.cpp:119
	TDirectorItem::TItemList& GetItemList(); // idirector.h:40
	void Init(); // idirector.cpp:108
	const char* GetName(); // idirector.h:44
	void SetName(const char*);
	void Run(float fTime); // idirector.cpp:352
	void UpdateCinematicTree(); // idirector.cpp:304
	int ChildIdx(IObject*, const char*);
protected:
	IInstancePtr<IObject> m_pObject; /* +0x004 */
	int m_nCinematicIndex; /* +0x008 */
	TCinematic* m_pCinematic; /* +0x00C */
	TString m_strName; /* +0x010 */
	TDirectorItem::TItemList m_aItemList; /* +0x014 */
}; // sizeof 0x34

#endif
