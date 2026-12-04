#ifndef SHV_AIMOVEMENTCONTROLLERFORMATIONSCRIPT_H
#define SHV_AIMOVEMENTCONTROLLERFORMATIONSCRIPT_H

#include "SHV_AIMovementControllerFormationBase.h"

struct TAIMovementControllerFormationScript : public TAIMovementControllerFormationBase
{
	typedef TAIMovementControllerFormationBase Parent;

	virtual void DefineFormation();
};

#endif
