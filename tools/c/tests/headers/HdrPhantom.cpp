// Compile check for `pdb.exe header physics::TPhantom`: only its "needs" are supplied (stand-ins).
namespace physics { struct TCollisionRep { int stub; }; struct TPhantomProps { int stub; }; }
template <class T> struct TEntityNode { T* next; };
template <class T> struct TArray { T* pData; };
#include "physics_TPhantom.gen.h"
int shh_probe = sizeof(physics::TPhantom);
