#include "IInstancePtrGOInterface.h"
#include "GObjects/GO.h"
#include <exception>





IObject* IInstancePtrGOInterface::GetIObject(int nId) // FUNCTION: SHH 0x10224c20
{
	IObject* pObject = TGO::GetObject(nId, true); return pObject;
}
