#ifndef NM_FACEBLOCKER_H
#define NM_FACEBLOCKER_H

struct TNMFaceBlockerIDSet;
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

#endif
