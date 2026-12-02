#ifndef TWEAPONMANAGER_H
#define TWEAPONMANAGER_H

// Partial declaration for inventory precaching.
struct TWeaponManager
{
	static void CreateInstance();
	static TWeaponManager* GetInstance();
	void PreCache(const char* weaponName);
};

#endif
