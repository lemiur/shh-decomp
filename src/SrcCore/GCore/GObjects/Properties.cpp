#include "Properties.h"
#include "InstanceManager.h"
#include "StdArchive.h"











// Turns a reference link from an archive back into an instance pointer; a plain cast.
IInstance* RefLinkToInstCast(unsigned char* nRef) // FUNCTION: SHH 0x103220e0
{
	return reinterpret_cast<IInstance*>(nRef);
}
// Turns an instance pointer into a reference link for an archive; a plain cast.
unsigned char* InstToRefLinkCast(IInstance* pInstance) // FUNCTION: SHH 0x103220f0
{
	return reinterpret_cast<unsigned char*>(pInstance);
}



// Stores a runtime type in the archive as its class name. When reading, a class that no longer exists gives the
// null type; when writing, the null type gives an empty name.
TArchive& operator<<(TArchive& aArchive, TTypeInfoPrim& aTypeInfo) // FUNCTION: SHH 0x10322100
{
	TString strClass;

	if (aArchive.IsReading())
	{
		aArchive << strClass;
		TScriptDef* pDef = TInstanceManager::FindScriptDef(*strClass);
		if (pDef)
			aTypeInfo = pDef->GetTypeInfo();
		else
			aTypeInfo = TTypeInfoPrim();
	}
	else
	{
		TScriptDef* pDef = TInstanceManager::FindScriptDef(aTypeInfo);

		strClass = pDef ? pDef->m_szScript : "";
		aArchive << strClass;
	}
	return aArchive;





}
