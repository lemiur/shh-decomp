#ifndef IFXHANDLEMANAGER_H
#define IFXHANDLEMANAGER_H

#include "StdString.h"

struct TFXEvent;
struct TVector;
struct TMatrix4;
struct IFXGroup;
struct TGTickParams;
struct TIDString;
struct IObject;
struct TObjectVerificationNode;
struct TFXHandle {
	void ProcEvent(const TFXEvent& event); // ifxhandlemanager.cpp:389
	void UpdatePosition(const TVector& pos); // ifxhandlemanager.cpp:399
	void UpdatePosition(const TMatrix4& pos); // ifxhandlemanager.cpp:401
	void SetPosition(const TVector& pos); // ifxhandlemanager.cpp:395
	void SetPosition(const TMatrix4& pos); // ifxhandlemanager.cpp:397
	void SetGhosted(bool ghosted); // ifxhandlemanager.cpp:375
	void SetPersistent(bool persistent); // ifxhandlemanager.h:44
	void SetProgrammableModulator(int programIdx, float val); // ifxhandlemanager.cpp:403
	bool IsActive() const; // ifxhandlemanager.h:47
	bool IsGhosted() const;
	IFXGroup* GetFXGroup() const; // ifxhandlemanager.h:49
	unsigned int GetID() const; // ifxhandlemanager.h:50
	bool IsEffectActive() const; // ifxhandlemanager.cpp:406
	void Validate(); // ifxhandlemanager.cpp:362
	void Tick(const TGTickParams& params); // ifxhandlemanager.cpp:326
	void ForceTick(); // ifxhandlemanager.cpp:343
	const char* m_ownerTypeName; /* +0x000 */
private:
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

inline unsigned int TFXHandle::GetID() const
{
	return m_id;
}

struct IFXHandleManager
{
	static TFXHandle* SpawnHandle(const TIDString& fxId, IObject* pOwner);
	static TFXHandle* SpawnTransientEffect(const TIDString& fxId);
	static TFXHandle* GetHandle(unsigned int id);
	static void ReleaseHandle(TFXHandle*& pHandle, bool bImmediate);
	static bool PreCacheEffect(const TIDString& fxID); // ifxhandlemanager.cpp:691
};

#endif
