// Compile check for `pdb.exe header ICharacter`: only its "needs" are supplied (stand-ins), plus the one nested
// class it lists as declared elsewhere.
struct IObject { enum EMapEvent { EMapEvent_stub }; int stub; };
struct IEntity : IObject { int stub; };
struct TVector { float x, y, z, pad; };
struct TMatrix4 { TVector rx, ry, rz, rl; };
struct TString { char* p; };
struct TGMMeshSpec { int stub; };
struct TDialogueData { int stub; };
template <class T> struct IInstancePtr { T* p; };
template <class T> struct TArray { T* pData; };
struct TCinematicsSaveInfo { int stub; };
struct TIDString { int stub; };
enum EBoundType { EBoundType_stub };
enum PHYSICS_CLASS { PHYSICS_CLASS_stub };
struct TDynamicHeightData { int stub; };
struct TCharacterHeadTracker { int stub; };
struct IWoundManager { struct TWounds { int stub; }; };
namespace localization { struct TText { int stub; }; }
struct TAnimPreview { int stub; };
struct ICharacterVariationManager { struct TXML { struct TCharacter; }; };
#include "ICharacter.gen.h"
