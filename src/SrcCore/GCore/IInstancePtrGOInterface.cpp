#include "IInstancePtrGOInterface.h"
#include "GObjects/GO.h"
#include <exception>



// Finds the object that an instance pointer refers to by its id, even if it is disabled. Returns NULL if there
// is none.
IObject* IInstancePtrGOInterface::GetIObject(int nId) // FUNCTION: SHH 0x10224c20
{
	IObject* pObject = TGO::GetObject(nId, true); return pObject;
}
