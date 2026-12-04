#ifndef IENTITY_H
#define IENTITY_H

#include "IObject.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct TAnimPreview;
struct IEntity : public IObject /* +0x0 */ {
	INSTANCE_DECLARE(IEntity, IObject, true) // FUNCTION: SHH 0x10334280 // FUNCTION: SHH 0x103342b0 // FUNCTION: SHH 0x103342e0 // FUNCTION: SHH 0x10334300
	IEntity(); // ientity.cpp:19
	virtual ~IEntity(); // override, ientity.cpp:24
	// PC only (the editor build); parameter names are not recorded.
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID() { return 0; }
	virtual unsigned int SlayEd_GetPlacementDistance() { return 0; } // FUNCTION: SHH 0x10114150
	virtual bool SlayEd_GetFlipState(bool&, bool&, bool&) { return false; } // FUNCTION: SHH 0x10114160
	virtual void SlayEd_SetFlipState(bool, bool, bool) {} // FUNCTION: SHH 0x10114180
	virtual TAnimPreview* GetAnimPreview() { return 0; } // vtbl slot 129, ientity.h:60 // FUNCTION: SHH 0x10114190
}; // sizeof 0x220 (X360: 0x210)

#endif
