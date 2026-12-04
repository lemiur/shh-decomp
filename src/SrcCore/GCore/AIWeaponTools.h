#ifndef AIWEAPONTOOLS_H
#define AIWEAPONTOOLS_H

struct TAI;
struct TVector;
struct TAIWeaponTools
{
	static bool GetWeaponAmmo(TAI* pAI, int& nAmmo, int& nMaxAmmo, int& nAmmoPerShot); // aiweapontools.cpp:183
	static bool AnyWeaponHasAmmo(TAI* pAI); // aiweapontools.cpp:311
	static bool CurrentWeaponHasAmmo(TAI* pAI); // aiweapontools.cpp:297
	static bool IsWeaponFiring(TAI* pAI); // aiweapontools.cpp:231
	static bool CanShoot(TAI* pAI); // aiweapontools.cpp:251
	static bool HasRangedWeapon(TAI* pAI, bool bHasAmmo); // aiweapontools.cpp:34
	static bool HasRangedWeaponDrawn(TAI* pAI, bool bHasAmmo); // aiweapontools.cpp:71
	static bool HasMeleeWeapon(TAI* pAI); // aiweapontools.cpp:104
	static bool HasMeleeWeaponDrawn(TAI* pAI); // aiweapontools.cpp:137
	static bool HasAnyWeapon(TAI* pAI); // aiweapontools.cpp:165
	static bool HasAnyWeaponDrawn(TAI* pAI); // aiweapontools.cpp:170
	static bool HasWeaponOfSameType(TAI* pAI, unsigned int hWeapon); // aiweapontools.cpp:334
	static float GetWeaponRank(TAI* pAI, unsigned int hWeapon); // aiweapontools.cpp:356
	static float GetCurrentWeaponRank(TAI* pAI); // aiweapontools.cpp:372
	static int CompareWeapons(TAI* pAI, unsigned int hWeapon1, unsigned int hWeapon2); // aiweapontools.cpp:413
	static TVector GetWeaponVisiblityPosition(TAI* pAI); // aiweapontools.cpp:396
}; // sizeof 0x1

#endif
