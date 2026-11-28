// Compile check for `pdb.exe header TGame`: only its by-value needs are supplied (stand-ins).
struct TString { char stub[4]; };
struct TMatrix4 { float m[16]; };
enum TGAMESTATE { TGAMESTATE_stub };
enum TWarningCategory { TWarningCategory_stub };
struct TGameStatus { int stub; };
template <class T> struct TArray { int stub; };
#include "TGame.gen.h"
