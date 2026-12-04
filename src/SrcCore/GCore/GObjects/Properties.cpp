#include "Properties.h"
#include "InstanceManager.h"
#include "StdArchive.h"












IInstance* RefLinkToInstCast(unsigned char* nRef) // FUNCTION: SHH 0x103220e0
{
	return reinterpret_cast<IInstance*>(nRef);
}

unsigned char* InstToRefLinkCast(IInstance* pInstance) // FUNCTION: SHH 0x103220f0
{
	return reinterpret_cast<unsigned char*>(pInstance);
}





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
