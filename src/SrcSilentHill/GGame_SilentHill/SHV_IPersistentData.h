#ifndef SHV_IPERSISTENTDATA_H
#define SHV_IPERSISTENTDATA_H

#include "../../SrcCore/GCore/GObjects/IEntity.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdDynArray.hpp"

#define MAX_SILENT_HILL_LEVELS 18

struct TArchive;
struct TString;
struct TInstRenderData;
struct TScriptDef;
struct TTypeInfoPrim;
struct IObject;

struct TLevelData
{
	TLevelData(); // shv_ipersistentdata.cpp:623
	TLevelData(const TString& levelName); // shv_ipersistentdata.cpp:628
	void Serialize(TArchive& archive); // shv_ipersistentdata.cpp:648
	bool IsLevel(const TString& levelName); // shv_ipersistentdata.cpp:638
	char m_levelName[20]; /* +0x000 */
}; // sizeof 0x14

struct TLevelList
{
	TLevelList(); // shv_ipersistentdata.cpp:658
	void Serialize(TArchive& archive); // shv_ipersistentdata.cpp:683
	void AddLevel(const TString& levelName); // shv_ipersistentdata.cpp:674
	int GetIndex(const TString& levelName); // shv_ipersistentdata.cpp:663
	TLevelData dLevelData[18]; /* +0x000 */
	int nextLevelData; /* +0x168 */
}; // sizeof 0x16C

struct TSilentHillPersistentDataManager
{
	static void CreateInstance(); // shv_ipersistentdata.cpp:91
	static void DestroyInstance(); // shv_ipersistentdata.cpp:96
	static TSilentHillPersistentDataManager* GetInstance(); // shv_ipersistentdata.cpp:102
	TSilentHillPersistentDataManager(); // shv_ipersistentdata.cpp:107
	~TSilentHillPersistentDataManager(); // shv_ipersistentdata.cpp:115
	void SaveCheckpoint(); // shv_ipersistentdata.cpp:120
	void ClearCheckpoint(); // shv_ipersistentdata.cpp:126
	void WriteOutData(); // shv_ipersistentdata.cpp:153
	void ReadInData(); // shv_ipersistentdata.cpp:140
	void GatherPersistentData(); // shv_ipersistentdata.cpp:161
	void DistributePersistentData(); // shv_ipersistentdata.cpp:209
	void GatherSettings(); // shv_ipersistentdata.cpp:185
	const unsigned char* GetPersistentData() const { return m_persistentData; } // shv_ipersistentdata.h:98
	void CopySaveGameDataIntoPersistentData(const unsigned char* pData); // shv_ipersistentdata.cpp:134
protected:
	bool Temp_ReadDataFile(); // shv_ipersistentdata.cpp:557
	void Temp_WriteDataFile(); // shv_ipersistentdata.cpp:594
	void Temp_ClearDataFile(); // shv_ipersistentdata.cpp:533
	void SerializeAllData(TArchive& archive); // shv_ipersistentdata.cpp:225
	void SerializeSettings(TArchive& archive); // shv_ipersistentdata.cpp:235
	void SerializeRelevantParams(TArchive& archive); // shv_ipersistentdata.cpp:268
	void SerializePlayerInventory(TArchive& archive); // shv_ipersistentdata.cpp:304
	void SerializePersistentSingletons(TArchive& archive); // shv_ipersistentdata.cpp:327
	void SerializeVariableSystem(TArchive& archive); // shv_ipersistentdata.cpp:335
	void SerializeLevelData(TArchive& archive); // shv_ipersistentdata.cpp:358
	void UpdatePlayerInventoryString(); // shv_ipersistentdata.cpp:463
private:
	static TSilentHillPersistentDataManager* s_pInstance;
	static unsigned char* s_staticPersistentData;
	TLevelList m_levelList; /* +0x000 */
	unsigned char* m_persistentData; /* +0x16C */
	unsigned int m_dataSize; /* +0x170 */
	bool m_bDataLoaded; /* +0x174 */
	bool unk175; /* +0x175 */
}; // sizeof 0x178

struct ISilentHillPersistentData : public IEntity /* +0x0 */
{
	INSTANCE_DECLARE(ISilentHillPersistentData, IEntity, true) // FUNCTION: SHH 0x10e31fe0 // FUNCTION: SHH 0x10e32010 // FUNCTION: SHH 0x10e320a0 // FUNCTION: SHH 0x10e320d0 // FUNCTION: SHH 0x10e320f0
	ISilentHillPersistentData(); // shv_ipersistentdata.cpp:54
	virtual void Prop_Serialize(); // override, shv_ipersistentdata.cpp:59
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 130, shv_ipersistentdata.cpp:65
	void SerializePersistentDataList(TArchive& aArchive); // shv_ipersistentdata.cpp:75
private:
	TArray<IInstancePtr<IObject> > m_dPersistentDataList; /* +0x210 */
}; // sizeof 0x230

#endif
