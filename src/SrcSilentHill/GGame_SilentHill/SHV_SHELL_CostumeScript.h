#ifndef SHV_SHELL_COSTUMESCRIPT_H
#define SHV_SHELL_COSTUMESCRIPT_H

#include "SHV_UIScript.h"

namespace _UI
{
struct TUICostumeScript : public TUISilentHillScript
{
	TUICostumeScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUICostumeScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("CostumeScript"); } // FUNCTION: SHH 0x10ee3ca0
	RTTI_DECLARE(TUICostumeScript, TUISilentHillScript) // FUNCTION: SHH 0x10ee3ce0 // FUNCTION: SHH 0x10ee3d10 // FUNCTION: SHH 0x10ee3d90 // FUNCTION: SHH 0x10ee3dc0
	virtual void Init();
	virtual bool Call(TIDString);
};
}

#endif
