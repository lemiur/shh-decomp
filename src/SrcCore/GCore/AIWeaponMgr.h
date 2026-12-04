#ifndef AIWEAPONMGR_H
#define AIWEAPONMGR_H

struct TAI;
struct TAIWeaponMgr
{
	TAIWeaponMgr(); // aiweaponmgr.cpp:42
	~TAIWeaponMgr(); // aiweaponmgr.cpp:47
	bool Initialize(TAI* pAI); // aiweaponmgr.cpp:60
	void Update(); // aiweaponmgr.cpp:81
protected:
	static void UpdateArmAndLoadStatus(TAI* pAI); // aiweaponmgr.cpp:100
	TAI* m_pAI; /* +0x000 */
}; // sizeof 0x4

#endif
