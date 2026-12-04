#ifndef STDREGISTRY_H
#define STDREGISTRY_H

struct TString;

struct TRegistryEdit
{
	static void SetModuleShortcut(const char*, const char*, const char*, const char*);
	static void GetModuleName(TString& name);
	static void GetSystemName(TString& name);
};

#endif
