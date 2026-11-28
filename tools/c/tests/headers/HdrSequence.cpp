// Compile check for `pdb.exe header scripting::TSequence`: only its "needs" are supplied (stand-ins).
struct TTypeInfoPrim { int stub; };
namespace scripting { struct TAnimEventCondition { enum Type { Type_stub }; }; }
template <int N> struct TBitField { unsigned int m_BitArray[(N + 31) / 32]; };
template <class T> struct TResource { void* m_pResBase; };
template <class T> struct TArray { T* pData; };
#include "scripting_TSequence.gen.h"
int shh_probe = sizeof(scripting::TSequence);
