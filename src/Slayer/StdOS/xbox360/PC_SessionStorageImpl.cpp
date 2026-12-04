#include <windows.h>
#include <shlobj.h>
#include <algorithm>
#include "StdDynArray.hpp"
#include "StdFileName.h"
#include "../PC/pcStdFile.h"
#include "../StdGlobalSessionStorage.h"

namespace Sessions
{

struct TPCSessionStorageManager;

struct TPCSessionStorageProcess
{
	TPCSessionStorageProcess(TPCSessionStorageManager* pManager);
	virtual void Tick() = 0;
	virtual void ReportToInterface(TLoadSaveInterface* pInterface) {} // FUNCTION: SHH 0x10c142f0
protected:
	virtual void PostProcessCleanup() {} // FUNCTION: SHH 0x10c14300
	virtual void OnProcessStart();
	virtual void OnProcessSuccess();
	virtual void OnProcessFail(TSessionReturnCode returnCode, int lastError);
	bool IsDataSizeValid(int dataSize);
public:
	bool IsSuccess() const { return m_status == SRC_Success; }
	bool IsReady() const { return m_status == SRC_Ready; }
	bool IsPending() const { return m_status == SRC_Pending; }
	bool IsFinished() const { return !IsReady() && !IsPending(); }
	TSessionReturnCode GetStatus() const { return m_status; }
	int GetLastError() const { return m_lastError; }

protected:
	TPCSessionStorageManager* GetManager() const { return m_pManager; }

	TPCSessionStorageManager* m_pManager; /* +0x04 */
	TSessionReturnCode m_status; /* +0x08 */
	int m_lastError; /* +0x0C */
	int m_processId; /* +0x10 */
};

struct TPCWriteProcess : public TPCSessionStorageProcess
{
	TPCWriteProcess(TPCSessionStorageManager* pManager);
	bool Start(const char* fileName, const unsigned char* pData, int dataSize);
	virtual void Tick();
protected:
	virtual void PostProcessCleanup();
	OVERLAPPED m_overlapped; /* +0x14 */
	HANDLE m_hFile; /* +0x28 */
	int m_dataSize; /* +0x2C */
};

struct TPCReadProcess : public TPCSessionStorageProcess
{
	TPCReadProcess(TPCSessionStorageManager* pManager);
	bool Start(const char* fileName, const unsigned char* pData, int dataSize);
	virtual void Tick();
protected:
	virtual void PostProcessCleanup();
	OVERLAPPED m_overlapped; /* +0x14 */
	HANDLE m_hFile; /* +0x28 */
	int m_dataSize; /* +0x2C */
};

struct TPCGetContentListProcess : public TPCSessionStorageProcess
{
	TPCGetContentListProcess(TPCSessionStorageManager* pManager);
	bool Start(TArray<TRefFile*>& dFileList);
	virtual void Tick();
};

struct TPCGetPreviewsProcess : public TPCSessionStorageProcess
{
	TPCGetPreviewsProcess(TPCSessionStorageManager* pManager);
	~TPCGetPreviewsProcess();
	bool Start();
	virtual void Tick();
	virtual void ReportToInterface(TLoadSaveInterface* pInterface);

private:
	TArray<TRefFile*> m_dFileList;
	TArray<TSessionPreview> m_dPreviews;
	TPCGetContentListProcess* m_pContentListProcess;
};

struct TPCDeleteProcess : public TPCSessionStorageProcess
{
	TPCDeleteProcess(TPCSessionStorageManager* pManager);
	bool Start(const char* fileName);
	virtual void Tick();
	virtual void ReportToInterface(TLoadSaveInterface* pInterface);
};

struct TPCSaveProcess : public TPCSessionStorageProcess
{
	TPCSaveProcess(TPCSessionStorageManager* pManager);
	~TPCSaveProcess();
	bool Start(TSaveGameData* pGameData);
	virtual void Tick();
	virtual void ReportToInterface(TLoadSaveInterface* pInterface);
protected:
	void TickWriteProcess();
	TSaveGameData* m_pGameData; /* +0x14 */
	TPCWriteProcess* m_pWriteProcess; /* +0x18 */
};

struct TPCLoadProcess : public TPCSessionStorageProcess
{
	TPCLoadProcess(TPCSessionStorageManager* pManager);
	~TPCLoadProcess();
	bool Start(TSaveGameData* pGameData);
	virtual void Tick();
	virtual void ReportToInterface(TLoadSaveInterface* pInterface);
protected:
	void StartReadProcess();
	void TickReadProcess();
	TSaveGameData* m_pGameData; /* +0x14 */
	TPCReadProcess* m_pReadProcess; /* +0x18 */
};

struct TPCSessionStorageManager : public TSessionStorageManager
{
	TPCSessionStorageManager(TLoadSaveInterface* pInterface);
	~TPCSessionStorageManager();

	virtual void Init();
	virtual void Tick();
	virtual void GetPreviews(int userId, int deviceId);
	virtual void SaveGame(TSaveGameData* pGameData, int userId, int deviceId);
	virtual void LoadGame(TSaveGameData* pGameData, int userId, int deviceId);
	virtual void DeleteGame(const char* fileName, int userId, int deviceId);
	virtual bool IsDeviceConnected(int deviceId);
	virtual bool IsUserSignedIn(int userId);
	virtual void SetActiveUser(int userId) {} // FUNCTION: SHH 0x10c14340
	virtual void RegisterAchievement(unsigned int achievementId) {} // FUNCTION: SHH 0x10c14350
	virtual void RichPresence(unsigned int a, unsigned int b, bool c) {} // FUNCTION: SHH 0x10c14360
	virtual TSessionReturnCode GetDeviceFreeSpace(int deviceId, int& freeSpace);
	virtual TSessionReturnCode GetDeviceName(int deviceId, unsigned short* const deviceName, int maxLength);
	virtual TSessionReturnCode SelectDevice(int userId, unsigned int bytesRequested, bool forceShow) { return SRC_Failed; } // FUNCTION: SHH 0x10c14370
	virtual TSessionReturnCode SignInCurrentUser() { return SRC_Failed; } // FUNCTION: SHH 0x10c14390
	virtual void GetCurrentDateAndTime(TSessionDateTime& dateTime);

	void GetMyDocumentsFolder(TString& folder);
	void GetSavesFolder(TString& folder);
	void GetFullFileName(const char* fileName, TString& fullFileName);

protected:
	void CreateSavesFolder();
	void HandleFinishedProcess(TPCSessionStorageProcess* pProcess);
	void RemoveFinishedProcess(TPCSessionStorageProcess* pProcess);

	TArray<TPCSessionStorageProcess*> m_dActiveProcesses; /* +0x08 */
};

static int s_nextProcessId = 0;

TPCSessionStorageProcess::TPCSessionStorageProcess(TPCSessionStorageManager* pManager) // FUNCTION: SHH 0x10c11e50
	: m_status(SRC_Ready),
	  m_lastError(0)
{
	++s_nextProcessId;
	m_processId = s_nextProcessId;
	m_pManager = pManager;
}

void TPCSessionStorageProcess::OnProcessStart() // FUNCTION: SHH 0x10c11ea0
{
	m_status = SRC_Pending;
}

void TPCSessionStorageProcess::OnProcessFail(TSessionReturnCode returnCode, int lastError) // FUNCTION: SHH 0x10c11ec0
{
	PostProcessCleanup();
	m_status = returnCode;
	m_lastError = lastError;
}

void TPCSessionStorageProcess::OnProcessSuccess() // FUNCTION: SHH 0x10c11ef0
{
	PostProcessCleanup();
	m_status = SRC_Success;
}

bool TPCSessionStorageProcess::IsDataSizeValid(int dataSize) // FUNCTION: SHH 0x10c11f20
{
	if ((dataSize % 512) == 0)
	{
		return true;
	}
	return false;
}

TPCSessionStorageManager::TPCSessionStorageManager(TLoadSaveInterface* pInterface) // FUNCTION: SHH 0x10c11f50
	: TSessionStorageManager(pInterface)
{
}

TPCSessionStorageManager::~TPCSessionStorageManager() // FUNCTION: SHH 0x10c11f90
{
}

void TPCSessionStorageManager::GetMyDocumentsFolder(TString& folder) // FUNCTION: SHH 0x10c11fc0
{
	HWND hParent = 0;
	char path[MAX_PATH];
	// NOTE: The original stores the result and uses the path without checking it.
	HRESULT hResult = SHGetFolderPathA(hParent, CSIDL_COMMON_DOCUMENTS, 0, SHGFP_TYPE_CURRENT, path);
	folder = TString(path);
}

void TPCSessionStorageManager::GetSavesFolder(TString& folder) // FUNCTION: SHH 0x10c12070
{
	GetMyDocumentsFolder(folder);
	folder.Append("\\");
	folder.Append(TString(m_pInterface->PC_GetApplicationFolderName()));
}

void TPCSessionStorageManager::GetFullFileName(const char* fileName, TString& fullFileName) // FUNCTION: SHH 0x10c12120
{
	TString suffix((char*)"\\%s.bin", fileName);
	GetSavesFolder(fullFileName);
	fullFileName.Append(suffix);
}

void TPCSessionStorageManager::CreateSavesFolder() // FUNCTION: SHH 0x10c121a0
{
	TString folder;
	GetSavesFolder(folder);
	Dir_Create(TFileName(folder, (CaseType)0));
}

void TPCSessionStorageManager::Init() // FUNCTION: SHH 0x10c12230
{
	CreateSavesFolder();
}

void TPCSessionStorageManager::HandleFinishedProcess(TPCSessionStorageProcess* pProcess) // FUNCTION: SHH 0x10c12250
{
	pProcess->ReportToInterface(m_pInterface);
}

void TPCSessionStorageManager::RemoveFinishedProcess(TPCSessionStorageProcess* pProcess) // FUNCTION: SHH 0x10c12280
{
	m_dActiveProcesses.Erase(std::find(m_dActiveProcesses.Begin(), m_dActiveProcesses.End(), pProcess));
	delete pProcess;
}

void TPCSessionStorageManager::Tick() // FUNCTION: SHH 0x10c12340
{
	for (int i = m_dActiveProcesses.Length() - 1; i >= 0; --i)
	{
		if (m_dActiveProcesses[i]->IsPending())
		{
			m_dActiveProcesses[i]->Tick();
		}
		if (m_dActiveProcesses[i]->IsFinished())
		{
			HandleFinishedProcess(m_dActiveProcesses[i]);
			RemoveFinishedProcess(m_dActiveProcesses[i]);
			// NOTE: The original explicitly continues from the finished-process branch.
			continue;
		}
	}
}

void TPCSessionStorageManager::SaveGame(TSaveGameData* pGameData, int userId, int deviceId) // FUNCTION: SHH 0x10c12470
{
	TPCSaveProcess* pProcess = new TPCSaveProcess(this);
	if (pProcess->Start(pGameData) == true)
	{
		m_dActiveProcesses.Add(pProcess);
	}
	else
	{
		HandleFinishedProcess(pProcess);
		delete pProcess;
	}
}

void TPCSessionStorageManager::LoadGame(TSaveGameData* pGameData, int userId, int deviceId) // FUNCTION: SHH 0x10c12570
{
	TPCLoadProcess* pProcess = new TPCLoadProcess(this);
	if (pProcess->Start(pGameData) == true)
	{
		m_dActiveProcesses.Add(pProcess);
	}
	else
	{
		HandleFinishedProcess(pProcess);
		delete pProcess;
	}
}

void TPCSessionStorageManager::DeleteGame(const char* fileName, int userId, int deviceId) // FUNCTION: SHH 0x10c12670
{
	TPCDeleteProcess* pProcess = new TPCDeleteProcess(this);
	if (pProcess->Start(fileName) == true)
	{
		m_dActiveProcesses.Add(pProcess);
	}
	else
	{
		HandleFinishedProcess(pProcess);
		delete pProcess;
	}
}

void TPCSessionStorageManager::GetPreviews(int userId, int deviceId) // FUNCTION: SHH 0x10c12740
{
	TPCGetPreviewsProcess* pProcess = new TPCGetPreviewsProcess(this);
	if (pProcess->Start() == true)
	{
		m_dActiveProcesses.Add(pProcess);
	}
	else
	{
		HandleFinishedProcess(pProcess);
		delete pProcess;
	}
}

bool TPCSessionStorageManager::IsDeviceConnected(int deviceId) // FUNCTION: SHH 0x10c12830
{
	return true;
}

bool TPCSessionStorageManager::IsUserSignedIn(int userId) // FUNCTION: SHH 0x10c12840
{
	return true;
}

TSessionReturnCode TPCSessionStorageManager::GetDeviceFreeSpace(int deviceId, int& freeSpace) // FUNCTION: SHH 0x10c12850 // The 64-bit size conversion awaits byte verification.
{
	ULARGE_INTEGER numberOfFreeBytes;
	ULARGE_INTEGER diskSize;
	ULARGE_INTEGER availableBytes;
	// NOTE: The original reports the low word of total capacity.
	GetDiskFreeSpaceExA(0, &availableBytes, &diskSize, &numberOfFreeBytes);
	freeSpace = (int)diskSize.QuadPart;
	return SRC_Success;
}

TSessionReturnCode TPCSessionStorageManager::GetDeviceName(int deviceId, unsigned short* const deviceName, int maxLength) // FUNCTION: SHH 0x10c12880
{
	const wchar_t* name = L"Hard Drive";
	MemCpy(deviceName, name, maxLength);
	return SRC_Success;
}

void TPCSessionStorageManager::GetCurrentDateAndTime(TSessionDateTime& dateTime) // FUNCTION: SHH 0x10c128b0
{
	SYSTEMTIME st;
	GetLocalTime(&st);
	dateTime.year = st.wYear;
	dateTime.month = (unsigned char)st.wMonth;
	dateTime.day = (unsigned char)st.wDay;
	dateTime.hour = (unsigned char)st.wHour;
	dateTime.minute = (unsigned char)st.wMinute;
	dateTime.second = (unsigned char)st.wSecond;
}

TSessionStorageManager* CreateSessionStorageManager(TLoadSaveInterface* pInterface) // FUNCTION: SHH 0x10c12900
{
	TSessionStorageManager* pManager = new TPCSessionStorageManager(pInterface);
	return pManager;
}

TPCWriteProcess::TPCWriteProcess(TPCSessionStorageManager* pManager) // FUNCTION: SHH 0x10c12980
	: TPCSessionStorageProcess(pManager),
	  m_hFile(0)
{
	ZeroMemory(&m_overlapped, sizeof(OVERLAPPED));
}

bool TPCWriteProcess::Start(const char* fileName, const unsigned char* pData, int dataSize) // FUNCTION: SHH 0x10c129d0
{
	OnProcessStart();
	m_dataSize = dataSize;
	if (!IsDataSizeValid(dataSize))
	{
		OnProcessFail(SRC_InvalidDataSize, 0);
		return false;
	}

	m_hFile = CreateFileA(fileName, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
	if (m_hFile == INVALID_HANDLE_VALUE)
	{
		OnProcessFail(SRC_CreateFileFailed, GetLastError());
		return false;
	}

	DWORD bytesWritten = 0;
	if (WriteFile(m_hFile, pData, dataSize, &bytesWritten, 0) && bytesWritten == dataSize)
	{
		return true;
	}

	OnProcessFail(SRC_Failed, GetLastError());
	return false;
}

void TPCWriteProcess::Tick() // FUNCTION: SHH 0x10c12ac0
{
	OnProcessSuccess();
}

void TPCWriteProcess::PostProcessCleanup() // FUNCTION: SHH 0x10c12ae0
{
	if (m_overlapped.hEvent)
	{
		CloseHandle(m_overlapped.hEvent);
	}
	if (m_hFile)
	{
		CloseHandle(m_hFile);
	}
}

TPCReadProcess::TPCReadProcess(TPCSessionStorageManager* pManager) // FUNCTION: SHH 0x10c12b20
	: TPCSessionStorageProcess(pManager),
	  m_hFile(0)
{
	ZeroMemory(&m_overlapped, sizeof(OVERLAPPED));
}

bool TPCReadProcess::Start(const char* fileName, const unsigned char* pData, int dataSize) // FUNCTION: SHH 0x10c12b70
{
	OnProcessStart();
	m_dataSize = dataSize;
	if (!IsDataSizeValid(dataSize))
	{
		OnProcessFail(SRC_InvalidDataSize, 0);
		return false;
	}

	m_hFile = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (m_hFile == INVALID_HANDLE_VALUE)
	{
		OnProcessFail(SRC_ContentNotFound, GetLastError());
		return false;
	}

	DWORD bytesRead = 0;
	if (ReadFile(m_hFile, const_cast<unsigned char*>(pData), m_dataSize, &bytesRead, 0) && bytesRead == m_dataSize)
	{
		return true;
	}

	OnProcessFail(SRC_Failed, GetLastError());
	return false;
}

void TPCReadProcess::Tick() // FUNCTION: SHH 0x10c12c70
{
	OnProcessSuccess();
}

void TPCReadProcess::PostProcessCleanup() // FUNCTION: SHH 0x10c12c90
{
	if (m_overlapped.hEvent)
	{
		CloseHandle(m_overlapped.hEvent);
	}
	if (m_hFile)
	{
		CloseHandle(m_hFile);
	}
}

TPCGetContentListProcess::TPCGetContentListProcess(TPCSessionStorageManager* pManager) // FUNCTION: SHH 0x10c12cd0
	: TPCSessionStorageProcess(pManager)
{
}

bool TPCGetContentListProcess::Start(TArray<TRefFile*>& dFileList) // FUNCTION: SHH 0x10c12d00 // Save-file enumeration awaits byte verification.
{
	OnProcessStart();
	TString folder;
	GetManager()->GetSavesFolder(folder);
	folder.Append(TString((char*)"\\*.%s", "bin"));
	TFileName fileName(folder, DONT_MODIFYCASE);
	Dir_Find(dFileList, fileName, true, false, false);
	return true;
}

void TPCGetContentListProcess::Tick() // FUNCTION: SHH 0x10c12de0
{
	OnProcessSuccess();
}

TPCGetPreviewsProcess::TPCGetPreviewsProcess(TPCSessionStorageManager* pManager) // FUNCTION: SHH 0x10c12e00
	: TPCSessionStorageProcess(pManager)
{
	m_pContentListProcess = new TPCGetContentListProcess(pManager);
}

TPCGetPreviewsProcess::~TPCGetPreviewsProcess() // FUNCTION: SHH 0x10c12ec0
{
	delete m_pContentListProcess;
}

bool TPCGetPreviewsProcess::Start() // FUNCTION: SHH 0x10c12f30
{
	OnProcessStart();
	if (!m_pContentListProcess->Start(m_dFileList))
	{
		OnProcessFail(m_pContentListProcess->GetStatus(), m_pContentListProcess->GetLastError());
		return false;
	}
	return true;
}

void TPCGetPreviewsProcess::Tick() // STUB: SHH 0x10c12fa0 // Preview loop locals and file-header buffer await byte verification.
{
	if (m_pContentListProcess->IsPending())
	{
		m_pContentListProcess->Tick();
		if (m_pContentListProcess->IsFinished())
		{
			if (m_pContentListProcess->GetStatus() != SRC_Success)
			{
				OnProcessFail(m_pContentListProcess->GetStatus(), m_pContentListProcess->GetLastError());
			}
			else
			{
				for (int i = 0, count = m_dFileList.Length(); i < count; ++i)
				{
					TSessionDateTime dateTime;
					TString fileName(m_dFileList[i]->name);
					fileName.Path_StripExt();
					TString fullFileName;
					GetManager()->GetFullFileName(*fileName, fullFileName);
					HANDLE hFile = CreateFileA(*fullFileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
					unsigned char headerData[1024];
					if (hFile != INVALID_HANDLE_VALUE)
					{
						FILETIME ignoredTime;
						FILETIME writeTime;
						if (GetFileTime(hFile, &ignoredTime, &ignoredTime, &writeTime) == TRUE)
						{
							FILETIME localTime;
							SYSTEMTIME systemTime;
							FileTimeToLocalFileTime(&writeTime, &localTime);
							FileTimeToSystemTime(&localTime, &systemTime);
							dateTime.year = systemTime.wYear;
							dateTime.month = (unsigned char)systemTime.wMonth;
							dateTime.day = (unsigned char)systemTime.wDay;
							dateTime.hour = (unsigned char)systemTime.wHour;
							dateTime.minute = (unsigned char)systemTime.wMinute;
							dateTime.second = (unsigned char)systemTime.wSecond;
						}
						DWORD bytesRead;
						ReadFile(hFile, headerData, sizeof(headerData), &bytesRead, 0);
						CloseHandle(hFile);
					}

					// NOTE: The original adds a preview even when opening or reading its header fails.
					TSessionPreview preview(*fileName, *fileName, 1, dateTime, headerData);
					m_dPreviews.Add(preview);
				}
				OnProcessSuccess();
			}
		}
	}
}

void TPCGetPreviewsProcess::ReportToInterface(TLoadSaveInterface* pInterface) // FUNCTION: SHH 0x10c13330
{
	if (IsSuccess() == true)
	{
		pInterface->OnGetPreviewsSuccess(m_dPreviews);
	}
	else
	{
		pInterface->OnGetPreviewsFailed(GetStatus(), GetLastError());
	}
}

TPCDeleteProcess::TPCDeleteProcess(TPCSessionStorageManager* pManager) // FUNCTION: SHH 0x10c13390
	: TPCSessionStorageProcess(pManager)
{
}

bool TPCDeleteProcess::Start(const char* fileName) // FUNCTION: SHH 0x10c133c0 // The manager accessor expansion and string cleanup await byte verification.
{
	OnProcessStart();
	TString fullFileName;
	GetManager()->GetFullFileName(fileName, fullFileName);
	if (!DeleteFileA(*fullFileName))
	{
		OnProcessFail(SRC_Failed, 0);
		return false;
	}

	OnProcessSuccess();
	return true;
}

void TPCDeleteProcess::Tick() // FUNCTION: SHH 0x10c13490
{
}

void TPCDeleteProcess::ReportToInterface(TLoadSaveInterface* pInterface) // FUNCTION: SHH 0x10c134a0
{
	if (GetStatus() == SRC_Success)
	{
		pInterface->OnDeleteGameSuccess();
	}
	else
	{
		// Original quirk: calls OnGetPreviewsFailed (vtable slot 18, +0x48) instead of OnDeleteGameFailed.
		pInterface->OnGetPreviewsFailed(GetStatus(), GetLastError());
	}
}

TPCSaveProcess::TPCSaveProcess(TPCSessionStorageManager* pManager) // FUNCTION: SHH 0x10c13500
	: TPCSessionStorageProcess(pManager)
{
	m_pWriteProcess = new TPCWriteProcess(pManager);
}

TPCSaveProcess::~TPCSaveProcess() // FUNCTION: SHH 0x10c135a0
{
	delete m_pWriteProcess;
}

bool TPCSaveProcess::Start(TSaveGameData* pGameData) // FUNCTION: SHH 0x10c135d0 // The manager accessor expansion and write failure cleanup await byte verification.
{
	OnProcessStart();
	m_pGameData = pGameData;
	TString fullFileName;
	GetManager()->GetFullFileName(pGameData->GetFileName(), fullFileName);
	m_pGameData->WriteToDataBuffer();

	if (!m_pWriteProcess->Start(*fullFileName, m_pGameData->GetData(), m_pGameData->GetDataSize()))
	{
		OnProcessFail(m_pWriteProcess->GetStatus(), m_pWriteProcess->GetLastError());
		return false;
	}
	return true;
}

void TPCSaveProcess::TickWriteProcess() // FUNCTION: SHH 0x10c136f0
{
	m_pWriteProcess->Tick();
	if (m_pWriteProcess->IsFinished())
	{
		if (!m_pWriteProcess->IsSuccess())
		{
			OnProcessFail(m_pWriteProcess->GetStatus(), m_pWriteProcess->GetLastError());
		}
		else
		{
			OnProcessSuccess();
		}
	}
}

void TPCSaveProcess::Tick() // FUNCTION: SHH 0x10c137b0
{
	if (m_pWriteProcess->IsPending())
	{
		TickWriteProcess();
	}
}

void TPCSaveProcess::ReportToInterface(TLoadSaveInterface* pInterface) // FUNCTION: SHH 0x10c137e0
{
	if (IsSuccess())
	{
		pInterface->OnSaveGameSuccess();
	}
	else
	{
		pInterface->OnSaveGameFailed(GetStatus(), GetLastError());
	}
}

TPCLoadProcess::TPCLoadProcess(TPCSessionStorageManager* pManager) // FUNCTION: SHH 0x10c13840
	: TPCSessionStorageProcess(pManager)
{
	m_pReadProcess = new TPCReadProcess(pManager);
}

TPCLoadProcess::~TPCLoadProcess() // FUNCTION: SHH 0x10c138e0
{
	delete m_pReadProcess;
}

bool TPCLoadProcess::Start(TSaveGameData* pGameData) // FUNCTION: SHH 0x10c13910
{
	OnProcessStart();
	m_pGameData = pGameData;
	return true;
}

void TPCLoadProcess::StartReadProcess() // FUNCTION: SHH 0x10c13940 // The filename and manager temporaries await byte verification.
{
	TString fullFileName;
	const char* fileName = m_pGameData->GetFileName();
	GetManager()->GetFullFileName(fileName, fullFileName);
	if (!m_pReadProcess->Start(*fullFileName, m_pGameData->GetData(), m_pGameData->GetDataSize()))
	{
		OnProcessFail(m_pReadProcess->GetStatus(), m_pReadProcess->GetLastError());
		return;
	}
}

void TPCLoadProcess::TickReadProcess() // FUNCTION: SHH 0x10c13a30
{
	m_pReadProcess->Tick();
	if (m_pReadProcess->IsFinished())
	{
		if (!m_pReadProcess->IsSuccess())
		{
			OnProcessFail(m_pReadProcess->GetStatus(), m_pReadProcess->GetLastError());
		}
		else
		{
			OnProcessSuccess();
		}
	}
}

void TPCLoadProcess::Tick() // FUNCTION: SHH 0x10c13af0
{
	if (m_pReadProcess->IsPending())
	{
		TickReadProcess();
	}
	else
	{
		StartReadProcess();
	}
}

void TPCLoadProcess::ReportToInterface(TLoadSaveInterface* pInterface) // FUNCTION: SHH 0x10c13b30
{
	if (IsSuccess())
	{
		m_pGameData->ReadFromDataBuffer();
		pInterface->OnLoadGameSuccess();
	}
	else
	{
		pInterface->OnLoadGameFailed(GetStatus(), GetLastError());
	}
}

} // namespace Sessions

// FUNCTION: SHH 0x10c147a0 ??0?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAE@XZ
// FUNCTION: SHH 0x10c14820 ??1?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@UAE@XZ
// FUNCTION: SHH 0x10c14910 ?OnHeapSwitch@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@UAEXXZ
// FUNCTION: SHH 0x10c14950 ?OnHeapReset@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@UAEXXZ
// FUNCTION: SHH 0x10c14a10 ?Add@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAEHABQAUTPCSessionStorageProcess@Sessions@@@Z
// FUNCTION: SHH 0x10c15070 ?At@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAEAAPAUTPCSessionStorageProcess@Sessions@@H@Z
// FUNCTION: SHH 0x10c15160 ?Erase@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAEXPAPAUTPCSessionStorageProcess@Sessions@@0@Z
// FUNCTION: SHH 0x10c15240 ?Expand@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@AAEXH@Z
// FUNCTION: SHH 0x10c152e0 ?MoveToNewBuffer@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@AAEXXZ
// FUNCTION: SHH 0x10c15510 ?SetAllocLength@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@QAEXH@Z
// FUNCTION: SHH 0x10c156c0 ?Allocate@?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@CAPAPAUTPCSessionStorageProcess@Sessions@@H@Z

template TArray<Sessions::TPCSessionStorageProcess*>::TArray();
template TArray<Sessions::TPCSessionStorageProcess*>::~TArray();
template void TArray<Sessions::TPCSessionStorageProcess*>::OnHeapSwitch();
template void TArray<Sessions::TPCSessionStorageProcess*>::OnHeapReset();
template int TArray<Sessions::TPCSessionStorageProcess*>::Add(Sessions::TPCSessionStorageProcess* const&);
template Sessions::TPCSessionStorageProcess*& TArray<Sessions::TPCSessionStorageProcess*>::At(int);
template void TArray<Sessions::TPCSessionStorageProcess*>::Erase(Sessions::TPCSessionStorageProcess**, Sessions::TPCSessionStorageProcess**);
template void TArray<Sessions::TPCSessionStorageProcess*>::Expand(int);
template void TArray<Sessions::TPCSessionStorageProcess*>::MoveToNewBuffer();
template void TArray<Sessions::TPCSessionStorageProcess*>::SetAllocLength(int);
template Sessions::TPCSessionStorageProcess** TArray<Sessions::TPCSessionStorageProcess*>::Allocate(int);
// FUNCTION: SHH 0x10c14ff0 ??_E?$TArray@PAUTPCSessionStorageProcess@Sessions@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10c14b70 ??0?$TArray@UTSessionPreview@Sessions@@@@QAE@XZ
template TArray<Sessions::TSessionPreview>::TArray();
// FUNCTION: SHH 0x10c14bf0 ??1?$TArray@UTSessionPreview@Sessions@@@@UAE@XZ
template TArray<Sessions::TSessionPreview>::~TArray();
// FUNCTION: SHH 0x10c14d00 ?OnHeapSwitch@?$TArray@UTSessionPreview@Sessions@@@@UAEXXZ
template void TArray<Sessions::TSessionPreview>::OnHeapSwitch();
// FUNCTION: SHH 0x10c14d40 ?OnHeapReset@?$TArray@UTSessionPreview@Sessions@@@@UAEXXZ
template void TArray<Sessions::TSessionPreview>::OnHeapReset();
// FUNCTION: SHH 0x10c14e20 ?Add@?$TArray@UTSessionPreview@Sessions@@@@QAEHABUTSessionPreview@Sessions@@@Z
template int TArray<Sessions::TSessionPreview>::Add(Sessions::TSessionPreview const&);
// FUNCTION: SHH 0x10c15030 ??_E?$TArray@UTSessionPreview@Sessions@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10c15390 ?Expand@?$TArray@UTSessionPreview@Sessions@@@@AAEXH@Z
template void TArray<Sessions::TSessionPreview>::Expand(int);
// FUNCTION: SHH 0x10c15430 ?MoveToNewBuffer@?$TArray@UTSessionPreview@Sessions@@@@AAEXXZ
template void TArray<Sessions::TSessionPreview>::MoveToNewBuffer();
// FUNCTION: SHH 0x10c15710 ?SetAllocLength@?$TArray@UTSessionPreview@Sessions@@@@QAEXH@Z
template void TArray<Sessions::TSessionPreview>::SetAllocLength(int);
// FUNCTION: SHH 0x10c15960 ?Allocate@?$TArray@UTSessionPreview@Sessions@@@@CAPAUTSessionPreview@Sessions@@H@Z
template Sessions::TSessionPreview* TArray<Sessions::TSessionPreview>::Allocate(int);
// FUNCTION: SHH 0x10c159b0 ?Erase@?$TArray@UTSessionPreview@Sessions@@@@QAEXPAUTSessionPreview@Sessions@@0@Z
template void TArray<Sessions::TSessionPreview>::Erase(Sessions::TSessionPreview*, Sessions::TSessionPreview*);
