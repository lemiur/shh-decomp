#ifndef SHV_IMASTERCAMERASILENTHILL_H
#define SHV_IMASTERCAMERASILENTHILL_H
#include "CameraDebugModes.h"
#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
























































// The game's camera manager: adds the Silent Hill camera components to those of the engine and keeps the
// Navigation camera as the default.
struct ICameraControlManagerSilentHill : public ICameraControlManager
{
	INSTANCE_DECLARE(ICameraControlManagerSilentHill, ICameraControlManager, false) // FUNCTION: SHH 0x10d38b50 // FUNCTION: SHH 0x10d38b80 // FUNCTION: SHH 0x10d38c20 // FUNCTION: SHH 0x10d38c50 // FUNCTION: SHH 0x10d38c70


	ICameraControlManagerSilentHill();
	virtual ~ICameraControlManagerSilentHill();


	// Returns how many component types there are, engine and game together: ids 0 to 39.
	virtual short Prop_SerializeNumberOfControllerItems() { return 40; } // FUNCTION: SHH 0x10d38c80
	virtual void Prop_SerializeControllerItems(TScriptDef* pScriptDef);
	virtual void SetTrait(unsigned int nTrait, TCameraControlComponentController& Dst);
	virtual void CopyTrait(const unsigned int Trait, const TCameraControlComponentBase& Src, TCameraControlComponentController& Dst);
	virtual TCameraControlComponentBase* SetupInstanceController(TXMLPropertyFormatter& f, const char* name);
	virtual void AddDefaultCameras();
	virtual void Singleton_OnMapEvent(const char* szMapName, IObject::EMapEvent eEvent, unsigned int flags);
};



#endif
