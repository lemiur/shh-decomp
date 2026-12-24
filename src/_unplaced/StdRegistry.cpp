



#include "StdRegistry.h"
#include "StdString.h"
#include "StdFileName.h"
#include "StdFile.h"
#include <windows.h>
#include <exception>
void TRegistryEdit::SetModuleShortcut(const char* pModulePath, const char* pCommandFormat, const char* pExtension, const char* pFileType) // FUNCTION: SHH 0x10cbf580
{
	TString iconText("%s,0", pModulePath);
	TString cmdStr((char*)pCommandFormat, pModulePath);
	HKEY rootKey;
	HKEY subKey;
	HKEY hOpenKey;
	HKEY hCommand;
	DWORD disposition;
	RegCreateKeyExA(HKEY_CLASSES_ROOT, pFileType, 0, 0, 0, KEY_ALL_ACCESS, 0, &rootKey, &disposition);
	if (!rootKey)
		return;
	RegCreateKeyExA(rootKey, "DefaultIcon", 0, 0, 0, KEY_ALL_ACCESS, 0, &subKey, &disposition);
	RegSetValueExA(subKey, 0, 0, REG_SZ, (const BYTE*)iconText.GetBufPtr(), iconText.Length());
	RegCloseKey(subKey);
	RegCreateKeyExA(rootKey, "shell", 0, 0, 0, KEY_ALL_ACCESS, 0, &subKey, &disposition);
	RegCreateKeyExA(subKey, "open", 0, 0, 0, KEY_ALL_ACCESS, 0, &hOpenKey, &disposition);
	RegCreateKeyExA(hOpenKey, "command", 0, 0, 0, KEY_ALL_ACCESS, 0, &hCommand, &disposition);
	bool writeCommand = true;
	if (disposition == REG_OPENED_EXISTING_KEY)
	{
		char szName[256];
		char dataBuf[256];
		DWORD dwNameLen = sizeof(szName);
		DWORD dwValLen = sizeof(dataBuf);
		DWORD dwType;
		if (RegEnumValueA(hCommand, 0, szName, &dwNameLen, 0, &dwType, (BYTE*)dataBuf, &dwValLen) == ERROR_SUCCESS)
		{
			TString existing(dataBuf);
			int i = existing.Length() - 1;
			while (i >= 0 && existing[i] != ' ')
				i--;
			if (i >= 0 && existing[i] == ' ')
				existing.SetLength(i);
			if (EqualsI(existing, TString(pModulePath)))
				writeCommand = false;
			else
			{
				TFileName existingFile(existing, LOWERCASE);
				TFileName moduleFile(pModulePath, LOWERCASE);
				if (StdFile::Exists(existingFile.GetFilePath(), false))
				{
					unsigned int moduleTime = StdFile::TimeAndDate(moduleFile.GetFilePath());
					unsigned int existingTime = StdFile::TimeAndDate(existingFile.GetFilePath());
					if (moduleTime < existingTime)
						writeCommand = false;
				}
			}
		}
	}
	if (writeCommand)
		RegSetValueExA(hCommand, 0, 0, REG_SZ, (const BYTE*)cmdStr.GetBufPtr(), cmdStr.Length());
	RegCloseKey(hCommand);
	RegCloseKey(hOpenKey);
	RegCloseKey(subKey);
	RegCloseKey(rootKey);
	RegCreateKeyExA(HKEY_CLASSES_ROOT, pExtension, 0, 0, 0, KEY_ALL_ACCESS, 0, &rootKey, &disposition);
	RegSetValueExA(rootKey, 0, 0, REG_SZ, (const BYTE*)pFileType, 20);
	RegCloseKey(rootKey);
}
// Returns the full path of the running program's executable file, not only its name.
void TRegistryEdit::GetModuleName(TString& name) // FUNCTION: SHH 0x10cbf9c0
{
	char path[1024];
	GetModuleFileNameA(0, path, sizeof(path));
	name.Set("%s", path);
}
// Returns the path of the Windows system folder.
void TRegistryEdit::GetSystemName(TString& name) // FUNCTION: SHH 0x10cbfa00
{
	char path[1024];
	GetSystemDirectoryA(path, sizeof(path));
	name.Set("%s", path);
}
