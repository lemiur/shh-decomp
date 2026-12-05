#ifndef TWEAPONMANAGER_H
#define TWEAPONMANAGER_H

#include "IWeapon.h"

// TWeaponInfo: element of m_CurrentLevelWeapons (no methods in the PDB; home is this module).
struct TWeaponInfo {
	TString m_name; /* +0x000 */
	TString m_fileName; /* +0x004 */
	int m_equipType; /* +0x008 */
}; // sizeof 0xC

struct TXMLPropertyFormatter;
// TPickupLoadRules: layout and methods from the PDB (home is this module).
struct TPickupLoadRules {
	struct TLevelPickups {
		void XML_Serialize(TXMLPropertyFormatter& f); // tweaponmanager.cpp:379
		TString levelName; /* +0x000 */
		TArray<TString> dPickupFilenames; /* +0x004 */
	}; // sizeof 0x24
	void XML_Serialize(TXMLPropertyFormatter& f); // tweaponmanager.cpp:389
	TArray<TPickupLoadRules::TLevelPickups> dLevelPickups; /* +0x000 */
}; // sizeof 0x20

struct TWeaponManager
{
	TString m_fileName; /* +0x000 */
	TString m_LastLevel; /* +0x004 */
	TArray<TWeaponInfo> m_CurrentLevelWeapons; /* +0x008 */
	TArray<TString> m_WeaponsFoundInDirScan; /* +0x028 */
	int AddWeapon(const char* weaponName, int atIndex); // tweaponmanager.cpp:147
	static void CreateInstance(); // tweaponmanager.cpp:45
	static void DeleteInstance(); // tweaponmanager.cpp:59
	static TWeaponManager* GetInstance(); // tweaponmanager.cpp:52
	bool IsWeaponLoaded(const TString& WeaponName); // tweaponmanager.cpp:220
	IWeapon* GetWeaponClone(int idx); // tweaponmanager.cpp:232
	int GetWeaponEquipType(int idx); // tweaponmanager.cpp:262
	int GetWeaponIDAdd(const char* weaponName); // tweaponmanager.cpp:279
	int GetWeaponID(const char* weaponName); // tweaponmanager.cpp:323
	int GetWeaponID(const TIDString& weaponName); // tweaponmanager.cpp:345
	TString GetWeaponName(int idx); // tweaponmanager.cpp:307
	TIDString GetWeaponNameTIDString(int idx); // tweaponmanager.cpp:315
	int GetNumWeapons() const; // tweaponmanager.cpp:425
	static void FindWeaponsToLoad(const char* szLevelName, TArray<TString>& weapons); // tweaponmanager.cpp:397
	void PreCache(); // tweaponmanager.cpp:68
	void PreCache(const char* weaponName); // tweaponmanager.cpp:91
	bool Init(); // tweaponmanager.cpp:112
	void CleanupSingleton(); // tweaponmanager.cpp:103
	bool ReInitialize(); // tweaponmanager.cpp:431
	bool ReloadWeaponXML(const char* weaponName); // tweaponmanager.cpp:503
	TArray<TString>& GetAllWeaponsList(); // PC only
private:
	TWeaponManager(); // tweaponmanager.cpp:30
	TWeaponManager(const TWeaponManager& copyWpn); // tweaponmanager.cpp:35
	~TWeaponManager(); // tweaponmanager.cpp:40
	static TWeaponManager* m_instance;
	bool m_precachedAll; /* +0x048 */
	TArray<int> m_CreatedWeapons; /* +0x04C */
}; // sizeof 0x6C

#endif
