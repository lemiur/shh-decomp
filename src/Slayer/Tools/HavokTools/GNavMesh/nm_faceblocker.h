#ifndef NM_FACEBLOCKER_H
#define NM_FACEBLOCKER_H

#include "../../../Standard/StdDynArray.h"

struct IObject;

struct TNMBlockerObjectMgr
{
private:
	TArray<IObject*> m_pObjectList;
	unsigned int m_nFreeCount;

public:
	TNMBlockerObjectMgr();
	unsigned int RegisterBlocker(IObject* pObj);
	void UnregisterBlocker(unsigned int id);
	unsigned int GetBlockerID(IObject* pObj);
	IObject* GetIObject(unsigned int id);
};

struct TNMFaceBlockerIDSet
{
private:
	TArray<unsigned int> m_blockers;

public:
	TNMFaceBlockerIDSet();
	unsigned short AddBlocker(unsigned int nObjID);
	unsigned int GetBlocker(unsigned char n);
	unsigned short GetIndex(unsigned int nObjID);
	bool IsBlocker(unsigned int nObjID);
	void ClearBlocker(unsigned char n);
};

struct TNMFaceBlockerList
{
private:
	TNMFaceBlockerIDSet* m_pBlockerSet;

public:
	TNMFaceBlockerList();
	~TNMFaceBlockerList();
	void AddBlocker(unsigned int nObjID);
	unsigned int GetBlocker(unsigned char n);
	bool IsBlocker(unsigned int nObjID);
	void ClearBlocker(unsigned int nObjID);
	bool IsBlocked();
};

inline TNMBlockerObjectMgr::TNMBlockerObjectMgr() : m_nFreeCount(0)
{
}

#endif
