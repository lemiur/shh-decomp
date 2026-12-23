#ifndef FXMODULATORMANAGER_H
#define FXMODULATORMANAGER_H

#include "TModulatorFunction.h"
#include "../../../Standard/StdAssert.h"
enum EModType
{
	emtModulator = 0,
	emtTable = 1,
	emtFunction = 2,
	emtCosine = 3,
	emtCubic = 4,
	emtLinear = 5
};

enum { MODULATOR_MAX = 256, MODULATOR_SIZE = 256 };

struct TFXModulatorManagerPersistent;
struct TArchive;
struct TFileName;
struct TModulator;
struct TFXModulatorManager
{
	static TFXModulatorManagerPersistent* sm_pData;
	TFXModulatorManager();
	~TFXModulatorManager();
	static void Init();
	static void Deinit();
	static void Clear();
	static bool ImportDir(const char* dir);
	static bool ExportDir(const char* dir);
	static bool SaveCompiledTables(const char* dir, const char* fname);
	static bool SaveCompiledTable(const char* pszPath, bool bMulti);
	static void* LoadCompiledTables(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData);
	static bool LoadModulator(const char* filename);
	static bool SaveModulator(int index, const char* dir);
	static bool DeleteModulator(int index);
	static int FindAvailableModulator();
	static TModulator* GetModulatorByIndex(int index);
	static const char* GetModulatorName(int index);
	static int GetModulatorIndex(const char* pszName);
	static void SetFlags(int nModIndex, unsigned int dwRemove, unsigned int dwAdd);
	static unsigned int GetFlags(int nModIndex);
	static int GetFirstCustomModulatorIndex();
	static int AddModulator(EModType modType);
	static bool ConvertModulator(int nModIndex, EModType typeConvertTo);
	static void SetProgrammableModulator(int nProgramModIndex, float fValue);
	static const char* GetLastError();
	static void* ResourceSerialize(TArchive&);
	static void Setup();
};
// The modulators in use: built-in functions first, then custom curves, with their flags and the last error.
struct TFXModulatorManagerPersistent
{
	TFXModulatorManagerPersistent();
	~TFXModulatorManagerPersistent() { Clear(); }
	void Clear();

	TModulator* m_pModulatorList[MODULATOR_MAX];
	unsigned int m_pFlags[MODULATOR_MAX];
	int m_nFuncCount;
	int m_nModCount;
	TString m_strLastError;
};








































// Returns the modulator in a slot, or null if the slot is empty.
inline TModulator* TFXModulatorManager::GetModulatorByIndex(int index) // FUNCTION: SHH 0x11009ba0
{
	ASSERTMSG((index >= 0) && (index < MODULATOR_SIZE), TString("TModulatorManager::GetModulatorByIndex(%d) out of bounds", index));
	ASSERTMSG(TFXModulatorManager::sm_pData, TString("TModulatorManager persistent data is NULL!"));
	return sm_pData->m_pModulatorList[index];
}

#endif
