#ifndef IFXHANDLEMANAGER_H
#define IFXHANDLEMANAGER_H

#include "IEntity.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdDynArray.h"
#include "StdHash.h"

struct TFXEvent;
struct TVector;
struct TMatrix4;
struct IFXGroup;
struct TGTickParams;
struct TIDString;
struct IObject;
struct TObjectVerificationNode;
enum
{
	FX_STATE_UNINIT = 0,
	FX_STATE_ACTIVE = 1,
	FX_STATE_FREE = 2,
};
// A running particle effect as the game sees it: its FX group, its owner and how long it lives.
struct TFXHandle {
	void ProcEvent(const TFXEvent& event); // ifxhandlemanager.cpp:389
	void UpdatePosition(const TVector& pos); // ifxhandlemanager.cpp:399
	void UpdatePosition(const TMatrix4& pos); // ifxhandlemanager.cpp:401
	void SetPosition(const TVector& pos); // ifxhandlemanager.cpp:395
	void SetPosition(const TMatrix4& pos); // ifxhandlemanager.cpp:397
	void SetGhosted(bool ghosted); // ifxhandlemanager.cpp:375
	void SetPersistent(bool persistent) { m_persistent = persistent; } // ifxhandlemanager.h:44
	void SetProgrammableModulator(int programIdx, float val); // ifxhandlemanager.cpp:403
	bool IsActive() const { return m_active; } // ifxhandlemanager.h:47
	bool IsGhosted() const;
	IFXGroup* GetFXGroup() const { return m_pFXGroup; } // ifxhandlemanager.h:49
	unsigned int GetID() const; // ifxhandlemanager.h:50
	bool IsEffectActive() const; // ifxhandlemanager.cpp:406
	void Validate(); // ifxhandlemanager.cpp:362
	void Tick(const TGTickParams& params); // ifxhandlemanager.cpp:326
	void ForceTick(); // ifxhandlemanager.cpp:343
	const char* m_ownerTypeName; /* +0x000 */
private:
	friend struct IFXHandleManager;
	friend struct TFXHandlePool;
	friend struct TObjectVerificationList;

	TFXHandle(); // ifxhandlemanager.cpp:236
	~TFXHandle(); // ifxhandlemanager.cpp:244
	bool Init(const TIDString& fxID, const char* groupFile, IObject* pOwner, bool persistent); // ifxhandlemanager.cpp:251
	bool Init(IFXGroup* pGroup, IObject* pOwner, bool persistent); // ifxhandlemanager.cpp:292
	void Release(); // ifxhandlemanager.cpp:351
	void Reset(); // ifxhandlemanager.h:97
	unsigned char m_state; /* +0x004 */
	bool m_active; /* +0x005 */
	bool m_ghosted; /* +0x006 */
	bool m_persistent; /* +0x007 */
	unsigned int m_id; /* +0x008 */
	int m_ownerID; /* +0x00C */
	int m_fxGroupID; /* +0x010 */
	IFXGroup* m_pFXGroup; /* +0x014 */
	TObjectVerificationNode* m_pVerificationNode; /* +0x018 */
	TString m_lastFXGroupName; /* +0x01C */
}; // sizeof 0x20
// Returns the ID to pass to IFXHandleManager::GetHandle(), or 0 once the handle was released.
inline unsigned int TFXHandle::GetID() const
{
	return m_id;
}
// Finds the particle group file for an effect ID, from the "fx_strings" table.
struct TFXIDStringTable
{
	TFXIDStringTable();
	const char* GetGroupFilePath(const TIDString& fxID) const;
	const TArray<TIDString>& GetIDList() const { return m_fxIDList; }
	void Reset();

private:
	int m_stringTableID;
	TArray<TIDString> m_fxIDList;
};
// Fixed pool of effect handles, which limits how many effects can run at the same time.
struct TFXHandlePool
{
	enum { MaxHandles = 700 };

	TFXHandlePool()
		: m_numFree(0)
	{
		Reset();
	}
	// Nothing to release here: each handle releases its own effect.
	~TFXHandlePool() {} // FUNCTION: SHH 0x1072d500
	TFXHandle* Alloc()
	{
		if (m_numFree <= 0)
			return 0;
		TFXHandle* p = m_freeList[--m_numFree];
		p->m_state = FX_STATE_ACTIVE;
		return p;
	}
	void Free(TFXHandle*& p);
	void Reset();

private:
	TFXHandle m_pool[MaxHandles];
	TFXHandle* m_freeList[MaxHandles];
	int m_numFree;
};

struct TObjectVerificationList;
// Remembers whether one object still exists, shared by all effect handles that the object owns.
struct TObjectVerificationNode
{
	TObjectVerificationNode(int id) : m_validated(false), m_objectID(id), m_refCount(1), m_pPrev(0), m_pNext(0) {}
	void Validate();
	bool Validated() const { return m_validated; }

private:
	friend struct TObjectVerificationList;

	bool m_validated;
	int m_objectID;
	int m_refCount;
	TObjectVerificationNode* m_pPrev;
	TObjectVerificationNode* m_pNext;
};
// The objects that own effect handles, checked on each tick of the manager.
struct TObjectVerificationList
{
	TObjectVerificationList() : m_pList(0) {}
	~TObjectVerificationList();
	void OnMapUnload();
	void Validate() { for (TObjectVerificationNode* pNode = m_pList; pNode; pNode = pNode->m_pNext) pNode->Validate(); }
	void LinkHandle(TFXHandle* pHandle);
	void UnlinkHandle(TFXHandle* pHandle) { TObjectVerificationNode* pNode = pHandle->m_pVerificationNode; if (pNode) { --pNode->m_refCount; if (pNode->m_refCount == 0) Remove(pNode); } }
	TObjectVerificationNode* Find(int id) { for (TObjectVerificationNode* pNode = m_pList; pNode; pNode = pNode->m_pNext) { if (pNode->m_objectID == id) return pNode; } return 0; }
	void Add(TObjectVerificationNode* pNode) { if (m_pList) m_pList->m_pPrev = pNode; pNode->m_pNext = m_pList; m_pList = pNode; }
	void Remove(TObjectVerificationNode* pNode);

	TObjectVerificationNode* m_pList;
};


// Returns a handle to the pool and clears the pointer passed in. The effect must have been released before,
// because this does not do it.
inline void TFXHandlePool::Free(TFXHandle*& p) // FUNCTION: SHH 0x1072d6f0
{
	ASSERT(p);
	ASSERT(m_numFree < MaxHandles);
	ASSERT(p->m_state == FX_STATE_ACTIVE);
	p->m_state = FX_STATE_FREE;
	m_freeList[m_numFree++] = p;
	p = 0;
}
// Starts, tracks and frees the particle effects of the game.
struct IFXHandleManager : public IEntity
{
	INSTANCE_DECLARE(IFXHandleManager, IEntity, false) // FUNCTION: SHH 0x1072d530 // FUNCTION: SHH 0x1072d560 // FUNCTION: SHH 0x1072d5f0 // FUNCTION: SHH 0x1072d620 // FUNCTION: SHH 0x1072d640
	IFXHandleManager();
	virtual ~IFXHandleManager();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	static TFXHandle* SpawnHandle(const TIDString& fxID, IObject* pOwner);
	static TFXHandle* SpawnHandle(IFXGroup* pGroup, IObject* pOwner);
	static TFXHandle* SpawnHandleByFile(const char* groupFile, IObject* pOwner);
	static void ReleaseHandle(TFXHandle*& pFX, bool forceRelease);
	static void ReleaseOwnedHandles(int ownerId);
	static TFXHandle* GetHandle(unsigned int id);
	static TFXHandle* SpawnTransientEffect(const TIDString& fxID);
	static TFXHandle* SpawnTransientEffectByFile(const char* groupFile);
	static bool PreCacheEffect(const TIDString& fxID);
	static bool PreCacheEffectByFile(const char* groupFile);
	static const TFXIDStringTable* GetStringTable();
	static void LoadStringTable();
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
	const TArray<TFXHandle*>& GetActiveFX() const { return m_activeFX; }

private:
	TFXHandle* SpawnHandleImpl(const TIDString& fxID, const char* groupName, IObject* pOwner);
	TFXHandle* SpawnHandleImpl(IFXGroup* pGroup, IObject* pOwner);
	void ReleaseHandleImpl(TFXHandle*& pFX, bool forceRelease);
	void ReleaseOwnedHandlesImpl(int ownerId);
	TFXHandle* SpawnTransientEffectImpl(const TIDString& fxID, const char* groupName);
	TFXHandle* AllocateHandle();
	void FreeHandle(TFXHandle* pHandle);

	TFXHandlePool m_fxHandlePool;
	TArray<TFXHandle*> m_activeFX;
	THash<TFXHandle*> m_activeFXTable;
	TObjectVerificationList* m_pVerificationList;
	static TFXIDStringTable* m_pIDTable;
};

#endif
