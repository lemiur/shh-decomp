



#include "StdRegistry.h"
#include "StdString.h"
#include "StdFileName.h"
#include "StdFile.h"
#include <windows.h>

void TRegistryEdit::SetModuleShortcut(const char* pModulePath, const char* pCommandFormat, const char* pExtension, const char* pFileType) // STUB: SHH 0x10cbf580
{
	TString icon("%s,0", pModulePath);
	TString command((char*)pCommandFormat, pModulePath);
	HKEY hKey;
	HKEY hSubKey;
	HKEY hOpenKey;
	HKEY hCommandKey;
	DWORD disposition;
	RegCreateKeyExA(HKEY_CLASSES_ROOT, pFileType, 0, 0, 0, KEY_ALL_ACCESS, 0, &hKey, &disposition);
	if (!hKey)
		return;
	RegCreateKeyExA(hKey, "DefaultIcon", 0, 0, 0, KEY_ALL_ACCESS, 0, &hSubKey, &disposition);
	RegSetValueExA(hSubKey, 0, 0, REG_SZ, (const BYTE*)icon.GetBufPtr(), icon.Length());
	RegCloseKey(hSubKey);
	RegCreateKeyExA(hKey, "shell", 0, 0, 0, KEY_ALL_ACCESS, 0, &hSubKey, &disposition);
	RegCreateKeyExA(hSubKey, "open", 0, 0, 0, KEY_ALL_ACCESS, 0, &hOpenKey, &disposition);
	RegCreateKeyExA(hOpenKey, "command", 0, 0, 0, KEY_ALL_ACCESS, 0, &hCommandKey, &disposition);
	bool bSetCommand = true;
	if (disposition == REG_OPENED_EXISTING_KEY)
	{
		char valueName[256];
		char value[256];
		DWORD valueNameLength = sizeof(valueName);
		DWORD valueLength = sizeof(value);
		DWORD type;
		if (RegEnumValueA(hCommandKey, 0, valueName, &valueNameLength, 0, &type, (BYTE*)value, &valueLength) == ERROR_SUCCESS)
		{
			TString existing(value);
			int i = existing.Length() - 1;
			while (i >= 0 && existing[i] != ' ')
				i--;
			if (i >= 0 && existing[i] == ' ')
				existing.SetLength(i);
			if (EqualsI(existing, pModulePath))
				bSetCommand = false;
			else
			{
				TFileName existingFile(existing, UPPERCASE);
				TFileName moduleFile(pModulePath, UPPERCASE);
				if (StdFile::Exists(existingFile.GetFilePath(), false))
				{
					if (StdFile::TimeAndDate(moduleFile.GetFilePath()) < StdFile::TimeAndDate(existingFile.GetFilePath()))
						bSetCommand = false;
				}
			}
		}
	}
	if (bSetCommand)
		RegSetValueExA(hCommandKey, 0, 0, REG_SZ, (const BYTE*)command.GetBufPtr(), command.Length());
	RegCloseKey(hCommandKey);
	RegCloseKey(hOpenKey);
	RegCloseKey(hSubKey);
	RegCloseKey(hKey);
	RegCreateKeyExA(HKEY_CLASSES_ROOT, pExtension, 0, 0, 0, KEY_ALL_ACCESS, 0, &hKey, &disposition);
	RegSetValueExA(hKey, 0, 0, REG_SZ, (const BYTE*)pFileType, 20);
	RegCloseKey(hKey);
}

void TRegistryEdit::GetModuleName(TString& name) // FUNCTION: SHH 0x10cbf9c0
{
	char path[1024];
	GetModuleFileNameA(0, path, sizeof(path));
	name.Set("%s", path);
}

void TRegistryEdit::GetSystemName(TString& name) // FUNCTION: SHH 0x10cbfa00
{
	char path[1024];
	GetSystemDirectoryA(path, sizeof(path));
	name.Set("%s", path);
}
